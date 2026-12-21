"""Check rear visibility on both detailed body shells, using local data.
python -B Verifica-fanali-295.py "<expanded FR2>" "<FR3>"
"""
import os,sys
from pathlib import Path
src=Path(__file__).resolve().parent/'Sorgenti'
sys.path.insert(0,str(src))
sys.path.insert(0,str(src/'Generazione'))
os.environ['SOURCE_FR3']=sys.argv[2]
game=Path(sys.argv[1])
import lights31 as l
import lenses295
from lenses295 import depth,triangles,struct,re
lenses295.l=l
def get(path):return path.read_text(encoding="utf-8-sig")
assert lenses295.calculate(game)==get(src/'positions64.h')
def project(p,dx,dy):
 x,y,z=p
 return x+z*dx,y+z*dy,z
counts=[0,0];failures=[]
for i in range(24):
 d=game/l.pair(i)[0]
 _,mesh=l.load(d,76)
 row=next(s for s in get(src/'positions64.h').splitlines() if s.startswith('{"X%02d"'%i))
 pts=[tuple(map(float,p)) for p in re.findall(r'{([-\d.]+)f,([-\d.]+)f,([-\d.]+)f}',row.split('}},',1)[1])]
 for level,(a,_,_) in enumerate(list(l.tree(d))[:2]):
  root=struct.unpack_from('<I',l.db(d),a-32)[0]
  shell=list(triangles(mesh[root],(0,0,0)))
  for dx,dy in [(0,0),(0,.2),(-.12,.25),(.12,.25),(0,.37)]:
   tris=[tuple(project(p,dx,dy) for p in tri) for tri in shell]
   for j,pt in enumerate(pts):
    x,y,z=project(pt,dx,dy)
    face=min(depth(tris,x,y),default=100.)
    counts[0]+=1
    if face>z:counts[1]+=1
    else:failures.append((i,level,j,dx,dy,round(z-face,3)))
if failures or counts[0]!=910:raise SystemExit((counts,failures))
print("OK: 91 rear lights, 5 viewing directions, 2 levels of detail, 910 clear rays")
