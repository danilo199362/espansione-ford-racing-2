"""Exercise host, guest, split and solo transitions on each relocation."""
import struct
from unicorn.x86_const import (UC_X86_REG_EDX as DX,UC_X86_REG_ECX as CX,
 UC_X86_REG_ESP as SP,UC_X86_REG_ESI as SI,UC_X86_REG_EIP as IP)
def menus97(e,base):
 def put(a,x):e.mem_write(a,struct.pack('<I',x))
 def get(a):return struct.unpack('<I',e.mem_read(a,4))[0]
 def run(offset,target):
  e.reg_write(SP,0x8ef000)
  e.emu_start(base+offset,target,count=160)
  assert e.reg_read(IP)==target and e.reg_read(SP)==0x8ef000
 objs=[0x8d9000+0x400*i for i in range(4)]
 first,turbo,relay,last=objs
 for i,q in enumerate(objs):
  put(q,0);put(q+4,q+16)
  put(q+16+0x194,41+i);put(q+16+0x198,51+i)
 for off,q in zip([0x1fb8,0x1fbc,0x1fc4,0x9550],objs):put(base+off,q)
 save=get(0x77bb74)
 e.mem_write(0x8dc000,b'\xc2\x04\x00')
 put(0x77bb74,0x8dc000)
 for flag in [1,1,0]:
  e.reg_write(DX,0);e.reg_write(SI,turbo)
  put(base+0x1fac,flag)
  run(0x76060,base+0x7e26)
  if flag:
   row=[last,turbo,relay,first]
   assert [get(q+16+0x198) for q in row[:3]]==row[1:]
   assert [get(q+16+0x194) for q in row[1:]]==row[:3]
  else:
   assert [get(q+16+0x194) for q in objs]==list(range(41,45))
   assert [get(q+16+0x198) for q in objs]==list(range(51,55))
 put(0x77bb74,save)
 e.reg_write(CX,0x8dc100);e.reg_write(DX,1)
 for role in [1,2,0]:
  put(base+0x1030,role)
  for course in range(27):
   target=base+0x8900+64*(course-1) if course else 0
   put(base+0x9008,target)
   run(0x8500,0x46fc77)
   assert get(base+0x900c)==target
  put(base+0x9008,0);put(base+0x900c,0)
 print('OK multiplayer navigation, solo restore, 26 track IDs per role')
