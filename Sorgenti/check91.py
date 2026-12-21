"""Exercise the paired reserve creation in the relocated 2004 race extension."""
import struct
from unicorn.x86_const import (UC_X86_REG_EAX as AX, UC_X86_REG_EDX as DX,
 UC_X86_REG_EBP as BP,UC_X86_REG_ESP as SP,UC_X86_REG_ESI as SI,UC_X86_REG_EIP as IP)
from unicorn import UC_HOOK_CODE
def pair91(emu,base,solo_grid=False):
 def put(addr,value):emu.mem_write(addr,struct.pack('<I',value))
 def get(addr):return struct.unpack('<I',emu.mem_read(addr,4))[0]
 def enter(addr):emu.reg_write(IP,addr)
 def pop(): 
  top=emu.reg_read(SP)
  emu.reg_write(SP,top+4)
  enter(get(top))
 roster,scene,stack=0x8dd000,0x8d9000,0x8ef000
 put(stack-0x1c,scene)
 put(scene+0x6c,0x111)
 put(base+0x1000,0x8d0200)
 put(base+0x9034,3)
 put(base+0x1030,0)
 put(0x52c5d0,scene)
 put(scene,5)
 put(scene+0x58,1)
 made=[]
 events=[]
 def fake(uc,addr,size,data):
  top=uc.reg_read(SP)
  if addr==0x49e1e0:
   assert uc.reg_read(AX)==roster and uc.reg_read(DX)==0x111
  if addr==0x4ab4b0:
   entity=0x8d3000+len(made)*0x400
   put(entity+4,entity+0x40)
   made.append(entity)
   uc.reg_write(AX,entity)
   pop()
  if addr==0x8d0200:
   assert get(top+8)==roster+0x100
   events.append(get(top+4))
   uc.reg_write(AX,0x8d7000 if events[-1] in (187,193) else 1+len(made)%12)
   pop()
  if addr==base+0x72342:
   assert uc.reg_read(DX)==0x8d7000
   enter(base+0x72361) # skip mesh allocation
  if addr==0x49e232:
   assert uc.reg_read(AX)==1+len(made)%12
   enter(0x49e283)
 hooks=[emu.hook_add(UC_HOOK_CODE,fake,begin=x,end=x) for x in (0x49e1e0,0x4ab4b0,0x8d0200,base+0x72342,0x49e232)]
 for k in range(8):
  role=4 if k==0 else (2 if k<=4 else 1)
  if solo_grid:role=4 if k==0 else 1
  put(base+0x1030,0 if solo_grid else (1 if k<5 else 2))
  put(roster+0x1c8,0x8d1000)
  put(0x8d1000,0x8d1100)
  put(0x8d1100,k)
  put(roster+4,roster+0x100)
  put(roster+0x214,role)
  for reg,val in [(SI,roster),(AX,roster+0x100),(BP,stack),(SP,stack-0x100)]:emu.reg_write(reg,val)
  emu.emu_start(base+0x73230,0x49be67,count=400)
  assert emu.reg_read(IP)==0x49be67 and emu.reg_read(SP)==stack-0x100
  assert emu.reg_read(AX)==roster+0x100
 for h in hooks:emu.hook_del(h)
 put(base+0x1030,0)
 assert len(made)==16
 assert events==[187,217,193,218]*8,events
 for k,e in enumerate(made):
  assert get(e+0x160)==0x524c5900+k
  emu.reg_write(AX,e)
  emu.reg_write(SP,stack-0x100)
  emu.emu_start(base+0x73630,base+0x73690,count=25)
  assert emu.reg_read(IP)==base+0x73690
 print('OK 8 entrants, 16 relay actors and body selections')
