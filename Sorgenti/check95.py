"""Exercise Sorpasso result columns after scene unload, plus the old race HUD."""
import struct
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import (UC_X86_REG_EAX as AX, UC_X86_REG_EDX as DX,
 UC_X86_REG_EBX as BX, UC_X86_REG_ECX as CX, UC_X86_REG_EBP as BP,
 UC_X86_REG_ESP as SP, UC_X86_REG_EIP as IP)

def results95(emu,base):
 def put(addr,value): emu.mem_write(addr,struct.pack('<I',value))
 def get(addr): return struct.unpack('<I',emu.mem_read(addr,4))[0]
 callback,strings,stack,exit95=0x8dc000,0x8dc100,0x8ef000,0x8ddc00
 put(base+0x1000,callback)
 put(0x77f8c0,10)
 put(0x77f8c4,11)
 for i in range(12):put(strings+4*i,0x100+i)
 results=[]
 hud=[]
 def simulate(uc,addr,size,user):
  sp=uc.reg_read(SP)
  cleanup=0
  if addr==callback:
   assert get(sp+4)==action and get(sp+8)==0
   uc.reg_write(AX,strings)
  elif addr==0x483ff0:
   results.append((uc.reg_read(AX),uc.reg_read(DX)))
  elif addr==0x4db9e0:
   hud.append((uc.reg_read(BX),uc.reg_read(CX)))
   cleanup=8
  elif addr in (0x4dd6a0,0x4dbae0):cleanup=8
  elif addr==0x4b4620:uc.reg_write(AX,0x122)
  else:
   uc.emu_stop()
   return
  uc.reg_write(SP,sp+4+cleanup)
  uc.reg_write(IP,get(sp))
 hooks=[emu.hook_add(UC_HOOK_CODE,simulate,begin=a,end=a) for a in
        (callback,0x483ff0,0x4db9e0,0x4dd6a0,0x4dbae0,0x4b4620,0x4837af,0x4835af,exit95)]
 emu.ctl_flush_tb()
 action=183
 put(base+0x9024,0)
 for mode in [0,1,3,2]:
  put(base+0x9038,mode)
  emu.reg_write(BP,stack-0x200)
  emu.reg_write(SP,stack)
  emu.emu_start(0x4835a9,exit95,count=180)
  assert emu.reg_read(SP)==stack
  assert emu.reg_read(IP)==(0x4837af if mode==2 else 0x4835af)
  assert results==([(0x100+i,10+i%2) for i in range(12)] if mode==2 else [])
 action=182
 put(base+0x9024,2)
 put(stack,exit95)
 emu.reg_write(SP,stack)
 emu.emu_start(base+0x72c00,exit95,count=150)
 assert emu.reg_read(IP)==exit95 and emu.reg_read(SP)==stack+4
 assert hud==[(0x100,0x101),(0x102,0x103)]
 for h in hooks:emu.hook_del(h)
 print('OK original two HUD counters, six Sorpasso result rows, native other modes')
