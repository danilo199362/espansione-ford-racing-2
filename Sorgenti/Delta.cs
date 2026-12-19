using System;
using System.IO;
using System.IO.Compression;
using System.Linq;
using System.Text;
using System.Security.Cryptography;
partial class Mesh {
 internal static string Hash(byte[] b){using(var h=SHA256.Create())return BitConverter.ToString(h.ComputeHash(b)).Replace("-","");}
 static byte[] Read(string path){
  if(path=="")return new byte[0];
  switch(Path.GetExtension(path).ToUpperInvariant()){
   case ".DXT":case ".XBX":case ".PAG":case ".DXG":return Inflate(path);
   default:return File.ReadAllBytes(path);
  }
 }
 static string Resolve(string[] roots,string src){
  if(src.Length==0)return "";
  string path=Path.GetFullPath(Path.Combine(roots[src[0]-'0'],src.Substring(1)));
  Check(path.StartsWith(roots[src[0]-'0']+"\\",StringComparison.OrdinalIgnoreCase));
  return path;
 }
 static byte[] Input(string[] roots,string spec){
  using(var ms=new MemoryStream()){
   foreach(string key in spec.Split('|')){
    byte[] b=Read(Resolve(roots,key));
    ms.Write(b,0,b.Length);
   }
   return ms.ToArray();
  }
 }
}
