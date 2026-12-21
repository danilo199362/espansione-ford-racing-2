from pathlib import Path as P
import struct,re,shutil,zlib,json
def db(b):
 n=struct.unpack_from('<I',b,4)[0]
 marks=[m.start() for m in re.finditer(b'\xff'*16,b)]
 assert len(marks)==n,(len(marks),n)
 out=bytearray(struct.pack('<I',17)+b[4:60]+b[64:72])
 for i,(start,end) in enumerate(zip(marks,marks[1:]+[len(b)])):
  j=start+24
  idx,l=struct.unpack_from('<II',b,start+16)
  assert idx<n
  out.extend(b[start:j])
  for k in range(l):
   out.extend(b[j:j+56]+b[j+60:j+84]);j+=84
  out.extend(b[j:end])
 return bytes(out)
def convert(b,layout):
 raw=db(b)
 start=layout['tail'];tail=raw[start:]
 l=struct.unpack_from('<I',b,60)[0]
 if l:
  n,k=struct.unpack_from('<II',tail)
  tail=tail[8+n*4+k*24+l*4:]
 n,k=struct.unpack_from('<II',tail);j=8+n*4+k*24
 cams=tail[j:]
 n,k=struct.unpack_from('<II',cams)
 assert len(cams)==8+100*n+k
 i=8
 for _ in range(n):
  typ,frames,sz=struct.unpack_from('<III',cams,i)
  assert not frames and sz<256,(typ,frames,sz)
  i+=100+sz
 assert i==len(cams)
 return raw[:start]+tail[:j]+struct.pack('<III',n,0,k)+cams[8:]
# Only these eight layouts use their first scene link solely for cones.
# Other tracks use RUBBER for unrelated props, including Pacific wheels.
CONE_LINKS = {tag: b'RUBBER' for tag in ('ENGAF','ENGAR','ENGBF','ENGBR','ENGCF','ENGCR')}
CONE_LINKS.update(JAPAF=b'PLASTIC', JAPAR=b'PLASTIC')

def info(d,tag=None):
 i=4;off=struct.unpack_from('<I',d,8)[0];groups=[]
 while i<off:
  n=struct.unpack_from('<I',d,i)[0]
  groups.append(struct.unpack_from('<%dI'%n,d,i+4))
  i+=4+n*4
 assert len(groups)==11 and not groups[-1] and i==off
 t=bytearray(struct.pack('<I',len(d)-4))
 for row in groups[:-1]:
  t+=struct.pack('<I',len(row))
  for pos in row:
   assert off<=pos<len(d)
   t+=struct.pack('<I',pos-4)
 t.extend(d[off:])
 if tag in CONE_LINKS:
  # Rewrite only the group 5 link. Keep mesh names, indices and offsets.
  pos=groups[5][0]-4
  label=CONE_LINKS[tag]+bytes(1)
  if (pos<off-4 or t[pos:pos+len(label)]!=label or
      sum(row.count(pos+4) for row in groups)!=1):
   raise ValueError(tag+' unexpected cone link')
  t[pos:pos+len(label)]=b'CONE'.ljust(len(label),bytes(1))
 return t
def prepare(source,mesh,out):
 routes=[]
 for folder in sorted(mesh.iterdir()):
  if not folder.is_dir():continue
  t=folder.name
  orig=source/'3ddata/tracks'/t
  layout=json.loads(P(__file__).with_name('Visibility.json').read_text())[t]
  b=distances(convert((orig/'3dobjdb.bin').read_bytes(),layout),layout)
  b=city_lamps(t,b)
  idx=info((orig/'bininfo.bin').read_bytes(),t)
  assert all((t+z).encode()+b'\0' in idx for z in ['_CUT_UP','_OBJECTS'])
  surface={'TARMAC':0,'KERB':1,'GRASS':2,'GRAVEL':3,'CONCRETE':4,'DIRT':5,'SNOW':5}
  names=re.findall('"([^"]+)"',(orig/'3dmodels.txt').read_text('latin1').split('Valid texture names:')[-1])
  rows=[':NAME '+n+'\r\n:TYPE '+str(surface[n.split('_')[0]]) for n in names if n.split('_')[0] in surface and len(n)<32]
  assert rows
  stt=':START\r\n\r\n:NUMBER %d\r\n'%len(rows)+'\r\n'.join(rows)+'\r\n\r\n:END\r\n'
  dest=out/'3DDATA/TRACKS'/t
  dest.mkdir(parents=True,exist_ok=True)
  (dest/'3DOBJDB.BIN').write_bytes(b)
  (dest/'BININFO.BIN').write_bytes(idx)
  (dest/(t+'.STT')).write_bytes(stt.encode('ascii'))
  for name in ['3dobjs.xbx','3dobjsp.xbx','textures.dxt','3dmodels.txt']:
   shutil.copyfile(folder/name,dest/name)
  for sub,ext in [('3DDATA/TRACKS/CONFIGS','.cfg'),('DATA/ASCII/TRACKS','.dat')]:
   (out/sub).mkdir(parents=True,exist_ok=True)
   shutil.copyfile(folder/(t+ext),out/sub/(t+ext))
  routes.append(t)
  print(t,struct.unpack_from('<I',b,4)[0],len(rows))
 assert len(routes)==26
 return routes

def distances(raw,layout):
 # Offsets identify visibility fields in the validated track, never vertex data.
 out=bytearray(raw)
 for op in ('extend','750','800'):
  for off in layout.get(op,()):
   old=struct.unpack_from('<f',out,off)[0]
   assert 0<=old<=800
   value=min(750.,max(old*1.65,old+135.)) if op=='extend' else float(op)
   struct.pack_into('<f',out,off,value)
 return bytes(out)

def city_lamps(tag,raw):
 # Validated FR2 layout after conversion. The lamp heads share one flare LOD.
 # Keep the existing light sprites visible out to the posts' last visible LOD.
 if tag not in ('JAPAF','JAPAR'):return raw
 base,first,mesh=(150552,216,744) if tag=='JAPAF' else (138368,218,685)
 def fields(fmt,pos):
  return struct.unpack_from('<'+fmt,raw,pos)
 limits=[]
 for n,off in enumerate((base,base+112,base+328)):
  if raw[off:off+16]!=b'\xff'*16 or fields('I',off+16)!=(first+n,):
   raise ValueError(tag+' unexpected lamp object')
  if n<2:
   m=mesh+n*3
   if fields('5I',off+92)!=(4,m,m+1,m+2,0) or fields('I3f',off+44)!=(4,0.,50.,100.):
    raise ValueError(tag+' unexpected post detail levels')
   limits.append(fields('f',off+60)[0])
  elif fields('Iff',off+44)!=(2,0.,200.) or fields('3I',off+84)!=(2,mesh+8,0):
   raise ValueError(tag+' unexpected lamp flare')
 if limits[0]!=limits[1] or not 200.<limits[0]<=750.:
  raise ValueError(tag+' invalid post visibility')
 out=bytearray(raw)
 struct.pack_into('<f',out,base+328+52,limits[0])

 # The FR2 cell renderer draws 0xffff objects first. It skips the separate
 # 0xfffe list for distant cells, before evaluating individual mesh LODs.
 # Submit just LAMP_FLARE in the same list as LAMP_POST2 and LAMP. Retain
 # the original transparent material, placement, orientation and LOD limit.
 group,end,count=(114920,149832,1072) if tag=='JAPAF' else (105088,137648,999)
 row=group+356+8*fields('I',group+352)[0]
 if fields('I',row)!=(count,) or row+4+32*count+40!=end or raw[end:end+16]!=b'\xff'*16:
  raise ValueError(tag+' unexpected city object table')
 seen=[0,0,0]
 for i in range(count):
  pos=row+4+32*i
  obj,group_id=fields('II',pos)
  if not first<=obj<=first+2:continue
  kind=obj-first
  if group_id!=(0xfffe if kind==2 else 0xffff):
   raise ValueError(tag+' unexpected lamp render group')
  seen[kind]+=1
  if kind==2:struct.pack_into('<I',out,pos+4,0xffff)
 if seen!=[160,41,240]:raise ValueError(tag+' unexpected city lamp counts')
 return bytes(out)
