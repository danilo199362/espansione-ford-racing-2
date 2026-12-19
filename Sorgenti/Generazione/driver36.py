from lights31 import *
def tris(obj):
 for part in obj:
  for c,v,t in part:
   pts=xyz(v,c);o=0
   while o<len(t):
    n=struct.unpack_from('<H',t,o)[0];o+=2
    strip=[pts[r] for r in struct.unpack_from('<%dH'%n,t,o)];o+=2*n
    yield from zip(strip,strip[1:],strip[2:])
def roof(ts,x,z):
 top=0
 for (a,y,b),(c,u,d),(e,v,f) in ts:
  det=(c-a)*(f-b)-(e-a)*(d-b)
  if abs(det)<1e-8:continue
  m=((x-a)*(f-b)-(z-b)*(e-a))/det
  n=((z-b)*(c-a)-(x-a)*(d-b))/det
  if min(m,n,1-m-n)>=-1e-5:top=max(top,y+m*(u-y)+n*(v-y))
 return top
def target(d,p):
 dst=dict(w.shells(w.raw(d/'3dobjs.xbx'),76))[1]
 src=dict(w.shells(w.raw(p/'3dobjs.xbx'),88))[1]
 j,off=next(tree(p))[2]['HELMET']
 pts=[pt for part in load(p,88)[1][j] for c,v,t in part for pt in xyz(v,c)]
 return tuple(dst[k]+(v+(min(ax)+max(ax))/2-src[k])*(dst[k+1]-dst[k])/(src[k+1]-src[k]) for k,v,ax in zip((1,3,5),off,zip(*pts)))
def groups(obj):
 g=collections.defaultdict(set)
 for tri in tris(obj):
  for pt in tri:g[pt].update(tri)
 while g:
  stack=[next(iter(g))];nodes=set()
  while stack:
   v=stack.pop()
   if v in nodes:continue
   nodes.add(v);stack.extend(g.pop(v))
  yield nodes

def opaque(pts,normals,strips,color):
 assert len(pts)<256 and len(pts)==len(normals) and strips
 c=bytearray(struct.pack('<IHHIII',0xffff0000,len(pts),len(strips),0,0,color))
 v=bytearray(b''.join(struct.pack('<3f',*p) for p in pts)+b''.join(normals))
 t=bytearray(b''.join(struct.pack('<H%dH'%len(r),len(r),*r) for r in strips))
 return c,v,t
def suit(obj,nodes):
 pts=[];ns=[];strips=[]
 for part in obj:
  for c,v,t in part:
   vs=xyz(v,c)
   if not nodes.intersection(vs):continue
   keep=bytearray();o=cnt=0;idx={}
   while o<len(t):
    start=o;n=struct.unpack_from('<H',t,o)[0];o+=2
    strip=struct.unpack_from('<%dH'%n,t,o);o+=2*n
    if vs[strip[0]] not in nodes:
     keep.extend(t[start:o]);cnt+=1;continue
    for j in strip:
     assert vs[j] in nodes
     if j not in idx:
      idx[j]=len(pts);pts.append(vs[j])
      a=len(vs)*12+4*j;ns.append(v[a:a+4])
    strips.append([idx[j] for j in strip])

   t[:]=keep;struct.pack_into('<H',c,6,cnt)
  part[:]=[row for row in part if row[2]]
 return opaque(pts,ns,strips,0xff42608b)
def helmet(center):
 # Separate shell and front visor. Coordinates in local car space.
 pts=[];normals=[];parts=[[],[]]
 for h,r in [(-.128,.65),(-.084,.96),(-.025,1),(.048,.98),(.102,.73),(.135,.36),(.142,0)]:
  for k in range(12):
   a=math.pi*k/6
   dx,dy,dz=.124*r*math.sin(a),h,.144*r*math.cos(a)
   pts.append(tuple(x+y for x,y in zip(center,(dx,dy,dz))))
   normals.append(struct.pack('<bbbB',*[round(126*v/math.hypot(dx,dy,dz)) for v in (dx,dy,dz)],0))
 for j in range(6):
  for k in range(12):
   a=j*12+k;b=j*12+(k+1)%12
   parts[int(j==2 and k in (0,1,10,11))].append([a,b,a+12,b+12])
 return [opaque(pts,normals,strips,color) for strips,color in zip(parts,[0xffe6e5df,0xff182336])]
def build(i):
 d,p=pair(i)
 b,obj=load(d,76);b=bytearray(b)
 a=bytearray(db(d));x,y,z=target(d,p)
 opened=i in (1,2,5,9,12)
 for lod,(start,end,ids) in enumerate(tree(d)):
  root=struct.unpack_from('<I',a,start-32)[0]
  shell=obj[root]
  if opened:
   gs=[g for g in groups(shell) if 40<=len(g)<=90 and any(abs(j-x)<.08 and -.16<k-y<.1 and -.08<l-z<.08 for j,k,l in g)]
   if gs:
    assert len(gs)==1
    body=suit(shell,gs[0])
   else:assert lod==2 and i in (1,9)
   shell[0].append(body)
   if lod==2 and i==5:
    baked,=[g for g in groups(shell) if len(g)==23 and any(abs(j-x)<.1 and 0<k-y<.16 and abs(l-z)<.1 for j,k,l in g)]
    suit(shell,baked)
  if 'HELMET' in ids:
   j,off=ids['HELMET'];assert j and j!=root
   pts=[pt for part in obj[j] for c,v,t in part for pt in xyz(v,c)]
   mid=[(min(r)+max(r))/2 for r in zip(*pts)]
   scale=min(1.13,.27/(max(v[1] for v in pts)-min(v[1] for v in pts)))
   ts=list(tris(shell));cy=y
   if not opened:
    heights=[roof(ts,x+dx,z+dz) for dx in (-.09,0,.09) for dz in (-.10,0,.10)]
    if min(heights)>y+.06:cy=min(y,min(heights)-.168)
   key=struct.pack('<II3f',j,1,*off)
   assert a.count(key,start,end)==1
   pos=a.index(key,start,end)+8
   mount=(x,cy-.118,z)
   struct.pack_into('<3f',a,pos,*mount)
   for part in obj[j]:
    for c,v,t in part:
     for m,pt in enumerate(xyz(v,c)):
      struct.pack_into('<3f',v,12*m,*[(r-base)*scale+h for r,base,h in zip(pt,mid,(0,.118,0))])
   bounds(b,j,obj[j])
  elif lod<2 or (i==9 and lod==2):
   shell[0].extend(helmet((x,y,z)))
  bounds(b,root,shell)
 assert list(w.anchors(a))==list(w.anchors(db(d)))
 mesh,verts=save(b,obj)
 return {d/'3dobjs.xbx':mesh,d/'3dobjsp.xbx':verts,d/'3dobjdb.bin':bytes(a)}
