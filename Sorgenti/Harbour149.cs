using System;
using System.IO;

partial class Mesh {
 // Harbour Side. Four groups of trees share a remote origin near z=104.
 // Translate each local vertex by -shift and the instance by rotation*shift.
 // Descriptor, position stream and placement database form a single revision.
 static void Pivot149(byte[] db,byte[] mesh,byte[] vertices,int model,int placement,
                      float[] shift,float[] origin,float[] bounds,params int[] spans){
  Check(R(db,placement+24)==model-61 && spans.Length%2==0);
  for(int axis=0;axis<3;axis++)BitConverter.GetBytes(origin[axis]).CopyTo(db,placement+4*axis);
  for(int i=0;i<7;i++)BitConverter.GetBytes(bounds[i]).CopyTo(mesh,4+76*model+4*i);
  for(int i=0;i<spans.Length;i+=2){
   int start=spans[i],count=spans[i+1];
   for(int j=0;j<count;j++)for(int axis=0;axis<3;axis++){
    int off=start+12*j+4*axis;
    float x=BitConverter.ToSingle(vertices,off)-shift[axis];
    Check(x>=bounds[1+2*axis]&&x<=bounds[2+2*axis]);
    BitConverter.GetBytes(x).CopyTo(vertices,off);
   }
  }
 }
 public static bool Harbour149(string folder,bool reverse){
  string d=Path.Combine(folder,"3DOBJDB.BIN"),m=Path.Combine(folder,"3dobjs.xbx"),v=Path.Combine(folder,"3dobjsp.xbx");
  byte[] db=File.ReadAllBytes(d),mesh=Inflate(m),vertices=Inflate(v);
  Func<string,string,string,bool> matches=(a,b,c)=>VertexHash144(db)==a&&VertexHash144(mesh)==b&&VertexHash144(vertices)==c;
  if(!reverse){
   if(matches("55C6B08D709F89C35E1DC6BAD315B25DB9435B298910BE9F051C6F3D98F71D5D",
      "E63BBACFC873F76263E4456DE6EC8748D0D51F4500C6D8CE2242BEA985FC3C35",
      "D76869AB24CE2360DD8FCE87892B3C909A1DCD8CDBB6238FBE4C9D3164DF75B3"))return false;
   Check(matches("1270093E13E0548A74710153232086FD585E5F3206B73D70F07D706C858DE88E",
      "C9A8F4DA3CB7380E8785F0F1248ABE475E131BC42125AD5E1C788B50D6520DBD",
      "6454C373253073C22D2657D4BD0B63162EACC18401ECF37B99619F9FFCFF4BE5"));
   Pivot149(db,mesh,vertices,659,100704,
    new float[]{-223.341125f,-9.53674316e-07f,-216.496246f},new float[]{308.40976f,23.5868721f,-206.689224f},
    new float[]{35.690937f,-11.4827728f,11.4827576f,-14.5263357f,14.5263357f,-35.1046295f,35.1046143f},
    2492848,200,2496848,48,2497808,177,2501348,27,2501888,105,2503988,99);
   Pivot149(db,mesh,vertices,660,100672,
    new float[]{-252.245758f,-9.53674316e-07f,-257.218506f},new float[]{363.792603f,34.2116928f,-249.916473f},
    new float[]{32.5245514f,-11.0402832f,11.0402832f,-15.0969515f,15.0969515f,-31.7952271f,31.7951965f},
    2505968,200,2509968,48,2510928,179,2514508,120,2516908,113);
   Pivot149(db,mesh,vertices,661,100640,
    new float[]{-154.818634f,9.53674316e-07f,-388.492889f},new float[]{401.579224f,41.674057f,-303.407379f},
    new float[]{34.6514969f,-12.5253754f,12.5253906f,-13.6232328f,13.6232328f,-34.1895752f,34.1895752f},
    2519168,201,2523188,48,2524148,177,2527688,29,2528268,99,2530248,101);
   Pivot149(db,mesh,vertices,663,100576,
    new float[]{-111.725143f,-0.698276043f,-217.724152f},new float[]{264.80191f,16.4091015f,-137.266144f},
    new float[]{28.9629116f,-10.8843536f,10.884346f,-14.1377907f,14.1377907f,-28.5694122f,28.569397f},
    2535528,124,2538008,105,2540108,99);
   Check(matches("55C6B08D709F89C35E1DC6BAD315B25DB9435B298910BE9F051C6F3D98F71D5D",
      "E63BBACFC873F76263E4456DE6EC8748D0D51F4500C6D8CE2242BEA985FC3C35",
      "D76869AB24CE2360DD8FCE87892B3C909A1DCD8CDBB6238FBE4C9D3164DF75B3"));
  }
  else{
   if(matches("E858E5371EF629AA0CFAC6042ED88607A9F2F6A9637E2D77E7869BC4E1A35846",
      "EE8FE81461B491611F995104216C2385234ED894E4505FDB0DDC5EE55D4D6490",
      "94DE23A250CCFCD6EA58AA03885F88AF1020D569712670AEE27AA4DC43C0069E"))return false;
   Check(matches("F6B3FEAD2B32E105B859C0E0F90831974B23F294976E8490B845BE2910056528",
      "B6ACDB1474719342F63EE4647693995A50C902B3CEC5323BAC01D245895FCA71",
      "47DCAD6F73D0A0389C3D91F5F609F203154D97A97898AC869BCF29730E1BDEE0"));
   Pivot149(db,mesh,vertices,660,100820,
    new float[]{-223.341125f,-9.53674316e-07f,-216.496246f},new float[]{308.40976f,23.5868721f,-206.689224f},
    new float[]{35.690937f,-11.4827728f,11.4827576f,-14.5263357f,14.5263357f,-35.1046295f,35.1046143f},
    2497308,200,2501308,48,2502268,177,2505808,27,2506348,105,2508448,99);
   Pivot149(db,mesh,vertices,661,100788,
    new float[]{-252.245758f,-9.53674316e-07f,-257.218506f},new float[]{363.792603f,34.2116928f,-249.916473f},
    new float[]{32.5245514f,-11.0402832f,11.0402832f,-15.0969515f,15.0969515f,-31.7952271f,31.7951965f},
    2510428,200,2514428,48,2515388,179,2518968,120,2521368,113);
   Pivot149(db,mesh,vertices,662,100756,
    new float[]{-154.818634f,9.53674316e-07f,-388.492889f},new float[]{401.579224f,41.674057f,-303.407379f},
    new float[]{34.6514969f,-12.5253754f,12.5253906f,-13.6232328f,13.6232328f,-34.1895752f,34.1895752f},
    2523628,201,2527648,48,2528608,177,2532148,29,2532728,99,2534708,101);
   Pivot149(db,mesh,vertices,664,100692,
    new float[]{-111.725143f,-0.698276043f,-217.724152f},new float[]{264.80191f,16.4091015f,-137.266144f},
    new float[]{28.9629116f,-10.8843536f,10.884346f,-14.1377907f,14.1377907f,-28.5694122f,28.569397f},
    2539988,124,2542468,105,2544568,99);
   Check(matches("E858E5371EF629AA0CFAC6042ED88607A9F2F6A9637E2D77E7869BC4E1A35846",
      "EE8FE81461B491611F995104216C2385234ED894E4505FDB0DDC5EE55D4D6490",
      "94DE23A250CCFCD6EA58AA03885F88AF1020D569712670AEE27AA4DC43C0069E"));
  }
  File.WriteAllBytes(d,db);
  Save(m,mesh);Save(v,vertices);
  return true;
 }
}
