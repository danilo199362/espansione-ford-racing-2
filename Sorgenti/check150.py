"""Exercise the actual PC 2004 menu callbacks with recreated track widgets."""
import struct
from unicorn.x86_const import *

def menu150(e,base):
 def put(a,x):e.mem_write(a,struct.pack('<I',x))
 def get(a):return struct.unpack('<I',e.mem_read(a,4))[0]
 def run(start,stop):
  e.reg_write(UC_X86_REG_ESP,0x8ef000)
  e.emu_start(start,stop,count=400)
  assert e.reg_read(UC_X86_REG_EIP)==stop,hex(e.reg_read(UC_X86_REG_EIP))
 A,D=UC_X86_REG_EAX,UC_X86_REG_EDX
 ctx,bp=0x8d0000,0x8e0000
 e.reg_write(UC_X86_REG_EBP,bp)
 put(0x52c5d0,ctx)
 put(ctx+0xb94,0)
 put(base+0x1000,0)
 def confirm(i):
  put(base+0x9004,i)
  run(0x487913,0x487918)
  assert get(base+0x96e4)==i
  put(base+0x9004,0)
 def reopen():
  put(base+0x9200,0)
  put(base+0x9204,0)
  run(base+0x718d9,0x4872c4)
  assert not get(base+0x96e4)
  return e.reg_read(A)
 for role in [0,1]:
  put(base+0x1030,role)
  put(base+0x9208,1)
  for group,first in enumerate([1,7,13,19,21]):
   ids=[19,20] if first==19 else [first,first+2,first+4]
   for slot,i in enumerate(ids):
    confirm(i)
    for repeat in range(2):
     widgets=0x8d6000+repeat*0x1000
     for j in range(5):put(base+0x9210+j*4,widgets+j*32)
     assert reopen()==1
     run(0x487a64,0x487a69)
     button=get(bp-24)
     assert button==widgets+group*32,(i,hex(button))
     e.reg_write(A,button)
     e.reg_write(D,0)
     run(0x48736a,0x487370)
     assert get(base+0x9200)==first
     for k,track in enumerate(ids):
      put(bp-20,4*k)
      put(bp-28,k)
      put(0x77f9a8+4*k,widgets+512+32*k)
      run(0x4873e7,0x4873f0)
      assert get(base+0x9460+k*4)==track
     run(0x487b40,0x475870)
     assert e.reg_read(A)==widgets+512+slot*32
     assert not get(base+0x96e8)
     put(base+0x9000,e.reg_read(A))
     run(0x48775a,0x487761)
     assert get(base+0x9004)==i
     run(0x487913,0x487918)
     assert get(base+0x9008)==base+0x8900+64*(i-1)
    run(base+0x8503,base+0x850d)
    assert reopen()==0
 confirm(21)
 run(base+0x84b5,base+0x84bf)
 assert reopen()==0
 for i,role,enabled,button in [(0,0,1,1),(27,0,1,1),(5,2,1,1),(5,1,0,1),(5,0,1,0)]:
  put(base+0x1030,role)
  put(base+0x9208,enabled)
  put(base+0x9210,button)
  put(base+0x96e4,i)
  assert reopen()==0 and not get(base+0x9204)
  run(0x487b40,0x487b47)
  assert get(bp-20)==0 and not e.reg_read(D)
 put(ctx+0xb94,1)
 assert reopen()==1 and not get(base+0x9204)
 print('OK 1.50 Back, 14 tracks x single/host x 2 consecutive returns, loading and fallback')
