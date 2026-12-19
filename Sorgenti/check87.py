"""Independent check of generated 0.87 files against a 0.86 installation."""
from pathlib import Path
import csv,sys,re
from decimal import Decimal
root=Path(__file__).parent
def check(old,new):
 rows=list(csv.DictReader((root/'balance87.csv').open()))
 assert len(rows)==24
 for name,tag in [('ENGDATA','TYPE'),('CARSET80','CAR_TYPE')]:
  def read(folder):
   return (Path(folder)/'DATA/ASCII/CARS'/(name+'.DAT')).read_bytes().decode('latin1')
  before=read(old)
  after=read(new)
  head,tail=before.split('// XP27')
  parts=re.split('(?m)(?=^:'+tag+r'[ \t]+X\d\d\b)',tail)
  assert len(parts)==25
  changes=0
  for i,row in enumerate(rows):
   block=parts[i+1]
   assert row['id']=='X%02d'%i and row['id']==block.split()[1]
   def apply(body,field,a,b):
    pat='(?m)^('+field+r'[ \t]+)([\d.]+)(?=[ \t]*\r?$)'
    matches=re.findall(pat,body)
    assert len(matches)==1 and Decimal(matches[0][1])==Decimal(a),(name,i,matches,a)
    if Decimal(a)==Decimal(b):return body
    return re.sub(pat,lambda m:m[1]+b,body)
   if name=='ENGDATA':
    body,sep,rest=block.partition('\n:TYPE ')
    block=apply(body,':TORQUE_MODIFIER',row['old_torque'],row['torque'])+sep+rest
   else:
    x,y=block.split(':GEARING_ARRAY')
    a,b=row['old_gears'].split('|'),row['gears'].split('|')
    assert len(a)==len(b)==int(y.split()[0])-2
    for j,(aa,bb) in enumerate(zip(a,b),1):
     y=apply(y,r'[ \t]*%d,'%j,aa,bb)
    block=x+':GEARING_ARRAY'+y
   if block!=parts[i+1]:
    assert i>=2
    changes+=1
   parts[i+1]=block
  assert head+'// XP27'+''.join(parts)==after,name
  print(name,changes,'changed profiles, stock and all unrelated bytes unchanged')
if __name__=='__main__':check(*sys.argv[1:])
