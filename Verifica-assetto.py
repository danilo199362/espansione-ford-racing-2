"""Compare expanded installations, without launching either game.
Usage: python -B Verifica-assetto.py <FR2-2.1.1> <FR2-2.8.6> <FR3>
"""
from pathlib import Path as P
import hashlib,sys,struct,re
if len(sys.argv)!=4 or not __debug__:raise SystemExit(__doc__)
game,test,three=map(P,sys.argv[1:])
src=P(__file__).resolve().parent/'Sorgenti'
import os
os.environ['SOURCE_FR3']=str(three.resolve())
sys.path.insert(0,str(src/'Generazione'))
import profiles27 as g
def get(path):return path.read_text(encoding="utf-8-sig")
def sha(path):return hashlib.sha256(path.read_bytes()).hexdigest().upper()
import math, csv
sys.path.insert(0,str(src))
import balance84 as lib,handling212 as h
def manifest(p):
 return {a:(b,c) for a,b,c in (r.split('|') for r in get(p/'FR2-Backup-Expansion/manifest.txt').splitlines()[1:])}
a,b=manifest(game),manifest(test)
# Public and private releases differ in the telemetry default.
changed=[k for k in a if k!='Expansion.ini' and b.get(k)!=a[k]]
new=list(b.keys()-a.keys())
print('delta',changed,new)
assert set(map(P,changed))=={P(g.base,k+'.DAT') for k in ['TYREDATA','CARSET80','BODYDATA']}|{P('FR2Mod/FR2X82.dll'),P('3DDATA/TRACKS/JAPAF/3dobjs.xbx'),P('3DDATA/TRACKS/JAPAR/3dobjs.xbx'),P('3DDATA/CARS/X13/3DOBJDB.BIN'),P('3DDATA/TRACKS/JAPAF/3DOBJDB.BIN'),P('3DDATA/TRACKS/JAPAR/3DOBJDB.BIN')}
assert set(map(P,new))=={P(g.base,'FR3INFO.DAT'),P('GRAPHICS/SPEEDO/_rvin5.utg'),P('GRAPHICS/SPEEDO/_rvout5.utg')}
for f in ['ENGDATA','GEARDATA','BRAKDATA','CARDATA','CTRLDATA','CARSETUP']:
 k=g.base+f+'.DAT'
 assert sha(test/k)==sha(game/k)
for k in ['TYREDATA','CARSET80','BODYDATA']:
 assert (test/g.base/(k+'.DAT')).read_bytes().split(b'// XP27')[0]==(game/g.base/(k+'.DAT')).read_bytes().split(b'// XP27')[0]
old,cur,ref=[{k:lib.table(p/g.base,k) for k in ['TYREDATA','BODYDATA','ENGDATA','CARSETUP' if p==three else 'CARSET80','CARDATA','CTRLDATA']} for p in (game,test,three)]
dat=(test/g.base/'FR3INFO.DAT').read_bytes()
assert dat[:4]==b'F212' and len(dat)==5380
steering_data=h.steering_context(test)
rows=[]
count=0
for i,name in enumerate(g.names):
 key=f'X{i:02}'
 car=ref['CARDATA'][name]
 source=lambda s:lib.field(car,'CAR_'+s+'_TYPE')
 def metrics(tbl):
  tyre=lib.resolve(tbl['TYREDATA'],'Y'+key[1:])
  r=float(lib.field(tyre,'RADIUS'))
  eng=lib.resolve(tbl['ENGDATA'],key)
  rpm=float(lib.field(eng,'MAX_RPM'))
  torque=float(lib.field(eng,'TORQUE_MODIFIER'))
  body=tbl['BODYDATA'][key];st=tbl['CARSET80'][key]
  m=math.fsum(float(q[1]) for q in h.mass(body)+h.mass(st))
  ratios=[float(q) for q in re.findall(r'(?m)^\s*[0-9],\s*([0-9.]+)',st.split(':GEARING_ARRAY')[-1])]
  final=ratios.pop(0)
  speed=[rpm*.12*math.pi*r/(final*j) for j in ratios]
  force=[torque*final*j/r/m for j in ratios]
  return m,speed,force
 m1,s1,f1=metrics(old);m2,s2,f2=metrics(cur)
 assert abs(m1-m2)<.00001 and s1==s2 and max(abs(x-y) for x,y in zip(f1,f2))<1e-10
 count+=len(s1)
 for prop in ['MODEL_CD_FACTOR','DIMENSIONS']:
  assert h.field(lib.resolve(old['BODYDATA'],key),prop)==h.field(lib.resolve(cur['BODYDATA'],key),prop)
 body=cur['BODYDATA'][key]
 assert re.findall('(?m)^:COLLISION_SPHERE.*',body)==re.findall('(?m)^:COLLISION_SPHERE.*',old['BODYDATA'][key])
 for prop in ['OPEN_TOP','BUMPER_HEIGHT','MODEL_DOWNFORCE_FACTOR']:
  assert h.field(lib.resolve(cur['BODYDATA'],key),prop)==h.field(lib.resolve(ref['BODYDATA'],source('BODY')),prop)
 st=cur['CARSET80'][key];st3=ref['CARSETUP'][source('SETUP')]
 assert h.field(st,'AEROFOIL_ANGLES')==h.field(old['CARSET80'][key],'AEROFOIL_ANGLES')
 for prop in ['BRAKE_DISTRIBUTION','BRAKE_PAD_FRICTION','RELAXATION_LENGTH','WHEEL_TOE_IN','WHEEL_SPACING']:
  assert h.field(st,prop)==h.field(st3,prop),(key,prop)
 for prop in re.findall(r'(?m)^:(SUSPENSION_\w+|ANTI_\w+_STIFFNESS) ',old['CARSET80'][key]):
  assert h.field(st,prop)==h.field(old['CARSET80'][key],prop),(key,prop)
 for axle,prefix in [('FRONT','X'),('BACK','Y')]:
  tag=prefix+key[1:]
  o,t,r=[lib.resolve(db['TYREDATA'],k) for db,k in [(old,tag),(cur,tag),(ref,source(axle+'_TYRE'))]]
  for prop in ('ROAD_MAGIC_GRIP_NUMBER','OFFROAD_MAGIC_GRIP_NUMBER','MASS','RADIUS','WIDTH','ROLLING_RESISTANCE'):
   assert float(h.field(o,prop))==float(h.field(t,prop)),(tag,prop)
  assert h.array(o,'LONGITUDINAL_COMBINED_VALUES',99)==h.array(t,'LONGITUDINAL_COMBINED_VALUES',99)
  assert h.array(t,'LATERAL_COMBINED_VALUES',210)==h.array(r,'LATERAL_COMBINED_VALUES',210)
 assert dat[4+i*224:4+(i+1)*224]==h.steering(car,ref['CTRLDATA'][source('CONTROL')],steering_data,i)
 rows.append([key,name,source('CONTROL'),source('FRONT_TYRE'),source('BACK_TYRE'),h.field(st,'BRAKE_DISTRIBUTION'),round(m2),len(s2),'OK','OK'])
print('OK',len(rows),'cars',count,'ratios at identical wheel speeds and tractive force per kg')
