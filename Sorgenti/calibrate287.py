"""Reproduce the 2.8.7 calibration with expanded FR2 (2.8.6 or .7) and standard FR3.
python -B calibrate287.py FR2 FR3 [--write]
Default checks the embedded tables and the local installation without changing them.
"""
from pathlib import Path
from dataclasses import replace
import re
src=Path(__file__).resolve().parent
def read(p):return p.read_text('latin1')
import sys,statistics,math,csv
sys.path.insert(0,str(src))
import balance87 as b
from balance84 import table,resolve,field,models
g,f=map(Path,sys.argv[1:3])
a2=g/'DATA/ASCII/CARS'
a3=f/'DATA/ASCII/CARS'

def profiles(path,imported=False):
 cars=table(a3 if imported else path,'CARDATA')
 eng=table(path,'ENGDATA')
 bodies=table(path,'BODYDATA')
 tyres=table(path,'TYREDATA')
 setup=table(path,'CARSET80' if imported else 'CARSETUP')
 mph=[float(x[:-1]) for x in read(src/'speed27.inc').strip().strip(',').split(',')]
 out={}
 for i,name in enumerate(models if (path==a3 or imported) else cars):
  car=cars[name]
  group=field(car,'CAR_GROUP_TYPE')
  if group=='STOCK':continue
  def key(part):
   if imported:return ('Y' if part=='BACK_TYRE' else 'X')+f'{i:02}'
   return field(car,'CAR_'+part+'_TYPE')
  def last(db,k,f):
   rec=db[k]
   while not re.search(r'(?m)^:'+f+r'\b',rec):rec=db[field(rec,'INHERIT_TYPE')]
   return rec
  body=last(bodies,key('BODY'),'MASS')
  st=last(setup,key('SETUP'),'GEARING_ARRAY')
  mass=sum(float(x) for x in re.findall(r'(?m)^:MASS\s+\w+,?\s+([0-9.]+)',body+'\n'+st))
  e=resolve(eng,key('ENGINE'))
  tyre=resolve(tyres,key('BACK_TYRE'))
  radius=float(field(tyre,'RADIUS'))
  rpm=float(field(e,'MAX_RPM'))
  torque=float(field(e,'TORQUE_MODIFIER'))
  curve=[(float(x),float(y)) for x,y in re.findall(r'(?m)^\s*(\d+\.?\d*)\s+([0-9.]+)',e.split(':TORQUE_ARRAY')[-1])]
  gears=[float(v) for v in re.findall(r'(?m)^\s*[0-9],\s*([0-9.]+)',st.split(':GEARING_ARRAY')[-1])]
  assert mass>300 and radius>.1 and 4<=len(gears)<=7 and len(curve)>1,(name,mass,radius,gears,curve)
  out[name]=b.Profile(name,group,mass,radius,rpm,curve,torque,gears[0],gears[1:],mph[i] if imported else float(field(car,'CAR_APPROXIMATE_TOP_SPEED')))
  out[name].drag=float(field(body,'MODEL_CD_FACTOR'))/mass
 return out
native=profiles(a2);orig=profiles(a3);current=profiles(a2,True)
def stats(p):
 u=p.metrics()
 return [math.sqrt(u[0]*u[1]),p.speeds()[-1],p.mph*1.609344,*u]
def peers(group):
 return [p for p in native.values() if p.group==group]
def median(ps):
 return [statistics.median(c) for c in zip(*(stats(p) for p in ps))]

from statistics import median as med
from bisect import bisect_left
def clamp(x,a,b):return max(a,min(b,x))
def rating(car,key):
 return float(re.search('(?m)^:CAR_PERFORMANCE\\s+'+key+r'\s+([0-9.]+)',car)[1])
def percentile(x,xs):
 # Midrank with ties + relative magnitude, centred on the group.
 a,b=min(xs),max(xs)
 if a==b:return 0.
 return .6*(sum((x>v)-(x<v) for v in xs)/(len(xs)-1))+.4*((x-a)*2/(b-a)-1)
def force(p,v,gear):
 r=p.gears[gear]*p.final/p.radius
 rpm=max(.27*p.rpm,min(p.rpm,v*r/(math.pi*.12)))
 j=max(1,bisect_left(p.curve,(rpm,0)))
 (x,y),(xx,yy)=p.curve[j-1:j+1]
 return (y+(yy-y)*(rpm-x)/(xx-x))*p.torque*r/p.mass
def trial(p,drag,grip=9.0,step=2):
 # Flat road, km/h, full throttle, no boost, compare like with like.
 # Shift at 95%, 0.20 s interruption. Upper limit is the wheel speed
 # at redline, not the CAR_APPROXIMATE_TOP_SPEED field.
 limits=p.speeds()
 k=0
 t=0
 times=[]
 for start in range(0,math.ceil(limits[-1]),step):
  v=start
  end=min(start+step,limits[-1])
  while v<end:
   while k+1<len(limits) and v>=limits[k]*.95:
    k+=1
    t+=.2
   right=min(end,limits[k]*.95) if k+1<len(limits) else end
   mid=(v+right)/2
   a=min(grip,.9*force(p,mid,k))-.13-drag*(mid/3.6)**2
   if a<=0:return times,v
   t+=(right-v)/3.6/a
   v=right
  times.append(t)
 return times,limits[-1]
def interval(p,d,tgt,grip=9.,step=2):
 times,v=trial(p,d,grip,step)
 def at(k):return times[k//step-1] if len(times)>=k//step else 999.
 return [at(100),at(160)-at(100),at(tgt),v]
def signature(p):
 car=table3[p.name]
 power=rating(car,'BHP')/rating(car,'WEIGHT_IN_KILOS')
 return [stats(p)[0],p.metrics()[2],p.power(),rating(car,'ACCELERATION'),power,
         p.mph,p.speeds()[-1],rating(car,'SPEED'),(p.power()/p.drag)**(1/3),
         1/interval(p,0,100,100)[0]]
table3=table(a3,'CARDATA')
base=list(csv.DictReader((src/'balance87.csv').open()))
def adjusted(p,row):
 q=replace(p,torque=float(row['torque']),gears=list(map(float,row['gears'].split('|'))),mph=float(row['mph']))
 q.drag=float(row['drag286'])/p.mass
 return q
for r,cd in zip(base,[7.65,7,7.33,10.75,10.4,10.7,8,6.6,9,8.55,8.95,9.4,8.7,7.89,8.45,10.25,10.15,9.4,10.25,10,23.8,11.85,11,10.2]):
 r['drag286']=cd
prior={r['model']:adjusted(current[r['model']],r) for r in base}
def limits(rows):
 return [(min(x),med(x),max(x)) for x in zip(*rows)]
def context(group):
 pool=peers(group)
 ref=median(pool)
 target=2*round(.83*ref[2]/2)
 # Class-specific road load at the median reference speed. Run
 # both with equal drag per kg and scaled by each car's CD/mass.
 avgcd=med(p.drag for p in pool)
 drag=(.9*ref[-1]/(ref[2]/3.6)-.13)/(ref[2]/3.6)**2
 def test(p):
  return stats(p)+interval(p,drag,target)+interval(p,drag*p.drag/avgcd,target)+interval(p,0,target,100)[:3]
 bounds=limits([test(p) for p in pool])
 cars={k:signature(p) for k,p in orig.items() if p.group==group}
 scores={}
 for k,s in cars.items():
  x=[percentile(v,[a[i] for a in cars.values()]) for i,v in enumerate(s)]
  launch=.44*x[0]+.22*x[3]+.16*x[9]+.10*x[1]+.08*x[4]
  mid=.40*x[1]+.42*x[2]+.18*x[4]
  high=.50*x[5]+.15*x[7]+.15*x[6]+.10*x[2]+.10*x[8]
  scores[k]=(launch,mid,high)
 return bounds,test,scores,target,drag,avgcd
groups={group:context(group) for group in sorted({p.group for p in list(orig.values())[2:]})}

def tune(p):
 bounds,test,scores,tgt,d,cd=groups[p.group]
 a,m,h=scores[p.name]
 low=(.081 if p.group=='OFFROAD' else .063)*a
 top=.5+.36*h
 def speed(i):
  lo,mid,hi=bounds[i]
  return lo+top*(hi-lo)
 speedref=round((.82*speed(2)+.18*stats(p)[2])/1.609344,3)
 last=round(p.gears[-1]*p.speeds()[-1]/speed(1),8)
 first,second,third,power=p.metrics()
 def aim(i,base,change):
  lo,mid,hi=bounds[i]
  return clamp(mid*(1+change)*.79+.21*base,lo*1.003,hi*.997)
 goal=[aim(3,first,low),aim(4,second,low*.82+m*.01),aim(5,third,.042*m),
       aim(6,power,.022*m+.013*h)]
 cdlo,cdhi=min(x.drag for x in peers(p.group)),max(x.drag for x in peers(p.group))
 # Penalize large drag corrections. Stay within native CD per kg.
 candidates=[]
 for delta in range(-16,17):
  torque=round(p.torque*(1+delta*.004),6)
  scale=torque/p.torque
  if not bounds[6][0]<power*scale<bounds[6][2]:continue
  for shift in range(-4,5):
   ratios=[goal[i]/x*(1+shift*.006)/scale for i,x in enumerate((first,second,third))]
   ratios+=[1+(ratios[2]-1)*(len(p.gears)-i-1)/(len(p.gears)-3) for i in range(3,len(p.gears)-1)]
   gears=[round(g*clamp(r,.915,1.095),7) for g,r in zip(p.gears,ratios)]+[last]
   if any(x/y<1.10 for x,y in zip(gears,gears[1:])):continue
   q=replace(p,torque=torque,gears=gears,mph=speedref)
   q.drag=p.drag
   z=test(q)
   if any(not l<=x<=u for x,(l,c,u) in zip(z[:7],bounds)):continue
   for weight in ([0,.33,.67,1.,1.16] if p.group=='OFFROAD' else [0,.17,.34,.51,.68,.85,1.]):
    q.drag=round(clamp(p.drag*(1-weight)+cd*weight,cdlo*1.001,cdhi*.999)*p.mass,5)/p.mass
    if weight==0 and cdlo-1e-10<=p.drag<=cdhi+1e-10:q.drag=p.drag
    z[11:15]=interval(q,d*q.drag/cd,tgt)
    def loss(i):
     x=z[i]
     lo,mid,hi=bounds[i]
     err=max(0.,(lo-x)/lo,(x-hi)/hi)
     return err**2*(350 if (x>hi and i not in (10,14)) or (x<lo and i in (10,14)) else 50000)
    miss=sum(loss(i) for i in range(7,len(z)))
    cost=miss+sum(w*(x/y-1)**2 for w,x,y in zip([3,3,1,1],z[3:7],goal))
    cost+=.085*(q.drag/p.drag-1)**2+.08*(scale-1)**2+.02*sum((x-1)**2 for x in ratios)
    for i,adj,w in [(7,-low*.5,1),(8,-m*.03,.5),(9,-.026*m,1),(11,-low*.5,3),(13,-.02*m,2),(15,-low*.8,1)]:
     cost+=w*(z[i]/bounds[i][1]-1-adj)**2
    cost+=6*(z[14]/bounds[14][1]-1-.018*h)**2
    if p.group=='OFFROAD':
     cost+=20*(z[14]/bounds[14][1]-1-.026*h)**2+5*(z[13]/bounds[13][1]-1+.025*m)**2
    candidates.append((cost,replace(q),q.drag))
 # Retest finalists at finer resolution, including high and low traction.
 # Reject any faster-than-native split time or excess terminal speed.
 def checks(car):
  times=[]
  for drag in (d,d*car.drag/cd):
   for traction in (7,9,13,100):
    times.extend(interval(car,drag,tgt,traction,1))
  times.extend(interval(car,0,tgt,100,1)[:3])
  return times
 envelope=limits([checks(s) for s in peers(p.group)])
 def launch(car):
  return [trial(car,d*car.drag/cd,n,1)[0][59] for n in (7,9,13,100)]
 fastest=[lo for lo,_,_ in limits([launch(s) for s in peers(p.group)])]
 for cost,q,drag in sorted(candidates,key=lambda row:row[0]):
  q.drag=drag
  # Full-throttle 0-60 can be faster even if the 0-100 check passes.
  # Lengthen first only until the initial advantage is gone.
  ratio=q.gears[0]/p.gears[0]
  q.gears=list(q.gears)
  while any(x<lo-1e-8 for x,lo in zip(launch(q),fastest)):
   ratio=round((math.ceil(ratio*1000)-1)//5*.005,3)
   if ratio<.905:break
   q.gears[0]=round(p.gears[0]*ratio,7)
  if ratio<.905 or q.gears[0]<q.gears[1]*1.1:continue
  z=test(q)
  if any(not l<=x<=u for x,(l,c,u) in zip(z[:7],bounds)):continue
  if any((x>hi+1e-8 if i in (10,14) else x<lo-1e-8) for i,(x,(lo,_,hi)) in enumerate(zip(z,bounds)) if i>=7):continue
  if all((x<=hi+1e-8 if i%4==3 else x>=lo-1e-8) for i,(x,(lo,_,hi)) in enumerate(zip(checks(q),envelope))):return q
 raise AssertionError(p.name)

def generate():
 lines=['id,model,group,torque286,torque,gears286,gears,mph,drag286,drag']
 report=['id,model,group,FR3_pull,286_pull,287_pull,FR2_min_pull,FR2_max_pull,FR3_ref_kmh,286_ref_kmh,287_ref_kmh,FR2_min_ref_kmh,FR2_max_ref_kmh,287_redline_kmh,FR2_max_redline_kmh,sim_0_60_s,FR2_fastest_0_60_s,sim_0_100_s,FR2_fastest_0_100_s,sim_100_160_s,FR2_fastest_100_160_s,threshold_kmh,sim_to_threshold_s,FR2_fastest_to_threshold_s,sim_top_kmh,FR2_max_sim_top_kmh']
 speeds=[]
 for i,r in enumerate(base):
  k=r['model']
  p=prior[k]
  assert k==models[i] and r['group']==orig[k].group and p.curve==orig[k].curve and p.rpm==orig[k].rpm
  q=tune(p) if i>=2 else p
  line=[r['id'],k,p.group,r['torque'],q.torque,r['gears'],'|'.join(map(str,q.gears)),q.mph,r['drag286'],round(q.drag*q.mass,5)]
  lines.append(','.join(map(str,line)))
  speeds.append(str(q.mph)+'f')
  if i>=2:
   bounds,test,scores,tgt,d,cd=groups[p.group]
   z=test(q)
   numbers=[stats(orig[k])[0],stats(p)[0],z[0],bounds[0][0],bounds[0][2],stats(orig[k])[2],stats(p)[2],z[2],bounds[2][0],bounds[2][2],z[1],bounds[1][2],trial(q,d*q.drag/cd,9,1)[0][59],min(trial(s,d*s.drag/cd,9,1)[0][59] for s in peers(p.group)),z[11],bounds[11][0],z[12],bounds[12][0],tgt,z[13],bounds[13][0],z[14],bounds[14][2]]
   report.append(','.join(line[:3]+[str(round(v,4)) for v in numbers]))
   print(k,*[round(x,3) for x in [z[0],z[2],*z[11:15]]],flush=True)
  c=current[k]
  def matches(x):
   return x.torque==c.torque and x.gears==c.gears and abs(x.drag-c.drag)<1e-9
  if '--write' in sys.argv:assert matches(p) or matches(q),k
  else:assert matches(q),k
 return {'balance287.csv':'\n'.join(lines)+'\n','comparison287.csv':'\n'.join(report)+'\n','speed27.inc':','.join(speeds)+'\n'}
if __name__=='__main__':
 assert __debug__ and len(base)==24 and len(native)==31
 for filename,data in generate().items():
  if '--write' in sys.argv:(src/filename).write_text(data,encoding='ascii')
  else:assert read(src/filename)==data,filename
 print('OK 22 calibrated imports, two unchanged vintage models.')

