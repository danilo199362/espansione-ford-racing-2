using System;
using System.IO;
using System.IO.Compression;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Windows.Forms;

internal static partial class Cups311 {
    static readonly string[] ModeNames={"BOOST","OVERT","RELAY","DRIFT"};
    const string AwardDir=@"GRAPHICS\GAME\TROPHY2";
    static int ReadInt(byte[] b,int at){return BitConverter.ToInt32(b,at);}
    static void CheckData(bool ok,string file){
        if(!ok)throw new InvalidDataException("Unexpected award data in "+file);
    }
    static byte[] Inflate(string file,int expected){
        using(var input=File.OpenRead(file))
        using(var reader=new BinaryReader(input)){
            CheckData(reader.ReadInt32()==expected&&reader.ReadByte()==120,file);
            reader.ReadByte();
            using(var z=new DeflateStream(input,CompressionMode.Decompress)){
                var result=new byte[expected];
                for(int at=0;at<expected;){
                    int count=z.Read(result,at,expected-at);
                    CheckData(count>0,file);at+=count;
                }
                CheckData(z.ReadByte()==-1,file);
                uint sum=Adler(result);
                input.Position=input.Length-4;
                for(int shift=24;shift>=0;shift-=8)CheckData(reader.ReadByte()==(byte)(sum>>shift),file);
                return result;
            }
        }
    }
    static uint Adler(byte[] raw){
        uint a=1,b=0;
        foreach(byte x in raw){a=(a+x)%65521;b=(b+a)%65521;}
        return b<<16|a;
    }
    static byte[] Compress(byte[] raw){
        using(var file=new MemoryStream()){
            file.Write(BitConverter.GetBytes(raw.Length),0,4);
            file.WriteByte(120);file.WriteByte(156);
            using(var z=new DeflateStream(file,CompressionMode.Compress,true))z.Write(raw,0,raw.Length);
            uint sum=Adler(raw);
            for(int shift=24;shift>=0;shift-=8)file.WriteByte((byte)(sum>>shift));
            return file.ToArray();
        }
    }
    static int Block(int size,int x,int y){return 36+(y/4*size/4+x/4)*16;}
    static int Light(int colour){
        return ((colour>>11)*8+((colour>>5)&63)*8+(colour&31)*8)/4;
    }
    static int Brightness(byte[] b,int size,int x,int y){
        int pos=Block(size,x,y);
        int a=Light(BitConverter.ToUInt16(b,pos+8)),d=Light(BitConverter.ToUInt16(b,pos+10));
        int code=(b[pos+12+y%4]>>(2*(x%4)))&3;
        return code==0?a:code==1?d:code==2?(2*a+d)/3:(a+2*d)/3;
    }
    static int IconInk(byte[] icon,int x,int y){
        int p=Block(128,x,y)+2*(y%4)+x%4/2;
        int alpha=(icon[p]>>(4*(x%2)))&15;
        return alpha*(255-Brightness(icon,128,x,y))/15;
    }
    static int Gold(int light){
        int red=Math.Min(255,light+light/9),blue=light*2/3;
        return ((red>>3)<<11)|((light>>2)<<5)|(blue>>3);
    }
    static byte[] ModeCup(byte[] standard,string path){
        byte[] cup=(byte[])standard.Clone(),icon=Inflate(path,16420);
        int width=ReadInt(icon,8),height=ReadInt(icon,12);
        CheckData(ReadInt(icon,0)==128&&ReadInt(icon,4)==128&&width>=80&&width<=100&&height>=80&&height<=100,path);
        // Emboss the mode symbol on the face of the original Racing cup.
        // Leave the pedestal, contours and all alpha blocks intact.
        for(int by=32;by<112;by+=4)for(int bx=64;bx<136;bx+=4){
            int pos=Block(256,bx,by),min=255,max=0;
            int[] tones=new int[16];bool touched=false;
            for(int i=0;i<16;i++){
                int x=bx+i%4,y=by+i/4;
                double u=(x-100)/36.0,v=(y-72)/40.0,r=Math.Sqrt(u*u+v*v);
                int tone=Brightness(standard,256,x,y);
                if(r<=1){
                    touched=true;
                    int light=(int)(177-28*u-13*v+30*Math.Cos(4*u+1));
                    if(r>.96)tone=60;
                    else if(r>.90)tone=(int)(170-60*v);
                    else{
                        int sx=(int)Math.Floor((u+.88)*width/1.76);
                        int sy=(int)Math.Floor((v+.88)*height/1.76);
                        int ink=sx>=0&&sx<width&&sy>=0&&sy<height?IconInk(icon,sx,sy):0;
                        tone=light-(light-28)*ink/255;
                    }
                }
                tones[i]=tone;min=Math.Min(tone,min);max=Math.Max(tone,max);
            }
            if(!touched)continue;
            BitConverter.GetBytes((ushort)Gold(max)).CopyTo(cup,pos+8);
            BitConverter.GetBytes((ushort)Gold(min)).CopyTo(cup,pos+10);
            Array.Clear(cup,pos+12,4);
            for(int i=0;i<16;i++){
                int step=((max-tones[i])*3+(max-min)/2)/Math.Max(1,max-min);
                int code=step==0?0:step==3?1:step+1;
                cup[pos+12+i/4]|=(byte)(code<<(2*(i%4)));
            }
        }
        return Compress(cup);
    }
    internal static void Create(string game,string stage){
        byte[] standard=Inflate(Path.Combine(game,AwardDir,"Racing.dxg"),65572);
        CheckData(ReadInt(standard,0)==256&&ReadInt(standard,4)==256&&ReadInt(standard,8)==201&&ReadInt(standard,12)==201,"Racing.dxg");
        Directory.CreateDirectory(Path.Combine(stage,AwardDir));
        for(int i=0;i<ModeNames.Length;i++){
            string icon=Path.Combine(@"GRAPHICS\GAME\MODEICON",ModeNames[i]+".dxg");
            string file=Path.Combine(stage,icon);
            byte[] cup=ModeCup(standard,File.Exists(file)?file:Path.Combine(game,icon));
            File.WriteAllBytes(Path.Combine(stage,AwardDir,"EXP311M"+i+".dxg"),cup);
        }
    }
}
