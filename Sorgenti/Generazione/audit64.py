import sys;sys.path.insert(0,str(__import__('pathlib').Path(__file__).parent))
from pathlib import Path as P
import lights31 as l,struct,hashlib,tempfile
s=P(__file__).parent
base=P(__import__('os').environ['SOURCE_FR2'])/'3ddata/cars'
def fmt(pts):
 return '{'+(','.join('{'+','.join('%.6ff'%x for x in pt)+'}' for pt in pts) or '{0}')+'}'
def profiles():
 updates={};rows=[];report=['Modello FR2;Origine;Modello originale;Punti stop;Stop ON per dettaglio;Retro ON per dettaglio;Retro tramite effetto']
 for d in sorted(P('3ddata/cars').iterdir()):
  if not (d/'3dobjdb.bin').exists():continue
  imp=d.name.startswith('X')
  p=l.pair(int(d.name[1:]))[1] if imp else base/d.name
  step=84 if imp else 80
  data=l.db(p);start=96 if imp else 92
  b,obj=l.load(d,76);sb,src=l.load(p,88 if imp else 76)
  dest=l.lights(d);orig=l.lights(p)
  target=next(l.w.shells(b,76))[1];ref=next(l.w.shells(sb,88 if imp else 76))[1]
  def project(pt):
   if not imp:return pt
   return tuple(target[k]+(v-ref[k])*(target[k+1]-target[k])/(ref[k+1]-ref[k]) for k,v in zip([1,3,5],pt))
  pts=[project(struct.unpack_from('<3f',data,start+j*step)) for j in range(struct.unpack_from('<I',data,start-4)[0])]
  rear=[pt for pt in pts if pt[2]<0];front=[pt for pt in pts if pt[2]>0]
  assert len(rear)<=8 and len(front)<=10 and len(pts)==len(front)+len(rear)
  if not imp:assert l.db(d)==data and orig==dest
  changed=set()
  for lod,level in enumerate(dest):
   source=orig[min(lod,len(orig)-1)]
   for k,(j,loc) in level.items():
    if not imp:
     if obj[j]!=src[j]:
      assert d.name=='MUSTCON' and k.startswith('BRAKE')
      old=src
      assert old[j]==src[j]
      obj[j]=old[j];changed.add(j)
     continue
    if k not in source:
     if any(obj[j]):obj[j]=[[],[]];changed.add(j)
     continue
    origparts=src[source[k][0]]
    if d.name=='X15' and len(obj[j][0])==2:
     obj[j][0]=obj[j][0][:1];l.bounds(b,j,obj[j]);changed.add(j)
    assert [len(x) for x in obj[j]]==[len(x) for x in origparts],(d,k,lod)
    for part,opart in zip(obj[j],origparts):
     for (c,v,t),(oc,ov,ot) in zip(part,opart):
      assert len(v)==len(ov) and t==ot,(d,k)
  white=[]
  key='REVERSE_LIGHTS_ON'
  if key in orig[0] and key not in dest[0]:
   j,offset=orig[0][key]
   points=[project(tuple(x+y for x,y in zip(pt,offset))) for part in src[j] for c,v,t in part for pt in l.xyz(v,c)]
   groups=[points] if d.name=='X05' else [[q for q in points if sign*q[0]>0] for sign in (-1,1)]
   for group in groups:
    x,y,z=zip(*group)
    white.append(((min(x)+max(x))/2,(min(y)+max(y))/2,min(z)-.015))
  assert bool(white)==(d.name in ('X05','X13','X23'))
  if changed:
   files=[d/'3dobjs.xbx',d/'3dobjsp.xbx']
   with tempfile.TemporaryDirectory() as tmp:
    for path,blob in zip(files,l.save(b,obj)):
     updates[path]=blob;(P(tmp)/path.name).write_bytes(blob)
    assert l.load(P(tmp),76)==(b,obj)
  rows.append('{"%s",%d,%d,%d,%s,%s,%s},'%(d.name,len(front),len(rear),len(white),fmt(front),fmt(rear),fmt(white)))
  levels=lambda k: '/'.join(str(int(k in t)) for t in orig)
  report.append(';'.join([d.name,'FR3' if imp else 'FR2',p.name,str(len(rear)),levels('BRAKE_LIGHTS_ON'),levels(key),str(len(white))]))
 assert len(rows)==59
 return updates,'\n'.join(rows)+'\n','\n'.join(report)+'\n'
