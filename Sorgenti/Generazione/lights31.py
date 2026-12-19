from pathlib import Path as P
import math,collections
import wheels28 as w,struct,re,zlib
def pair(i):return [P('3ddata/cars',f'X{i:02d}'),w.f/'3ddata/cars'/w.names[i]]
def db(p):return (p/'3dobjdb.bin').read_bytes()
def desc(p,stride):
 b=w.raw(p/'3dobjs.xbx')
 for j in range(struct.unpack_from('<I',b)[0]):
  o=4+(j+1)*stride-76
  yield j,struct.unpack_from('<7f',b,o),b[o+28],b[o+44]
def sub(p):return re.findall('"([^"]+)"',(p/'3dmodels.txt').read_text('latin1').split('Valid sub-object names:')[1].split('////')[0])
def batches(p,t):
 b=w.raw(p/'3dobjs.xbx');v=w.raw(p/'3dobjsp.xbx')
 q=0
 for j,k,h,tr,o,l in w.w.mesh(p,t):
  n=struct.unpack_from('<H',b,o+4)[0]
  size=n*((16 if h>>16==65535 else 20)+(4 if h&64 else 0)+(4 if h&128 else 0)+(20 if h&2048 else 0))
  yield j,k,h,n,b[o:o+l],v[q:q+size]
  q+=size
 assert q==len(v)
def tree(p):
 b=db(p);names=sub(p)
 def u(o):return struct.unpack_from('<I',b,o)[0]
 def branch(o,ids):
  n=u(o);assert 0<=n<=40
  a=[(u(o+4+8*j),u(o+8+8*j)) for j in range(n)]
  assert all(k<len(names) and l==j for j,(k,l) in enumerate(a))
  o+=4+8*n
  m=u(o);assert n<=m<=40
  o+=4
  for j in range(m):
   idx=u(o);assert u(o+4)==1
   for k,l in a:
    if l==j:ids[names[k]]=(idx,struct.unpack_from("<3f",b,o+8))
   o=branch(o+32,ids)
  return o
 for o in range(100,len(b)-16,4):
  if 4<=u(o)<=32:
   ids={}
   try:end=branch(o,ids)
   except (AssertionError,struct.error):continue
   if len(ids)>=5:yield o,end,ids

def lights(p):
 return [{k.replace('BRAKELIGHTS','BRAKE_LIGHTS').replace('BACK_LIGHTS','BRAKE_LIGHTS'):v for k,v in c.items() if 'LIGHT' in k} for a,b,c in tree(p)]

def load(p,t):
 b=w.raw(p/'3dobjs.xbx')
 n=struct.unpack_from('<I',b)[0]
 out=[[[],[]] for j in range(n)]
 records=list(batches(p,t))
 pos=4+t*n+sum(len(c) for _,_,_,_,c,_ in records)
 for j,k,h,n,c,v in records:
  start=pos
  for _ in range(struct.unpack_from('<H',c,6)[0]):
   count=struct.unpack_from('<H',b,pos)[0];pos+=2
   assert count>=3 and max(struct.unpack_from('<%dH'%count,b,pos))<n
   pos+=2*count
  out[j][k].append((c,v,b[start:pos]))
 assert pos==len(b)
 return b[:4+t*len(out)],out
def save(b,objects):
 allb=[]
 for j,obj in enumerate(objects):
  for k,items in enumerate(obj):
   o=4+76*j+28+16*k
   struct.pack_into('<H',b,o,len(items))
   struct.pack_into('<I',b,o+8,len(allb))
   allb.extend(items)
 return w.pack(b+b''.join(c for c,v,t in allb)+b''.join(t for c,v,t in allb)),w.pack(b''.join(v for c,v,t in allb))
def xyz(v,c):
 return list(struct.iter_unpack('<fff',v[:12*struct.unpack_from('<H',c,4)[0]]))
def bounds(b,j,obj):
 pts=[pt for part in obj for c,v,t in part for pt in xyz(v,c)]
 assert pts and max(map(math.hypot,*zip(*pts)))<8
 struct.pack_into('<7f',b,4+j*76,max(math.hypot(*p) for p in pts)+.01,*[n for axis in zip(*pts) for n in (min(axis),max(axis))])
def convert(i):
 d,p=pair(i)
 b,obj=load(d,76);sb,src=load(p,88)
 dest=lights(d);orig=lights(p)
 assert len(dest)==3 and len(orig)>=2
 roots=[struct.unpack_from('<I',db(d),a-32)[0] for a,_,_ in tree(d)]
 shells=dict(w.shells(b,76));refs=list(w.shells(sb,88))
 a=bytearray(db(d));r=db(p)
 def points(buf,o,stride):
  return [(j,struct.unpack_from('<3f',buf,j)) for j in range(o,o+stride*struct.unpack_from('<I',buf,o-4)[0],stride)]
 anchors=points(r,96,84)
 for lod,root in enumerate(roots):
  target=shells.get(root,shells[1]);ref=refs[lod if root in shells else 0][1]
  def project(pt):
   return tuple(target[k]+(v-ref[k])*(target[k+1]-target[k])/(ref[k+1]-ref[k]) for k,v in zip([1,3,5],pt))
  if not lod:
   for off,(x,y,z) in points(a,92,80):
    opts=[v for _,v in anchors if v[2]*z>0]
    if not opts:continue
    pt=min(opts,key=lambda v:math.dist(project(v),(x,y,z)))
    if pt[0]*x<0:pt=(-pt[0],pt[1],pt[2])
    struct.pack_into('<3f',a,off,*project(pt))
  mat=next(struct.unpack_from('<H',c,2)[0] for c,v,t in obj[root][0] if c[2:4]!=b'\xff\xff')
  source={**orig[1],**orig[0],**orig[min(lod,len(orig)-1)]}
  def add(key):
   j,offset=source.get(key,orig[0].get(key))
   slot,local=dest[lod].get(key,(root,(0,0,0)))
   new=[[],[]]
   for k,part in enumerate(src[j]):
    for c,v,t in part:
     c=c.copy();v=v.copy();c[1]&=15
     if c[2:4]!=b'\xff\xff':struct.pack_into('<H',c,2,mat)
     for m,pt in enumerate(xyz(v,c)):
      projected=project([x+y for x,y in zip(pt,offset)])
      struct.pack_into('<3f',v,12*m,*(x-y for x,y in zip(projected,local)))
     new[k].append((c,v,t))
     if i==15 and key.startswith('BRAKE'):
      other=v.copy()
      for m,(x,y,z) in enumerate(xyz(v,c)):
       struct.pack_into('<f',other,m*12,-x-2*local[0])
      strips=bytearray();off=0
      while off<len(t):
       size=struct.unpack_from('<H',t,off)[0];off+=2
       strips+=struct.pack('<H',size+1)+t[off:off+2]+t[off:off+size*2];off+=size*2
      new[k].append((c,other,strips))
   if not any(new):raise ValueError((i,lod,key,j))
   if slot==root:
    for k in range(2):obj[root][k].extend(new[k])
   else:
    obj[slot]=new;bounds(b,slot,new)
   return [pt for part in new for c,v,t in part for pt in xyz(v,c)]
  pts=add('HEADLIGHTS_OFF')
  assert min(x for x,y,z in pts)<-.1 and max(x for x,y,z in pts)>.1 and min(z for x,y,z in pts)>.3,(i,lod,pts[:2])
  for kind in ['BRAKE_LIGHTS','REVERSE_LIGHTS']:
   for state in ['_ON','_OFF']:
    key=kind+state
    if key not in source and key not in orig[0]:continue
    if state=='_ON' and key not in dest[lod]:continue
    pts=add(key)
    assert max(z for x,y,z in pts)<.2,(i,lod,key,pts[:2])
  if i==0:
   # The T has effect positions but no separate toggled stop lens in FR3.
   for key,(j,local) in dest[lod].items():
    if not key.startswith('BRAKE'):continue
    for part in obj[j]:
     for c,v,t in part:
      for m,(x,y,z) in enumerate(xyz(v,c)):
       struct.pack_into('<3f',v,m*12,x*1.1,y+.14,-1.88)
    bounds(b,j,obj[j])
  bounds(b,root,obj[root])
 mesh,verts=save(b,obj)
 assert list(w.anchors(a))==list(w.anchors(db(d)))
 return {str(d/'3dobjs.xbx'):mesh,str(d/'3dobjsp.xbx'):verts,str(d/'3dobjdb.bin'):bytes(a)}
def build():
 out={}
 for i in range(24):out.update(convert(i))
 assert len(out)==72
 return out
