using System;
using System.IO;
using System.Text;
using System.Drawing;
using System.Drawing.Drawing2D;

internal static partial class Cups311 {
    // UI artwork in the same 89 x 89 logical box as Staffetta.
    // Coordinates follow the car, hairpin and apex of the supplied reference.
    static byte[] Mode315(bool paletted) {
        byte[] raw=new byte[paletted?17440:16420];
        int[] header={128,128,89,89,1,1,1,1,16384};
        Buffer.BlockCopy(header,0,raw,0,paletted?32:36);
        if(paletted){
            for(int i=0;i<255;i++){
                for(int c=0;c<3;c++)raw[32+4*i+c]=(byte)i;
                raw[35+4*i]=255;
            }
            for(int i=1056;i<raw.Length;i++)raw[i]=255;
        }
        using(var b=new Bitmap(356,356)){
            using(var g=Graphics.FromImage(b))
            using(var stroke=new Pen(Color.Black,5))
            using(var bend=new Pen(Color.Black,16)){
                g.SmoothingMode=SmoothingMode.AntiAlias;
                g.ScaleTransform(2,2);
                var diamond=new[]{new Point(89,6),new Point(174,91),new Point(89,174),new Point(4,91)};
                g.FillPolygon(Brushes.White,diamond);g.DrawPolygon(stroke,diamond);
                g.DrawBezier(bend,132,54,94,80,141,137,90,137);
                g.DrawBezier(bend,90,137,57,137,49,114,56,86);
                g.FillPolygon(Brushes.Black,new[]{new Point(35,85),new Point(60,66),new Point(74,95)});
                g.FillEllipse(Brushes.Black,82,102,18,18);
                g.TranslateTransform(68,39);g.RotateTransform(14);
                g.FillRectangle(Brushes.White,-22,-32,44,64);
                g.DrawRectangle(stroke,-22,-32,44,64);
                g.FillRectangle(Brushes.Black,-20,-16,40,14);
                g.FillRectangle(Brushes.Black,-20,15,40,7);
                foreach(int i in new[]{-14,14}){
                    g.DrawLine(Pens.Black,i,-31,i,-16);g.DrawLine(Pens.Black,i,22,i,31);
                }
            }
            for(int y=0;y<89;y++)for(int x=0;x<89;x++){
                int a=0,light=0;
                for(int v=0;v<4;v++)for(int u=0;u<4;u++){
                    Color c=b.GetPixel(x*4+u,y*4+v);a+=c.A;light+=c.A*c.R;
                }
                if(a==0)continue;
                int level=light/a;
                if(paletted){
                    if(a>=2040)raw[1056+y*128+x]=(byte)Math.Min(254,level);
                }else{
                    int p=Block(128,x,y),i=(y%4)*4+x%4;
                    raw[p+i/2]|=(byte)(((a+136)/272)<<(4*(i%2)));
                    raw[p+8]=raw[p+9]=255;
                    int k=level<43?1:level<128?3:level<213?2:0;
                    raw[p+12+i/4]|=(byte)(k<<(2*(i%4)));
                }
            }
        }
        return Compress(raw);
    }
    internal static void Drift(string game,string stage){
        string icons=Path.Combine(stage,@"GRAPHICS\GAME\MODEICON");
        Directory.CreateDirectory(icons);
        File.WriteAllBytes(Path.Combine(icons,"DRIFT.DXG"),Mode315(false));
        File.WriteAllBytes(Path.Combine(icons,"DRIFT.PAG"),Mode315(true));
        Directory.CreateDirectory(Path.Combine(stage,"UI"));
        Encoding enc=Encoding.GetEncoding(28591);
        foreach(string rel in new[]{@"UI\CMODE.UI",@"UI\GRAPHICS.UI"}){
            string dest=Path.Combine(stage,rel);
            string s=enc.GetString(File.ReadAllBytes(File.Exists(dest)?dest:Path.Combine(game,rel)));
            if(!s.Contains(@"\MODEICON\DRIFT.PSD")){
                int index=s.IndexOf(@"\MODEICON\RELAY.PSD",StringComparison.Ordinal);
                CheckData(index>=0,rel);
                bool menu=rel.EndsWith("CMODE.UI");
                int a=menu?s.LastIndexOf("\t\t:TYPE UI_TYPE_BUTTON",index,StringComparison.Ordinal):s.LastIndexOf('\n',index)+1;
                int z=s.IndexOf('\n',menu?s.IndexOf(":WORD_WRAP 0",index,StringComparison.Ordinal):index)+1;
                CheckData(a>=0&&z>index,rel);
                string button=s.Substring(a,z-a).Replace("RELAY","DRIFT").Replace("0.560000","0.616250");
                s=s.Insert(z,(menu?"\r\n":"")+button);
                // Install the links dynamically only when entering single player.
                if(menu){
                    CheckData(button.Contains(":OBJECT_ID XDRIFT"),rel);
                    string link=":CONNECTION \"XRELAY\" \"BUTTON1\" \"none\" \"XOVERT\" \"XBOOST\"";
                    CheckData(s.Contains(link),rel);
                    s=s.Replace(link,link+"\r\n:CONNECTION \"XDRIFT\" \"BUTTON1\" \"none\" \"XRELAY\" \"XBOOST\"");
                }
            }
            File.WriteAllBytes(dest,enc.GetBytes(s));
        }
    }
}
