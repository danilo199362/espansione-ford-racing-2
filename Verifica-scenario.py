"""Read-only comparison: python -B Verifica-scenario.py <FR2-2.8.4> <FR2-2.8.6>.
Estimate horizontal distance rejection only. This is not a GPU or LAN test.
"""
import math, os, re, sys, struct, hashlib, json
from pathlib import Path
if len(sys.argv)!=3 or not __debug__:
 raise SystemExit(__doc__)
old,new=map(Path,sys.argv[1:])
gen=Path(__file__).resolve().parent/'Sorgenti/Generazione'
sys.path.insert(0,str(gen))
os.environ['SOURCE_FR3']='.'
import visibility285 as vis, sectors34 as sec, england
fingerprints=json.loads((gen/'scenery285.json').read_text())
for rel,pair in fingerprints.items():
 for root,h in zip((old,new),pair):
  assert hashlib.sha256((root/'3ddata/tracks'/rel).read_bytes()).hexdigest()==h,rel
def rotation(x,y,z,a,p,r):
 assert not p and not r
 c,s=struct.unpack('<2f',struct.pack('<2f',math.cos(a),math.sin(a)))
 return (c,0,s,0,0,1,0,0,-s,0,c,0,x,y,z,1)
def sample(db,head):
 out={}
 for k,q,flag,ids,limit in vis.scenery(db):
  pos=struct.unpack_from('<6f',db,q+8)
  radius=max(struct.unpack_from('<f',head,4+76*i)[0] for i in ids if i)
  out[q]=(k,flag,ids,pos,radius,struct.unpack_from('<f',db,limit)[0])
 return out
def camera(tag):
 b=(new/'data/ascii/tracks'/(tag+'.dat')).read_text('latin1')
 raw=b.split(':TRACK_TOOL_RACING_LINE_POINTS_START')[1].split(':TRACK_TOOL_RACING_LINE_POINTS_END')[0]
 pts=[row for row in raw.splitlines() if row.strip() and not row.startswith('//')]
 count=int(re.search(r':TRACK_TOOL_NUM_RACING_LINE_POINTS\s+(\d+)',b)[1])
 for i in range(count):
  x,_,z=map(float,pts[i*6].split())
  a,_,c=map(float,pts[((i+1)%count)*6].split())
  length=math.hypot(a-x,c-z)
  if length>0:yield x,z,(a-x)/length,(c-z)/length
def verify(tag):
 before=old/'3ddata/tracks'/tag
 after=new/'3ddata/tracks'/tag
 aftermesh=after
 assert (before/'textures.dxt').read_bytes()==(after/'textures.dxt').read_bytes()
 if tag not in ('ENGAF','ENGAR','ENGBF','ENGBR','ENGCF','ENGCR','JAPCF','JAPCR'):
  for name in ('3dobjs.xbx','3dobjsp.xbx'):assert (before/name).read_bytes()==(after/name).read_bytes()
 db,db2=[(p/'3dobjdb.bin').read_bytes() for p in (before,after)]
 head,head2=[england.w.raw(p/'3dobjs.xbx') for p in (before,aftermesh)]
 a,b=sample(db,head),sample(db2,head2)
 extras=b.keys()-a.keys()
 assert a.keys()<=b.keys() and len(extras)==(2 if tag in ('JAPAF','JAPAR') else 0)
 for q in extras:
  assert b[q][1]==65535 and b[q][-1]==760
 moved={}
 for q in a:
  k,flag,ids,pos,rad,far=a[q]
  assert a[q][:3]==b[q][:3] and far<=b[q][-1]
  pos2=b[q][3]
  if pos!=pos2:
   assert flag==65532 and ids==(ids[0],0) and pos[3:]==pos2[3:]
   moved[ids[0]]=(rotation(*pos),rotation(*pos2))
 vertices=0;worst=0
 if moved:
  for left,right in zip(sec.parse(before),sec.parse(aftermesh),strict=True):
   j=left[3]
   assert left[3:7]==right[3:7] and left[8:]==right[8:]
   if j not in moved:
    assert left[7]==right[7]
    continue
   n=left[8]
   assert left[7][12*n:]==right[7][12*n:]
   for i in range(n):
    w=[england.world(rot,struct.unpack_from('<3f',batch[7],i*12)) for rot,batch in zip(moved[j],(left,right))]
    worst=max(worst,math.dist(*w));vertices+=1
  assert worst<.0005
 # Horizontal visibility envelope. Ignore height, occluders and weather.
 # Check both headings as reverse races may load the forward database.
 cams=list(camera(tag))
 results=[]
 for direction in (1,-1):
  counts=[0,0];peak=[0,0];near=[0,0]
  for x,z,dx,dz in cams:
   for idx,items in enumerate((a,b)):
    visible=0
    for k,fl,ids,pos,r,far in items.values():
     X,Z=pos[0]-x,pos[2]-z
     dot=direction*(X*dx+Z*dz)
     if dot<-r or abs(X*dz-Z*dx)>.8391*dot+1.306*r:continue
     dist=math.hypot(X,Z)
     if dist>far:
      if dist-r<350:near[idx]+=1
      continue
     visible+=1
    counts[idx]+=visible;peak[idx]=max(peak[idx],visible)
  assert near[1]==0 and counts[1]>counts[0]
  results.append((peak,near))
 print(tag,'views',len(cams)*2,'objects',len(a),'groups',len(moved),'vertices',vertices,'max error',round(worst,7),'[peak,near exclusions]',results,flush=True)
 return len(cams)*2,len(a),len(moved),vertices
print('Totals',list(map(sum,zip(*(verify(tag) for tag in vis.ROUTES)))))

