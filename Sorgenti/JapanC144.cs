using System;
using System.IO;
using System.Security.Cryptography;

partial class Mesh {
 static string VertexHash144(byte[] data){
  using(var sha=SHA256.Create())return BitConverter.ToString(sha.ComputeHash(data)).Replace("-","");
 }

 // JAPCF only. Lower both segmented strips all the way to their ends.
 // Use the nearby pavement level and keep the shared verge vertices together.
 static float JapanHeight145(int sector,int mat,double x,float y,double z){
  const float road=-79.56591796875f;
  if(y<=-79.56f||y>=-79.2f)return y;
  if(mat==35||mat==37){
   if((sector==116||sector==136||sector==154)&&x>-2419&&x< -2413&&z>50&&z<182)
    return road;
   if((sector==100||sector==119)&&x>-2207&&x< -2155&&z> -16&&z<41)
    return x> -2175?-79.57322692871094f:x> -2180?-79.569580078125f:road;
  }
  if(mat==30||mat==34){
   if(sector==154&&x> -2429&&x< -2420&&z>187&&z<205)
    return z>192?-79.569580078125f:road;
   if((sector==77||sector==99)&&x> -2243&&x< -2219&&z> -37&&z< -16){
    // Ease back into the unmodified bank, including both sides of Z=-32.
    if(x< -2240)return -79.37f;
    if(x< -2237)return -79.46f;
    if(x< -2235)return -79.49f;
    return z> -21?-79.6015625f:road;
   }
  }
  return y;
 }

 public static bool JapanC145(string staged,string current=null){
  const string before="B3E783ED7323AA6CF3DEC5D9192A80A343A67561AC9CE762280288003FEC9D75";
  const string prior="9B9A63A79E71D898AFF79803A56E4241983BF65761C06969D223B98B409B8358";
  const string after="0C235140B0F70C73E595F275611288D697C71AAF872BFFA5C6F1EAF956F13E53";
  string hash=VertexHash144(Inflate(staged));
  if(hash==after)return false;
  Check(hash==before||hash==prior);
  Mesh track=new Mesh(Path.GetDirectoryName(current??staged),76,true);
  int changes=0;
  using(var data=new MemoryStream()){
   for(int i=0;i<track.objects.Count;i++){
    var obj=track.objects[i];
    for(int pass=0;pass<2;pass++)foreach(var batch in obj.pass[pass]){
     var v=batch.vertices;
     if(pass==0&&(i==77||i==99||i==100||i==116||i==119||i==136||i==154)){
      int mat=H(batch.hdr,2);
      for(int q=0;q<12*H(batch.hdr,4);q+=12){
       double x=(double)BitConverter.ToSingle(obj.desc,68)+BitConverter.ToSingle(v,q);
       double z=(double)BitConverter.ToSingle(obj.desc,72)+BitConverter.ToSingle(v,q+8);
       float y=BitConverter.ToSingle(v,q+4);
       float fixedY=JapanHeight145(i,mat,x,y,z);
       if(fixedY!=y){
        BitConverter.GetBytes(fixedY).CopyTo(v,q+4);
        changes++;
       }
      }
     }
     data.Write(v,0,v.Length);
    }
   }
   byte[] result=data.ToArray();
   Check(changes==(hash==prior?500:672)&&VertexHash144(result)==after);
   Save(staged,result);
  }
  return true;
 }
}
