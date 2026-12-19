import struct
def ray53():
 import zlib,math
 data=bytearray(struct.pack('<9I',256,16,256,16,1,1,1,1,4096))
 for by in range(0,16,4):
  for bx in range(0,256,4):
   alpha=0
   for k in range(16):
    x=(bx+k%4+.5)/256
    y=(by+k//4+.5)/8-1
    v=math.sin(math.pi*x)**.72*math.exp(-y*y*6)
    alpha|=round(15*v)<<(4*k)
   data+=struct.pack('<QHHI',alpha,65535,0,0)
 assert len(data)==4132
 return struct.pack('<I',len(data))+zlib.compress(data,9)
