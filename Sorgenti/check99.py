"""PC 2004 entry points: selection -> 2-player loader, focus and client wait."""
from unicorn.x86_const import *
from unicorn import UC_HOOK_CODE
import struct
from layout84 import NAV99

def multiplayer99(e,base):
 def put(a,x):e.mem_write(a,struct.pack('<I',x))
 def get(a):return struct.unpack('<I',e.mem_read(a,4))[0]
 def run(begin,end,sp=0x8ef000,limit=400):
  e.reg_write(UC_X86_REG_ESP,sp)
  e.emu_start(begin,end,count=limit)
  assert e.reg_read(UC_X86_REG_EIP)==end, hex(e.reg_read(UC_X86_REG_EIP))
 def call(addr):
  put(0x8ef000,0x401000)
  run(addr,0x401000)
  assert e.reg_read(UC_X86_REG_ESP)==0x8ef004
 A,D,C=UC_X86_REG_EAX,UC_X86_REG_EDX,UC_X86_REG_ECX
 read=e.reg_read
 ctx=0x8d0000
 put(0x52c5d0,ctx)
 put(base+0x1000,0)
 # Stub out only resource consumers. Run the real count test and both
 # filename dispatches, including the 46fcb1 two-player detail branch.
 loads=[]
 def capture(emu,address,n,data):
  loads.append((address,read(A),read(D)))
 for addr in [0x449ff0,0x4d8cf0,0x4d5a20,0x4ce530]:
  e.mem_write(addr,b'\xc3')
  if addr in (0x449ff0,0x4d8cf0):e.hook_add(UC_HOOK_CODE,capture,begin=addr,end=addr)
 for role,count in [(1,2),(2,2),(0,1),(0,2)]:
  put(base+0x1030,role)
  put(ctx+0x58,count)
  for i in [*range(1,27),0]:
   target=base+0x8900+64*(i-1) if i else 0
   put(base+0x9004,i)
   put(0x8ef000,0x1234)
   run(base+0x8450,0x487918)
   assert get(base+0x9008)==target
   loads.clear()
   e.reg_write(C,ctx)
   run(0x46fc6a,0x46fc95)
   assert [v[1] for v in loads]==[target or ctx+8]*2,(role,count,i,loads)
   assert get(base+0x900c)==target and loads[0][2]==(count==1)
 # Focus notifications redraw without changing difficulty or direction.
 e.mem_write(0x484ee0,bytes.fromhex('ff0540908d00c3'))
 e.mem_write(0x4d02b0,b'\xc3')
 put(base+0x1f0c,1);put(base+0x1f08,0);put(0x77f8f8,3);put(0x8d9040,0)
 expected=0
 for n,key in enumerate([0,2,0,3,0,0,2,3],1):
  put(ctx,key)
  e.reg_write(D,ctx if key else 0)
  call(base+0x2090)
  expected^=int(key!=0)
  assert get(0x8d9040)==n and get(base+0x1f08)==expected and get(0x77f8f8)==3
 # Visibility writes for the mode window and description on each entry.
 e.mem_write(0x458e60,b'\x89\xd0\xc3')
 e.mem_write(base+0x5b00,b'\xc3')
 put(0x52c9ac,ctx)
 put(0x779cd8,0x8d9050)
 e.mem_write(0x8d9050,b'\x89\x50\x04\xc3')
 put(0x4ff02c,0);put(base+0x58d0,0)
 for role in [1,2,2,0,1]:
  put(base+0x1030,role)
  call(base+0x77c60)
  assert get(base+0x96dc)==(role==2)
  assert get(0x4ff030)==get(base+0x58d4)==(role!=2)
  for site in NAV99:
   put(ctx,0);put(ctx+4,1);e.reg_write(A,ctx)
   run(0x400000+site,0x400005+site)
   assert read(A)==(role!=2)
  if role==2:
   for addr in (0x5500,0x5d00,0x5d40):call(base+addr)
 print('OK 26 imported courses and stock reset, both loader passes, focus, wait and input',hex(base))
