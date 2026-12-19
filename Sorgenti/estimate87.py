import sys,statistics
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parent))
import balance87 as v
stock,imports=v.load(*sys.argv[1:])
def envelope(p,s):
 def at(rpm):
  for (x,y),(xx,yy) in zip(p.curve,p.curve[1:]):
   if rpm<=xx:return y+(yy-y)*(rpm-x)/(xx-x)
  raise ValueError(p.name)
 return max((at(max(p.curve[0][0],p.rpm*s/r))*p.torque*p.final*g/p.mass/p.radius for r,g in zip(p.speeds(),p.gears) if s<=r),default=0)
# Ideal gears, no drag, tyre slip, traction limit or shifts. Relative indices only.
print('id,old30_100,old100_160,old160_215,new30_100,new100_160,new160_215')
for p in imports[2:]:
 q=v.tune(p,stock)
 members=[s for s in stock if s.group==p.group]
 speeds=range(30,211,5)
 def times(c):return [5/3.6/envelope(c,s) for s in speeds]
 def stats(c):
  a=times(c);return [sum(a[:14]),sum(a[14:26]),sum(a[26:])]
 ref=[stats(s) for s in members]
 mid=[statistics.median(c) for c in zip(*ref)]
 def ratios(p):return [round(100*y/x) for x,y in zip(mid,stats(p))]
 assert all(y>=min(x) for x,y in zip(zip(*ref),stats(q))),p.name
 print(p.name,*ratios(p),*ratios(q),sep=',')
