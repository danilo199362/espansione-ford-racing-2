"""python -B Verifica-alberi-288.py <FR2-2.8.7> <FR2-2.8.8>
Read-only geometry comparison. The camera test covers the horizontal field
of view near both markers. It does not simulate full rasterization.
"""
from pathlib import Path
import sys, os, struct, json, hashlib
if len(sys.argv)!=3 or not __debug__:
 raise SystemExit(__doc__)
game,updated=map(Path,sys.argv[1:])
gen=Path(__file__).resolve().parent/'Sorgenti/Generazione'
sys.path.insert(0,str(gen))
os.environ['SOURCE_FR3']='.'
before=json.loads((gen/'scenery285.json').read_text())
after=json.loads((gen/'trees288.json').read_text())
import visibility285 as vis, sectors34 as sec, trees288 as trees, england, collections, math
for tag in ['JAPCF','JAPCR']:
 old=game/'3ddata/tracks'/tag
 new=updated/'3ddata/tracks'/tag
 assert hashlib.sha256((old/'3dobjs.xbx').read_bytes()).hexdigest()==before[tag+'/3dobjs.xbx'][1]
 assert hashlib.sha256((new/'3dobjs.xbx').read_bytes()).hexdigest()==after[tag]
 for asset in ('3dobjdb.bin','3dobjsp.xbx','textures.dxt'):
  assert (old/asset).read_bytes()==(new/asset).read_bytes()
 db=(old/'3dobjdb.bin').read_bytes()
 tex=england.textures(old)
 points=collections.defaultdict(list)
 extra=0
 for a,b in zip(sec.parse(old),sec.parse(new),strict=True):
  desc,cells,c,j,k,flags,hdr,vs,n,st,idx=a
  newdesc=b[0]
  assert a[1:6]==b[1:6] and a[7:9]==b[7:9]
  if b[9]!=st:
   assert j in trees.models and tex[flags>>16] in trees.leaves
   assert b[9]==st+[(r[0],)+r for r in st]
   extra+=sum(len(s)-2 for s in st)
  else:assert b[6:]==a[6:]
  if j in trees.models:points[j].extend(struct.iter_unpack('<fff',vs[:12*n]))
 outside=[0,0]
 def bounds(d):
  return struct.unpack_from('<7f',d)
 def corners(d,x,z):
  import itertools
  a=bounds(d)
  return [(x+u,z+w) for u,w in itertools.product(a[1:3],a[5:7])]
 tests=clips=0
 for key,q,group,ids,limit in vis.scenery(db):
  j=ids[0]
  if j not in trees.models:continue
  x,y,z,yaw,pitch,roll=struct.unpack_from('<6f',db,q+8)
  cell=round(x/64)*64,round(z/64)*64
  world=[(x+math.cos(yaw)*u-math.sin(yaw)*w,y+h,z+math.sin(yaw)*u+math.cos(yaw)*w) for u,h,w in points[j]]
  for n,d in enumerate((desc,newdesc)):
   box=bounds(d[cells[cell]])
   for u,h,w in world:
    if any(not box[2*i+1]<=v1<=box[2*i+2] for i,v1 in enumerate((u-cell[0],h,w-cell[1]))):outside[n]+=1
  X,Z,direction=(-1688.256,463.632,-1) if j in trees.zones[0] else (-2414.344,207.089,1)
  oldbox,newbox=(corners(d[cells[cell]],*cell) for d in (desc,newdesc))
  if tag.endswith('R'):direction=-direction
  for offset in range(-90,91,3):
   for degrees in range(-30,31,5):
    ang=math.radians(degrees)
    dx,dz=math.sin(ang)*direction,math.cos(ang)*direction
    def inside(x,z):
     xx,zz=x-X,z-Z-offset
     return xx*dx+zz*dz>=abs(xx*dz-zz*dx)/.8391
    if not any(inside(u,w) for u,h,w in world):continue
    def rejected(box):
     return any(all((u-X)*dx+(w-Z-offset)*dz<side*((u-X)*dz-(w-Z-offset)*dx)/.8391 for u,w in box) for side in (-1,1))
    tests+=1
    clips+=rejected(oldbox)
    assert not rejected(newbox)
 assert outside[0]>0 and outside[1]==0 and extra>0
 print(tag,'outside cell bounds before/after',outside,'camera cases',tests,'old box rejected',clips,'new box rejected 0, reversed faces',extra)

