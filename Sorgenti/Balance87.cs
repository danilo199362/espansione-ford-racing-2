using System;
using System.IO;
using System.Text;
using System.Reflection;
using System.Text.RegularExpressions;
using System.Globalization;
internal static class Balance87 {
 static decimal Number(string s) {
  return decimal.Parse(s,NumberStyles.AllowDecimalPoint,CultureInfo.InvariantCulture);
 }
 internal static string Set(string text,string section,string key,string field,string oldValue,string newValue) {
  int start=text.IndexOf("// XP27",StringComparison.Ordinal);
  if(start<0)throw new InvalidDataException("Missing XP27 data.");
  string head="^:"+section+@"[ \t]+"+key+@"[ \t]*\r?\n";
  string pattern=head+"(?:(?!^:"+section+@"\b).)*?^"+field+@"[ \t]+([0-9.]+)";
  Match m=new Regex(pattern,RegexOptions.Multiline|RegexOptions.Singleline).Match(text,start);
  Group v=m.Groups[1];
  if(!m.Success||Number(v.Value)!=Number(oldValue)||Number(newValue)<=0)
   throw new InvalidDataException("Unrecognized profile: "+key+" "+field);
  if(Number(oldValue)==Number(newValue))return text;
  return text.Remove(v.Index,v.Length).Insert(v.Index,newValue);
 }
 internal static void Install(string enginePath,string gearPath) {
  Encoding latin=Encoding.GetEncoding(28591);
  string engines=latin.GetString(File.ReadAllBytes(enginePath));
  string gears=latin.GetString(File.ReadAllBytes(gearPath));
  using(var reader=new StreamReader(Assembly.GetExecutingAssembly().GetManifestResourceStream("balance87"))){
   reader.ReadLine();
   for(int i=0;i<24;i++){
    string[] cols=reader.ReadLine().Split(',');
    string key="X"+i.ToString("00",CultureInfo.InvariantCulture);
    if(cols.Length!=8||cols[0]!=key||Number(cols[4])>Number(cols[3]))throw new InvalidDataException(key);
    string[] a=cols[5].Split('|'),b=cols[6].Split('|');
    if(a.Length!=b.Length||a.Length<3||a.Length>6)throw new InvalidDataException(key);
    engines=Set(engines,"TYPE",key,":TORQUE_MODIFIER",cols[3],cols[4]);
    for(int j=0;j<a.Length;j++){
     if(j>0&&Number(b[j-1])<=Number(b[j]))throw new InvalidDataException(key);
     gears=Set(gears,"CAR_TYPE",key,@"[ \t]*"+(j+1)+",",a[j],b[j]);
    }
   }
   if(reader.ReadLine()!=null)throw new InvalidDataException("Unexpected extra profiles.");
  }
  File.WriteAllBytes(enginePath,latin.GetBytes(engines));
  File.WriteAllBytes(gearPath,latin.GetBytes(gears));
 }
}
