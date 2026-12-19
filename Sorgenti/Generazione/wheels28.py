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
 out={}
 db=g.blocks(P('.'),'TYREDATA')
 for i,name in enumerate(names):
  key=f'X{i:02d}'
  p=P('3ddata/cars',key);d=root/p;src=f/'3ddata/cars'/name
  r=sum(float(g.field(db[k+key[1:]],'RADIUS')) for k in 'XY')/2
  b=raw(d/'3dobjs.xbx');data=raw(d/'3dobjsp.xbx')
  objects=dict(shells(b,76));target=dict(shells(raw(src/'3dobjs.xbx'),88))
  orig=objects[1];ref=target[1]
  def project(x,k):return orig[k]+(x-ref[k])*(orig[k+1]-orig[k])/(ref[k+1]-ref[k])
  hubs={}
  for off,x,y,z in anchors((src/'3dobjdb.bin').read_bytes()):
   if i==22 and abs(x)>=1:continue
   hubs.setdefault((x>0,z>0),(project(x,1),project(y,3),project(z,5)))
  assert len(hubs)==4,(key,hubs)
  dy=r-sum(v[1] for v in hubs.values())/4
  a=bytearray((d/'3dobjdb.bin').read_bytes())
  mounts=list(anchors(a))
  assert len(mounts)==12 and abs(dy)<.28,(key,dy)
  for off,x,y,z in mounts:
   X,Y,Z=hubs[x>0,z>0]
   struct.pack_into('<3f',a,off,X,r,Z)
  wh=dict(w.wheels(d));assert len(wh)>=12
  q=0
  for j,k,flags,tr,o,l in w.mesh(d):
   n=struct.unpack_from('<H',b,o+4)[0]
   if j in wh or j in objects:
    for m in range(q+4,q+n*12,12):
     y,z=struct.unpack_from('<ff',data,m)
     if j in wh:y,z=y*r/wh[j],z*r/wh[j]
     else:y+=dy
     struct.pack_into('<ff',data,m,y,z)
   q+=n*((16 if flags>>16==65535 else 20)+(4 if flags&64 else 0)+(4 if flags&128 else 0)+(20 if flags&2048 else 0))
  assert q==len(data)
  for j in wh.keys()|objects.keys():
   off=4+76*j
   rad,x,X,y,Y,z,Z=struct.unpack_from('<7f',b,off)
   if j in wh:
    scale=r/wh[j]
    rad*=max(scale,1)
    y,Y,z,Z=[v*scale for v in (y,Y,z,Z)]
    assert abs(Y-r)<.0001
   else:
    rad+=abs(dy)
    y+=dy;Y+=dy
   struct.pack_into('<7f',b,off,rad,x,X,y,Y,z,Z)
  out[str(p/'3dobjdb.bin')]=bytes(a)
  out[str(p/'3dobjs.xbx')]=pack(b)
  out[str(p/'3dobjsp.xbx')]=pack(data)
  print(key,name,round(dy,3),round(r,3),len(wh))
 assert len(out)==72
 return out
