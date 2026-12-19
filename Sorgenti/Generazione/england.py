from pathlib import Path as P
import re,struct,zlib,math,collections,hashlib
import sectors34 as sec,wheels28 as w
def textures(p):
 d=w.raw(p/'textures.dxt');i,j,k=struct.unpack_from('<III',d);base=12+1024*(i+k)+64*j
 names=[]
 for m in re.finditer(rb'(?=([\x02-\x7f]\0\0\0)([ -~]{1,126})\0)',d[base+8:]):
  if m[1][0]!=len(m[2])+1:continue
  kind,l,_,W,H=struct.unpack_from('<5I',d,base+8+m.start()+5+len(m[2]))
  if 1<=W<=2048 and 1<=H<=2048 and not W&W-1 and not H&H-1:names.append(m[2].decode())
 assert len(names)==struct.unpack_from('<I',d,base)[0],(p,len(names),d[base])
 return names
def rails(p):
 orig=(p/'3dobjsp.xbx')
 vtx=w.raw(orig);q=0;heads=[];indices=[];ends={};found=[]
 # Pairs of pavement edge indices along each rail, in increasing cross-road order.
 pairs={89:((57,59,78,66,76,65),(51,53,71,85,69,88)),
        55:((45,38,46,35),(39,53,40,54)),
        82:((47,52,49,54,51,56),(62,40,60,42,58,44))}
 for desc,cells,centres,j,k,f,hdr,v,n,strips,idx in sec.parse(p):
  base=q;q+=len(v)
  if (j,n) in [(41,89),(55,55),(55,82)] and f==0xe0600:
   found.append(n)
   assert len(v)==n*20 and len(strips)=={89:32,55:28,82:15}[n]
   def pos(i):
    x,y,z=struct.unpack_from('<fff',vtx,base+12*i)
    return (x+centres[j][0],y,z+centres[j][1])
   # Replace the exposed rail web and top with one continuous running surface.
   # Duplicate boundary vertices only for rail texture coordinates.
   new=[]
   if n==89:free=iter([4,5,6,7,8,9,14,15,16,17,18,19])
   elif n==82:free=iter([4,5,6,7,12,13,14,15,16,17,18,19])
   else:free=iter(range(8))
   for side,pair in enumerate(pairs[n]):
    strip=[]
    for r,i in enumerate(pair):
     x,y,z=pos(i);assert 26.41<y<26.46
     t=next(free);strip.append(t)
     vtx[base+12*t:base+12*t+12]=vtx[base+12*i:base+12*i+12]
     d=(x+680)*.515+(z+672)*.857
     struct.pack_into('<hh',vtx,base+16*n+4*t,round(-70*(d+.4)),735 if r%2 else 662)
     vtx[base+12*n+4*t:base+12*n+4*t+4]=v[12*n+4*i:12*n+4*i+4]
    ends[n,side]=[pos(i) for i in strip]
    for h in range(len(strip)-2):
     a,b,c=map(pos,strip[h:h+3])
     u=[b[t]-a[t] for t in range(3)];v1=[c[t]-a[t] for t in range(3)]
     normal=[u[t-2]*v1[t-1]-u[t-1]*v1[t-2] for t in range(3)]
     assert normal[1]*(-1)**h>0 and abs(normal[1])/math.hypot(*normal)>.999,(n,normal)
    new.append(strip)
    if n==89:
     a=side*10;new.extend([(a,a+1,a+2,a+3),(a+2,a+3,*strip[:2])])
    if n==82:
     a=side*8;new.extend([(a,a+1,a+2,a+3),(*strip[-2:],a+3,a+2)])
   new.extend(strips[{89:17,82:6,55:17}[n]:])
   hdr=bytearray(hdr);struct.pack_into('<H',hdr,6,len(new))
   idx=b''.join(struct.pack('<%dH'%(len(row)+1),len(row),*row) for row in new)
  heads.append(hdr);indices.append(idx)
 assert q==len(vtx) and sorted(found)==[55,82,89]
 for side in range(2):
  assert ends[89,side][-2:]==ends[55,side][:2] and ends[55,side][-2:]==ends[82,side][:2]
 mesh=struct.pack('<I',len(desc))+b''.join(desc)+b''.join(heads)+b''.join(indices)
 return {p/'3dobjs.xbx':w.pack(mesh),p/'3dobjsp.xbx':w.pack(vtx)}

# Selected tree groups on the outside of the English bend.
groups={key:key-18 for key in (544,559,570,580,598,599,600,606,642,643,682,683,734,778,779,781,829,830,832,836)}
def matrix(tag,mid):
 raw=(P('3DDATA/TRACKS')/tag/'3dobjdb.bin').read_bytes()
 at={811:114784,812:114752,813:114720}[mid]
 x,y,z,angle,pitch,roll,obj=struct.unpack_from('<6fI',raw,at)
 assert obj==mid+17 and not pitch and not roll
 c,s=struct.unpack('<ff',struct.pack('<ff',math.cos(angle),math.sin(angle)))
 return (c,0.,s,0.,0.,1.,0.,0.,-s,0.,c,0.,x,y,z,1.)
def leaves(tag):
 p=P('3DDATA/TRACKS')/tag;tex=textures(p)
 mids=set(groups.values())
 heads=[];inds=[];seen=set()
 for desc,cells,c,j,k,f,hdr,v,n,strips,idx in sec.parse(p):
  if j in mids and f>>16<len(tex) and tex[f>>16].startswith('TREE') and 'BARK' not in tex[f>>16]:
   assert not f&0x600 and len(strips)*2<256
   # Make single-sided leaf cards visible from the back by reversing strip parity.
   hdr=bytearray(hdr);struct.pack_into('<H',hdr,6,2*len(strips))
   idx+=b''.join(struct.pack('<%dH'%(len(row)+2),len(row)+1,row[0],*row) for row in strips)
   seen.add(j)
  heads.append(hdr);inds.append(idx)
 assert {811,814,818,624,588}<=seen
 print(tag,len(seen),'canopy groups')
 return p/'3dobjs.xbx',w.pack(struct.pack('<I',len(desc))+b''.join(desc)+b''.join(heads)+b''.join(inds))
def trees(tag):
 p=P('3DDATA/TRACKS')/tag

 assert len(groups)==20
 db=p/'3dobjdb.bin';raw=bytearray(db.read_bytes())
 mesh=p/'3dobjs.xbx';b=bytearray(w.raw(mesh))
 # Keep both detail slots populated and pad local mesh bounds for the second
 # clipping pass. Only non-terrain models, never the driving surface.
 marks=[x.start() for x in re.finditer(b'\xff'*16,raw)]
 done=set()
 for i,j in zip(marks,marks[1:]+[len(raw)]):
  k=struct.unpack_from('<I',raw,i+16)[0]
  if k not in groups:continue
  mid=groups[k]
  key=struct.pack('<III',2,mid,0)
  assert raw.count(key,i,j)==1,(k,mid)
  struct.pack_into('<I',raw,raw.index(key,i,j)+8,mid)
  off=4+76*mid
  bounds=list(struct.unpack_from('<7f',b,off))
  assert struct.unpack_from('<ff',b,off+68)==(0.,0.)
  for l in range(1,7):bounds[l]+=(-45 if l%2 else 45)
  bounds[0]=max(bounds[0],math.hypot(*(max(abs(x),abs(y)) for x,y in zip(bounds[1::2],bounds[2::2]))))
  struct.pack_into('<7f',b,off,*bounds)
  done.add(k)
 assert done==groups.keys()
 return {db:bytes(raw),mesh:w.pack(b)}
def relocate(tag):
 p=P('3DDATA/TRACKS')/tag;tex=textures(p)
 groups=[(829,811,matrix(tag,811))]
 assert {i for i,j,r in groups}=={829} and len(groups)==1
 transforms={j:r for i,j,r in groups}
 keep=collections.defaultdict(list);extra=collections.defaultdict(list)
 count=0
 for desc,cells,c,j,k,f,hdr,v,n,strips,idx in sec.parse(p):
  if j not in transforms or f>>16!=83:
   keep[j,k].append((hdr,v,idx));continue
  assert j==811 and n==32 and len(strips)==16 and tex[83]=='TREE_08_X'
  assert tex[f>>16].startswith('TREE') and len(v)==n*20 and not f&0x600
  r=transforms[j]
  assert r[15]==1
  pos=[tuple(r[12+l]+r[l]*x+r[4+l]*y+r[8+l]*z for l in range(3)) for x,y,z in struct.iter_unpack('<fff',v[:12*n])]
  parts=collections.defaultdict(list)
  for strip in strips:
   centre=tuple(sum(pos[i][l] for i in strip)/len(strip) for l in (0,2))
   dest=min(cells,key=lambda t:math.dist(t,centre))
   assert math.dist(dest,centre)<46
   parts[cells[dest]].append(strip)
  for dest,part in parts.items():
   remap={};indices=bytearray()
   for strip in part:
    ids=[remap.setdefault(i,len(remap)) for i in strip]
    indices+=struct.pack('<%dH'%(len(ids)+1),len(ids),*ids)
    count+=len(strip)-2
   h=bytearray(hdr);struct.pack_into('<IHH',h,0,f|0x400,len(remap),len(part))
   vtx=bytearray();x0,z0=c[dest]
   for i in remap:
    x,y,z=pos[i];local=(x-x0,y,z-z0)
    extra[dest].append(local);vtx+=struct.pack('<fff',*local)
   for base in (12*n,16*n):
    for i in remap:vtx+=v[base+4*i:base+4*i+4]
   keep[dest,k].append((h,vtx,indices))
 rows=[]
 for j,h in enumerate(desc):
  if j in extra:
   bounds=list(struct.unpack_from('<7f',h))
   for pt in extra[j]:
    bounds[0]=max(bounds[0],math.hypot(*pt)+.01)
    for l,a in enumerate(pt):
     bounds[1+l*2]=min(bounds[1+l*2],a-.01);bounds[2+l*2]=max(bounds[2+l*2],a+.01)
   struct.pack_into('<7f',h,0,*bounds)
  for k in range(2):
   g=keep[j,k];off=28+16*k
   assert len(g)<256
   struct.pack_into('<H',h,off,len(g));struct.pack_into('<I',h,off+8,len(rows))
   rows.extend(g)
 b=struct.pack('<I',len(desc))+b''.join(desc)+b''.join(x[0] for x in rows)+b''.join(x[2] for x in rows)
 d=b''.join(x[1] for x in rows)
 assert len(b)<0x400000 and len(d)<0x600000 and len(rows)<65536
 assert count==40 and len(extra)>=2
 print(tag,count,len(extra),'cells',len(rows),len(b),len(d))
 return {p/'3dobjs.xbx':w.pack(b),p/'3dobjsp.xbx':w.pack(d)}
def world(r,v):
 return tuple(r[12+l]+sum(v[h]*r[4*h+l] for h in range(3)) for l in range(3))
def bake(tag):
 p=P('3DDATA/TRACKS')/tag;tex=textures(p)
 transforms={i:matrix(tag,i) for i in [812,813]}
 db=p/'3dobjdb.bin';mesh=p/'3dobjs.xbx';stream=p/'3dobjsp.xbx'
 b=bytearray(w.raw(mesh));d=bytearray(w.raw(stream));a=bytearray(db.read_bytes())
 parts=collections.defaultdict(list);off=0
 for desc,cells,c,j,k,f,hdr,v,n,strips,idx in sec.parse(p):
  if j in transforms:
   assert tex[f>>16].startswith('TREE') and not f&0x600 and len(v)==n*20
   parts[j].extend((off+12*i,t) for i,t in enumerate(struct.iter_unpack('<fff',v[:12*n])))
  off+=len(v)
 assert off==len(d)
 proof={}
 for j,r in transforms.items():
  values=[t for _,t in parts[j]]
  shift=tuple((min(col)+max(col))/2 for col in zip(*values))
  pos=world(r,shift)
  assert 100<math.dist(r[12:15],pos)<300
  key=struct.pack('<fff',*r[12:15]);assert a.count(key)==1
  addr=a.index(key);assert struct.unpack_from('<I',a,addr+24)[0]==j+17
  struct.pack_into('<fff',a,addr,*pos)
  pts=[]
  for ofs,t in parts[j]:
   local=tuple(x-y for x,y in zip(t,shift))
   struct.pack_into('<fff',d,ofs,*local)
   proof[ofs]=(j,world(r,t));pts.append(local)
  bounds=[max(math.hypot(*pt) for pt in pts)+1]
  for col in zip(*pts):bounds.extend([min(col)-1,max(col)+1])
  assert bounds[0]<60
  struct.pack_into('<7f',b,4+j*76,*bounds)
  print('radius',j,bounds[0],len(pts))
 return {db:bytes(a),mesh:w.pack(b),stream:w.pack(d)},proof
