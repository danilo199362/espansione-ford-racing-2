using System;
using System.IO;
using System.Linq;
partial class Mesh {
 static void Maps(string[] args){
  var files=Directory.GetFiles(@"GRAPHICS\GAME\TRACKS2","Z*.DXG");
  Check(files.Length==14);
  foreach(var file in files){
   var map=Inflate(file);
   Check(R(map,0)==128&&R(map,4)==128&&R(map,8)==128&&R(map,12)==128&&map.Length==16420);
   // Reserve 28/160 of the preview above the ribbon for the course title.
   var layout=new byte[36+65536];
   Array.Copy(map,layout,36);
   foreach(int k in new int[]{0,4,8,12,32})
    BitConverter.GetBytes(k==32?65536:k<8?256:160).CopyTo(layout,k);
   for(int row=0;row<32;row++)
    Buffer.BlockCopy(map,36+row*512,layout,36+(row+7)*1024+64,512);
   var path=Path.Combine(args[0],Path.GetFileName(file));
   Save(path,layout);
   var check=Inflate(path);
   for(int i=0;i<16384;i++)Check(check[36+(7+i/512)*1024+64+i%512]==map[36+i]);
  }
 }
}
