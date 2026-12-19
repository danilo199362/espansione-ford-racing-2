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
def info(d):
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
 return t+d[off:]
def prepare(source,mesh,out):
 routes=[]
 for folder in sorted(mesh.iterdir()):
  if not folder.is_dir():continue
  t=folder.name
  orig=source/'3ddata/tracks'/t
  layout=json.loads(P(__file__).with_name('Visibility.json').read_text())[t]
  b=distances(convert((orig/'3dobjdb.bin').read_bytes(),layout),layout)
  idx=info((orig/'bininfo.bin').read_bytes())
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
