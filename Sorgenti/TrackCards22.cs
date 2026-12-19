using System;
using System.IO;
using System.Linq;
partial class Mesh {
 static int Sample(byte[] src,int x,int y){return Pixel(src,-92,x,y);}
 static int Blend(int a,int b,double t){
  int result=0;
  for(int n=0;n<24;n+=8)result|=(int)Math.Round(((a>>n)&255)*(1-t)+((b>>n)&255)*t)<<n;
  return result;
 }
 static void Cards(string[] args){
  string root=@"GRAPHICS\GAME\TRACKS",template=Path.Combine(root,"Bay_A.dxg");
  var frame=Inflate(template);
  Check(R(frame,0)==128&&R(frame,4)==256&&R(frame,8)==93&&R(frame,12)==243);
  var paths=Directory.GetFiles(root,"Z*.DXG");Check(paths.Length==14);
  foreach(string path in paths){
   var src=Inflate(path);
   Check(R(src,0)==128&&R(src,4)==256&&R(src,8)==80&&R(src,12)==130);
   // Limit UVs to the scenic area, excluding the FR3 direction badge.
   int top=Path.GetFileName(path).StartsWith("ZOVAL")?0:19;
   int[] card=new int[93*243];
   for(int y=0;y<243;y++)for(int x=0;x<93;x++){
    int alpha=Sample(frame,x,y)&0x0f000000;
    if(alpha==0)continue;
    int i=93*y+x;
    card[i]=alpha;
    if(x<5||x>87||y<5||y>237)continue;
    int dx=Math.Max(0,8-Math.Min(x,92-x)),dy=Math.Max(0,8-Math.Min(y,242-y));
    if(dx*dx+dy*dy>12)continue;
    double u=(x-5)*79.0/82,v=top+(y-5)*(129.0-top)/232;
    int a=(int)u,b=(int)v,c=Math.Min(79,a+1),d=Math.Min(129,b+1);
    card[i]|=Blend(Blend(Sample(src,a,b),Sample(src,c,b),u-a),Blend(Sample(src,a,d),Sample(src,c,d),u-a),v-b);
   }
   string output=Path.Combine(args[0],Path.GetFileName(path));
   File.Copy(template,output);
   Encode(card,output);
   byte[] result=Inflate(output); Check(new FileInfo(output).Length>1500);
   for(int p=36;p<result.Length;p+=16)
    for(int k=0;k<16;k++){int x=((p-36)/16%32)*4+k%4,y=((p-36)/512)*4+k/4;if(x<93&&y<243)Check((Sample(result,x,y)>>24)==(Sample(frame,x,y)>>24));}
   Console.WriteLine(Path.GetFileName(path)+" OK");
  }
 }
}


