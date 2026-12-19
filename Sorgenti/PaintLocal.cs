using System;
using System.IO;
using System.Collections.Generic;
using System.Linq;
partial class Mesh {
 internal static void PaintLocal(string three,string seed,string paint){
  string[] names="MODELT MODELA 64GALAX XB CAPRS26 66TBIRD 78CAP MONDEO PUMA_AL 46CONV 04LIGHT 72RANCH 66FAIR RS200 73ESCRS 1948_F1 FR100 FOCUSAIR 92ESCRS RS500 GT70 FALCON MUSTGTR 05MUST".Split(' ');
  int total=0;
  for(int i=0;i<24;i++){
   string slot="X"+i.ToString("00");
   var src=Inflate(Path.Combine(three,"3ddata","cars",names[i],"textures.dxt"));
   var original=Inflate(Path.Combine(seed,"3ddata","cars",donors[i],"textures.dxt"));
   var from=ReadTextures(src);var to=ReadTextures(original);
   var major=from.Where(t=>t.Matches(from[0])).ToList();
   bool one=new[]{0,8,16,17,20,22}.Contains(i);
   if(one)continue;
   Check(major.Count==4);
   var dir=Path.Combine(paint,slot);Directory.CreateDirectory(dir);
   for(int z=0;z<4;z++){
    var buf=(byte[])original.Clone();int n=0;
    foreach(var t in to){
     if(t.format!=1||t.levels!=0||t.width<64)continue;
     var matches=from.Where(u=>u.Matches(t)).ToList();
     if(matches.Count!=4)continue;
     var selected=matches[z==0?0:4-z];
     Buffer.BlockCopy(src,selected.data,buf,t.data,t.size);
     if(t.width>=256)n++;
    }
    Check(n>0);
    Save(Path.Combine(dir,"paint"+"DABC"[z]+".dxt"),buf);total++;
   }
   Check(Directory.GetFiles(dir).Select(p=>Convert.ToBase64String(Inflate(p))).Distinct().Count()==4);
  }
  Check(total==72);
 }
}
