"""Exercise the room display and the per-pair filter inside the relocated PC image."""
import struct
from unicorn.x86_const import *
def lobby100(e,base):
 def put(a,x):e.mem_write(a,struct.pack('<I',x))
 def run(begin,end):
  e.reg_write(UC_X86_REG_ESP,0x8ee000)
  e.emu_start(begin,end,count=160)
  assert e.reg_read(UC_X86_REG_EIP)==end
  assert e.reg_read(UC_X86_REG_ESP)==0x8ee000
 reg=e.reg_write
 read=e.reg_read
 A=UC_X86_REG_EAX
 D=UC_X86_REG_EDX
 cars=[0x8d0000+0x100*i for i in range(8)]
 for i,addr in enumerate(cars):
  put(0x78e7c0+i*0x14c,addr)
  put(addr,0x10000+i)
 for mask in (0,2,4,0x80,0x42,0xfe):
  put(base+0x96e0,mask)
  for i,s in enumerate(cars):
   for j,d in enumerate(cars):
    reg(A,d);reg(UC_X86_REG_ESI,s);reg(UC_X86_REG_EDI,d)
    reg(D,0x9876)
    run(0x4bbd41,0x4bbd46)
    assert read(A)==(0 if mask&(1<<i|1<<j) else 1)
    assert read(D)==0x9876
 # Driver renderer gets a null actor only for hidden vehicles.
 put(base+0x1000,0x8d9200)
 e.mem_write(0x8d9200,bytes.fromhex('31c0c3'))
 put(cars[0]+0x68,1)
 for mode in [0,1,3]:
  put(base+0x9024,mode)
  for mask in [0,2]:
   put(base+0x96e0,mask);reg(D,cars[0])
   run(base+0x73730,0x4cb3e2 if mask or mode==3 else 0x4cb41b)
 put(0x77f518,0x8d8000);put(0x8d8000,0)
 put(0x77aeac,0x8d9200)
 for code in (1,2,4,25):
  reg(A,code)
  run(base+0x2cc,base+0x2d6)
  assert read(A)==(4 if code==25 else code)
  if code==25:assert read(D)==base+0x9700
 print('OK 384 collision pairs, render dispatch and room counter',hex(base))
