from pathlib import Path as P
import struct
def stops():
 import lights31 as l
 folder=P('3ddata/cars/MUSTCON')
 meta,objects=l.load(folder,76)
 for level in l.lights(folder)[:2]:
  for state,old,new in [('ON',178,255),('OFF',153,104)]:
   index=level['BRAKE_LIGHTS_'+state][0]
   part=objects[index][0]
   assert len(part)==1
   c,v,tri=part[0]
   assert c[16:]==bytes([old]*3+[255]) and c[0]==4
   if state=='ON':
    data=bytearray(v)
    for i,(x,y,z) in enumerate(l.xyz(v,c)):
     assert z < -1.9
     struct.pack_into('<f',data,12*i+8,z-.003)
    v=bytes(data)
   part[0]=(c[:16]+bytes([new]*3+[255]),v,tri)
 files=[folder/'3dobjs.xbx',folder/'3dobjsp.xbx']
 out=dict(zip(files,l.save(meta,objects)))
 import tempfile
 with tempfile.TemporaryDirectory() as tmp:
  for path,data in out.items():(P(tmp)/path.name).write_bytes(data)
  assert l.load(P(tmp),76)==(meta,objects)
 return out
