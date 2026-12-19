"""Run with verify83.py. Test FR2's actual overlay lookup and finish paths."""
import struct
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import (UC_X86_REG_EAX as AX, UC_X86_REG_EDX as DX,
 UC_X86_REG_ESP as SP, UC_X86_REG_EIP as IP)

def finish93(emu,base,previous=False):
 def put(addr,value): emu.mem_write(addr,struct.pack('<I',value))
 def get(addr): return struct.unpack('<I',emu.mem_read(addr,4))[0]
 top,stop,stack,ret=0x8db000,0x8db100,0x8ef000,0x8e7000
 push,clear=0x4011d0,0x4a6580
 outro,hud=0x46b160,0x4aa630
 order=[]
 def simulate(uc,addr,size,user):
  if addr in (push,clear):
   order.append(addr)
   if addr==push:
    assert uc.reg_read(AX)==outro and uc.reg_read(DX)==0x4fd3c8
   sp=uc.reg_read(SP)
   uc.reg_write(SP,sp+4)
   uc.reg_write(IP,get(sp))
  else: uc.emu_stop()
 hooks=[emu.hook_add(UC_HOOK_CODE,simulate,begin=a,end=a) for a in
        (push,clear,0x401317,0x4012e5,ret)]
 for mode,result in [(2,1),(2,2),(2,0),(2,3),(1,1),(3,2),(0,1)]:
  ending=mode==2 and (result==2 or (result==1 and not previous))
  put(base+0x9024,mode)
  put(base+0x95f4,result)
  order.clear()
  emu.reg_write(SP,stack)
  emu.reg_write(DX,0x4fd3c8)
  emu.emu_start(0x46f0e2,0x46f0f1,count=60)
  assert order==([clear,push] if ending else [push,clear])
  assert emu.reg_read(SP)==stack and emu.reg_read(IP)==0x46f0f1
  for requested in (hud,outro,0x4785f0):
   for present in (False,True):
    put(0x536010,top)
    put(top,requested if present else 0x401000)
    put(top+9,4)
    put(top+12,stop)
    put(stop+9,8)
    put(stack,ret)
    emu.reg_write(SP,stack)
    emu.reg_write(AX,requested)
    emu.emu_start(0x4012b0,ret,count=90)
    skip=ending and requested in (hud,outro)
    expect=0x401317 if present else ret if skip else 0x4012e5
    assert emu.reg_read(IP)==expect,(mode,result,requested,present,hex(emu.reg_read(IP)))
    if expect==ret: assert emu.reg_read(SP)==stack+4 and get(0x536010)==top
    if expect==0x4012e5: assert emu.reg_read(DX)==359
 for h in hooks: emu.hook_del(h)
 print('OK', 'previous win reaches EV_STACK 359 on missing overlay' if previous else 'Sorpasso win/timeout, duplicate close and normal overlay paths')
