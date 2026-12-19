using System;
using System.IO;
using System.Reflection;
using System.Text;
using System.Text.RegularExpressions;
using System.Globalization;
static class MenuPatch {
 public static void Controls(string root){
  string file=Path.Combine(root,"UI","CMODE.UI");
  string ui=File.ReadAllText(file,Encoding.ASCII);
  int position=ui.IndexOf("\t:READ_SCRIPT_FILE UI\\FORDBAR.UI",StringComparison.Ordinal);
  int rowBegin=ui.LastIndexOf("\t\t:TYPE UI_TYPE_BUTTON",ui.IndexOf(":OBJECT_ID BUTTON1",StringComparison.Ordinal),StringComparison.Ordinal);
  string button=ui.Substring(rowBegin,ui.IndexOf(":WORD_WRAP 0",rowBegin,StringComparison.Ordinal)+12-rowBegin)
   .Replace("BUTTON1","TURBOMP").Replace("0.062500 0.240000","0.300000 0.755000")
   .Replace("0.105000 0.145000","0.400000 0.080000").Replace(":DRAWABLE 0",":DRAWABLE 1")
   .Replace(":COLOUR 216 234 242 255",":COLOUR 0 0 0 100").Replace(":HIGHLIGHTED_COLOUR 255 249 135 255",":HIGHLIGHTED_COLOUR 0 0 0 155")
   .Replace(@":TEXTURE_ENUM GRAPHICS\GAME\MODEICON\RACING.PSD","//:TEXTURE_ENUM none")
   .Replace(":STRETCH_GRAPHIC 1",":STRETCH_GRAPHIC 0");
  ui=ui.Insert(position,button+"\r\n\r\n").Replace("0.700000 0.270000","0.700000 0.195000");
  ui=Regex.Replace(ui,@"(?m)^:CONNECTION ""(BUTTON[1-8])"" ""none"" ""none""",":CONNECTION \"$1\" \"none\" \"TURBOMP\"");
  ui+="\r\n:CONNECTION \"TURBOMP\" \"BUTTON1\" \"none\" \"none\" \"none\"\r\n";
  File.WriteAllText(file,ui,Encoding.ASCII);
  foreach(bool key in new[]{true}){
   string path=Path.Combine(root,"UI",key?"PCCON.UI":"R18H.UI");
   string t=File.ReadAllText(path,Encoding.ASCII);
   string id=key?"TURBOX":"EXMODE";
   int start=t.LastIndexOf("\t:TYPE UI_TYPE_BUTTON",StringComparison.Ordinal);
   int end=t.IndexOf(":WORD_WRAP 0",start,StringComparison.Ordinal)+12;
   string row=t.Substring(start,end-start);
   if(!row.Contains(key?"GEARDOWN":"RACE"))throw new IOException(path);
   row=Regex.Replace(row,@"(?m):TEXT TXT_\w+","//:TEXT 0").Replace(key?"GEARDOWN":"RACE",id)
    .Replace("0.680000","0.740000").Replace("0.710000","0.605000")
    .Replace(":SIZE 0.500000",":SIZE 1.000000").Replace(":TEXT_JUSTIFY 2",":TEXT_JUSTIFY 0")
    .Replace(":HIGHLIGHTED_FONT 4",":HIGHLIGHTED_FONT 3");
   if(key){
    row=row.Replace(":SIZE 1.000000",":SIZE 0.500000").Replace(":TEXT_JUSTIFY 0",":TEXT_JUSTIFY 2").Replace("//:TEXT 0",":TEXT TXT_OPTIONS_CONTROLS_INPUT_GEAR_DOWN");
    int a=t.LastIndexOf("\t:TYPE UI_TYPE_AREA",StringComparison.Ordinal);
    row+="\r\n\r\n"+t.Substring(a,t.IndexOf(":WORD_WRAP 0",a,StringComparison.Ordinal)+12-a).Replace("GEARDOWNVALUE","TURBOVALUE").Replace("0.680000","0.740000");

    t=t.Replace("\"ACCELERATE\" \"GEARDOWN\" \"BRAKE\"","\"ACCELERATE\" \"TURBOX\" \"BRAKE\"")
       .Replace("\"GEARDOWN\" \"GEARUP\" \"ACCELERATE\"","\"GEARDOWN\" \"GEARUP\" \"TURBOX\"");
   }else{
    t=t.Replace("\"DIR18\" \"DIFF\" \"RACE\"","\"DIR18\" \"DIFF\" \"EXMODE\"").Replace("\"RACE\" \"DIR18\"","\"RACE\" \"EXMODE\"");
    t=Regex.Replace(t,@"(:POSITION_(?:START|END)\s+\S+\s+)(0\.\d+)",m=>{
     double y=double.Parse(m.Groups[2].Value,CultureInfo.InvariantCulture);
     double[] old={.25,.34,.43,.52,.605};
     for(int i=0;i<5;i++)if(y>=old[i]&&y-old[i]<.02)return m.Groups[1].Value+(.22+i*.075+(y-old[i])).ToString("F6",CultureInfo.InvariantCulture);
     return m.Value;
    });
   }
   t=t.Insert(t.IndexOf("\t:READ_SCRIPT_FILE UI\\FORDBAR.UI",StringComparison.Ordinal),row+"\r\n\r\n");
   t+="\r\n:CONNECTION \""+id+"\" "+(key?"\"GEARDOWN\" \"ACCELERATE\"":"\"DIR18\" \"RACE\"")+" \"none\" \"none\"\r\n";
   if(Regex.Matches(t,"\""+id+"\"").Count!=3)throw new IOException(path);
   File.WriteAllText(path,t,Encoding.ASCII);
  }
 }
}
