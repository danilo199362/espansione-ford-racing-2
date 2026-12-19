"""Run native PC 2004 distance selection and camera projection with synthetic actors."""
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import *
import struct

def visual151(e,base):
 def put(a,x):e.mem_write(a,struct.pack('<I',x))
 def get(a):return struct.unpack('<I',e.mem_read(a,4))[0]
 def floats(a,*x):e.mem_write(a,struct.pack('<%df'%len(x),*x))
 read,reg=e.reg_read,e.reg_write
 A,B,C,D=UC_X86_REG_EAX,UC_X86_REG_EBX,UC_X86_REG_ECX,UC_X86_REG_EDX
 bp,sp=0x8e0000,0x8ee000
 actor,visual,cam,desc,levels,states,callback=range(0x8d0000,0x8d7000,0x1000)
 put(0x52baf4,0);put(0x52bb00,0);put(0x52bafc,0)
 put(0x6649a4,cam)
 floats(cam,1,0,0,0,0,1,0,0,0,0,1,0,4,8,12,1)
 floats(visual+0x38,5,10,15,1)
 put(desc+0x11,0x505);put(desc+0x4c,desc+0x100);put(desc+0x54,levels)
 floats(desc+0x100,0,15,45,65,380)
 put(bp-0x30,actor);put(bp-0x24,desc);put(0x697974,actor+0x48)
 put(base+0x1000,callback)
 floats(0x697850,4,5,6)
 e.mem_write(callback,b'\xc3')
 e.mem_write(0x4386d0,b'\xc3')
 observed=[]
 def request(emu,addr,n,data):
  stack=read(UC_X86_REG_ESP)
  assert get(stack+4)==203
  q=get(stack+8)
  assert get(q)==actor and get(q+4)==level and get(q+8)==5
  if imported and level in (2,3):put(q+4,1)
  reg(A,visual if smooth and level<4 else 0)
 def draw(emu,addr,n,data):
  use=smooth and level<4
  m=visual if use else actor
  assert read(B)==m+8 and get(0x697974)==read(C)==m+0x48
  assert read(D)==levels+44*expected
  assert read(A)==(states+16*expected if animated else 0)
  assert struct.unpack('<3f',e.mem_read(0x697850,12))==((1,2,3) if use else (4,5,6))
  observed.append(expected)
 e.hook_add(UC_HOOK_CODE,request,begin=callback,end=callback)
 e.hook_add(UC_HOOK_CODE,draw,begin=0x4386d0,end=0x4386d0)
 for animated in (False,True):
  put(actor+0x74,states if animated else 0)
  for imported in (False,True):
   for smooth in (False,True):
    for distance,level in [(1,0),(15,0),(16,1),(45,1),(46,2),(65,2),(66,3),(380,3),(381,4)]:
     expected=1 if imported and level in (2,3) else level
     floats(bp+8,distance)
     reg(A,desc);reg(B,actor+8);reg(UC_X86_REG_EBP,bp);reg(UC_X86_REG_ESP,sp)
     e.emu_start(0x4384d9,0x438522,count=350)
     assert read(UC_X86_REG_EIP)==0x438522 and read(UC_X86_REG_ESP)==sp
     assert get(0x697974)==actor+0x48
     assert struct.unpack('<3f',e.mem_read(0x697850,12))==(4,5,6)
 assert len(observed)==72
 print("OK 1.51 native LOD, aligned body and component indices, visual projection and restore",len(observed))
