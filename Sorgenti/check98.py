"""Follow the relocated game calls up to the native mesh lookup."""
import struct
from unicorn.x86_const import (UC_X86_REG_EDX as DX,UC_X86_REG_ECX as CX,
 UC_X86_REG_ESP as SP,UC_X86_REG_EBX as BX,UC_X86_REG_EIP as IP,
 UC_X86_REG_EDI as DI,UC_X86_REG_EAX as AX)
def paint98(e,base):
 def put(a,x):e.mem_write(a,struct.pack('<I',x))
 def get(a):return struct.unpack('<I',e.mem_read(a,4))[0]
 def run(start,target):
  e.emu_start(start,target,count=2000)
  assert e.reg_read(IP)==target,hex(e.reg_read(IP))
 obj,props,car,clone,body,entry=0x8d8000,0x8d8100,0x8d7000,0x8d7300,0x8d7600,0x8d9000
 key,cb,sp=0x8da000,0x8db000,0x8ef000
 put(obj+4,props)
 put(entry,car)
 put(clone+0x174,body)
 put(entry+0x60,55)
 e.mem_write(key,b'.\\X19\0')
 e.mem_write(body+0x58,b'X19\0')
 e.reg_write(SP,sp)
 e.reg_write(AX,body)
 e.reg_write(BX,key)
 e.reg_write(CX,0)
 e.reg_write(DI,entry)
 run(base+0x71028,0x4d620b)
 assert e.reg_read(DX)==body+0x58 and get(body+0x6c)==55 and e.reg_read(SP)==sp
 # Register duplicate and different FR3 liveries with FR2's own resource table.
 cache=0x8db800
 path=0x8da100
 put(cache+0x7d0,0)
 for j,count in [(0,1),(1,2),(4,3),(1,3),(2,4),(0,4)]:
  name=b'.\\'*j+b'X19\0'
  e.mem_write(key,name)
  e.mem_write(path,b'3ddata\\cars\\'+name)
  e.reg_write(AX,cache)
  e.reg_write(DX,path)
  e.reg_write(BX,key)
  e.reg_write(SP,sp-4)
  put(sp-4,cb)
  run(0x4d5ef0,cb)
  assert e.reg_read(SP)==sp and get(cache+0x7d0)==count
  assert any(e.mem_read(cache+k*100,len(name))==name for k in range(count))
 # Event stub records the two cdecl arguments and returns a descriptor.
 e.mem_write(cb,b'\x8b\x44\x24\x04\xa3'+struct.pack('<I',cb+64)+
             b'\x8b\x44\x24\x08\xa3'+struct.pack('<I',cb+68)+
             b'\xa1'+struct.pack('<I',cb+72)+b'\xc3')
 put(base+0x1000,cb)
 put(cb+72,clone)
 e.reg_write(CX,entry)
 run(base+0x722bf,0x46f920)
 assert (get(cb+64),get(cb+68),e.reg_read(CX))==(199,entry,clone)
 put(0x52c5d0,0x8dd000)
 for role,result,split in [(1,clone,0),(2,clone,0),(2,0,0),(0,clone,0),(0,clone,3)]:
  put(0x8dd000+0xb80,split)
  put(base+0x1030,role)
  put(props+0x134,car)
  put(cb+64,0)
  put(cb+72,result)
  for reg in [AX,CX]:e.reg_write(reg,obj)
  for reg in [DX,DI]:e.reg_write(reg,entry)
  e.reg_write(SP,sp)
  run(0x49bc56,0x49bfd0)
  assert get(props+0x134)==(clone if (role or split) and result else car)
  assert e.reg_read(AX)==obj and e.reg_read(DX)==entry
  assert get(cb+64)==(200 if role or split else 0) and get(cb+68)==entry
  top=e.reg_read(SP)
  e.reg_write(SP,top+4)
  if get(top)!=0x49bc5b:run(get(top),0x49bc5b)
  assert get(props+0x134)==car and e.reg_read(SP)==sp and e.reg_read(CX)==obj
 print('OK native graphics handoff',hex(base))
