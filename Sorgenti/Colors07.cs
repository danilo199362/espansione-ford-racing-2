using System;
using System.IO;
using System.Text;
using System.Collections.Generic;
partial class Mesh {
 // FR3 icon suffixes in logical paint order D, A, B, C.
 // The side profiles and 3D textures already use this logical order.
 internal static string MenuPaintPath(string rel){
  string folder=Path.GetDirectoryName(rel);
  if(!String.Equals(folder,@"GRAPHICS\GAME\MATRIX",StringComparison.OrdinalIgnoreCase)
     &&!String.Equals(folder,@"GRAPHICS\GAME\CARS",StringComparison.OrdinalIgnoreCase))return rel;
  string name=Path.GetFileName(rel).ToUpperInvariant();
  if(name.Length!=8||!name.EndsWith(".DXG",StringComparison.Ordinal))return rel;
  string id=name.Substring(0,3);
  string sources=id=="X19"?"ABCD":id=="X04"?"BACD":null;
  if(sources==null)return rel;
  int i=sources.IndexOf(name[3]);
  return i<0?rel:Path.Combine(folder,id+"DABC"[i]+".DXG");
 }
 static void Thumb(byte[] b,int o,string path){
  var dst=Inflate(path);
  int w=(int)R(dst,0),h=(int)R(dst,4),u=(int)R(dst,8),v=(int)R(dst,12);
  Check(dst.Length==36+w*h&&u<=w&&v<=h&&R(b,o+8)==128&&R(b,o+12)==128);
  Array.Clear(dst,36,dst.Length-36);
  int[] px=new int[16],palette=new int[4];
  for(int y=0;y<v;y+=4)for(int x=0;x<u;x+=4){
   int p=36+(y/4*w/4+x/4)*16,lo=999,hi=-1,c=0,d=0;
   for(int i=0;i<16;i++){
    int xx=x+i%4,yy=y+i/4;
    int width=Math.Min(u,(119*v+43)/87),height=Math.Min(v,(87*u+59)/119);
    xx-=(u-width)/2;yy-=(v-height)/2;
    int a=px[i]=xx>=0&&yy>=0&&xx<width&&yy<height?Pixel(b,o,xx*119/width,yy*87/height):0;
    dst[p+i/2]|=(byte)((a>>24)<<((i%2)*4));
    if((a>>24)==0)continue;
    int l=((a>>16)&255)+((a>>8)&255)+(a&255);
    if(l<lo){lo=l;d=a;}if(l>hi){hi=l;c=a;}
   }
   BitConverter.GetBytes(Pack(c)).CopyTo(dst,p+8);BitConverter.GetBytes(Pack(d)).CopyTo(dst,p+10);
   palette[0]=RGB(Pack(c));palette[1]=RGB(Pack(d));palette[2]=Mix(palette[0],palette[1]);palette[3]=Mix(palette[1],palette[0]);
   for(int i=0;i<16;i++){
    int best=0;
    for(int k=1;k<4;k++)if(Diff(px[i],palette[k])<Diff(px[i],palette[best]))best=k;
    dst[p+12+i/4]|=(byte)(best<<(2*(i%4)));
   }
  }
  Save(path,dst);
 }
 static void Colors(string[] args){Icons(args[0],args[1]);}
 public static void Icons(string three,string dst){
  var b=Inflate(Path.Combine(three,@"GRAPHICS\GAME\MATRIX\graphics.pcg"));
  Check(R(b,0)==186&&b.Length==3072+186*16512);
  var entries=new Dictionary<string,int>();
  for(int i=16;i<2992;i+=16)entries.Add(Encoding.ASCII.GetString(b,i+4,12).TrimEnd('\0').ToLowerInvariant(),3072+(int)R(b,i));
  string[] slots="49COUPE 49MOVIE TORINO MACH1A MUST68 TBIRD COBRA CROWNV FOCSVT FORTY LIGHT POWER TBIRD22 EX EXPLORE F10056 F10065 FOCWRC FR200 FR500 FORDGT GT90 MACH3 MUSTCON".Split(' ');
  string[] cars="modelt modela galax64 falcxb capri tbird66 capmk3 mond puma conv46 light04 ranch fairln rs200 escort 48f1 fr100 focair escorrs sierra gt70 falc mustgtr 05must".Split(' ');
  for(int i=0;i<24;i++)foreach(string sub in new[]{"MATRIX","CARS","LIVERY"})foreach(char k in "abcd"){
   string path=Path.Combine(dst,@"GRAPHICS\GAME",sub,"X"+i.ToString("00")+Char.ToUpperInvariant(k)+".DXG");
   
   Directory.CreateDirectory(Path.GetDirectoryName(path));
   File.Copy(Path.Combine("GRAPHICS","GAME",sub,"49COUPED.DXG"),path,true);
   int off;if(!entries.TryGetValue(cars[i]+k,out off))off=entries[cars[i]+"d"];
   Thumb(b,off,path);
  }
 }
}
