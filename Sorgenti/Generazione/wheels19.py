import struct,zlib,collections
def mesh(p,stride=76):
 b=zlib.decompress((p/'3dobjs.xbx').read_bytes()[4:])
 n=struct.unpack_from('<I',b)[0];o=4+n*stride
 for j in range(n):
  for k in range(2):
   for r in range(struct.unpack_from('<H',b,4+(j+1)*stride-76+28+k*16)[0]):
    flags,m,c=struct.unpack_from('<IHH',b,o)
    length=16+4*(flags&472).bit_count()+(4 if flags>>16==65535 or flags&6 else 0)+(20 if flags&2048 else 0)
    yield j,k,flags,struct.unpack_from('<I',b,o+16+(20 if flags&2048 else 0))[0] if flags&256 else None,o,length
    o+=length

import re
from pathlib import Path as P
s=P(__file__).resolve().parent
def tex(p):
 d=zlib.decompress((p/'textures.dxt').read_bytes()[4:])
 a,b,c=struct.unpack_from('<III',d)
 start=12+1024*(a+c)+64*b
 out=[]
 for m in re.finditer(rb'(?=([\x03-\x7f]\0\0\0)([ -~]{2,126})\0)',d[start+8:]):
  if m[1][0]!=len(m[2])+1:continue
  j=start+8+m.start()+5+len(m[2])
  kind,l,_,w,h=struct.unpack_from('<5I',d,j)
  if 16<=w<=1024 and 8<=h<=1024 and not w&w-1 and not h&h-1:out.append((m[2],kind,l,w,h,d[j+28:j+28+w*h//2]))
 assert len(out)==struct.unpack_from('<I',d,start)[0],(p,len(out),d[start])
 return out
def wheels(p):
 d=zlib.decompress((p/'3dobjs.xbx').read_bytes()[4:])
 for j in range(struct.unpack_from('<I',d)[0]):
  r,x,X,y,Y,z,Z=struct.unpack_from('<7f',d,4+76*j)
  if .2<Y<.65 and abs(y+Y)<.025 and abs(Z+z)<.025 and abs(Y-Z)<.03 and X-x>.10 and (X-x)<1.55*Y and r<.98:yield j,Y
def cars():
 for i,n in enumerate(re.findall('"([A-Z0-9_]+)",L"',(s/'models.inc').read_text())):
  p=P('3ddata/cars',f'X{i:02d}');orig=tex(p.parent/n);new=tex(p)
  yield i,p,orig,new

def palette(ts):
 _,_,_,w,h,_=ts[0]
 # Look for neutral blocks present in every paint variant. Prioritize tyre colour.
 def rgb(x):return ((x>>11)*255//31,((x>>5)&63)*255//63,(x&31)*255//31)
 def cost(t,off,target):
  a,b,k=struct.unpack_from('<HHI',t[-1],off)
  if a<=b and k&(k>>1)&0x55555555:return 10000
  c=(*rgb(a),*rgb(b))
  return max(abs(v-target) for v in c)
 best=100000
 for off in range(0,w*h//2,8):
  err=max(cost(t,off,27) for t in ts)
  if err>65 or err*4>=best:continue
  for diff in (-8,8,2*w,-2*w):
   other=off+diff
   if other<0 or other>=w*h//2 or (abs(diff)==8 and other//(2*w)!=off//(2*w)):continue
   total=err*4+max(cost(t,other,139) for t in ts)
   if total<best:best=total;pair=off,other;dark=err
  if best<=20:break
 assert best<10000,(ts[0][0],best)
 def uv(o):return ((o//8%(w//4)*4+2)*2048//w,(o//(w*2)*4+2)*2048//h)
 return uv(pair[0]),uv(pair[1]),dark
def build():
 out={}
 for i,p,orig,ts in cars():
  wh=dict(wheels(p));assert len(wh)>=12
  path=p/'3dobjsp.xbx'
  b=zlib.decompress((p/'3dobjs.xbx').read_bytes()[4:])
  data=bytearray(zlib.decompress(path.read_bytes()[4:]))
  cache={};q=0;changed=0
  for j,k,f,tr,o,l in mesh(p):
   n=struct.unpack_from('<H',b,o+4)[0]
   idx=f>>16
   if j in wh and k==0 and idx!=65535:
    assert not f&0x8c0 and ts[idx][1]==1
    if idx not in cache:cache[idx]=palette([t for t in ts if t[:5]==ts[idx][:5]])
    dark,metal,_=cache[idx]
    for r in range(n):
     y,z=struct.unpack_from('<ff',data,q+12*r+4)
     radius=(y*y+z*z)**.5/wh[j]
     struct.pack_into('<hh',data,q+n*16+4*r,*(dark if radius>=.7 else metal))
     changed+=1
   q+=n*((16 if idx==65535 else 20)+(4 if f&64 else 0)+(4 if f&128 else 0)+(20 if f&2048 else 0))
  assert q==len(data) and changed>0
  out[str(path)]=struct.pack('<I',q)+zlib.compress(data,6)
  print(i,changed,max(c[2] for c in cache.values()))
 return out
