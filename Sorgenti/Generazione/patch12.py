import struct
def model(d,name):
 u=lambda j:struct.unpack_from('<I',d,j)[0]
 assert u(0)==len(d) and u(4)==1
 j=4;offsets=[]
 for _ in range(10):
  n=u(j);assert n<1000
  offsets.extend(range(j+4,j+4+n*4,4));j+=4+n*4
 assert j==u(8) and d.index(0,j)+1==u(16)
 out=bytearray(d[:j]+name.encode()+b'\0'+d[u(16):])
 struct.pack_into('<I',out,0,len(out))
 for k in offsets[1:]:
  assert u(16)<=u(k)<len(d)
  struct.pack_into('<I',out,k,u(k)+len(out)-len(d))
  assert out[struct.unpack_from('<I',out,k)[0]:]==d[u(k):]
 return bytes(out)
