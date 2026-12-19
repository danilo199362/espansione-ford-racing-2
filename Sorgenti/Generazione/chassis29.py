from pathlib import Path as P
import re,hashlib,patch271
def block(t,n,key):
 tag='CAR_TYPE' if n=='CARSETUP' else 'TYPE'
 m=re.search(r'(?ms)^:'+tag+r'[ \t]+'+key+r'[ \t]*\r?\n.*?(?=^:(?:'+tag+r'|END)\b)',t,re.I)
 assert m,key
 return m[0]
def build(root=P('.')):
 out={}
 for n,sha in [('BODYDATA','b29a5030ee826f4015f7b09bbdba17b6fb9e52cc19f0f70db98dfa135c3b3744'),('CARSETUP','4971df92e9ed56fe4af124933883c05e9751681ff92be7ff8349c55e03df3378')]:
  path='DATA/ASCII/CARS/'+n+'.DAT'
  raw=(root/path).read_bytes()
  if n!='CARSETUP':assert hashlib.sha256(raw).hexdigest()==sha
  t=raw.decode('latin1')
  donor=block(t,n,'49_COUPE')
  for key in ['X00','X01']:
   before=block(t,n,key)
   if n=='BODYDATA':
    # Keep visual model, drag, bumper and mass total. Match FR2 symmetric hull.
    core=donor[donor.index(':MASS '):donor.index(':INHERIT_TYPE')]
    after=before[:before.index(':MASS ')]+core+before[before.index(':INHERIT_TYPE'):]
    def mass(b):return sum(float(x.split()[2]) for x in b.splitlines() if x.startswith(':MASS '))
    assert mass(before)==mass(after)
   else:
    start=':ANTI_ROLLBAR_STIFFNESS'
    after=before[:before.index(start)]+donor[donor.index(start):donor.index(':WHEEL_TOE_IN')]+before[before.index(':WHEEL_TOE_IN'):]
    assert after.count(':GEARING_ARRAY')==1
   assert t.count(before)==1
   t=t.replace(before,after)
  out[path]=t.encode('latin1')
  if n=='BODYDATA':
   m,k=patch271.counts(out[path]);assert m<=1650 and k<=512
   print('Masses and collision spheres',m,k)
 return out
