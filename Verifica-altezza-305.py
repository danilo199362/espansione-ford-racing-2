# Run with python -B Verifica-altezza-305.py <expanded FR2 folder>.
# Recompute the rolling support radii of the two active detail levels.
import sys,os,math,statistics
from pathlib import Path
src=Path(__file__).resolve().parent/'Sorgenti'
sys.path.insert(0,str(src/'Generazione'))
game=Path(sys.argv[1])
os.environ['SOURCE_FR3']=str(game)
import lights31 as l,rims2982 as rims
def metric(nodes,m,state):
 out=[]
 for k in ('hub','wheel',state):
  if k not in nodes:continue
  j,(x,y,z)=nodes[k]
  if j:out.extend((b+y,c+z) for batches in m[j] for desc,verts,t in batches for a,b,c in l.xyz(verts,desc))
 if not out:return None
 # A single isolated vertex outside the tread (X06 rear right, LOD1)
 # must not change the rolling radius of the entire axle.
 radii=sorted(math.hypot(*p) for p in out)
 if len(radii)>8 and radii[-1]>1.20*radii[-2]:
  out=[p for p in out if math.hypot(*p)<=radii[-2]]
 radius=max(math.hypot(*p) for p in out)
 profile=[max(b*math.sin(math.radians(i))-a*math.cos(math.radians(i)) for a,b in out) for i in range(0,360,3)]
 return radius,profile[0],min(profile),statistics.mean(profile)
def gather(p,fmt):
 trees=list(l.tree(p))
 m=l.load(p,fmt)[1]
 for level,group in enumerate(rims.wheel_nodes(p)):
  if level>=len(trees):continue
  for side,nodes in group.items():
   y=trees[level][2]['HUB_'+side][1][1]
   for state in ('WHEEL_STATIC','WHEEL_MOVING'):
    q=metric(nodes,m,state)
    if q:yield level,side,state,y,q

def measure():
 for i in range(24):
  wheels=list(gather(game/l.pair(i)[0],76))
  radii=[]
  for key in ('FRONT_LEFT','FRONT_RIGHT','BACK_LEFT','BACK_RIGHT'):
   used=[row for row in wheels if row[1]==key and row[0]<2]
   assert len(used)==4
   radius=statistics.mean(q[3] for _,_,_,_,q in used)
   assert .22<radius<.55
   radii.append(radius)
  yield ' {'+', '.join('%.7ff'%r for r in radii)+'}, // X%02d'%i
def standing():
 for i in range(24):
  wheels=list(gather(game/l.pair(i)[0],76))
  levels=[]
  for level in range(2):
   values=[]
   for key in ('FRONT_LEFT','FRONT_RIGHT','BACK_LEFT','BACK_RIGHT'):
    radius,=[q[1] for lev,side,state,y,q in wheels if lev==level and side==key and state=='WHEEL_STATIC']
    assert .22<radius<.55
    values.append('%.7ff'%radius)
   levels.append('{'+', '.join(values)+'}')
  yield ' {'+', '.join(levels)+'}, // X%02d'%i
if __name__=='__main__':
 assert list(standing())==(src/'standing308.inc').read_text(encoding="utf-8-sig").splitlines()
 lines=list(measure())
 assert lines==(src/'rolling305.inc').read_text(encoding="utf-8-sig").splitlines()
 print("OK 24 models, four wheels, standing and moving, two driving detail levels")
