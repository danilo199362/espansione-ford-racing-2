"""Check the actual x86 Turbo HUD draw loop, its terminator and its bound."""
import struct
from unicorn.x86_const import *
from unicorn import UC_HOOK_CODE
def verify_turbo(e,base):
 ctx=e.context_save()
 stack,table,draw,color=0x8e7800,0x8e8500,0x410c90,0x54c150
 save=[(a,bytes(e.mem_read(a,n))) for a,n in [(stack-64,64),(table,47*16),(draw,5),(color,4)]]
 seen=[]
 h=e.hook_add(UC_HOOK_CODE,lambda em,a,size,data:seen.append(em.reg_read(UC_X86_REG_EAX)),begin=draw,end=draw)
 try:
  e.mem_write(draw,bytes.fromhex('d9eec20c00'))
  e.ctl_flush_tb()
  for n in (0,17,21,22,29,35,39,40,45,46):
   seen.clear()
   e.mem_write(table,b''.join(struct.pack('<IffI',i+1,0.2,0.3,0xffeeeeff) for i in range(n))+bytes(16))
   e.mem_write(color,b'RGBA')
   e.reg_write(UC_X86_REG_ESP,stack)
   e.reg_write(UC_X86_REG_EAX,table)
   e.emu_start(base+0x75e2a,base+0x75e66,count=1100)
   assert e.reg_read(UC_X86_REG_EIP)==base+0x75e66
   assert e.reg_read(UC_X86_REG_ESP)==stack and e.mem_read(color,4)==b'RGBA'
   assert seen==list(range(1,min(39,n)+1)),(n,seen)
 finally:
  e.hook_del(h)
  for a,b in save:e.mem_write(a,b)
  e.ctl_flush_tb()
  e.context_restore(ctx)
 print('OK Turbo HUD, 17 meter items + 18 fallback streaks, stop at terminator or 39')
