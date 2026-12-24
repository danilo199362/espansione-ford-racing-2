using System;
using System.IO;
using System.IO.Compression;
using System.Linq;
using System.Collections.Generic;
using System.Text;
partial class Mesh {
 // Submesh offsets are counts, not byte addresses. Two passes per object.
 internal class Batch {public byte[] hdr,vertices,strips;}
 internal class Obj {
  public byte[] desc;
  public List<Batch>[] pass={new List<Batch>(),new List<Batch>()};
  public float Radius {get{return BitConverter.ToSingle(desc,0);}}
 }
 public List<Obj> objects=new List<Obj>();
 static uint R(byte[] b,int off){return BitConverter.ToUInt32(b,off);}
 static ushort H(byte[] b,int off){return BitConverter.ToUInt16(b,off);}
 static byte[] Cut(byte[] b,int i,int n){byte[] a=new byte[n];Buffer.BlockCopy(b,i,a,0,n);return a;}
 static void Check(bool ok,[System.Runtime.CompilerServices.CallerLineNumber] int line=0){if(!ok)throw new InvalidDataException("Incompatible 3D data at line "+line);}
 static byte[] Inflate(string name){
  byte[] a=File.ReadAllBytes(name);int size=(int)R(a,0);
  Check(size>0&&size<32000000&&a[4]==120);
  using(var f=new DeflateStream(new MemoryStream(a,6,a.Length-10),CompressionMode.Decompress)){
   byte[] b=new byte[size];int i=0;
   while(i<size){int r=f.Read(b,i,size-i);Check(r>0);i+=r;}
   Check(f.ReadByte()<0);return b;
  }
 }
 static void Save(string path,byte[] b){
  uint a=1,c=0;foreach(byte v in b){a=(a+v)%65521;c=(c+a)%65521;}
  using(var s=File.Create(path)){
   s.Write(BitConverter.GetBytes(b.Length),0,4);s.WriteByte(120);s.WriteByte(156);
   using(var z=new DeflateStream(s,CompressionMode.Compress,true))z.Write(b,0,b.Length);
   s.WriteByte((byte)(c>>8));s.WriteByte((byte)c);s.WriteByte((byte)(a>>8));s.WriteByte((byte)a);
  }
  Check(Inflate(path).SequenceEqual(b));
 }
 static int Bits(uint x){int c=0;while(x!=0){x&=x-1;c++;}return c;}
 public Mesh(string dir,int stride,bool track=false){
  byte[] b=Inflate(Path.Combine(dir,"3dobjs.xbx")),v=Inflate(Path.Combine(dir,"3dobjsp.xbx"));
  int n=(int)R(b,0),o=4+n*stride,q=0;
  Check(n>0&&n<=4096);
  var all=new List<Batch>();
  for(int j=0;j<n;j++){
   var obj=new Obj{desc=Cut(b,4+(j+1)*stride-76,76)};
   objects.Add(obj);
   for(int k=0;k<2;k++){
    int p=28+16*k,count=H(obj.desc,p);
    if(count>0)Check(R(obj.desc,p+8)==all.Count);
    for(int i=0;i<count;i++){
     uint flags=R(b,o);int m=H(b,o+4);bool plain=(flags>>16)==65535;
     int bytes=16+4*Bits(flags&472)+(plain||(flags&6)!=0?4:0)+((flags&2048)!=0?20:0),sz=m*((plain?16:20)+((flags&64)!=0?4:0)+((flags&128)!=0?4:0)+((flags&2048)!=0?20:0));
     Check(m>0&&m<512);
     var batch=new Batch{hdr=Cut(b,o,bytes),vertices=Cut(v,q,sz)};
     for(int t=0;t<m*12;t+=4)Check(Math.Abs(BitConverter.ToSingle(batch.vertices,t))<(track?100000:20));
     obj.pass[k].Add(batch);all.Add(batch);o+=bytes;q+=sz;
    }
   }
  }
  foreach(Batch a in all){
   int start=o;
   for(int i=0;i<H(a.hdr,6);i++){
    int num=H(b,o);o+=2;Check(num>=3);
    for(int j=0;j<num;j++,o+=2)Check(H(b,o)<H(a.hdr,4));
   }
   a.strips=Cut(b,start,o-start);
  }
  Check(o==b.Length&&q==v.Length);
 }
 List<Obj> Shells(){return objects.Where(x=>x.Radius>1.7&&x.pass[0].Count>=5).ToList();}
 static string Key(Obj b){return b.pass[0].Count+" / "+b.pass[1].Count;}
 public void Port(Mesh source,string dest,string from){
  var orig=Shells();var donor=source.Shells();
  // FORTYNIN has only four opaque batches in its last body.
  if(orig.Count==2 && objects.Count>29 && objects[29].pass[0].Count==4)orig.Add(objects[29]);
  Check(orig.Count==3&&donor.Count==3);
  var mats=orig.SelectMany(x=>x.pass[0].Concat(x.pass[1])).Select(x=>H(x.hdr,2)).Where(x=>x!=65535).Distinct().ToArray();
  Check(mats.Length>0);
  var sourceTex=ReadTextures(Inflate(Path.Combine(from,"textures.dxt")));
  var destTex=ReadTextures(Inflate(Path.Combine(dest,"textures.dxt")));
  for(int z=0;z<Math.Min(orig.Count,donor.Count);z++){
   Obj a=orig[z],b=donor[z];
   // Use FR3 coordinates at all three LODs. Keep FR2's hierarchy and material indices.
   Buffer.BlockCopy(b.desc,0,a.desc,0,28);
   for(int k=0;k<2;k++){

    a.pass[k]=b.pass[k];
    foreach(var item in a.pass[k]){
     ushort tex=H(item.hdr,2);
     if(tex!=65535){
      ushort dst=mats[Math.Min(z,mats.Length-1)];
      if(tex<sourceTex.Count){
       Tex refTex=sourceTex[tex];
       foreach(ushort mat in mats)if(mat<destTex.Count&&refTex.width==destTex[mat].width&&refTex.height==destTex[mat].height){dst=mat;break;}
      }
      BitConverter.GetBytes(dst).CopyTo(item.hdr,2);
     }
     item.hdr[1]&=15;
    }
   }
  }
  Export(dest,false);
 }
 public static void Circuit(string src,string dest){
  Mesh m=new Mesh(src,88,true);
  Directory.CreateDirectory(dest);
  foreach(var obj in m.objects){
   obj.desc[31]=obj.desc[47]=0;
   foreach(var a in obj.pass.SelectMany(x=>x)){
    a.hdr[1]&=15;
   }
  }
  m.Export(dest,true);
 }
 void Export(string dest,bool track){
  var list=new List<Batch>();
  using(var stream=new MemoryStream())using(var vertices=new MemoryStream())using(var w=new BinaryWriter(stream)){
   w.Write(objects.Count);
   foreach(var ob in objects){
    for(int k=0;k<2;k++){
     int p=28+16*k;
     BitConverter.GetBytes((ushort)ob.pass[k].Count).CopyTo(ob.desc,p);
     BitConverter.GetBytes(list.Count).CopyTo(ob.desc,p+8);
     list.AddRange(ob.pass[k]);
    }
    w.Write(ob.desc);
   }
   foreach(var batch in list){w.Write(batch.hdr);vertices.Write(batch.vertices,0,batch.vertices.Length);}
   foreach(var batch in list)w.Write(batch.strips);
   Save(Path.Combine(dest,"3dobjs.xbx"),stream.ToArray());
   Save(Path.Combine(dest,"3dobjsp.xbx"),vertices.ToArray());
  }
  var verify=new Mesh(dest,76,track);
  Check(verify.objects.Select(Key).SequenceEqual(objects.Select(Key)));
 }
 // The GT90 donor has duplicate RIGHT_EXHAUST names at two depths.
 // The conversion clears the inner bank. The outer bank remains drawable.
 // Remove only those eight batches in X21, preserving all node indices.
 public static void Falcon389(string input,string dest){
  var car=new Mesh(input,76);
  Check(car.objects.Count==73);
  foreach(int lod in new[]{0,30}){
   for(int i=2;i<=13;i++){
    var part=car.objects[lod+i];
    Check(part.pass[0].Count==0);
    if(i>=6&&i<=9){
     Check(part.pass[1].Count==1&&R(part.pass[1][0].hdr,0)==0x40005);
     part.pass[1].Clear();
    }else Check(part.pass[1].Count==0);
   }
  }
  Directory.CreateDirectory(dest);
  car.Export(dest,false);
 }
 public static void Cars(string output,string three){
  string[] slots="49COUPE 49MOVIE G_TORINO MACH1A MUST68 TBIRD COBRA CROWNV FOCUSSVT FORTYNIN LIGHTNIN POWERST TBIRD2 EX EXPLORER F100_56 F100_65 FOCUSWRC FR200 FR500 FORDGT GT90 MACH3 MUSTCON".Split(' ');
  string[] models="MODELT MODELA 64GALAX XB CAPRS26 66TBIRD 78CAP MONDEO PUMA_AL 46CONV 04LIGHT 72RANCH 66FAIR RS200 73ESCRS 1948_F1 FR100 FOCUSAIR 92ESCRS RS500 GT70 FALCON MUSTGTR 05MUST".Split(' ');
  var report=new StringBuilder("FR2\tFR3\tLOD\tTexture\r\n");
  for(int i=0;i<slots.Length;i++){
   string slot=Path.Combine(output,@"3DDATA\CARS",slots[i]);
   Console.WriteLine(models[i]);var src=new Mesh(Path.Combine(three,@"3DDATA\CARS",models[i]),88);
   var dst=new Mesh(slot,76);dst.Port(src,slot,Path.Combine(three,@"3DDATA\CARS",models[i]));
   int painted=Paint(Path.Combine(three,@"3DDATA\CARS",models[i],"textures.dxt"),Path.Combine(slot,"textures.dxt"));
   report.AppendLine(slots[i]+"\t"+models[i]+"\t"+Math.Min(src.Shells().Count,dst.Shells().Count)+"\t"+painted);
  }
  File.WriteAllText(Path.Combine(output,"Carrozzerie.tsv"),report.ToString());
 }
}
