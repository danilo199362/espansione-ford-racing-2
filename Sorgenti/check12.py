"""Emulate FR2's texture audit with measured totals in 256-byte units."""
from unicorn.x86_const import *
import struct

def textures12(e,base):
 def put(a,v):e.mem_write(a,struct.pack('<I',v))
 def get(a):return struct.unpack('<I',e.mem_read(a,4))[0]
 def run(start,stop):
  e.ctl_flush_tb()
  e.emu_start(start,stop,count=100)
  assert e.reg_read(UC_X86_REG_EIP)==stop,(hex(start),hex(e.reg_read(UC_X86_REG_EIP)))
 ctx=e.context_save()
 sp=0x8edf00
 db=0x8ed000
 save=[(a,get(a)) for a in [0x746d0c,base+0x1030,base+0x900c,base+0x9004,base+0x9008]]
 put(0x746d0c,db)
 put(db,0)
 put(db+16,0)
 count=0
 for role in (1,2):
  put(base+0x1030,role)
  for token in [*range(1,27),0]:
   # Exercise the selection and loader with the graphics stubs from check99.
   put(base+0x9004,token)
   e.reg_write(UC_X86_REG_ESP,sp)
   run(base+0x8450,0x487918)
   e.reg_write(UC_X86_REG_ECX,0x8d0000)
   run(0x46fc6a,0x46fc95)
   assert get(base+0x900c)==(base+0x8900+64*(token-1) if token else 0)
   limit=1216 if token else 960
   for units in (960*4,960*4+1,967*4,967*4+3,1216*4,1216*4+1):
    e.reg_write(UC_X86_REG_ESP,sp)
    run(0x44c3d0,0x43c60c)
    frame=e.reg_read(UC_X86_REG_EBP)
    # Replace only the sum accumulated by the per-texture loop.
    put(frame-0x14,get(frame-0x24)+units)
    run(0x43c60c,0x43c72b if units<=limit*4 else 0x43c651)
    assert e.reg_read(UC_X86_REG_EDI)==limit
    assert e.reg_read(UC_X86_REG_ESI)==units//4
    count+=1
 for a,v in save:put(a,v)
 e.context_restore(ctx)
 print('OK',count,'TRACK BASE cases, PACAF 967 KB, both peers, imported and stock limits, overflow rejection')



