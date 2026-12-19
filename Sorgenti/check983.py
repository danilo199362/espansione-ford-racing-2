"""Exercise the actual PC 2004 mode layout, including parent transforms."""
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import *
import struct

def row983(e,base):
 def put(a,x):e.mem_write(a,struct.pack('<I',x))
 def get(a):return struct.unpack('<I',e.mem_read(a,4))[0]
 def flt(a):return struct.unpack('<f',e.mem_read(a,4))[0]
 def fput(a,x):e.mem_write(a,struct.pack('<f',x))
 def reg(r):return e.reg_read(r)
 frame,stack=0x8e0000,0x8ef000
 window,first,second,turbo,relay,overtake=[0x8d0000+i*0x400 for i in range(6)]
 objects=[first,second,turbo,relay,overtake]
 for i,q in enumerate([window]+objects):
  put(q,0);put(q+4,q+16)
  put(q+16+0x194,41+i);put(q+16+0x198,51+i)
 for off,q in zip([0x1fb8,0x9550,0x1fbc,0x1fc4,0x1fc0],objects):put(base+off,q)
 for off in (0x9554,0x96d0):put(base+off,0)
 # The two original buttons keep their adjacent links in CMODE.UI.
 put(first+16+0x198,second);put(second+16+0x194,first)
 initial=[(get(q+16+0x194),get(q+16+0x198)) for q in objects]
 fput(first+8,.0625);fput(second+8,.175)
 # Native x getter, and captures for x and y; colour setters pop one argument.
 stub=0x8d9000
 e.mem_write(stub,b'\xd9\x40\x08\xc3')
 e.mem_write(stub+16,b'\xc2\x04\x00')
 e.mem_write(stub+32,b'\xc2\x04\x00')
 e.mem_write(stub+48,b'\xc2\x04\x00')
 tables=[0x77b910,0x77bb50,0x77bb74,0x77a1cc,0x779f68,0x77a160]
 saved=[get(a) for a in tables]
 for addr,delta in zip(tables,[0,16,32,48,48,48]):put(addr,stub+delta)
 def capture(u,a,n,_):
  (x if a==stub+16 else y)[reg(UC_X86_REG_EAX)]=flt(reg(UC_X86_REG_ESP)+4)
 hook=e.hook_add(UC_HOOK_CODE,capture,begin=stub+16,end=stub+32)
 try:
  for split in [1,1,0,1,0]:
   x,y={},{}
   put(base+0x1fac,split)
   put(frame-0x24,2 if split else 8)
   for r,v in [(UC_X86_REG_EBX,window),(UC_X86_REG_ECX,first),(UC_X86_REG_EAX,second),(UC_X86_REG_EBP,frame),(UC_X86_REG_ESP,stack)]:
    e.reg_write(r,v)
   e.emu_start(0x47a48e,0x47a4e1,count=700)
   assert reg(UC_X86_REG_EIP)==0x47a4e1 and reg(UC_X86_REG_ESP)==stack
   if split:
    left=[x[window]+flt(first+8),x[window]+flt(second+8),x[window]+x[turbo],x[window]+x[relay]]
    print('left edges',*[round(j,6) for j in left])
    assert abs(left[0]+left[-1]+.105-1)<1e-5
    assert all(abs(b-a-.1125)<1e-5 for a,b in zip(left,left[1:]))
    assert all(abs(y[j]-.24)<1e-5 for j in (turbo,relay))
    row=objects[:4]
    for i,q in enumerate(row):
     assert get(q+16+0x194)==row[i-1] and get(q+16+0x198)==row[(i+1)%4]
   else:
    assert [(get(q+16+0x194),get(q+16+0x198)) for q in objects]==initial
    assert all(abs(x[window]+x[q]-v)<1e-5 for q,v in [(turbo,.335),(overtake,.4475),(relay,.56)])
    assert all(abs(y[q]-.39)<1e-5 for q in (turbo,relay))
 finally:
  e.hook_del(hook)
  for a,v in zip(tables,saved):put(a,v)
 print("OK equal multiplayer spacing, focus wrap and solo restore",hex(base))
