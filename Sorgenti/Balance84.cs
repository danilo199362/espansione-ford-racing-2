using System;
using System.IO;
using System.Text;
using System.Reflection;
using System.Text.RegularExpressions;
using System.Globalization;
internal static class Balance84 {
 internal static void Install(string path) {
  Encoding latin=Encoding.GetEncoding(28591);
  string input=latin.GetString(File.ReadAllBytes(path));
  int start=input.IndexOf("// XP27",StringComparison.Ordinal);
  if(start<0)throw new InvalidDataException("The FR3 engine data block is missing.");
  string added=input.Substring(start);
  using(var reader=new StreamReader(Assembly.GetExecutingAssembly().GetManifestResourceStream("balance"))){
   reader.ReadLine();
   for(int i=0;i<24;i++){
    string[] cols=reader.ReadLine().Split(',');
    string key="X"+i.ToString("00");
    if(cols.Length!=8||cols[0]!=key)throw new InvalidDataException(key);
    decimal before=decimal.Parse(cols[4],CultureInfo.InvariantCulture);
    decimal after=decimal.Parse(cols[5],CultureInfo.InvariantCulture);
    Match m=Regex.Match(added,@"(?ms)^:TYPE[ \t]+"+key+@"\s+(?:(?!^:TYPE\b).)*?^:TORQUE_MODIFIER[ \t]+([0-9.]+)");
    Group v=m.Groups[1];
    if(!m.Success||decimal.Parse(v.Value,CultureInfo.InvariantCulture)!=before||after<=0||after>before)
     throw new InvalidDataException("Unrecognized engine: "+key);
    if(before!=after)added=added.Remove(v.Index,v.Length).Insert(v.Index,cols[5]);
   }
   if(reader.ReadLine()!=null)throw new InvalidDataException("Unexpected extra engine profiles.");
  }
  File.WriteAllBytes(path,latin.GetBytes(input.Substring(0,start)+added));
 }
}
