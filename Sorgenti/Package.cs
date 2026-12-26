using System;
using System.IO;
using System.Linq;
using System.Collections.Generic;
using System.Security.Cryptography;
using System.Diagnostics;
using System.Reflection;
using System.Windows.Forms;
using System.ComponentModel;
using System.Drawing;
using System.Text;
using System.Threading;
[assembly: AssemblyTitle("Ford Racing 2 - Multilingual Expansion")]
[assembly: AssemblyVersion("3.1.98.0")]
[assembly: AssemblyFileVersion("3.1.98.0")]
class Package {
 const string Clean="DE0E88A1BDA9DF8AEBD1EA1D27CE7BAE500645AEA9722E96B385324812E49768";
 const string Title="DLL Expansion 3.1.98",Layer="Expansion";
 const string Plugin=@"plugins\FR2Mod21.asi";
 const string Lan=@"plugins\FR2Lan25.asi";
 const string BaseLan="C7D284EEC1DF80E24C8C0AE41473D1A9C4CC6696A9B9598561C26532B9D98043";
 static bool SupportedLoader(string h){return h==Loader251||h=="9D8D37D393C989BADF76714C3EAC111250503D61F53D1069F8094FF470F84FC0";}
 const string Loader251="E0942E503AFF3591BF8A51C3C4E8E30ECBD3640FED8395F0BA6890523ACF0AAA";
 // Released builds only. The edition also selects the local diagnostics default.
 static readonly Dictionary<string,string> RaceReleases=new Dictionary<string,string>{
  {"32E979C029FAAA822B9239B083DA20403C72AA85FBF92709DECEF6DAD3B28FA8","25.86 (Private)"},
  {"135A2A56A8E2D8C67E4562809CA9FB5F9B05F128CFB8184790CB4D1D25D9EC3E","25.86 (Public)"},
 };
 const string Dll=@"FR2Mod\FR2X82.dll", Ini="Expansion.ini", Index=@"FR2-Backup-Expansion\manifest.txt";
 const string GripSignature="CA1148BFED28A16019119491BC44C3B158EE1FB291C32B47144D8F10AEFA4DC6";
 const string DialSignature="0650D83D64696EC8A3564236636E2F4FB49959D74FA355BA5D05C092CC4D9F89";
 const string FalconSignature="FB553B3DC915B479059869144B3FBFAF9DAEB53E212B9D5D54669DB32E4E1692";
 const string DriftSignature="E72603E400F814DDD45CF8B330FD2B637A49FE8B8E2B39FE2FDCFB77A0B2C6C9";
 const string DataSignature="EDEB4C3D1A90F2B3F192916E94D144BDF3A51617784E0216FBE54E829C9C52ED";
 const string PreviousDataSignature="23194869CB11767F1BAF52C78B25A976CDB6A3F448FA633909AF61CB33A9AB76";
 // Later patches opt in at build time, never through an editable game setting.
 static string CompatibleRelease(string path){
  if(!File.Exists(path))return null;
  var matches=System.Text.RegularExpressions.Regex.Matches(Encoding.ASCII.GetString(File.ReadAllBytes(path)),
   @"FR2EXP\|251\|([0-9]{1,5}\.[0-9]{1,5}(?:\.[0-9]{1,5})?)\|(Public|Private)\x00");
  Version ver;
  if(matches.Count!=1||!Version.TryParse(matches[0].Groups[1].Value,out ver)||ver<=new Version(25,86))return null;
  return ver+" ("+matches[0].Groups[2].Value+")";
 }
 const string Directions=@"plugins\FR2Directions314.asi",Collection=@"plugins\FR2Collection311.asi";
 static bool Extra311(string path){
  return path==Directions||path==Collection||path==@"GRAPHICS\GAME\TROPHY2\EXP311M3.dxg"||
   path==@"GRAPHICS\GAME\MODEICON\DRIFT.DXG"||path==@"GRAPHICS\GAME\MODEICON\DRIFT.PAG"||path==@"GRAPHICS\GAME\TROPHY2\EXP311M0.dxg"||
   path==@"GRAPHICS\GAME\TROPHY2\EXP311M1.dxg"||path==@"GRAPHICS\GAME\TROPHY2\EXP311M2.dxg";
 }
 // FR3 road rear/front ratios on FR2's grip scale: 36*47.58/47.07
 // and 38*49.59/44.74. The Focus also has equal off-road grip in FR3.
 // Apply after conversion or to a staged copy on update. X17/X20 and
 // the native WRC/GT records remain intact.
 static void RearGrip(string game,string stage){
  const string rel=@"DATA\ASCII\CARS\TYREDATA.DAT";
  const string prior="8E03E8E56088ED9596429CAFB4E4DF6C4089F2A834B6921B8AC47257AE06318D";
  const string tuned="4D4FDFC9E3159190163658034FE634BD3B8587DEA86FC72A4976975719BBBCDA";
  string dest=At(stage,rel);
  string source=File.Exists(dest)?dest:At(game,rel);
  string hash=Hash(source);
  if(hash==tuned)return;
  Require(hash==prior,"Unrecognized expansion tyre data. Check "+rel);
  var enc=Encoding.GetEncoding(28591);
  string data=enc.GetString(File.ReadAllBytes(source));
  data=SetGrip(data,"Y17","ROAD","32.0","36.39");
  data=SetGrip(data,"Y17","OFFROAD","30.0","33.5");
  data=SetGrip(data,"Y20","ROAD","37.50","42.12");
  Directory.CreateDirectory(Path.GetDirectoryName(dest));
  File.WriteAllBytes(dest,enc.GetBytes(data));
  Require(Hash(dest)==tuned,"Rear tyre verification failed.");
 }
 static string SetGrip(string data,string tyre,string surface,string before,string after){
  int start=data.IndexOf(":TYPE "+tyre+"\r\n",StringComparison.Ordinal);
  Require(start>=0,"Missing tyre "+tyre);
  int end=data.IndexOf("\r\n:TYPE ",start,StringComparison.Ordinal);
  Require(end>start,"Incomplete tyre "+tyre);
  string key="\r\n:"+surface+"_MAGIC_GRIP_NUMBER ";
  return data.Substring(0,start)+data.Substring(start,end-start).Replace(key+before+"\r\n",key+after+"\r\n")+data.Substring(end);
 }
 static void ExtraFiles(string game,string stage){
  RearGrip(game,stage);
  string path=At(stage,Collection);
  Directory.CreateDirectory(Path.GetDirectoryName(path));
  using(var input=Assembly.GetExecutingAssembly().GetManifestResourceStream("collection"))
  using(var f=new FileStream(path,FileMode.CreateNew,FileAccess.Write))input.CopyTo(f);
  using(var input=Assembly.GetExecutingAssembly().GetManifestResourceStream("directions"))
  using(var f=new FileStream(At(stage,Directions),FileMode.CreateNew,FileAccess.Write))input.CopyTo(f);
  Cups311.Drift(game,stage);
  Cups311.Create(game,stage);
  // Both full conversions and incremental installs use the same staged fix.
  const string falcon=@"3DDATA\CARS\X21";
  string target=At(stage,falcon);
  string source=File.Exists(Path.Combine(target,"3dobjs.xbx"))?target:At(game,falcon);
  string mesh=Hash(Path.Combine(source,"3dobjs.xbx")),vertices=Hash(Path.Combine(source,"3dobjsp.xbx"));
  const string fixedMesh="515AEB39E53E025D56DF37EECFFCD16352CDA394A9F3642E432CB10BD0A6C19C",
               fixedVertices="CFC28D041117C740FB0FBD9664D1B8EE7F60F651A45D63FE61C90F7403B0E079";
  if(mesh!=fixedMesh||vertices!=fixedVertices){
   Require(mesh=="EA770F4793B16F141E7384557522545206C42B6E88C0E5B26F8629ED69C72335"&&
           vertices=="918C1AEB1233D44B799F07E6EF98552D6BC667FE583991C571D3BF552434A57A","Unrecognized X21 model.");
   Mesh.Falcon389(source,target);
   Require(Hash(Path.Combine(target,"3dobjs.xbx"))==fixedMesh&&Hash(Path.Combine(target,"3dobjsp.xbx"))==fixedVertices,"X21 verification failed.");
  }
  // 3.1.8. Some AI cars are rendered without a tracked driver slot.
  // Protect those draws in the asset itself. In the native distance
  // loop (42F320), the first matching upper bound wins. Keep the near
  // cut and the invisible level. Never change stock cars or course LODs.
  for(int i=0;i<24;i++){
   string rel=@"3DDATA\CARS\X"+i.ToString("00")+@"\3DOBJDB.BIN";
   string dest=At(stage,rel);
   var data=File.ReadAllBytes(File.Exists(dest)?dest:At(game,rel));
   int pos=-1;
   for(int o=4;o+20<=data.Length;o+=4){
    if(BitConverter.ToInt32(data,o-4)!=5||BitConverter.ToInt32(data,o)!=0||
       BitConverter.ToSingle(data,o+16)!=380f)continue;
    float near=BitConverter.ToSingle(data,o+4),mid=BitConverter.ToSingle(data,o+8),far=BitConverter.ToSingle(data,o+12);
    if((near!=10f&&near!=15f)||!(((mid==35f||mid==45f||mid==50f)&&(far==65f||far==70f))||
       (mid==380f&&far==380f)))continue;
    Require(pos<0,"Ambiguous vehicle detail table: "+rel);
    pos=o;
   }
   Require(pos>=0,"Missing vehicle detail table: "+rel);
   Buffer.BlockCopy(data,pos+16,data,pos+8,4);
   Buffer.BlockCopy(data,pos+16,data,pos+12,4);
   Directory.CreateDirectory(Path.GetDirectoryName(dest));
   File.WriteAllBytes(dest,data);
  }
 }
 static string Signature(IEnumerable<string> lines){
  var rows=lines.Where(s=>!Extra311(s.Split('|')[0])&&!s.StartsWith(Ini+"|",StringComparison.Ordinal)&&!s.StartsWith(Dll+"|",StringComparison.Ordinal));
  using(var h=SHA256.Create())return BitConverter.ToString(h.ComputeHash(Encoding.UTF8.GetBytes(String.Join("\n",rows.OrderBy(s=>s,StringComparer.Ordinal))))).Replace("-","");
 }
 // Only copy converter inputs. Read replaced originals from the initial backup.
 static void OriginalTree(string game,string backup,string clean,string rel,Dictionary<string,string[]> old){
  string path=At(game,rel);
  if(Directory.Exists(path)){
   Directory.CreateDirectory(At(clean,rel));
   foreach(string child in Directory.EnumerateFileSystemEntries(path))
    OriginalTree(game,backup,clean,rel+"\\"+Path.GetFileName(child),old);
  }else if(File.Exists(path)){
   string[] r;
   if(old.TryGetValue(rel,out r)){
    if(r[1]=="-")return;
    path=At(backup,rel);
   }
   Copy(path,At(clean,rel));
  }
 }
 static void PlanUpgrade(string game,string three,string temp,string stage,string backup,List<string[]> rows,bool priv,Action<string> log){
  log("Checking the current expansion and original backup...");
  string manifest=At(game,Index),initial=Hash(manifest);
  string[] lines=File.ReadAllLines(manifest);
  Require(lines.Length>1&&lines[0]==Layer+"|"+Clean+"|"+Clean,"Unrecognized backup.");
  var old=new Dictionary<string,string[]>(StringComparer.OrdinalIgnoreCase);
  foreach(string line in lines.Skip(1)){
   var r=line.Split('|');
   Require(r.Length==3&&Allowed(r[0])&&!old.ContainsKey(r[0]),"Unsupported or duplicate backup entry.");
   if(r[1]!="-")Require(Hash(At(backup,r[0]))==r[1],"Damaged backup: "+r[0]);
   string current=Hash(At(game,r[0]));
   Require(current!="-"&&(r[0]==Ini||current==r[2]),"Missing or modified file: "+r[0]);
   old.Add(r[0],r);
  }
  Require(old.ContainsKey(Dll)&&old[Dll][1]=="-"&&old.ContainsKey(Ini)&&old[Ini][1]=="-"&&old.ContainsKey(PacificLine)&&old.ContainsKey(JapanVertices),"Incomplete expansion backup.");
  Directory.CreateDirectory(stage);
  string signature=Signature(lines.Skip(1));
  bool same=signature==GripSignature||signature==DialSignature||signature==FalconSignature||signature==DriftSignature||signature==DataSignature||signature==PreviousDataSignature;
  if(same){
   log("Data verified. Checking expansion components...");
   if(signature!=GripSignature&&signature!=DialSignature){
    log("Rebuilding the two 5000 rpm dials for the Model T and Model A...");
    Mesh.UpdateDials(game,temp);
   }
   ExtraFiles(game,stage);
   string module=At(stage,Dll);
   Directory.CreateDirectory(Path.GetDirectoryName(module));
   using(var input=Assembly.GetExecutingAssembly().GetManifestResourceStream("module"))
   using(var f=new FileStream(module,FileMode.CreateNew,FileAccess.Write))input.CopyTo(f);
  }else{
   Require(!String.IsNullOrWhiteSpace(three)&&File.Exists(Path.Combine(three,@"DATA\ASCII\TRACKS\ENGAF.DAT")),
    "This update needs local game data. Select the Ford Racing 3 folder and click Install / Update again.");
   log("Preparing original inputs for the update...");
   string clean=Path.Combine(temp,"base");
   foreach(string key in new[]{"3DDATA","DATA","GRAPHICS","UI","SOUNDS","PHYSICS","SHADERS","fr2.exe"})
    OriginalTree(game,backup,clean,key,old);
   CheckAssets(clean,three,temp,stage,priv,log);
  }
  var next=new List<string>{lines[0]};
  foreach(var r in old.Values){
   string rel=r[0];
   if(rel!=Ini&&(!same||File.Exists(At(stage,rel)))){
    string target=Hash(At(stage,rel));
    Require(target!="-","Unsupported expansion layout: "+rel);
    if(target!=r[2]){
     rows.Add(new[]{rel,r[2],target});
     r[2]=target;
    }
   }
   next.Add(String.Join("|",r));
  }
  {
   foreach(string path in Directory.GetFiles(stage,"*",SearchOption.AllDirectories)){
    string rel=path.Substring(stage.Length+1);
    if(old.ContainsKey(rel))continue;
    Require(Allowed(rel),"Unexpected file: "+rel);
    string before=Hash(At(game,rel)),after=Hash(path);
    if(Extra311(rel))Require(before=="-","Existing file outside expansion: "+rel);
    if(before==after)continue;
    Require(before=="-","Existing file outside the expansion backup: "+rel);
    rows.Add(new[]{rel,before,after});
    next.Add(rel+"|"+before+"|"+after);
   }
   Require(Signature(next.Skip(1))==GripSignature,"Expansion data verification failed. The installed files have not been changed.");
  }
  if(rows.Count==0)return;
  // Commit the manifest last through the same rollback journal as the installed files.
  string index=At(stage,Index);
  Directory.CreateDirectory(Path.GetDirectoryName(index));
  File.WriteAllLines(index,next);
  rows.Add(new[]{Index,initial,Hash(index)});
 }

 static string Hash(string path){
  if(!File.Exists(path))return "-";
  using(var f=File.OpenRead(path))using(var h=SHA256.Create())return BitConverter.ToString(h.ComputeHash(f)).Replace("-","");
 }
 static string At(string root,string relative){
  if(Path.IsPathRooted(relative)||relative.Contains(":")||relative.Split('\\','/').Any(p=>p.Length==0||p.TrimEnd(' ','.')!=p))throw new IOException(relative);
  string path=Path.GetFullPath(Path.Combine(root,relative));
  if(!path.StartsWith(root+"\\",StringComparison.OrdinalIgnoreCase))throw new IOException(relative);
  for(string q=path;q!=root;q=Path.GetDirectoryName(q))
   if((Directory.Exists(q)||File.Exists(q))&&(File.GetAttributes(q)&FileAttributes.ReparsePoint)!=0)throw new IOException("Unsupported link: "+q);
  return path;
 }
 static void Copy(string from,string to){
  Directory.CreateDirectory(Path.GetDirectoryName(to));File.Copy(from,to);
 }
 static void CheckClosed(){
  if(Process.GetProcessesByName("fr2").Length!=0)throw new IOException("Close Ford Racing 2 before continuing.");
 }
 static void Require(bool ok,string message){if(!ok)throw new IOException(message);}
 static void Prepare(string game,string three,string temp,string stage,string id,Action<string> log){
  string plugin=Hash(At(game,Plugin));
  Require(id==Clean&&SupportedLoader(plugin),"Install DLL Patch 25.86 or a later compatible release on the original 2004 PC version of Ford Racing 2 first.");
  bool priv=CheckBase(game,log);
  Require(Hash(At(game,Lan))==BaseLan,"Install DLL Patch 25.86 or a later compatible release first.");
  CheckAssets(game,three,temp,stage,priv,log);
 }
 static bool CheckBase(string game,Action<string> log){
  string race=Hash(At(game,@"FR2Mod\FR2Race21.dll"));
  string release;
  if(!RaceReleases.TryGetValue(race,out release))release=CompatibleRelease(At(game,@"FR2Mod\FR2Race21.dll"));
  Require(release!=null,"Install Patch 25.86 or a later compatible release (public or private) before installing or updating the expansion.");
  string lan=Hash(At(game,Lan));
  Require(lan==BaseLan&&SupportedLoader(Hash(At(game,Plugin))),"The FR2Lan25.asi module from DLL Patch 25.86 or a later compatible release is required.");
  bool priv=release.EndsWith(" (Private)",StringComparison.Ordinal);
  Require(Hash(At(game,"dsound.dll"))=="9F77E5FC7DCCE8D34556A943191E43BF92386ED87EECC6E83423D143E83129F1","Unrecognized DLL loader.");
  foreach(string key in new[]{@"FR2Mod\Config.ini",@"UI\LAN10.UI",@"UI\NET19.UI",@"UI\R18H.UI"})
   Require(File.Exists(At(game,key)),"Missing base patch file: "+key);
  log("Verified DLL Patch "+release);
  return priv;
 }
 // PACBF point 300 is point 1 after the base patch reverses the line.
 // Its signed radius should match the local arc through points 299, 300, 0.
 // Change only the verified staged copy, never the source in Ford Racing 3.
 const string JapanVertices=@"3DDATA\TRACKS\JAPCF\3dobjsp.xbx";
 const string PacificLine=@"DATA\ASCII\TRACKS\PACBF.dat";
 const string PacificOriginal="B6E46DB649E407B75CAFAACE9DC481917F2F206D5C18B67E59989D4268EBAAE9";
 const string PacificFixed="53DAB4C436CE4E3A9BB4725233F8DC460D460F09232FC9D0E291DA6736F4F3A9";
 static void FixPacific(string staged){
  string hash=Hash(staged);
  if(hash==PacificFixed)return;
  Require(hash==PacificOriginal,"Unrecognized racing line for Pacific B (PACBF).");
  var enc=Encoding.GetEncoding(28591);
  string data=enc.GetString(File.ReadAllBytes(staged));
  File.WriteAllBytes(staged,enc.GetBytes(data.Replace("2.125531","212.906654")));
  Require(Hash(staged)==PacificFixed,"Racing line verification failed for Pacific B (PACBF).");
 }
 static void CheckAssets(string game,string three,string temp,string stage,bool priv,Action<string> log){
  foreach(string key in new[]{@"FR2Mod\FR2X82.dll",@"FR2Mod\Race82.dll",@"DATA\ASCII\CARS\FR3INFO.DAT","Expansion.ini"})
   Require(!File.Exists(At(game,key)),"Already present: "+key+". Check the previous expansion installation.");
  Require(!String.IsNullOrWhiteSpace(three)&&File.Exists(Path.Combine(three,@"DATA\ASCII\TRACKS\ENGAF.DAT")),"Select the Ford Racing 3 folder containing the game data.");
  three=Path.GetFullPath(three).TrimEnd('\\');
  string seed=Path.Combine(temp,"conversion");
  Require(!File.Exists(At(game,@"DATA\ASCII\CARS\CARSET80.DAT")),"CARSET80.DAT already exists. Check the previous installation.");
  Mesh.Generate(game,three,seed,log);
  Mesh.Apply(new[]{game,three,seed},temp,stage,log);
  FixPacific(At(stage,PacificLine));
  Mesh.JapanC145(At(stage,JapanVertices));
  foreach(string tag in new[]{"ENGAF","ENGAR"})Mesh.Harbour149(At(stage,@"3DDATA\TRACKS\"+tag),tag=="ENGAR");
  Mesh.Scenery285(new[]{game,three,seed},temp,log);
  log("Traffic cone links verified on eight imported layouts.");
  log("Pacific B racing line verified.");
  Balance84.Install(At(stage,@"DATA\ASCII\CARS\ENGDATA.DAT"));
  Balance87.Install(At(stage,@"DATA\ASCII\CARS\ENGDATA.DAT"),At(stage,@"DATA\ASCII\CARS\CARSET80.DAT"));
  Balance287.Install(At(stage,@"DATA\ASCII\CARS"));
  log("Calibrated 22 imported cars within the original vehicle classes.");
  Engine88.Install(game,three,stage);
  log("Ford Racing 3 engine sounds verified for all 24 cars.");
  Require(File.Exists(At(stage,@"DATA\ASCII\CARS\CARSET80.DAT"))&&!File.Exists(At(stage,@"DATA\ASCII\CARS\CARSETUP.DAT")),"The separate car configuration is missing.");
  foreach(var pair in new Dictionary<string,string>{{@"FR2Mod\FR2X82.dll","module"}}){
   string path=At(stage,pair.Key);
   Directory.CreateDirectory(Path.GetDirectoryName(path));
   using(var stream=Assembly.GetExecutingAssembly().GetManifestResourceStream(pair.Value))
   using(var f=new FileStream(path,FileMode.CreateNew,FileAccess.Write))stream.CopyTo(f);
  }
  ExtraFiles(game,stage);
  File.WriteAllText(At(stage,"Expansion.ini"),"[Game]\r\nMode=0\r\nTurboScan=64\r\nTurboScan2=65\r\n\r\n[Expansion]\r\n; Suoni motore FR3 solo sulle vetture importate.\r\nEngineSounds=1\r\n; Log locali e marcatori F9. 1 = attivi, 0 = disattivi.\r\nTelemetry="+(priv?"1":"0")+"\r\n",Encoding.ASCII);
 }
 static void Run(string path,string three,bool remove,Action<string> log,string export=null){
  CheckClosed();
  Require(!String.IsNullOrWhiteSpace(path),"Select your Ford Racing 2 folder.");
  string game=Path.GetFullPath(path).TrimEnd('\\');
  string exe=At(game,"fr2.exe"),id=Hash(exe);
  Require(id==Clean,"The original 2004 version of fr2.exe and DLL Patch 25.86 or a later compatible release are required.");
  string[] reserved={Plugin,Lan,@"plugins\FR2WMA.asi","dsound.dll",@"FR2Mod\FR2Race21.dll",@"FR2Mod\Config.ini",@"FR2Mod\UAL-LICENSE.txt",@"UI\LAN10.UI",@"UI\NET19.UI",@"UI\R18H.UI"};
  var frozen=reserved.ToDictionary(k=>k,k=>Hash(At(game,k)));
  using(var guard=File.Open(exe,FileMode.Open,FileAccess.Read,FileShare.Read)){
  string backup=At(game,"FR2-Backup-"+Layer);
  string manifest=At(game,Index);
  bool upgrade=!remove&&export==null&&File.Exists(manifest);
  Require(remove?File.Exists(manifest):upgrade||!Directory.Exists(backup),remove?"No backup found for this edition.":"An installation already exists. Keep the backup folder.");
  if(export!=null){
   export=Path.GetFullPath(export).TrimEnd('\\');
   Require(!remove&&!Directory.Exists(export)&&!File.Exists(export)&&Directory.Exists(Path.GetDirectoryName(export)),"Choose a new destination folder.");
   foreach(string input in new[]{game,Path.GetFullPath(three).TrimEnd('\\')})
    Require(!export.StartsWith(input+"\\",StringComparison.OrdinalIgnoreCase),"Choose an export location outside both game folders.");
  }
  string temp=Path.Combine(export==null?game:Path.GetDirectoryName(export),"FR2-work-"+Guid.NewGuid().ToString("N"));
  Directory.CreateDirectory(temp);
  string stage=Path.Combine(temp,"files"),prior=Path.Combine(temp,"backup"),undo=Path.Combine(temp,"undo");
  bool preserve=false;
  var changed=new List<Action>();
  var created=new List<string>();
  try{
   var rows=new List<string[]>();
   string final;
   if(upgrade){
    final=Clean;
    PlanUpgrade(game,three,temp,stage,backup,rows,CheckBase(game,log),log);
    if(rows.Count==0){log("Expansion 3.1.98 is already installed and verified.");return;}
   }else if(!remove){
    Directory.CreateDirectory(stage);Directory.CreateDirectory(prior);
    log("Checking the game version and preparing files...");
    Prepare(game,three,temp,stage,id,log);
    final=Clean;
    foreach(string file in Directory.GetFiles(stage,"*",SearchOption.AllDirectories)){
     string rel=file.Substring(stage.Length+1),target=At(game,rel),before=Hash(target),after=Hash(file);
     Require(Allowed(rel),"Unexpected file: "+rel);
     if(Extra311(rel))Require(before=="-","Existing file outside expansion: "+rel);
     if(before==after){if(export!=null)File.Delete(file);continue;}
     if(before!="-"){string saved=At(prior,rel);Copy(target,saved);Require(Hash(saved)==before,rel);}
     rows.Add(new[]{rel,before,after});
    }
    File.WriteAllLines(Path.Combine(prior,"manifest.txt"),new[]{Layer+"|"+id+"|"+final}.Concat(rows.Select(x=>String.Join("|",x))));
    if(export!=null){
     Directory.Move(prior,At(stage,"FR2-Backup-Expansion"));
     Directory.Move(stage,export);log("Files ready for manual installation.");return;
    }
   }else{
    log("Checking the backup...");
    string[] lines=File.ReadAllLines(At(backup,"manifest.txt"));
    string[] header=lines.First().Split('|');
    Require(header[0]==Layer&&id==header[2],"Version mismatch. Check the uninstall order.");
    final=header[1];
    Require(final==Clean,"Unrecognized backup.");
    foreach(string line in lines.Skip(1)){
     var r=line.Split('|');string rel=r[0];
     Require(r.Length==3&&Allowed(rel),"Unrecognized entry: "+rel);
     string target=At(game,rel);
     if(r[1]!="-"){
      string saved=At(backup,rel);Require(Hash(saved)==r[1],"Damaged backup: "+rel);
      Copy(saved,At(stage,rel));
     }
     if(Hash(target)!=r[2]&&File.Exists(target)){
      string keep=At(Path.Combine(temp,"keep"),rel);
      Copy(target,keep);Require(Hash(keep)==Hash(target),rel);
     }
     rows.Add(new[]{rel,Hash(target),r[1]});
    }
    Require(rows.Count(x=>x[0]==@"FR2Mod\FR2X82.dll"&&x[2]=="-")==1,"Incomplete backup manifest.");
   }
   CheckClosed();
   log(remove?"Restoring files...":"Installing and verifying files...");
   if(!remove&&!upgrade){Directory.Move(prior,backup);changed.Add(()=>Directory.Move(backup,prior));}
   foreach(var row in rows.OrderBy(x=>x[0]==Index?2:x[0]==@"FR2Mod\FR2X82.dll"?1:0)){
    string rel=row[0],target=At(game,rel),old=At(undo,rel);
    Require(Hash(target)==row[1],"File changed during setup: "+rel);
    if(File.Exists(target)){
     Directory.CreateDirectory(Path.GetDirectoryName(old));File.Move(target,old);
     changed.Add(()=>File.Move(old,target));
    }
    if(row[2]!="-"){
     string source=At(stage,rel);
     string parent=Path.GetDirectoryName(target);
     if(!Directory.Exists(parent))created.Add(parent);
     Directory.CreateDirectory(parent);File.Move(source,target);
     changed.Add(()=>File.Move(target,source));
    }
    Require(Hash(target)==row[2],"Verification failed: "+rel);
   }
   Require(frozen.All(p=>Hash(At(game,p.Key))==p.Value),"Base patch files changed during this operation.");
   Require(Hash(exe)==final,"Final verification failed.");
   if(remove){
    string keep=Path.Combine(temp,"keep");
    if(Directory.Exists(keep)){
     string dest=At(game,"FR2-Conservati-"+Guid.NewGuid().ToString("N").Substring(0,8));
     Directory.Move(keep,dest);log("Modified files saved in "+dest);
    }
    Directory.Move(backup,prior);
    foreach(var r in rows)try{
     string p=Path.GetDirectoryName(At(game,r[0]));
     while(p!=game&&Directory.Exists(p)&&!Directory.EnumerateFileSystemEntries(p).Any()){Directory.Delete(p);p=Path.GetDirectoryName(p);}
    }catch(IOException){}catch(UnauthorizedAccessException){}
   }
  }catch(Exception err){
   changed.Reverse();foreach(var op in changed)try{op();}catch{preserve=true;}
   if(preserve)throw new IOException("Recovery incomplete. Keep this folder: "+temp,err);
   throw;
  }finally{
   if(!preserve&&Directory.Exists(temp)&&Path.GetDirectoryName(temp)==(export==null?game:Path.GetDirectoryName(export))&&Path.GetFileName(temp).StartsWith("FR2-work-"))
    try{Directory.Delete(temp,true);}catch{log("Temporary files remain in "+temp);}
  }
 }
 }
 internal static bool Allowed(string rel){
  if(new[]{@"UI\LAN10.UI",@"UI\NET19.UI",@"UI\R18H.UI"}.Contains(rel,StringComparer.OrdinalIgnoreCase))return false;
  if(rel.Equals(@"DATA\ASCII\CARS\CARSETUP.DAT",StringComparison.OrdinalIgnoreCase))return false;
  if(rel==@"FR2Mod\Terrain284.dat"||rel==@"FR2Mod\Engines88.dat"||System.Text.RegularExpressions.Regex.IsMatch(rel,@"^SOUNDS\\x88_[0-3]\.spc\z"))return true;
  return rel==Directions||rel==Collection||rel=="Expansion.ini"||rel==@"FR2Mod\FR2X82.dll"||
   new[]{@"3DDATA\",@"DATA\ASCII\",@"GRAPHICS\",@"UI\"}.Any(x=>rel.StartsWith(x,StringComparison.OrdinalIgnoreCase));
 }
 static TextBox PathRow(Form form,string label,int y){
  form.Controls.Add(new Label{Text=label,Left=24,Top=y,Width=590,Height=23});
  var t=new TextBox{Left=24,Top=y+24,Width=475};
  var pick=new Button{Text="Browse...",Left=508,Top=y+22,Width=100,Height=28};
  pick.Click+=delegate{using(var b=new FolderBrowserDialog{Description=label,ShowNewFolderButton=false}){
   if(Directory.Exists(t.Text))b.SelectedPath=t.Text;
   if(b.ShowDialog()==DialogResult.OK)t.Text=b.SelectedPath;
  }};
  form.Controls.Add(t);form.Controls.Add(pick);return t;
 }
 [STAThread] static int Main(string[] args){
  if(args.Length>0){
   try{
    if(args.Length==4&&args[0]=="--prepare"){Run(args[1],args[2],false,Console.WriteLine,args[3]);return 0;}
    if((args.Length!=2&&args.Length!=3)||(args[0]!="--install"&&args[0]!="--remove"))return 2;
    Run(args[1],args.Length==3?args[2]:"",args[0]=="--remove",Console.WriteLine);return 0;
   }catch(Exception err){Console.Error.WriteLine(err);return 1;}
  }
  Application.EnableVisualStyles();
  var f=new Form{Text="Ford Racing 2  |  "+Title,Font=new Font("Segoe UI",10),ClientSize=new Size(636,400),FormBorderStyle=FormBorderStyle.FixedDialog,MaximizeBox=false,StartPosition=FormStartPosition.CenterScreen,BackColor=Color.White};
  f.Controls.Add(new Label{Left=0,Top=0,Width=636,Height=64,Text="   Ford Racing 2     /     "+Title,BackColor=Color.FromArgb(22,47,78),ForeColor=Color.White,Font=new Font("Segoe UI",15,FontStyle.Bold),TextAlign=ContentAlignment.MiddleLeft});
  var two=PathRow(f,"Ford Racing 2 folder containing fr2.exe",84);
  TextBox three=null;
  three=PathRow(f,"Ford Racing 3 folder (first install or when game data changes)",153);
  string note="Requires Patch 25.86 or a later compatible release (public or private).";
  f.Controls.Add(new Label{Left=24,Top=224,Width=590,Height=49,Text=note+"\r\nUpdate without uninstalling. Keep the FR2-Backup-Expansion folder."});
  var status=new Label{Left=24,Top=278,Width=590,Height=48,Text="Close the game before continuing.",ForeColor=Color.FromArgb(22,74,128)};
  f.Controls.Add(status);
  var install=new Button{Text="Install / Update",Left=470,Top=342,Width=140,Height=36,BackColor=Color.Gold,FlatStyle=FlatStyle.Flat};
  var remove=new Button{Text="Uninstall",Left=24,Top=342,Width=140,Height=36};
  f.Controls.Add(install);f.Controls.Add(remove);
  bool busy=false;
  f.FormClosing+=(sender,ev)=>{ev.Cancel=busy;};
  EventHandler go=delegate(object sender,EventArgs ev){
   bool del=sender==remove;string a=two.Text.Trim().Trim('"'),b=three==null?"":three.Text.Trim().Trim('"');
   if(String.IsNullOrWhiteSpace(a)){status.Text="Select your Ford Racing 2 folder.";return;}
   if(MessageBox.Show(f,(del?"Uninstall ":"Install or update ")+Title+"?\r\n"+a,Title,MessageBoxButtons.YesNo,MessageBoxIcon.Question)!=DialogResult.Yes)return;
   busy=true;foreach(Control x in f.Controls)if(x!=status)x.Enabled=false;
   var worker=new BackgroundWorker{WorkerReportsProgress=true};
   worker.DoWork+=delegate{Run(a,b,del,text=>worker.ReportProgress(0,text));};
   worker.ProgressChanged+=(x,t)=>{status.Text=(string)t.UserState;};
   worker.RunWorkerCompleted+=(x,t)=>{
    busy=false;foreach(Control ctrl in f.Controls)ctrl.Enabled=true;
    string result=t.Error!=null?t.Error.Message:del?"Expansion uninstalled. Your saved games have been preserved.":"Expansion 3.1.98 is ready. Run fr2.exe to play.";
    if(t.Error!=null||!status.Text.Contains("saved in"))status.Text=result;
    MessageBox.Show(f,result,Title,MessageBoxButtons.OK,t.Error!=null?MessageBoxIcon.Warning:MessageBoxIcon.Information);
   };worker.RunWorkerAsync();
  };
  install.Click+=go;remove.Click+=go;Application.Run(f);return 0;
 }
}
