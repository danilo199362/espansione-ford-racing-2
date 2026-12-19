"""Emulate FR2's colour key, wrap and image setters. The C events and the
DXG contents are checked separately in testCycles982.c and verifyMenu981.py."""
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import *
import struct

def cycles982(e,base):
 def put(a,x):e.mem_write(a,struct.pack('<I',x))
 def get(a):return struct.unpack('<I',e.mem_read(a,4))[0]
 def reg(r):return e.reg_read(r)
 def path(c):return ('GRAPHICS\\GAME\\MATRIX\\X%02d%s.PSD'%(model,'DABC'[c])).encode()+b'\0'
 ax,dx,si,sp=UC_X86_REG_EAX,UC_X86_REG_EDX,UC_X86_REG_ESI,UC_X86_REG_ESP
 car,profile,card,callback,setter,key,ctx=range(0x8d0000,0x8d7000,0x1000)
 put(base+0x1000,callback)
 put(0x52c5d0,ctx)
 put(0x77f450,profile)
 put(profile,0);put(card,0);put(0x77b008,setter)
 put(0x8e0000-24,card)
 for n in range(4):put(0x77f41c+4*n,0x100+n)
 events=[]
 def dispatch(e,at,size,_):
  if at==setter:
   events.append((reg(ax),reg(dx)))
   return
  code,arg=get(reg(sp)+4),get(reg(sp)+8)
  if code==81:
   assert arg==car
   index=get(0x52c98c)
   assert index==expected
   e.reg_write(ax,index+1)
  elif code==62:
   assert arg==car
   e.mem_write(key,path(get(0x52c98c)))
   e.reg_write(ax,key)
  else:
   assert code==191 and arg==key
   assert bytes(e.mem_read(arg,len(path(expected))))==path(expected)
   e.reg_write(ax,0x200+expected)
 hooks=[]
 for address in (callback,setter):
  e.mem_write(address,b'\xc3')
  hooks.append(e.hook_add(UC_HOOK_CODE,dispatch,begin=address,end=address))
 try:
  for model in (4,19):
   e.mem_write(car+0x22,b'\x04')
   for p in (0,1):
    put(0x52c988,p)
    put(0x52c98c,0)
    for k in range(1,129):
     expected=k%4
     events.clear()
     e.reg_write(UC_X86_REG_EBP,0x8e0000)
     e.reg_write(sp,0x8ef000)
     e.reg_write(si,car)
     e.emu_start(0x478738,0x478839,count=220)
     assert reg(UC_X86_REG_EIP)==0x478839 and reg(sp)==0x8ef000
     assert events==[(profile,0x100+expected),(card,0x200+expected)],events
 finally:
  for hook in hooks:e.hook_del(hook)
 print("OK 512 colour key updates and 128 wraps",hex(base))
