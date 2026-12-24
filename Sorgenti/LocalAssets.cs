using System.Linq;
using System;
using System.IO;
using System.IO.Compression;
using System.Diagnostics;
using System.Reflection;
using System.Text;
partial class Mesh {
 static string ExtractTools(string work){
  string tools=Path.Combine(work,"tools");
  Directory.CreateDirectory(tools);
  using(var zip=new ZipArchive(Assembly.GetExecutingAssembly().GetManifestResourceStream("generator"))){
   foreach(var entry in zip.Entries){
    if(entry.FullName!=Path.GetFileName(entry.FullName))throw new IOException("Invalid conversion tool name.");
    using(var input=entry.Open())
    using(var output=File.Open(Path.Combine(tools,entry.FullName),FileMode.CreateNew,FileAccess.Write))
     input.CopyTo(output);
   }
  }
  return tools;
 }
 // Fast upgrades use the same local FR2 inputs and generator as clean installs.
 internal static void UpdateDials(string game,string work){
  RunLocal(new[]{game,"",""},work,ExtractTools(work),"dials26.py");
 }
 static void ConvertLocally(string[] roots,string work,Action<string> log){
  string tools=ExtractTools(work),game=Path.Combine(work,"game");
  Directory.CreateDirectory(Path.Combine(game,"UI"));
  foreach(var item in new[]{"CMODE.UI","PCCON.UI"})
   File.Copy(Path.Combine(roots[0],"UI",item),Path.Combine(game,"UI",item));
  MenuPatch.Controls(game);
  PaintLocal(roots[1],roots[2],Path.Combine(work,"paint"));
  log("Generating cars, surfaces and track visibility data...");
  RunLocal(roots,work,tools,"generate.py");
 }
 internal static void Scenery285(string[] roots,string work,Action<string> log){
  log("Adjusting scenery in Colonial Run and Asuka Battle...");
  RunLocal(roots,work,Path.Combine(work,"tools"),"visibility285.py");
 }
 static void RunLocal(string[] roots,string work,string tools,string script){
  var psi=new ProcessStartInfo(Path.Combine(tools,"python.exe")){
   CreateNoWindow=true,UseShellExecute=false,WorkingDirectory=tools,
   RedirectStandardError=true,RedirectStandardOutput=true,
   Arguments="-I -B -X utf8 "+script
  };
  psi.EnvironmentVariables["FR2_INPUT"]=roots[0];
  psi.EnvironmentVariables["FR3_INPUT"]=roots[1];
  psi.EnvironmentVariables["FR2_WORK"]=work;
  psi.EnvironmentVariables["FR2_SEED"]=roots[2];
  psi.EnvironmentVariables["TMP"]=psi.EnvironmentVariables["TEMP"]=work;
  using(var proc=Process.Start(psi)){
   var stdout=proc.StandardOutput.ReadToEndAsync();
   string errors=proc.StandardError.ReadToEnd();
   proc.WaitForExit();stdout.Wait();
   if(proc.ExitCode!=0)
    throw new IOException("Conversion stopped. Check your FR2 and FR3 game files. "+errors.Substring(Math.Max(0,errors.Length-700)));
  }
 }
 internal static void Apply(string[] roots,string work,string dest,Action<string> log){
  string[] recipes;
  using(var reader=new StreamReader(Assembly.GetExecutingAssembly().GetManifestResourceStream("manifest")))
   recipes=reader.ReadToEnd().Split(new[]{'\n','\r'},StringSplitOptions.RemoveEmptyEntries);
  Check(recipes.Length==790);
  log("Checking local game files...");
  foreach(string entry in recipes){
   var row=entry.Split(';');
   string input=Hash(Input(roots,row[1]));
   if(input!=row[2] && !(row[0]==@"DATA\ASCII\CARS\CARSETUP.DAT" && input=="27C38010284BB3966AD5A0B2099D5F20CCD3AC6FF4B1017084BEFBD1B2FB0366"))
    throw new InvalidDataException("Incompatible input for "+row[0]+" ("+row[1]+")");
  }
  ConvertLocally(roots,work,log);
  int count=0;
  foreach(string entry in recipes){
   var row=entry.Split(';');
   string rel=row[0],expected=row[3];
   bool cars=rel==@"DATA\ASCII\CARS\CARSETUP.DAT";
   Check(cars||Package.Allowed(rel));
   if(++count%100==0)log("Verifying output  "+count+"   "+rel);
   byte[] output=Read(Resolve(new[]{Path.Combine(work,"game")},"0"+rel));
   if(cars){
    byte[] original=Input(roots,row[1]);
    if(Hash(original)=="27C38010284BB3966AD5A0B2099D5F20CCD3AC6FF4B1017084BEFBD1B2FB0366")
     expected="E0BAE1B7E6277DDBEE2554673341BD90E1B525C150288AE47732A9D31309B9B5";
    Check(original.Length==55218&&output.Take(54825).SequenceEqual(original.Take(54825)));
    rel=@"DATA\ASCII\CARS\CARSET80.DAT";
   }
   if(Hash(output)!=expected)throw new InvalidDataException("Unexpected output: "+rel);
   string path=Resolve(new[]{dest},"0"+MenuPaintPath(rel));
   Directory.CreateDirectory(Path.GetDirectoryName(path));
   switch(Path.GetExtension(rel).ToUpperInvariant()){
    case ".XBX":case ".DXT":case ".DXG":case ".PAG": Save(path,output);break;
    default:File.WriteAllBytes(path,output);break;
   }
   if(Hash(Read(path))!=expected)throw new IOException(rel);
  }
 }
}
