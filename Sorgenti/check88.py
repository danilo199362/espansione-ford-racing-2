"""Verify the installed FR3 engine loops, including sound sharing by model."""
from pathlib import Path
import sys,struct,io,wave,re,hashlib
sys.path.insert(0,str(Path(__file__).resolve().parent))
from balance84 import table,models,field

def sound(b):
 with wave.open(io.BytesIO(b),'rb') as w:
  return w.getparams()[:4],hashlib.sha256(w.readframes(w.getnframes())).digest()

def verify(fr2,fr3):
 profiles=(fr2/'FR2Mod/Engines88.dat').read_bytes()
 assert len(profiles)==4+24*296 and profiles[:4]==b'FR88'
 cars=table(fr3/'DATA/ASCII/CARS','CARDATA')
 settings=(fr3/'DATA/ASCII/ENGSND.DAT').read_text('latin1')
 names=('MODELT','MODELA','ENGINE3','ENGINE9')
 report=[]
 for i,model in enumerate(models):
  audio=field(cars[model],'CAR_SOUND_TYPE')
  section=next(s for s in re.split(r'(?m)^:NAME\s+',settings) if s.split()[0]==audio)
  source=field(section,'BANK')
  bank,pitch=struct.unpack_from('<If',profiles,4+i*296)
  assert abs(float(field(section,'ENGINE_PITCH_MODIFIER'))-pitch)<1e-5
  assert bank==(26+names.index(source) if source in names else int(source[6:])-1)
  path=('car%d_snd.spc'%(bank+1)) if bank<8 else ('x88_%d.spc'%(bank-26))
  spc2=(fr2/'SOUNDS'/path).read_bytes()
  spc3=(fr3/'SND'/(source+'.SPC')).read_bytes()
  assert struct.unpack_from('<4I',spc2)==(76,5,len(spc2)-76,0x3fb24489)
  for j,layer in enumerate(['TICKOVER','LOW_UNLOADED','LOW_LOADED','HIGH_UNLOADED','HIGH_LOADED']):
   slot=next(k for k in range(5) if spc3[4+k*76:36+k*76].split(b'\0')[0].decode()=='ENGINE_SAMPLE_TYPE_'+layer)
   a,n=struct.unpack_from('<II',spc3,72+slot*76)
   b,m,flags=struct.unpack_from('<III',spc2,16+j*12)
   assert flags==5 and sound(spc2[76+b:76+b+m])==sound(spc3[384+a:384+a+n]),(model,layer)
   clip=section.split('ENGINE_SAMPLE_TYPE_'+layer)[1].split(':SOUND_INFO')[0]
   expected=[float(field(clip,k)) for k in ['START_RPM','RPM_TO_HZ','SOUND_SAMPLE_MAX_VOLUME']]
   expected+=list(map(float,clip.split(':SOUND_SAMPLE_EDIT_POINTS')[1].split()[:4]))
   actual=struct.unpack_from('<7f',profiles,12+i*296+28*(4-j))
   assert all(abs(x-y)<.001 for x,y in zip(actual,expected)),model
  report.append((model,audio,source,path))
 print('OK 24 models, 120 PCM loops and layer parameters,',len(set(r[2] for r in report)),'banks')
 return report
if __name__=='__main__':verify(*map(Path,sys.argv[1:]))
