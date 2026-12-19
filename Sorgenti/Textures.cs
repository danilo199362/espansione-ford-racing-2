using System;
using System.IO;
using System.Linq;
using System.Collections.Generic;
partial class Mesh {
 class Tex{
  public int start,data,width,height,size,format,levels;
  public bool Matches(Tex b){return width==b.width&&height==b.height&&size==b.size&&format==b.format&&levels==b.levels;}
 }
 static List<Tex> ReadTextures(byte[] b){
  int p=12+1024*((int)R(b,0)+(int)R(b,8))+64*(int)R(b,4);
  int expected=(int)R(b,p);var list=new List<Tex>();
  for(int j=p+8;j<b.Length-38;j++){
   uint n=R(b,j+4);
   if(n<3||n>128||j+n+36>b.Length||b[j+7+n]!=0)continue;
   int t=j+8+(int)n;
   int w=(int)R(b,t+12),h=(int)R(b,t+16);
   if(w<16||w>1024||(w&(w-1))!=0||h<8||h>1024||(h&(h-1))!=0)continue;
   bool name=true;for(int u=j+8;u<t-1;u++)if(b[u]<32||b[u]>126)name=false;
   if(!name)continue;
   list.Add(new Tex{start=j,data=t+28,width=w,height=h,format=(int)R(b,t),levels=(int)R(b,t+4)});
  }
  Check(list.Count==expected&&expected>0&&list[0].start==p+8);
  for(int i=0;i<list.Count;i++){
   list[i].size=(i+1<list.Count?list[i+1].start:b.Length)-list[i].data;
   Check(list[i].size>0);
  }
  return list;
 }
 static int Paint(string src,string dest){
  byte[] a=Inflate(src),b=Inflate(dest);
  var donor=ReadTextures(a);var slots=ReadTextures(b);int replaced=0;
  for(int i=0;i<slots.Count;i++){
   Tex t=slots[i];
   var choices=donor.Where(x=>x.Matches(t)).ToList();
   if(choices.Count==0||t.levels!=0||t.width<64||t.format==3)continue;
   int variant=slots.Take(i).Count(x=>x.Matches(t));
   var pick=choices[variant%choices.Count];
   Buffer.BlockCopy(a,pick.data,b,t.data,t.size);replaced++;
  }
  Save(dest,b);return replaced;
 }
}
