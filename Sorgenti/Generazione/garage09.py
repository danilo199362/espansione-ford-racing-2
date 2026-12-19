import struct,zlib
def blocks():
 for y in range(16):
  for x in range(23):
   if y in (0,15) or x in (0,21,22) or (y in (1,14) and x in (1,20)):
    yield 36+(32*y+x)*16
def frame(raw,template):
 src=zlib.decompress(raw[4:])
 assert template[:36]==src[:36] and len(src)==len(template)==8228
 assert struct.unpack_from('<4I',src)==(128,64,90,64)
 d=bytearray(src)
 for i in blocks():d[i:i+16]=template[i:i+16]
 for y in range(16):
  for x in range(32):
   i=36+(32*y+x)*16
   assert d[i:i+16]==(template if i in border else src)[i:i+16]
 return raw[:4]+zlib.compress(d,9)
def layout(ui):
 for old,new,n in [(b'0.000000 0.243000',b'0.000000 0.205000',4),
                   (b'0.488000 0.500000',b'0.488000 0.588000',1),
                   (b'0.010000 0.590000',b'0.010000 0.636000',2)]:
  assert ui.count(old)==n
  ui=ui.replace(old,new)
 return ui
border=set(blocks())
