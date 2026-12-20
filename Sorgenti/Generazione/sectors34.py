from pathlib import Path
import math,struct,zlib,collections,re
import sys;sys.path.insert(0,str(Path(__file__).parent))
from wheels19 import mesh
from wheels28 import raw,pack
def clip(poly,k,bound,sign):
 out=[]
 a=poly[-1]
 for b in poly:
  if (a[k]-bound)*(b[k]-bound)<0:
   t=(bound-a[k])/(b[k]-a[k])
   c=[x+(y-x)*t for x,y in zip(a,b)];c[k]=bound
   out.append(tuple(c))
  if (b[k]-bound)*sign>=0:out.append(b)
  a=b
 return out
def area(a,b,c):
 x,y,z=a[:3];u,v,w=b[0]-x,b[1]-y,b[2]-z;r,s,t=c[0]-x,c[1]-y,c[2]-z
 return math.hypot(v*t-w*s,w*r-u*t,u*s-v*r)
def pieces(tri):
 xs=[v[0] for v in tri];zs=[v[2] for v in tri]
 for x in (0,-64,64):
  if x and (min(xs)>=-32 if x<0 else max(xs)<=32):continue
  for z in (0,-64,64):
   if z and (min(zs)>=-32 if z<0 else max(zs)<=32):continue
   p=tri
   for k,h in ((0,x),(2,z)):
    for side in (-1,1):
     if p:p=clip(p,k,h+32*side,-side)
   for i in range(2,len(p)):
    a,b,c=p[0],p[i-1],p[i]
    ar=area(a,b,c)
    if ar>1e-8:yield x,z,ar,(a,b,c)
def parse(p):
 b=raw(p/'3dobjs.xbx');d=raw(p/'3dobjsp.xbx')
 count=struct.unpack_from('<I',b)[0]
 desc=[bytearray(b[4+j*76:80+j*76]) for j in range(count)]
 centres=[struct.unpack_from('<ff',a,68) for a in desc]
 ids=[j for j,(x,z) in enumerate(centres) if (x or z) and x%64==0 and z%64==0]
 cells={centres[j]:j for j in range(min(ids),max(ids)+1)}
 assert len(cells)==max(ids)-min(ids)+1 and len(cells)-len(ids)<=1
 q=0;rows=[]
 for j,k,f,tr,o,l in mesh(p):
  n,h=struct.unpack_from('<HH',b,o+4)
  size=n*((16 if f>>16==65535 else 20)+(4 if f&64 else 0)+(4 if f&128 else 0)+(20 if f&2048 else 0))
  rows.append((j,k,f,bytes(b[o:o+l]),d[q:q+size],n,h))
  q+=size
 assert q==len(d)
 t=o+l
 for j,k,f,hdr,v,n,h in rows:
  start=t;strips=[]
  for _ in range(h):
   sz=struct.unpack_from('<H',b,t)[0];t+=2
   strip=struct.unpack_from('<%dH'%sz,b,t);t+=2*sz
   assert max(strip)<n and sz>=3
   strips.append(strip)
  yield desc,cells,centres,j,k,f,hdr,v,n,strips,b[start:t]
 assert t==len(b)
def convert(p):
 keep=collections.defaultdict(list);add=collections.defaultdict(list)
 ext=collections.defaultdict(list);moved=0;skips=0
 for desc,cells,centres,j,k,f,hdr,v,n,strips,idx in parse(p):
  if cells.get(centres[j])!=j or not any(abs(x)>32.00001 or abs(z)>32.00001 for x,y,z in struct.iter_unpack('<fff',v[:12*n])):
   keep[j,k].append((hdr,v,idx));continue
  assert not f&2048 
  x0,z0=centres[j]
  planes=len(v)//(4*n)-4
  vv=[struct.unpack_from('<fff',v,12*i)+struct.unpack_from('<4B',v,12*n+4*i)+sum((struct.unpack_from('<hh',v,(16+4*l)*n+4*i) for l in range(planes)),()) for i in range(n)]
  key=hdr[:4]+bytes(4)+hdr[8:]
  for strip in strips:
   for h in range(2,len(strip)):
    tri=(vv[strip[h-2]],vv[strip[h-1]],vv[strip[h]])
    if h%2:tri=tri[1],tri[0],tri[2]
    if all(abs(a[0])<=32 and abs(a[2])<=32 for a in tri):
     add[j,k,key].append(tri);continue
    parts=list(pieces(tri))
    if abs(sum(row[2] for row in parts)-area(*tri))>1.e-5:
     skips+=1;add[j,k,key].append(tri);continue
    for x,z,ar,t in parts:
     if (x0+x,z0+z) not in cells:
      # No active sector beyond the edge. Keep only the outer fragment here.
      x=z=0;skips+=1
     slot=cells[x0+x,z0+z]
     if x or z:
      t=tuple((a[0]-x,a[1],a[2]-z)+a[3:] for a in t)
      ext[slot].extend(t);moved+=1
     add[slot,k,key].append(t)
 for (j,k,key),tris in add.items():
  def flush():
   stripsOut=[]
   for i in range(0,len(indices),3):
    a,b,c=indices[i:i+3]
    if stripsOut:
     last=stripsOut[-1]
     u,w=last[-2:]
     if len(last)%2:u,w=w,u
     if (a,b)==(u,w):last.append(c);continue
     if (b,c)==(u,w):last.append(a);continue
     if (c,a)==(u,w):last.append(b);continue
    stripsOut.append([a,b,c])
   n=len(ids);h=bytearray(key);struct.pack_into('<HH',h,4,n,len(stripsOut))
   data=bytearray()
   for v in ids:data.extend(struct.pack('<fff',*v[:3]))
   for v in ids:data.extend(bytes(map(round,v[3:7])))
   for i in range(7,len(v),2):
    for v in ids:data.extend(struct.pack('<hh',round(v[i]),round(v[i+1])))
   keep[j,k].append((h,data,b''.join(struct.pack('<%dH'%(len(group)+1),len(group),*group) for group in stripsOut)))
  ids={};indices=[]
  for tri in tris:
   if len(ids)>240 or len(indices)>=720:
    flush();ids={};indices=[]
   indices.extend(ids.setdefault(v,len(ids)) for v in tri)
  if ids:flush()
 rows=[]
 for j,a in enumerate(desc):
  if j in ext:
   bounds=list(struct.unpack_from('<7f',a))
   for v in ext[j]:
    bounds[0]=max(bounds[0],math.hypot(*v[:3]))
    for i,c in enumerate(v[:3]):
     bounds[1+2*i]=min(bounds[1+2*i],c);bounds[2+2*i]=max(bounds[2+2*i],c)
   struct.pack_into('<7f',a,0,*bounds)
  for k in range(2):
   g=keep[j,k];off=28+16*k
   struct.pack_into('<H',a,off,len(g));struct.pack_into('<I',a,off+8,len(rows))
   rows.extend(g)
 b=struct.pack('<I',len(desc))+b''.join(desc)+b''.join(i[0] for i in rows)+b''.join(i[2] for i in rows)
 d=b''.join(i[1] for i in rows)
 print(p.name,moved,skips,len(rows),len(b),len(d),flush=True)
 assert len(b)<0x400000 and len(d)<0x600000 and len(rows)<65536
 return pack(b),pack(d)
def tracks():
 return sorted(p for p in Path('3ddata/tracks').iterdir() if re.fullmatch('(JAP|ALAS|ENG|PAC)[ABC][FR]|OVAL[12]F',p.name.upper()))

def city_lamp_faces(p):
 # Reverse races can use JAPAF with a reversed line. Apply to both scenes.
 # Each four-index strip has triangles (a,b,c) and (c,b,d).
 # (d,b,c,a) reverses both faces on the same diagonal. Reuse the material,
 # vertices and UVs, retaining the two front strips and the original draw call.
 obj,tex={'JAPAF':(752,63),'JAPAR':(693,65)}[p.name.upper()]
 b=raw(p/'3dobjs.xbx')
 rows=list(mesh(p))
 pos=rows[-1][4]+rows[-1][5]
 found=None
 for j,k,flags,_,off,length in rows:
  start=pos
  n,count=struct.unpack_from('<HH',b,off+4)
  for _ in range(count):
   size=struct.unpack_from('<H',b,pos)[0]
   pos+=2+size*2
  if j!=obj:continue
  if found or (k,flags,n,count)!=(1,(tex<<16)|5,8,2):
   raise ValueError('Unexpected City Highway lamp material')
  if b[start:pos]!=struct.pack('<10H',4,0,1,2,3,4,4,5,6,7):
   raise ValueError('Unexpected City Highway lamp faces')
  found=off,pos
 if not found or pos!=len(b) or len(b)+20>=0x400000:
  raise ValueError('Invalid City Highway strip table')
 off,end=found
 struct.pack_into('<H',b,off+6,4)
 b[end:end]=struct.pack('<10H',4,3,1,2,0,4,7,5,6,4)
 return pack(b)
