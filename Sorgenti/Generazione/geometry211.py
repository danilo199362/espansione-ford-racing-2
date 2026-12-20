"""Translate FR3's half-hull to the fixed FR2 sphere budget without changing mass or drag."""
from pathlib import Path
import re
import profiles27 as g, lights31 as l, patch271
from chassis29 import block

def build(three):
 path=Path('DATA/ASCII/CARS/BODYDATA.DAT')
 raw=path.read_bytes()
 text=raw.decode('latin1')
 cars=g.blocks(three,'CARDATA')
 bodies=g.blocks(three,'BODYDATA')
 for i,name in enumerate(g.names):
  source=bodies[g.field(cars[name],'CAR_BODY_TYPE')]
  points=[tuple(map(float,s.split()[1:])) for s in source.splitlines() if s.startswith(':COLLISION_SPHERE')]
  assert len(points) in (5,6)
  # A few cars have an extra centre bumper. Fold it into the front pair.
  shapes=points[-5:]
  p=l.pair(i)[1]
  _,mesh=l.load(p,88)
  xyz=[q for part in mesh[1] for c,v,t in part for q in l.xyz(v,c)]
  x,_,z=zip(*xyz)
  half=min(max(x),-min(x))
  hull=[]
  for j in (3,1,4,0):
   a,h,b,r=shapes[j]
   if j==0:b=max(q[2]+q[3] for q in points)-r
   b=max(min(z)+r,min(max(z)-r,b))
   a=min(abs(a),half-r)
   assert a>0 and h>0 and r>0
   hull.extend([(sign*a,h,b,r) for sign in (-1,1)])
  a,h,b,r=shapes[2]
  hull.append((0,h,b,min(half,r+abs(a))))
  key=f'X{i:02}'
  before=block(text,'BODYDATA',key)
  rows=iter(hull)
  def format_row(m):return ':COLLISION_SPHERE %.5f %.5f %.5f %.5f'%next(rows)
  after,count=re.subn(r'(?m)^:COLLISION_SPHERE[^\r\n]*',format_row,before)
  assert count==9 and text.count(before)==1
  text=text.replace(before,after)
 result=text.encode('latin1')
 assert patch271.counts(result)==patch271.counts(raw)==(1283,506)
 return {path:result}
