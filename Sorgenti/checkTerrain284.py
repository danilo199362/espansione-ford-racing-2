"""Exercise both material passes, native wheel lookup and the stock reset."""
import struct
from unicorn.x86_const import *

def verify_terrain(e,base):
 ctx=e.context_save()
 stack,stub,addr=0x8e7800,0x8e8100,0x8e8400
 def put(p,v):e.mem_write(p,struct.pack('<I',v))
 def run(a,b):
  e.reg_write(UC_X86_REG_ESP,stack)
  e.emu_start(a,b,count=100)
  assert e.reg_read(UC_X86_REG_EIP)==b
 save=[(a,bytes(e.mem_read(a,n))) for a,n in [(base+0x1000,4),(base+0x900c,4),(base+0x95e8,4),(stack-160,164),(stub,16)]]
 try:
  # Return 15 only when called with the material event and label pointer.
  e.mem_write(stub,bytes.fromhex('8b4424042dd800000003442408c3'))
  put(base+0x1000,stub)
  for route in range(26):
   put(base+0x900c,base+0x8900+route*64)
   for site in (0x4d5a89,0x4d5aec):
    e.reg_write(UC_X86_REG_EAX,15)
    e.reg_write(UC_X86_REG_EDX,0x1234)
    e.reg_write(UC_X86_REG_ECX,0x4567)
    run(site,site+5)
    assert e.reg_read(UC_X86_REG_ESP)==stack
    assert e.reg_read(UC_X86_REG_EAX)==15
    assert e.reg_read(UC_X86_REG_EDX)==0x1234 and e.reg_read(UC_X86_REG_ECX)==0x4567
  for token in (0,base+0x8901,base+0x8f80):
   put(base+0x900c,token)
   run(0x4d5a89,0x4d5b30)
  for table in (addr,0):
   put(base+0x95e8,table)
   for i in range(20):
    put(stack,0x401000)
    e.reg_write(UC_X86_REG_EAX,i)
    e.reg_write(UC_X86_REG_EDX,0x1234)
    run(0x4d5e10,0x401000)
    assert e.reg_read(UC_X86_REG_EAX)==(table if table and i<=18 else 0x799414)+i*44
    assert e.reg_read(UC_X86_REG_EDX)==0x1234 and e.reg_read(UC_X86_REG_ESP)==stack+4
 finally:
  for a,v in save:e.mem_write(a,v)
  e.ctl_flush_tb()
  e.context_restore(ctx)
 print('OK 26 imported surfaces, both lookup passes, wheel contact stride, original routes')
