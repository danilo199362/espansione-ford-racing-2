using System;
using System.IO;
using System.Text;
using System.Reflection;
using System.Globalization;

internal static class Balance287 {
 static decimal Read(string s) {
  return Decimal.Parse(s,NumberStyles.AllowDecimalPoint,CultureInfo.InvariantCulture);
 }
 static void Range(string key,string a,string b,decimal limit) {
  if(Read(a)<=0 || Read(b)<=0 || Math.Abs(Read(b)/Read(a)-1)>limit)
    throw new InvalidDataException("Invalid 2.8.7 profile for "+key);
 }
 internal static void Install(string dir) {
  var latin=Encoding.GetEncoding(28591);
  string engine=Path.Combine(dir,"ENGDATA.DAT"), box=Path.Combine(dir,"CARSET80.DAT"), body=Path.Combine(dir,"BODYDATA.DAT");
  string e=File.ReadAllText(engine,latin), g=File.ReadAllText(box,latin), b=File.ReadAllText(body,latin);
  var dll=Assembly.GetExecutingAssembly();
  using(var tune=new StreamReader(dll.GetManifestResourceStream("balance287")))
  using(var prior=new StreamReader(dll.GetManifestResourceStream("balance87"))) {
   tune.ReadLine();
   prior.ReadLine();
   for(int i=0;i<24;i++) {
    string[] row=tune.ReadLine().Split(','),old=prior.ReadLine().Split(',');
    string key="X"+i.ToString("00",CultureInfo.InvariantCulture);
    if(row.Length!=10 || row[0]!=key || row[1]!=old[1] || row[2]!=old[2] ||
       row[3]!=old[4] || row[5]!=old[6])throw new InvalidDataException(key);
    if(i<2)continue;
    Range(key,row[3],row[4],0.065m);
    e=Balance87.Set(e,"TYPE",key,":TORQUE_MODIFIER",row[3],row[4]);
    string[] before=row[5].Split('|'),after=row[6].Split('|');
    if(before.Length!=after.Length)throw new InvalidDataException(key);
    for(int j=0;j<after.Length;j++) {
     Range(key,before[j],after[j],0.096m);
     if(j>0 && Read(after[j])>=Read(after[j-1]))throw new InvalidDataException(key);
     g=Balance87.Set(g,"CAR_TYPE",key,@"[ \t]*"+(j+1)+",",before[j],after[j]);
    }
    b=Balance87.Set(b,"TYPE",key,":MODEL_CD_FACTOR",row[8],row[9]);
   }
   if(tune.ReadLine()!=null)throw new InvalidDataException("Unexpected profiles.");
  }
  File.WriteAllBytes(engine,latin.GetBytes(e));
  File.WriteAllBytes(box,latin.GetBytes(g));
  File.WriteAllBytes(body,latin.GetBytes(b));
 }
}
