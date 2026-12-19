using System;
using System.IO;
using System.Drawing;
using System.Linq;
using System.Collections.Generic;
partial class Mesh {
 const int W=227,Ht=85,S=3;
 static double[] back={-1.22,-1.18,-1.28,-1.27,-1.39,-1.36,-1.35,-1.34,-1.24,-1.29,-1.51,-1.3,-1.18,-1.25,-1.04,-1.44,-1.35,-1.4,-1.15,-1.3,-1.23,-1.31,-1.28,-1.25};
 static double[] front={1.31,1.43,1.73,1.56,1.15,1.75,1.21,1.42,1.2,1.61,1.73,1.62,1.85,1.29,1.36,1.43,1.53,1.25,1.38,1.33,1.02,1.52,1.58,1.47};
 static double[] radius={.378,.362,.34,.33,.291,.36,.303,.36,.30,.37,.43,.324,.317,.332,.295,.352,.35,.325,.294,.325,.309,.325,.326,.33};
 struct V {public double x,y,z,u,v,l;}
 static double F(byte[] b,int i){return BitConverter.ToSingle(b,i);}
 static int sat(double x){return Math.Max(0,Math.Min(255,(int)x));}
 static int sample(byte[] d,Tex t,double u,double v){
  int x=((int)(u*t.width/2048+4*t.width))&(t.width-1),y=((int)(v*t.height/2048+4*t.height))&(t.height-1);
  int p=t.data+8*(x/4+y/4*(t.width/4));
  int a=RGB(H(d,p)),b=RGB(H(d,p+2)),k=(int)(R(d,p+4)>>(2*(x%4+y%4*4)))&3;
  return k==0?a:k==1?b:k==2?Mix(a,b):Mix(b,a);
 }
 static int[] Render(string folder,int id,int variant,Mesh mesh,byte[] tex,List<Tex> ts){
  Obj body=mesh.objects[1];
  Obj wheel=mesh.objects.Take(21).Where(o=>o.Radius<.87&&o.Radius>.3&&Math.Abs(F(o.desc,20)+F(o.desc,24))<.04&&Math.Abs(F(o.desc,12)+F(o.desc,16))<.04&&Math.Abs(F(o.desc,24)-radius[id])<.055).OrderByDescending(o=>o.pass[0].Sum(m=>H(m.hdr,4))).First();
  if(id==16){
   var alt=Path.Combine(Path.GetDirectoryName(folder),"04LIGHT");
   wheel=new Mesh(alt,88).objects[11];
  }
  if(id==15)wheel=mesh.objects[8];if(id==14)wheel=mesh.objects[7];
  double len=F(body.desc,24)-F(body.desc,20),hei=F(body.desc,16);
  double scale=Math.Min(207/len,69/hei),mid=(F(body.desc,24)+F(body.desc,20))/2;
  int[] buf=new int[W*Ht*S*S];double[] depth=new double[buf.Length];
  for(int pass=0;pass<3;pass++){
   if(id==16&&pass==1){tex=Inflate(Path.Combine(Path.GetDirectoryName(folder),"04LIGHT","textures.dxt"));ts=ReadTextures(tex);}
   Obj obj=pass==0?body:wheel;
   foreach(var m in obj.pass[0].Concat(obj.pass[1])){
    int idx=H(m.hdr,2),n=H(m.hdr,4);Tex tx=null;
    if(idx<ts.Count){
     tx=ts[idx];
     var group=ts.Where(z=>z.width==tx.width&&z.height==tx.height&&z.format==tx.format).ToList();
     if(group.Count==4)tx=group[variant==0?0:4-variant];
    }
    V[] vs=new V[n];var b=m.vertices;
    for(int i=0;i<n;i++){
     double x=F(b,12*i),y=F(b,12*i+4),z=F(b,12*i+8);
     if(pass!=0){if(id==16){y*=.81;z*=.81;}x=(id==4||id==17||id==2?-x:x)+1.4;y+=radius[id];z+=pass==1?back[id]:front[id];}
     if(pass==0&&id==17)x=-x;
     int no=n*12+4*i,uv=n*16+4*i;
     vs[i]=new V{x=(W*.5-(z-mid)*scale)*S,y=(Ht*.5+(hei*.5-y)*scale)*S,z=x+3,
     u=tx==null?0:BitConverter.ToInt16(b,uv),v=tx==null?0:BitConverter.ToInt16(b,uv+2),
     l=1.05+(128-b[no+1])*.002};
    }
    for(int p=0;p<m.strips.Length;){
     int count=H(m.strips,p);p+=2;
     for(int j=2;j<count;j++){
      int h=p+2*j;V a=vs[H(m.strips,h-4)],c=vs[H(m.strips,h-2)],e=vs[H(m.strips,h)];
      double det=(c.y-e.y)*(a.x-e.x)+(e.x-c.x)*(a.y-e.y);
      if(Math.Abs(det)<.001)continue;
      int left=Math.Max(0,(int)Math.Min(a.x,Math.Min(c.x,e.x))),right=Math.Min(W*S-1,(int)Math.Max(a.x,Math.Max(c.x,e.x)));
      int top=Math.Max(0,(int)Math.Min(a.y,Math.Min(c.y,e.y))),bt=Math.Min(Ht*S-1,(int)Math.Max(a.y,Math.Max(c.y,e.y)));
      for(int y=top;y<=bt;y++)for(int x=left;x<=right;x++){
       double r=((c.y-e.y)*(x+.5-e.x)+(e.x-c.x)*(y+.5-e.y))/det,t=((e.y-a.y)*(x+.5-e.x)+(a.x-e.x)*(y+.5-e.y))/det,g=1-r-t;
       if(r<0||t<0||g<0)continue;
       int at=y*W*S+x;double z=a.z*r+c.z*t+e.z*g;if(z<=depth[at])continue;
       int col=tx==null?(int)(R(m.hdr,16)&0xffffff):sample(tex,tx,r*a.u+t*c.u+g*e.u,r*a.v+t*c.v+g*e.v);
       double l=a.l*r+c.l*t+e.l*g;
       depth[at]=z;buf[at]=0x1000000+sat((col>>16)*l)*65536+sat((col>>8&255)*l)*256+sat((col&255)*l);
      }
     }
     p+=2*count;
    }
   }
  }
  int[] img=new int[W*Ht];double[] alpha=new double[img.Length];
  for(int y=0;y<Ht;y++)for(int x=0;x<W;x++){
   int sum=0,r=0,g=0,b=0;
   for(int j=0;j<S;j++)for(int i=0;i<S;i++){
    int c=buf[(y*S+j)*W*S+x*S+i];if(c==0)continue;
    sum++;r+=c>>16&255;g+=c>>8&255;b+=c&255;
   }
   if(sum>0){img[y*W+x]=(r/sum<<16)|(g/sum<<8)|b/sum;alpha[y*W+x]=sum/(double)(S*S);}
  }
  for(int y=0;y<Ht;y++)for(int x=0;x<W;x++){
   int j=y*W+x;double a=alpha[j],glow=0;
   if(a<1)for(int v=Math.Max(0,y-8);v<=Math.Min(Ht-1,y+8);v++)for(int u=Math.Max(0,x-8);u<=Math.Min(W-1,x+8);u++)
    glow=Math.Max(glow,alpha[v*W+u]*Math.Exp(-((u-x)*(u-x)+(v-y)*(v-y))/24.0));
   int c=img[j];double w=(1-a)*glow*.91,k=w+a;
   if(k>.033)img[j]=((int)Math.Round(15*k)<<24)|(sat(((c>>16)*a+255*w)/k)<<16)|(sat(((c>>8&255)*a+206*w)/k)<<8)|sat(((c&255)*a+90*w)/k);
  }
  return img;
 }
 static void Profiles(string[] args){
  string[] names="MODELT MODELA 64GALAX XB CAPRS26 66TBIRD 78CAP MONDEO PUMA_AL 46CONV 04LIGHT 72RANCH 66FAIR RS200 73ESCRS 1948_F1 FR100 FOCUSAIR 92ESCRS RS500 GT70 FALCON MUSTGTR 05MUST".Split(' ');
  Directory.CreateDirectory(args[1]);
  var sheet=new Bitmap(W*4,Ht*6);
  for(int i=0;i<24;i++){
   string f=Path.Combine(args[0],"3ddata","cars",names[i]);Console.WriteLine(names[i]);
   var mesh=new Mesh(f,88);var tex=Inflate(Path.Combine(f,"textures.dxt"));var ts=ReadTextures(tex);
   for(int j=0;j<(args.Length==2?1:4);j++){
    var pix=Render(f,i,j,mesh,tex,ts);
    if(j==0)for(int y=0;y<Ht;y++)for(int x=0;x<W;x++){
     int c=pix[y*W+x];int g=c>>24;
     sheet.SetPixel(i%4*W+x,i/4*Ht+y,Color.FromArgb(((c>>16&255)*g+48*(15-g))/15,((c>>8&255)*g+48*(15-g))/15,((c&255)*g+48*(15-g))/15));
    }
    string path=Path.Combine(args[1],"X"+i.ToString("00")+"DABC"[j]+".DXG");
    File.Copy(@"graphics\game\livery\MUST68D.DXG",path,true);Encode(pix,path);
   }
  }
  sheet.Save(Path.Combine(args[1],"sheet.png"));
 }
}
