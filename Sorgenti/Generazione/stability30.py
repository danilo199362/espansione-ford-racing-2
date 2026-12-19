from pathlib import Path as P
import re,hashlib,struct,zlib,math
import profiles27 as g,patch271
from chassis29 import block
s=P(__file__).parent
def chassis(root=P('.')):
 out={}
 cars=g.blocks(root,'CARDATA')
 models=re.findall(r'{(\d+),(\d+),"(\w+)"',(s/'models.inc').read_text())
 assert len(models)==24
 for n,sha in [('BODYDATA','b40236172898308fd004b09cfce687885cb9f6533179cdfd02942634e317adb2'),('CARSETUP','6ade72bbf0b8de69451053d356e99e0327bafd937226c166524664c39a27950a'),('TYREDATA','7028fca51f435c1d1a621e5025b07e277a77842af9ec492d140e9a02cd5788f2')]:
  path=g.base+n+'.DAT'
  raw=(root/path).read_bytes()
  if n!='CARSETUP':assert hashlib.sha256(raw).hexdigest()==sha
  orig=t=raw.decode('latin1')
  db=g.blocks(root,n)
  def make(k,v):
   tag='CAR_TYPE' if n=='CARSETUP' else 'TYPE'
   return ':'+tag+' '+k+'\r\n'+v.strip().replace('\n','\r\n')+'\r\n\r\n'
  for i,(idx,group,shape) in enumerate(models[2:],2):
   name=list(cars)[int(idx)]
   key=f'X{i:02d}'
   if n=='BODYDATA':
    assert g.field(db[name],'OBJECT_3D_SHAPE')==shape
    v=re.sub(r':OBJECT_3D_SHAPE\s+\S+',':OBJECT_3D_SHAPE '+key,db[name])
   elif n=='CARSETUP':
    v=db[name]
    gears=db[key].split(':GEARING_ARRAY')[1].split(':BRAKE_PAD_FRICTION')[0]
    v=v[:v.index(':GEARING_ARRAY')]+':GEARING_ARRAY'+gears+v[v.index(':BRAKE_PAD_FRICTION'):]
   else:
    # Preserve the physical wheel dimensions used by the converted meshes.
    for prefix,axle in [('X','FRONT'),('Y','BACK')]:
     k=prefix+key[1:]
     source=g.field(cars[name],'CAR_'+axle+'_TYRE_TYPE')
     v=db[source]
     for prop in ['RADIUS','WIDTH']:
      v,count=re.subn(':'+prop+r'\s+\S+',':'+prop+' '+g.field(db[k],prop),v)
      assert count==1,(k,source,prop)
     t=t.replace(block(t,n,k),make(k,v))
    continue
   t=t.replace(block(t,n,key),make(key,v))
  if n=='BODYDATA':
   for k in ['XP00','XP01','XP02']:t=t.replace(block(t,n,k),'')
   assert not re.search(r':INHERIT_TYPE\s+XP',t)
   m,c=patch271.counts(t.encode('latin1'));print(m,c)
   assert m<=1650 and c<=512
  assert t.split('// XP27')[0]==orig.split('// XP27')[0]
  for k in ['X00','X01']+(['Y00','Y01'] if n=='TYREDATA' else []):
   assert block(t,n,k)==block(orig,n,k)
  out[path]=t.encode('latin1')
 return out
def spark():
 # Warm radial particle in BC2. Each level ends on a complete block.
 buf=bytearray()
 for n in (32,16,8,4):
  for y in range(0,n,4):
   for x in range(0,n,4):
    alpha=idx=0
    for i in range(16):
     r=math.hypot((x+i%4+.5)*2/n-1,(y+i//4+.5)*2/n-1)
     f=max(0,1-r)
     alpha|=round(15*min(1,f*1.6))<<(4*i)
     idx|=(0 if r<.19 else 2 if r<.4 else 3 if r<.7 else 1)<<(2*i)
    buf+=struct.pack('<QHHI',alpha,0xfdc6,0x0000,idx)
 return bytes(buf)
def tracks(routes,root=P(".")):
 out={}
 for tag in routes:
  assert re.fullmatch('(ALAS|ENG|PAC|JAP|OVAL)[ABC12][FR]',tag)
  path='3DDATA/TRACKS/'+tag+'/textures.dxt'
  raw=(root/path).read_bytes()
  d=zlib.decompress(raw[4:])
  token=b'\x06\0\0\0SPARK\0'
  assert d.count(token)==1
  j=d.index(token)+len(token)
  kind,lod,size,w,h,tex,avg=struct.unpack_from('<7I',d,j)
  assert (kind,lod,w,h,avg)==(2,5,128,128,4294249484)
  end=j+28+10920
  assert d[end+8:end+14]==b'GRASS\0',(tag,d[end:end+22])
  data=d[:j]+struct.pack('<7I',3,3,size,32,32,tex,0x00402406)+spark()+d[end:]
  assert len(data)==len(d)-10920+1360
  out[path]=struct.pack('<I',len(data))+zlib.compress(data,5)
 assert len(out)==26
 return out
