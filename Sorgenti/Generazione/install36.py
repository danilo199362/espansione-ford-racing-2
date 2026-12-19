from driver36 import *
import patch271,hashlib
from chassis29 import block
def mass():
 path=P('DATA/ASCII/CARS/BODYDATA.DAT')
 raw=path.read_bytes()
 assert hashlib.sha256(raw).hexdigest()=='4e292446c214ecdaf0647575b1345c293a08e67de88dda64a04b06b51e490e1e'
 text=raw.decode('latin1')
 def center(b):
  m=[(float(k.split()[2]),float(k.split()[4])) for k in b.splitlines() if k.startswith(':MASS ')]
  return sum(v*h for v,h in m)/sum(v for v,h in m)
 shifts=[]
 for i in range(24):
  before=block(text,'BODYDATA',f'X{i:02}')
  y=center(before)
  def lower(m):
   h=float(m[2])
   if h<=0:return m[0]
   return m[1]+format(h*(.88 if y>.5 else .92),'.5f')
  after=re.sub(r'(?m)^(:MASS[ \t]+(?!WHEEL)\S+[ \t]+\S+[ \t]+\S+[ \t]+)(\S+)',lower,before)
  delta=y-center(after)
  assert .012<delta<.08,(i,delta)
  shifts.append(delta)
  assert text.count(before)==1
  text=text.replace(before,after)
 print('CG shift cm',100*min(shifts),100*max(shifts))
 result=text.encode('latin1')
 assert patch271.counts(result)==patch271.counts(raw)
 assert raw.split(b'// XP27')[0]==result.split(b'// XP27')[0]
 return {path:result}
