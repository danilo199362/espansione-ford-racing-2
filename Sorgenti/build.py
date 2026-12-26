from pathlib import Path as P
import re,struct,hashlib,sys,os,zipfile,tempfile,subprocess
root=P(__file__).resolve().parent
os.chdir(root)
sys.path.insert(0,str(root))

from layer import generate,src
if not __debug__: raise RuntimeError("Enable build checks")
api=src
def cc(src,out,*opts):
 subprocess.run([sys.executable,'-m','ziglang','cc','-target','x86-windows-gnu','-O2','-mstackrealign','-shared','-s','-I',str(out.parent),'-I',str(api),src,'-o',str(out),*opts],check=True)
with tempfile.TemporaryDirectory() as t:
 d=P(t)
 from compile311 import build311
 build311(d)
 generate(d)
 # Test only. The installer does not ship either test DLL.
 cc(str(src/'lan25.c'),d/'lan.dll')
 cc(str(src/'lan25.c'),d/'testlan.dll','-DLAB25')
 for test in ('test397','test392','test315','test77','test83','test91','testModels91','testRelay97','testPaint98','testPaint293','testRotation296','testRecovery986','testFlames987','testRelay988','testIndigo989','testExhaust299','testExhaust2991','testLights295','testCycles982','testRetire100','testPacific141','testVisual200','testDials26','testClassic262','testPanel2992','testMustang2993','testGuide2994','test300','test301','test302','test303','test304','test305','test307','test308','testSnow28','testTerrain284'):
  path=d/(test+'.exe')
  subprocess.run([sys.executable,'-m','ziglang','cc','-target','x86-windows-gnu','-O2','-mstackrealign','-I',str(d),'-I',str(src),test+'.c','-Wl,--image-base,0x10000000','-luser32','-o',path],check=True)
  subprocess.run([path],check=True,cwd=d if test in ("testVisual200","test392","test397") else root)
 cc('events.c',d/'module.dll','-luser32')
 from archive import package
 package(d/'generator.zip')
 resources=['/resource:'+str(d/(x+'.dll'))+','+x for x in ['module']]
 resources.append('/resource:'+str(d/'collection.asi')+',collection')
 dest=root.parent/'DLL/plugins/FR2Collection311.asi'
 dest.parent.mkdir(parents=True,exist_ok=True)
 dest.write_bytes((d/'collection.asi').read_bytes())
 resources.append('/resource:'+str(d/'directions.asi')+',directions')
 (dest.parent/'FR2Directions314.asi').write_bytes((d/'directions.asi').read_bytes())
 resources.extend(['/r:System.IO.Compression.dll','/resource:'+str(d/'generator.zip')+',generator','/resource:manifest.txt,manifest','/resource:balance84.csv,balance','/resource:balance87.csv,balance87','/resource:balance287.csv,balance287'])
 for key,rel in [('module','FR2Mod/FR2X82.dll')]:
  dest=root.parent/'DLL'/rel
  dest.parent.mkdir(parents=True,exist_ok=True)
  dest.write_bytes((d/(key+'.dll')).read_bytes())
 out=root.parent/'Installa-FR2-Espansione-DLL-3.1.98.exe'
 subprocess.run([P(os.environ['WINDIR'])/'Microsoft.NET/Framework64/v4.0.30319/csc.exe','/nologo','/target:winexe','/optimize+','/platform:x64','/define:EXPANSION','/main:Package',*resources,'/out:'+str(out),*sorted(root.glob('*.cs'),key=lambda f:f.name.lower())],check=True)
 from release_meta import finalize
 finalize(out)
 print(out,hashlib.sha256(out.read_bytes()).hexdigest())


