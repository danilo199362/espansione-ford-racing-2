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
[assembly: AssemblyVersion("2.8.9.0")]
[assembly: AssemblyFileVersion("2.8.9.0")]
class Package {
 const string Clean="DE0E88A1BDA9DF8AEBD1EA1D27CE7BAE500645AEA9722E96B385324812E49768";
 const string Title="DLL Expansion 2.8.9 for Patch 25.2 / 25.3",Layer="Expansion";
 const string Plugin=@"plugins\FR2Mod21.asi";
 const string Lan=@"plugins\FR2Lan25.asi";
 const string BaseLan="C7D284EEC1DF80E24C8C0AE41473D1A9C4CC6696A9B9598561C26532B9D98043";
 const string Loader251="E0942E503AFF3591BF8A51C3C4E8E30ECBD3640FED8395F0BA6890523ACF0AAA";
 // Released builds only. The edition also selects the local diagnostics default.
 static readonly Dictionary<string,string> RaceReleases=new Dictionary<string,string>{
  {"C37A198B08B09090D93EFA72ED95D2BFB4038FEEAA518F03596AF671D46CE593","25.2 (Private)"},
  {"0770C2D438C13D2C3EF2D57880D2A2242FDC086AAA2D2E5C6B13EF9DF877BDBC","25.2 (Public)"},
 };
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
  Require(id==Clean&&plugin==Loader251,"Install DLL Patch 25.2 or 25.3 on the original 2004 PC version of Ford Racing 2 first.");
  bool priv=CheckBase(game,log);
  Require(Hash(At(game,Lan))==BaseLan,"Install DLL Patch 25.2 or 25.3 first.");
  CheckAssets(game,three,temp,stage,priv,log);
 }
 static bool CheckBase(string game,Action<string> log){
  string race=Hash(At(game,@"FR2Mod\FR2Race21.dll"));
  string release;
  Require(RaceReleases.TryGetValue(race,out release),"FR2Race21.dll is missing or unrecognized. Install the public or private edition of Patch 25.2 or 25.3 on Ford Racing 2 (2004).");
  string lan=Hash(At(game,Lan));
  Require(lan==BaseLan&&Hash(At(game,Plugin))==Loader251,"The FR2Lan25.asi module from DLL Patch 25.2 or 25.3 is required.");
  bool priv=release.EndsWith(" (Private)",StringComparison.Ordinal);
  Require(Hash(At(game,"dsound.dll"))=="9F77E5FC7DCCE8D34556A943191E43BF92386ED87EECC6E83423D143E83129F1","Unrecognized DLL loader.");
  foreach(string key in new[]{@"FR2Mod\Config.ini",@"UI\LAN10.UI",@"UI\NET19.UI",@"UI\R18H.UI"})
   Require(File.Exists(At(game,key)),"Missing base patch file: "+key);
  log("Verified DLL Patch 25.2 / 25.3 core "+(priv?"(Private)":"(Public)"));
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
  File.WriteAllText(At(stage,"Expansion.ini"),"[Game]\r\nMode=0\r\nTurboScan=64\r\nTurboScan2=65\r\n\r\n[Expansion]\r\n; Suoni motore FR3 solo sulle vetture importate.\r\nEngineSounds=1\r\n; Log locali e marcatori F9. 1 = attivi, 0 = disattivi.\r\nTelemetry="+(priv?"1":"0")+"\r\n",Encoding.ASCII);
 }
 static void Run(string path,string three,bool remove,Action<string> log,string export=null){
  CheckClosed();
  Require(!String.IsNullOrWhiteSpace(path),"Select your Ford Racing 2 folder.");
  string game=Path.GetFullPath(path).TrimEnd('\\');
  string exe=At(game,"fr2.exe"),id=Hash(exe);
  Require(id==Clean,"The original 2004 version of fr2.exe and DLL Patch 25.2 or 25.3 are required.");
  string[] reserved={Plugin,Lan,@"plugins\FR2WMA.asi","dsound.dll",@"FR2Mod\FR2Race21.dll",@"FR2Mod\Config.ini",@"FR2Mod\UAL-LICENSE.txt",@"UI\LAN10.UI",@"UI\NET19.UI",@"UI\R18H.UI"};
  var frozen=reserved.ToDictionary(k=>k,k=>Hash(At(game,k)));
  using(var guard=File.Open(exe,FileMode.Open,FileAccess.Read,FileShare.Read)){
  string backup=At(game,"FR2-Backup-"+Layer);
  string manifest=Path.Combine(backup,"manifest.txt");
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
    CheckBase(game,log);
    string[] lines=File.ReadAllLines(manifest);
    Require(lines.Length>1&&lines[0]==Layer+"|"+id+"|"+id,"Unrecognized backup.");
    var seen=new HashSet<string>(StringComparer.OrdinalIgnoreCase);
    for(int i=1;i<lines.Length;i++){
     var r=lines[i].Split('|');
     Require(r.Length==3&&Allowed(r[0])&&seen.Add(r[0]),"If Expansion 2.0 is installed, uninstall it first using its own installer.");
     if(r[1]!="-")Require(Hash(At(backup,r[0]))==r[1],"Damaged backup: "+r[0]);
     string installed=Hash(At(game,r[0]));
     Require(installed!="-"&&(installed==r[2]||r[0]=="Expansion.ini"),"Missing or modified file: "+r[0]);
    }
    Require(seen.Contains(@"FR2Mod\FR2X82.dll")&&seen.Contains(PacificLine)&&seen.Contains(JapanVertices)&&seen.Contains("Expansion.ini"),"Incomplete backup manifest.");
    string module=At(stage,@"FR2Mod\FR2X82.dll");
    Directory.CreateDirectory(Path.GetDirectoryName(module));
    using(var input=Assembly.GetExecutingAssembly().GetManifestResourceStream("module"))
    using(var f=new FileStream(module,FileMode.CreateNew,FileAccess.Write))input.CopyTo(f);
    Require(Hash(module)==Hash(At(game,@"FR2Mod\FR2X82.dll")),"Version mismatch. Uninstall the previous expansion using its installer first.");
    log("Expansion 2.8.9 is already installed and has been verified.");return;
   }else if(!remove){
    Directory.CreateDirectory(stage);Directory.CreateDirectory(prior);
    log("Checking the game version and preparing files...");
    Prepare(game,three,temp,stage,id,log);
    final=Clean;
    foreach(string file in Directory.GetFiles(stage,"*",SearchOption.AllDirectories)){
     string rel=file.Substring(stage.Length+1),target=At(game,rel),before=Hash(target),after=Hash(file);
     Require(Allowed(rel),"Unexpected file: "+rel);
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
   foreach(var row in rows.OrderBy(x=>x[0]==@"FR2Mod\FR2X82.dll"?1:0)){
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
  return rel=="Expansion.ini"||rel==@"FR2Mod\FR2X82.dll"||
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
#if EXPANSION
  three=PathRow(f,"Ford Racing 3 folder (required only for the first installation)",153);
  string note="Requires DLL Patch 25.2 or 25.3 (public or private). Leaves fr2.exe unchanged.";
#else
  f.Controls.Add(new Label{Left=24,Top=157,Width=585,Height=56,Text="Original 2004 audio, up to 8 players, reverse tracks and Super Hard difficulty."+
   (Layer=="Private"?"\r\nPrivate edition with custom menu voices.":"\r\nPublic edition with the original menu voices.")});
  string note="Requires the 2004 version. Uninstall any expansions first.";
#endif
  f.Controls.Add(new Label{Left=24,Top=224,Width=590,Height=49,Text=note+"\r\nKeep the FR2-Backup-Expansion folder in the game directory."});
  var status=new Label{Left=24,Top=278,Width=590,Height=48,Text="Close the game before continuing.",ForeColor=Color.FromArgb(22,74,128)};
  f.Controls.Add(status);
  var install=new Button{Text="Install",Left=470,Top=342,Width=140,Height=36,BackColor=Color.Gold,FlatStyle=FlatStyle.Flat};
  var remove=new Button{Text="Uninstall",Left=24,Top=342,Width=140,Height=36};
  f.Controls.Add(install);f.Controls.Add(remove);
  bool busy=false;
  f.FormClosing+=(sender,ev)=>{ev.Cancel=busy;};
  EventHandler go=delegate(object sender,EventArgs ev){
   bool del=sender==remove;string a=two.Text.Trim().Trim('"'),b=three==null?"":three.Text.Trim().Trim('"');
   if(String.IsNullOrWhiteSpace(a)){status.Text="Select your Ford Racing 2 folder.";return;}
   if(MessageBox.Show(f,(del?"Uninstall ":"Install ")+Title+"?\r\n"+a,Title,MessageBoxButtons.YesNo,MessageBoxIcon.Question)!=DialogResult.Yes)return;
   busy=true;foreach(Control x in f.Controls)if(x!=status)x.Enabled=false;
   var worker=new BackgroundWorker{WorkerReportsProgress=true};
   worker.DoWork+=delegate{Run(a,b,del,text=>worker.ReportProgress(0,text));};
   worker.ProgressChanged+=(x,t)=>{status.Text=(string)t.UserState;};
   worker.RunWorkerCompleted+=(x,t)=>{
    busy=false;foreach(Control ctrl in f.Controls)ctrl.Enabled=true;
    string result=t.Error!=null?t.Error.Message:del?"Expansion uninstalled. Your saved games have been preserved.":"Expansion installed. Run fr2.exe to play.";
    if(t.Error!=null||!status.Text.Contains("saved in"))status.Text=result;
    MessageBox.Show(f,result,Title,MessageBoxButtons.OK,t.Error!=null?MessageBoxIcon.Warning:MessageBoxIcon.Information);
   };worker.RunWorkerAsync();
  };
  install.Click+=go;remove.Click+=go;Application.Run(f);return 0;
 }
}
