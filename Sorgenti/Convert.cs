using System;
using System.IO;
using System.Linq;
using System.Text;
partial class Mesh {
 internal static string[] routes="ALASAF ALASAR ALASBF ALASBR ALASCF ALASCR ENGAF ENGAR ENGBF ENGBR ENGCF ENGCR JAPAF JAPAR JAPBF JAPBR JAPCF JAPCR OVAL1F OVAL2F PACAF PACAR PACBF PACBR PACCF PACCR".Split();
 internal static string[] donors="49COUPE 49MOVIE G_TORINO MACH1A MUST68 TBIRD COBRA CROWNV FOCUSSVT FORTYNIN LIGHTNIN POWERST TBIRD2 EX EXPLORER F100_56 F100_65 FOCUSWRC FR200 FR500 FORDGT GT90 MACH3 MUSTCON".Split();
 internal static string[] models="MODELT MODELA 64GALAX XB CAPRS26 66TBIRD 78CAP MONDEO PUMA_AL 46CONV 04LIGHT 72RANCH 66FAIR RS200 73ESCRS 1948_F1 FR100 FOCUSAIR 92ESCRS RS500 GT70 FALCON MUSTGTR 05MUST".Split();
 static int Gray(int c){return (c>>11)*76/31+((c>>5)&63)*149/63+(c&31)*29/31;}
 static void Extract(byte[] b,int root,string key,string output,bool mode){
  int i=Enumerable.Range(1,b[0]).Select(n=>n*16).Single(n=>Encoding.ASCII.GetString(b,n+4,12).TrimEnd('\0').ToUpperInvariant()==key);
  int j=root+(int)R(b,i);
  byte[] buf=new byte[36+R(b,j+40)];
  Array.Copy(b,j+8,buf,0,36);buf[28]=1;Array.Copy(b,j+128,buf,36,buf.Length-36);
  Save(output,buf);
  if(!mode)return;
  byte[] pal=new byte[1056+16384];Array.Copy(buf,pal,32);
  for(int n=0;n<255;n++){for(int k=0;k<3;k++)pal[32+4*n+k]=(byte)n;pal[35+4*n]=255;}
  for(int y=0;y<128;y++)for(int x=0;x<128;x++){
   int p=36+16*(32*(y/4)+x/4),k=y%4*4+x%4,u=Gray(H(buf,p+8)),v=Gray(H(buf,p+10));
   pal[1056+y*128+x]=(byte)(((buf[p+k/2]>>(4*(k%2)))&15)>5?new int[]{u,v,(2*u+v)/3,(u+2*v)/3}[(R(buf,p+12)>>(2*k))&3]:255);
  }
  Save(Path.ChangeExtension(output,"PAG"),pal);
 }
 internal static void Generate(string two,string three,string work,Action<string> log){
  string old=Directory.GetCurrentDirectory();
  Directory.CreateDirectory(work);
  Directory.SetCurrentDirectory(work);
  try{
   log("Converting 24 vehicles...");
   foreach(string donor in donors){
    string folder=@"3DDATA\CARS\"+donor;Directory.CreateDirectory(folder);
    foreach(string file in new[]{"3dobjs.xbx","3dobjsp.xbx","textures.dxt"}) File.Copy(Path.Combine(two,folder,file),Path.Combine(folder,file));
   }
   Cars(work,three);
   log("Converting 26 track variants...");
   foreach(string route in routes){
    string path=@"3DDATA\TRACKS\"+route;
    Circuit(Path.Combine(three,path),path);
   }
   log("Creating previews and liveries...");
   foreach(string sub in new[]{"MATRIX","CARS","LIVERY","TRACKS","TRACKS2","MODEICON"}){
    string dir=@"GRAPHICS\GAME\"+sub;Directory.CreateDirectory(dir);
    foreach(string n in new[]{"49COUPED.DXG","MUST68D.DXG","Bay_A.dxg"})
     if(File.Exists(Path.Combine(two,dir,n)))File.Copy(Path.Combine(two,dir,n),Path.Combine(dir,n));
   }
   Icons(three,work);
   Profiles(new[]{three,@"GRAPHICS\GAME\LIVERY","all"});
   string mode=@"GRAPHICS\GAME\COMMON\MODEICON\graphics.pcg";
   var m=Inflate(Path.Combine(three,mode));
   foreach(string k in new[]{"BOOST","OVERT","RELAY"})Extract(m,384,k,@"GRAPHICS\GAME\MODEICON\"+k+".DXG",true);
   foreach(string group in new[]{"TRACKS","RIBBONS"}){
    var gfx=Inflate(Path.Combine(three,"GRAPHICS","GAME",group,"graphics.pcg"));
    foreach(string t in routes.Where(x=>x.EndsWith("F"))){
     string key=t.Replace("ENG","NEW").Replace("OVAL1F","OVALA").Replace("OVAL2F","OVALB");
     Extract(gfx,512,key,@"GRAPHICS\GAME\"+(group=="TRACKS"?"TRACKS":"TRACKS2")+@"\Z"+t+".DXG",false);
    }
   }
   Directory.CreateDirectory("Cards");Directory.CreateDirectory("Maps");
   Cards(new[]{"Cards"});Maps(new[]{"Maps"});
  }finally{Directory.SetCurrentDirectory(old);}
 }
}