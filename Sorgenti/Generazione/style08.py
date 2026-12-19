import struct,zlib
def screen(raw):
 a=raw.rindex(b'\t\t:TYPE UI_TYPE_BUTTON',0,raw.index(b':OBJECT_ID XBOOST'))
 z=raw.index(b'\t:READ_SCRIPT_FILE',a)
 i=raw.index(b'\t:E}*****<<<')
 assert i<a and raw[a:z].count(b':TYPE UI_TYPE_BUTTON')==3
 return raw[:i]+raw[a:z]+raw[i:a]+raw[z:]
def pad(raw,pag):
 d=bytearray(zlib.decompress(raw[4:]))
 w,h,x,y=struct.unpack_from('<4I',d)
 assert (w,h,x)==(128,128,81) and y in (81,86)
 # Add one transparent compression block on each side. Keep all original texels.
 step,start,size,blank=(1,1056,1,255) if pag else (4,36,16,0)
 stride=w//step*size
 buf=bytearray([blank])*(len(d)-start)
 for row in range((y+step-1)//step):
  n=(x+step-1)//step*size
  dest=(row+4//step)*stride+4//step*size
  src=start+stride*row
  buf[dest:dest+n]=d[src:src+n]
  assert buf[dest:dest+n]==d[src:src+n]
 if not pag:
  for v in range((y+3)//4*4):
   for u in range((x+3)//4*4):
    if u<x and v<y:continue
    index=((v//4+1)*32+u//4+1)*16+(v%4)*2+u%4//2
    buf[index]&=0x0f if u%2 else 0xf0
 d[start:]=buf
 struct.pack_into('<II',d,8,x+8,y+8)
 assert len(d)==int.from_bytes(raw[:4],'little')
 return raw[:4]+zlib.compress(d,9)
