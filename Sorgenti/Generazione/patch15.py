from pathlib import Path as P
import zlib,struct,hashlib
targets={'JAPAF':'096fccdd3363b615973838e8fb9877de889ceefbd914fba5516fed540f619d82','JAPAR':'6fb111dbbcf9a994afd15c3641a94f88286bd19d0d82eefc8b4547709390d4b0'}
def path(t):return P('3DDATA/TRACKS',t,'textures.dxt')
def unpack(raw):
 d=zlib.decompress(raw[4:])
 assert len(d)==int.from_bytes(raw[:4],'little')
 return d
def build(t,raw):
 d=unpack(raw)
 assert hashlib.sha256(d).hexdigest()==targets[t]
 start=d.index(b'SUN_FLARE\0')-8
 header=start+18
 end=d.index(b'SPECULAR_SPRITE\0',header)-8
 assert struct.unpack_from('<II',d,start)==(4492,10)
 assert struct.unpack_from('<6I',d,header)==(2,5,1067959222,128,128,1)
 # BC1 transparent selector 3 throughout all six levels. Preserve invisible sun.
 blocks=sum((128>>i)**2//16 for i in range(6))
 assert d[header+28:end]==bytes.fromhex('0000ffffffffffff')*blocks
 out=bytearray(d[:header+28])
 struct.pack_into('<I',out,start,4996)
 struct.pack_into('<I',out,header,3)
 struct.pack_into('<I',out,header+20,0)
 out.extend(bytes(16*blocks)) # BC2 explicit alpha zero, RGB black
 out.extend(d[end:])
 raw=struct.pack('<I',len(out))+zlib.compress(out,9)
 assert unpack(raw)==out and out[end+8*blocks:]==d[end:]
 return raw
