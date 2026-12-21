"""Exercise the race HUD paths without opening a game window."""
import struct
from unicorn.x86_const import *
def verify_snow(e,base):
 ctx=e.context_save()
 stack,frame,bounds,callback=0x8e7800,0x8e8200,0x8e8400,0x8e8800
 def put(p,v):e.mem_write(p,struct.pack('<I',v))
 def get(p):return struct.unpack('<I',e.mem_read(p,4))[0]
 def run(a,b):
  e.reg_write(UC_X86_REG_ESP,stack)
  e.reg_write(UC_X86_REG_EBP,frame)
  e.emu_start(a,b,count=100)
  assert e.reg_read(UC_X86_REG_EIP)==b
  assert e.reg_read(UC_X86_REG_ESP)==stack
 save=[(a,bytes(e.mem_read(a,n))) for a,n in [(base+0x1000,4),(base+0x9024,4),(base+0x900c,4),(base+0x95b0,4),(0x4db340,7),(callback,20),(bounds,16),(frame-32,32)]]
 # The resource loader writes a nonzero test handle. Count Event(215) calls.
 e.mem_write(0x4db340,bytes.fromhex('c70241000000c3'))
 e.mem_write(callback,bytes.fromhex('8b4424048b5424088902c3'))
 put(base+0x1000,callback)
 for test in range(4*27):
  mode,i=divmod(test,27)
  put(base+0x9024,mode)
  put(base+0x900c,base+0x8900+(i-1)*64 if i else 0)
  put(base+0x95b0,0)
  e.reg_write(UC_X86_REG_EAX,5)
  e.reg_write(UC_X86_REG_EFLAGS,2)
  run(0x4dace5,base+0x72f46)
  assert e.reg_read(UC_X86_REG_EAX)==5
  assert get(base+0x95b0)==(65 if mode in (1,3) or i in (3,4) else 0)
  put(bounds,0)
  e.reg_write(UC_X86_REG_EAX,bounds)
  e.reg_write(UC_X86_REG_ECX,0x5555)
  e.reg_write(UC_X86_REG_EDX,0xaaaa)
  run(0x4dc0db,0x4dc0e2)
  assert get(bounds)==(215 if mode in (1,3) or i in (3,4) else 0)
  assert e.reg_read(UC_X86_REG_EBX)==bounds and get(frame-32)==get(bounds)
  assert e.reg_read(UC_X86_REG_ECX)==0x5555 and e.reg_read(UC_X86_REG_EDX)==0xaaaa
 for a,v in save:e.mem_write(a,v)
 e.ctl_flush_tb()
 e.context_restore(ctx)
 print('OK pre-gauge callback for Turbo and Relay on all tracks, snow on ALASBF/R')
