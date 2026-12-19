from pathlib import Path as P
import re
s=P(__file__).parent
base='DATA/ASCII/CARS/'
def blocks(d,n):
 t=(d/(base+n+'.DAT')).read_text('latin1')
 tag='CAR_TYPE' if n in ('CARDATA','CARSETUP') else 'TYPE'
 t='\n'.join(l.split('//')[0].rstrip() for l in t.splitlines()).split(':END')[0]
 parts=re.split('(?m)^:'+tag+r'\s+(\S+)',t)
 return dict(zip((k.upper() for k in parts[1::2]),parts[2::2]))
def field(t,key):
 m=re.search(':'+key+r'\s+(\S+)',t)
 assert m,key
 return m[1].upper()
names=['MODEL_T', 'MODEL_A', 'GALAXY_64', 'FALCON_XB_GT', 'CAPRI_RS2600_70', 'THUNDERBIRD_66', 'CAPRI_78', 'MONDEO_ST220', 'PUMA', '46_CONVERTIBLE', 'LIGHTNING_SVT_2004', 'RANCH_1972', 'FAIRLANE_66', 'RS200', 'ESCORT_RS2000_73', 'F1_1948', 'FR100', 'FOCUS_AIR_FORCE', 'ESCORT_RS', 'RS500', 'GT70', 'FALCON_XR8', 'MUSTANG_GTR', 'MUSTANG_2005']
def generate(f):
 assert len(names)==24
 cars=blocks(f,'CARDATA')
 out={}
 for n,keys in [('CARSETUP',['SETUP']),('ENGDATA',['ENGINE']),('GEARDATA',['GEARBOX']),('BRAKDATA',['BRAKE']),('TYREDATA',['FRONT_TYRE','BACK_TYRE']),('BODYDATA',['BODY'])]:
  path=base+n+'.DAT'
  orig=P(path).read_bytes()
  assert b'// XP27' not in orig
  db=blocks(f,n)
  tag='CAR_TYPE' if n=='CARSETUP' else 'TYPE'
  additions=[]
  extra={}
  def add(k,id):
   t=db[k]
   def inherit(m):
    parent=m[1].upper()
    if parent=='DEFAULT' or (n=='TYREDATA' and parent.startswith('DEFAULT_')):
     assert parent in blocks(P('.'),n)
     return m[0]
    if parent not in extra:
     extra[parent]='XP%02d'%len(extra)
     add(parent,extra[parent])
    return ':INHERIT_TYPE '+extra[parent]
   t=re.sub(r':INHERIT_TYPE\s+(\S+)',inherit,t)
   t=re.sub(r'(?m)^:(FUEL_CUTOFF|TORQUE_SHIFT|GENERIC_BODY_FLAG)\s+[^\n]+','',t)
   t=t.replace('QUAIFE','TORSON')
   if n=='ENGDATA' and ':INHERIT_TYPE' not in t:t+='\n:FUELING_TYPE INJECTION\n'
   if n=='BODYDATA':
    t=re.sub(r':OBJECT_3D_SHAPE\s+\S+',':OBJECT_3D_SHAPE '+id,t)
   additions.append(':'+tag+' '+id+'\n'+t.strip()+'\n')
  for i,name in enumerate(names):
   for j,key in enumerate(keys):
    add(field(cars[name],'CAR_'+key+'_TYPE'),('Y' if j else 'X')+'%02d'%i)
  t='\n'.join(additions)
  assert not set(re.findall(r'[:]([A-Z_0-9]+)',t))-set(re.findall(r'[:]([A-Z_0-9]+)',orig.decode('latin1'))),n
  found=re.findall('(?m)^:'+tag+r'\s+(\S+)',t)
  assert len(found)==len(set(found)) and not set(found).intersection(blocks(P('.'),n))
  assert all(f'X{i:02d}' in found for i in range(24))
  if n=='CARSETUP':
   assert t.count(':GEARING_ARRAY')==24
  if n=='TYREDATA':assert all(f'Y{i:02d}' in found for i in range(24))
  assert len(re.findall(rb'(?m)^:END\b',orig))==1
  pos=orig.index(b':END')
  out[path]=orig[:pos]+('// XP27\n'+t+'\n').replace('\n','\r\n').encode('ascii')+orig[pos:]
 assert [float(x[:-1]) for x in (s/"speed27.inc").read_text().strip().split(",")]==speeds(f)
 return out
def speeds(f):
 c=blocks(f,'CARDATA')
 return [float(field(c[k],'CAR_APPROXIMATE_TOP_SPEED')) for k in names]
