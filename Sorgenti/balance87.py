"""Generate .87 ratios from the .86 installation and the corresponding FR3.
Units: wheel speed at the rev limit, and ideal tractive force per kg.
These are comparison indices, not timed runs or road top speeds.
"""
import math,sys,re,csv,statistics
from dataclasses import dataclass,replace
from statistics import median
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parent))
from balance84 import table,resolve,field,models
root=Path(__file__).parent
@dataclass
class Profile:
 name:str
 group:str
 mass:float
 radius:float
 rpm:float
 curve:list
 torque:float
 final:float
 gears:list
 mph:float
 def speeds(self):
  return [self.radius*self.rpm*.12*math.pi/(self.final*g) for g in self.gears]
 def power(self):
  return max(x*y for x,y in self.curve)*self.torque/9.55/self.mass
 def metrics(self):
  # Compare torque over the usable rev range, with a second check
  # over the upper part of each gear. Preserve rev limit and curve.
  def at(f):
   rpm=self.rpm*f
   for (x,y),(xx,yy) in zip(self.curve,self.curve[1:]):
    if rpm<=xx:return y+(yy-y)*(rpm-x)/(xx-x)
   raise ValueError(self.name)
  pull=statistics.mean(at(i/100) for i in range(50,94,2))*self.torque*self.final/self.radius/self.mass
  upper=statistics.mean(at(i/100) for i in range(70,96,2))*self.torque*self.final/self.radius/self.mass
  return [pull*self.gears[0],pull*self.gears[1],upper*self.gears[2],self.power()]
def load(fr2,fr3):
 left=Path(fr2)/'DATA/ASCII/CARS'
 right=Path(fr3)/'DATA/ASCII/CARS'
 cars=table(left,'CARDATA')
 source=table(right,'CARDATA')
 setup=table(left,'CARSET80')
 bodies=table(left,'BODYDATA')
 tyres=table(left,'TYREDATA')
 engines=table(left,'ENGDATA')
 original=table(right,'ENGDATA')
 prev=list(csv.DictReader((root/'balance84.csv').open()))
 def one(name,i=None):
  stock=i is None
  car=cars[name] if stock else source[models[i]]
  group=field(car,'CAR_GROUP_TYPE')
  def key(part):
   return field(car,'CAR_'+part+'_TYPE') if stock else name
  tyre=resolve(tyres,key('BACK_TYRE') if stock else 'Y'+name[1:])
  radius=float(field(tyre,'RADIUS'))
  eng=resolve(engines,key('ENGINE'))
  body=bodies[key('BODY')]
  st=setup[key('SETUP')]
  # Exclude cosmetic variants with inherited mass/ratios.
  if not re.search(r'(?m)^:MASS\s+',body) or ':GEARING_ARRAY' not in st:
   assert stock
   return
  mass=sum(float(x) for x in re.findall(r'(?m)^:MASS\s+\w+,?\s+([0-9.]+)',body+'\n'+st))
  gears=[float(v) for v in re.findall(r'(?m)^\s*[0-9],\s*([0-9.]+)',st.split(':GEARING_ARRAY')[-1])]
  def curve(e):
   return [(float(x),float(y)) for x,y in re.findall(r'(?m)^\s*(\d+\.?\d*)\s+([0-9.]+)',e.split(':TORQUE_ARRAY')[-1])]
  torque=float(field(eng,'TORQUE_MODIFIER'))
  rpm=float(field(eng,'MAX_RPM'))
  if not stock:
   ref=resolve(original,field(car,'CAR_ENGINE_TYPE'))
   assert curve(ref)==curve(eng) and float(field(ref,'MAX_RPM'))==rpm
   assert prev[i]['id']==name and float(prev[i]['FR2_084_modifier'])==torque
   assert prev[i]['group']==group and prev[i]['model']==models[i]
  return Profile(name,group,mass,radius,rpm,curve(eng),torque,gears[0],gears[1:],float(field(car,'CAR_APPROXIMATE_TOP_SPEED')))
 stock=[p for k in cars if field(cars[k],'CAR_GROUP_TYPE')!='STOCK' and (p:=one(k))]
 return stock,[one(f'X{i:02}',i) for i in range(24)]
def tune(p,stock):
 group=[s for s in stock if s.group==p.group]
 if not group:
  assert p.group=='VINTAGE'
  return p
 peers=[s for s in group if len(s.gears)==len(p.gears)]
 assert peers
 mid=[median(x) for x in zip(*(s.metrics() for s in group))]
 limits=[s.speeds() for s in peers]
 targets=[]
 for i,(before,values) in enumerate(zip(p.speeds(),zip(*limits))):
  center=median(values)
  # FR2 has particularly consistent last-gear speeds within each class.
  if i==len(p.gears)-1:
   dest=max(min(values),min(max(values),.82*center+.18*before))
  else:
   dest=max(.94*center,min(1.07*center,.75*center+.25*before))
  targets.append(dest)
 gears=[round(g*v/t,5) for g,v,t in zip(p.gears,p.speeds(),targets)]
 mp=[s.mph for s in group]
 mph=round(max(min(mp),min(max(mp),.7*median(mp)+.3*p.mph)),1)
 q=replace(p,gears=gears,mph=mph)
 rel=[v/m for v,m in zip(q.metrics(),mid)]
 scale=min(1.0,1/statistics.mean(rel),1.045/max(rel[:2]),1.06/max(rel[2:]))
 # Avoid further increases in engine power. For shapes with a narrow
 # power band, correct residual low-gear deficits with a small ratio change.
 for i in range(3):
  target=min(1.035,max(.955,rel[i]*scale))
  speed=max(.92*median(row[i] for row in limits),targets[i]*rel[i]*scale/target)
  gears[i]=round(p.gears[i]*p.speeds()[i]/speed,5)
 return replace(q,gears=gears,torque=round(p.torque*scale,4))
def generate(fr2,fr3):
 stock,imports=load(fr2,fr3)
 def ratios(p):return '|'.join(map(str,p.gears))
 tableout=['id,model,group,old_torque,torque,old_gears,gears,mph']
 report=['id,group,first,second,third,power_per_tonne,geared_kmh,ref_mph']
 def audit(p):
  report.append(','.join([p.name,p.group]+[str(round(v,3)) for v in p.metrics()+[p.speeds()[-1],p.mph]]))
 for s in stock:audit(s)
 for i,p in enumerate(imports):
  q=tune(p,stock)
  assert len(p.gears)==len(q.gears) and all(x>y>0 for x,y in zip(q.gears,q.gears[1:]))
  assert 0<q.torque<=float(list(csv.DictReader((root/'balance84.csv').open()))[i]['FR3_modifier'])
  group=[s for s in stock if s.group==p.group]
  if group:
   mid=[median(x) for x in zip(*(s.metrics() for s in group))]
   ratios87=[v/m for v,m in zip(q.metrics(),mid)]
   assert all(.94<=k<=1.05 for k in ratios87[:2]) and max(ratios87)<=1.061, q.name
   speeds=[s.speeds()[-1] for s in group]
   assert min(speeds)-.01<=q.speeds()[-1]<=max(speeds)+.01, q.name
   assert min(s.mph for s in group)<=q.mph<=max(s.mph for s in group)
  else:assert p==q
  tableout.append(f'{p.name},{models[i]},{p.group},{p.torque},{q.torque},{ratios(p)},{ratios(q)},{q.mph}')
  audit(p);audit(replace(q,name=q.name+'_87'))
 return {'balance87.csv':'\n'.join(tableout)+'\n','comparison87.csv':'\n'.join(report)+'\n','speed27.inc':','.join(r.split(',')[-1]+'f' for r in tableout[1:])+'\n'}
if __name__=='__main__':
 for n,data in generate(*sys.argv[1:]).items():(root/n).write_bytes(data.encode('ascii'))
