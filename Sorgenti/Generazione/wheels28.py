import struct,re,zlib
from pathlib import Path as P
s=P(__file__).parent
f=P(__import__('os').environ['SOURCE_FR3'])
names=['MODELT', 'MODELA', '64GALAX', 'XB', 'CAPRS26', '66TBIRD', '78CAP', 'MONDEO', 'PUMA_AL', '46CONV', '04LIGHT', '72RANCH', '66FAIR', 'RS200', '73ESCRS', '1948_F1', 'FR100', 'FOCUSAIR', '92ESCRS', 'RS500', 'GT70', 'FALCON', 'MUSTGTR', '05MUST']
import wheels19 as w,profiles27 as g
def anchors(b):
 for off in range(504,len(b)-12,4):
  if struct.unpack_from('<I',b,off-4)[0]!=1:continue
  x,y,z=struct.unpack_from('<3f',b,off)
  if .55<abs(x)<1.17 and .24<y<.49 and .8<abs(z)<2.3:yield off,x,y,z
def shells(b,stride):
 for j in range(struct.unpack_from('<I',b)[0]):
  off=4+(j+1)*stride-76
  if struct.unpack_from('<f',b,off)[0]>1.7 and struct.unpack_from('<H',b,off+28)[0]>=5:yield j,struct.unpack_from('<7f',b,off)
def raw(p):return bytearray(zlib.decompress(p.read_bytes()[4:]))
def pack(b):return struct.pack('<I',len(b))+zlib.compress(b,6)
def build(root=P('.')):
 # Match the FR3 visual tyres independently of the tuned tyre physics.
 import lights31 as l
 out={}
 for i,name in enumerate(names):
  key=f'X{i:02d}'
  p=P('3ddata/cars',key);d=root/p;src=f/'3ddata/cars'/name
  hubs={k:v for k,(_,v) in next(l.tree(src))[2].items() if k.startswith('HUB_')}
  assert len(hubs)==4
  b,obj=l.load(d,76)
  a=bytearray(l.db(d))
  def nodes(folder,data,level):
   labels=l.sub(folder)
   def u(o):return struct.unpack_from('<I',data,o)[0]
   wheel={}
   def branch(o,axle=None):
    n=u(o);m=u(o+4+8*n);cursor=o+8+8*n
    for j in range(m):
     label=labels[u(o+4+8*j)] if j<n else ''
     parent=axle
     if label in hubs:
      if data is a:struct.pack_into('<3f',data,cursor+8,*hubs[label])
      parent=label
     if parent and u(cursor) and not label.startswith('SUSPENSION'):
      index=u(cursor)
      assert wheel.setdefault(index,parent)==parent
     cursor=branch(cursor+32,parent)
    return cursor
   start,end,ids=level
   assert hubs.keys()<=ids.keys() and branch(start)==end
   return wheel
  def measure(objects,wheel):
   result={}
   for hub in hubs:
    pts=[q for j,k in wheel.items() if k==hub for part in objects[j] for c,v,t in part for q in l.xyz(v,c)]
    lo,hi=min(x for x,y,z in pts),max(x for x,y,z in pts)
    rad=max((y*y+z*z)**.5 for x,y,z in pts)
    assert .08<hi-lo<.65 and .20<rad<.65,(key,hub,lo,hi,rad)
    result[hub]=((lo+hi)/2,hi-lo,rad)
   return result
  target=measure(l.load(src,88)[1],nodes(src,l.db(src),next(l.tree(src))))
  levels=list(l.tree(d))
  assert len(levels)==3
  seen=set()
  for level in levels:
   wheel=nodes(d,a,level)
   old=measure(obj,wheel)
   for j,hub in wheel.items():
    if j in seen:continue
    seen.add(j)
    mid,width,radius=target[hub]
    center,w0,r0=old[hub]
    if not any(obj[j]):continue
    for part in obj[j]:
     for c,v,t in part:
      for m,(x,y,z) in enumerate(l.xyz(v,c)):
       struct.pack_into('<fff',v,12*m,mid+(x-center)*width/w0,y*radius/r0,z*radius/r0)
    l.bounds(b,j,obj[j])
   check=measure(obj,wheel)
   assert all(abs(q-r)<1e-5 for k in hubs for q,r in zip(target[k],check[k]))
  mesh,verts=l.save(b,obj)
  out[str(p/'3dobjdb.bin')]=bytes(a)
  out[str(p/'3dobjs.xbx')]=mesh
  out[str(p/'3dobjsp.xbx')]=verts
 assert len(out)==72
 return out

