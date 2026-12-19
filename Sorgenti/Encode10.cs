using System;
using System.IO;
using System.Text;
using System.Collections.Generic;
partial class Mesh {
 static int RGB(int c){return (((c>>11)*255/31)<<16)|((((c>>5)&63)*255/63)<<8)|((c&31)*255/31);}
 static int Mix(int x,int y){
  int result=0;
  for(int n=0;n<24;n+=8)result|=((2*((x>>n)&255)+((y>>n)&255))/3)<<n;
  return result;
 }
 static int Pixel(byte[] b,int o,int x,int y){
  int p=o+128+(y/4*32+x/4)*16,i=y%4*4+x%4;
  int a=(b[p+i/2]>>(4*(i%2)))&15;
  int c=RGB(H(b,p+8)),d=RGB(H(b,p+10)),j=(int)(R(b,p+12)>>(i*2))&3;
  return (a<<24)|(j==0?c:j==1?d:j==2?Mix(c,d):Mix(d,c));
 }
 static int Diff(int a,int b){
  int r=((a>>16)&255)-((b>>16)&255),g=((a>>8)&255)-((b>>8)&255),v=(a&255)-(b&255);
  return r*r+g*g+v*v;
 }
 static ushort Pack(int v){return (ushort)(((v>>8)&0xf800)|((v>>5)&0x7e0)|((v>>3)&31));}
 static void Encode(int[] pixels,string path){
  var dst=Inflate(path);
  int w=(int)R(dst,0),h=(int)R(dst,4),u=(int)R(dst,8),v=(int)R(dst,12);
  Check(dst.Length==36+w*h&&u<=w&&v<=h&&((u==227&&v==85)||(u==93&&v==243)));
  Array.Clear(dst,36,dst.Length-36);
  int[] px=new int[16],palette=new int[4];
  for(int y=0;y<v;y+=4)for(int x=0;x<u;x+=4){
   int p=36+(y/4*w/4+x/4)*16,lo=999,hi=-1,c=0,d=0;
   for(int i=0;i<16;i++){
    int xx=x+i%4,yy=y+i/4;
    int a=px[i]=xx<u&&yy<v?pixels[yy*u+xx]:0;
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
}

