using System;
using System.IO;
using System.Text;
using System.Linq;
using System.Reflection;
using System.Globalization;
using System.Text.RegularExpressions;
using System.Collections.Generic;

// Data from the user's installations only. No PCM in the package.
internal static class Engine88 {
 static readonly string[] extra={"MODELT","MODELA","ENGINE3","ENGINE9"};
 static readonly string[] clips={"TICKOVER","LOW_UNLOADED","LOW_LOADED","HIGH_UNLOADED","HIGH_LOADED"};
 static readonly string[] layers={"HIGH_LOADED","HIGH_UNLOADED","LOW_LOADED","LOW_UNLOADED","TICKOVER","GEARBOX_WHINE","SUPERCHARGER","TURBO"};
 static void Check(bool ok,string detail){
  if(!ok)throw new InvalidDataException("Incompatible engine audio: "+detail);
 }
 static int I(byte[] b,int at){return BitConverter.ToInt32(b,at);}
 static string A(byte[] b,int at,int len){return Encoding.ASCII.GetString(b,at,len).Split('\0')[0];}
 static byte[] Wave(byte[] b,int head,int at,string file){
  int pos=I(b,at),len=I(b,at+4);
  Check(pos>=0&&len>=44&&pos<=b.Length-head-len,file);
  int k=head+pos,rate=I(b,k+24),size=I(b,k+40);
  Check(A(b,k,4)=="RIFF"&&A(b,k+8,8)=="WAVEfmt "&&I(b,k+16)==16&&I(b,k+20)==65537
    &&(rate==22050||rate==44100)&&I(b,k+28)==rate*2&&I(b,k+32)==0x100002
    &&A(b,k+36,4)=="data"&&size>0&&(size&1)==0&&size<=len-44&&I(b,k+4)==len-8,file);
  byte[] wave=new byte[44+size];
  Buffer.BlockCopy(b,k,wave,0,wave.Length);
  Buffer.BlockCopy(BitConverter.GetBytes(wave.Length-8),0,wave,4,4);
  return wave;
 }
 static int Bank(string game,string three,string stage,string name){
  int n=Array.IndexOf(extra,name),id=Array.IndexOf(new[]{"ENGINE1","ENGINE2","","ENGINE4","ENGINE5","ENGINE6","ENGINE7","ENGINE8"},name);
  Check(n>=0||id>=0,name);
  byte[] b=File.ReadAllBytes(Path.Combine(three,@"SND\"+name+".SPC"));
  Check(b.Length>=384&&I(b,0)==5,name);
  var waves=new byte[5][];
  for(int j=0;j<5;j++){
   int a=4+76*j;
   int slot=Array.FindIndex(clips,s=>"ENGINE_SAMPLE_TYPE_"+s==A(b,a,32));
   Check(slot>=0&&waves[slot]==null,name);
   waves[slot]=Wave(b,384,a+68,name);
  }
  if(n<0){
   string file="car"+(id+1)+"_snd.spc";
   var original=File.ReadAllBytes(Path.Combine(game,"SOUNDS",file));
   Check(original.Length>=76&&I(original,0)==76&&I(original,4)==5,file);
   for(int j=0;j<5;j++)Check(Wave(original,76,16+12*j,file).SequenceEqual(waves[j]),file+" "+clips[j]);
   return id;
  }
  string dir=Path.Combine(stage,"SOUNDS");
  Directory.CreateDirectory(dir);
  using(var w=new BinaryWriter(File.Create(Path.Combine(dir,"x88_"+n+".spc")))){
   w.Write(76);w.Write(5);w.Write(waves.Sum(x=>x.Length));w.Write(0x3fb24489);
   int pos=0;
   foreach(var wave in waves){w.Write(pos);w.Write(wave.Length);w.Write(5);pos+=wave.Length;}
   foreach(var wave in waves)w.Write(wave);
  }
  return 26+n;
 }
 static string Text(string file){return Regex.Replace(File.ReadAllText(file,Encoding.GetEncoding(28591)),@"//[^\r\n]*","");}
 static string Section(string db,string tag,string key){
  string sep=@"(?m)^:"+tag+@"\s+";
  var m=Regex.Match(db,sep+Regex.Escape(key)+@"\s+");
  Check(m.Success,tag+" "+key);
  int a=m.Index+m.Length;
  var end=new Regex(sep).Match(db,a);
  return db.Substring(a,(end.Success?end.Index:db.Length)-a);
 }
 static string Value(string s,string tag){
  Match m=Regex.Match(s,@":"+tag+@"\s+(\S+)");
  Check(m.Success,tag);
  return m.Groups[1].Value;
 }
 static float Num(string s,float max){
  float n=float.Parse(s,CultureInfo.InvariantCulture);
  Check(n>=0&&n<=max,s);return n;
 }
 static void Curve(BinaryWriter w,string s,string key){
  Match m=Regex.Match(s,key+@"\s+(\S+)\s+(\S+)\s+(\S+)\s+(\S+)");
  Check(m.Success,key);
  for(int i=1;i<=4;i++)w.Write(Num(m.Groups[i].Value,1));
 }
 internal static void Install(string game,string three,string stage){
  string db=Text(Path.Combine(three,@"DATA\ASCII\ENGSND.DAT"));
  string cars=Text(Path.Combine(three,@"DATA\ASCII\CARS\CARDATA.DAT"));
  var banks=new Dictionary<string,int>();
  Directory.CreateDirectory(Path.Combine(stage,"FR2Mod"));
  using(var rows=new StreamReader(Assembly.GetExecutingAssembly().GetManifestResourceStream("balance87")))
  using(var w=new BinaryWriter(File.Create(Path.Combine(stage,@"FR2Mod\Engines88.dat")))){
   w.Write(0x38385246);
   rows.ReadLine();
   for(int i=0;i<24;i++){
    string model=rows.ReadLine().Split(',')[1];
    string key=Value(Section(cars,"CAR_TYPE",model),"CAR_SOUND_TYPE");
    string d=Section(db,"NAME",key);
    string name=Value(d,"BANK");
    if(!banks.ContainsKey(name))banks[name]=Bank(game,three,stage,name);
    w.Write(banks[name]);w.Write(Num(Value(d,"ENGINE_PITCH_MODIFIER"),3));
    var data=Regex.Split(d,@":SOUND_INFO\s+");
    foreach(string layer in layers){
     string part=data.FirstOrDefault(x=>Regex.IsMatch(x,@"^:TYPE\s+ENGINE_SAMPLE_TYPE_"+layer+@"\s"));
     bool core=clips.Contains(layer);
     Check(!core||part!=null,key+" "+layer);
     if(part==null){w.Write(new byte[28]);continue;}
     w.Write(Num(Value(part,"START_RPM"),40000));w.Write(Num(Value(part,"RPM_TO_HZ"),8));w.Write(Num(Value(part,"SOUND_SAMPLE_MAX_VOLUME"),2));
     if(core)Curve(w,part,":SOUND_SAMPLE_EDIT_POINTS");
     else {w.Write(0f);w.Write(0f);w.Write(1f);w.Write(1f);}
    }
    foreach(string k in new[]{"HIGH_LOAD_IN","HIGH_LOAD_OUT","LOW_LOAD_IN","LOW_LOAD_OUT"})Curve(w,d,@":TYPE\s+"+k);
   }
   Check(banks.Count==11,"sound banks");
  }
 }
}
