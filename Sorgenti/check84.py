"""Offline checks for the 2004 grid, focus links and screen pool."""
import struct
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import *
from layout84 import CARDS,BADGES,SCREENS,CAPACITY

def exercise(u,base):
 def write(p,n):u.mem_write(p,struct.pack('<I',n))
 def read(p):return struct.unpack('<I',u.mem_read(p,4))[0]
 def run(start,exit,count=15000):
  u.reg_write(UC_X86_REG_EBP,0x8e0000)
  u.reg_write(UC_X86_REG_ESP,0x8df000)
  write(0x8df000,exit)
  try:u.emu_start(start,exit,count=count)
  except Exception:
   print("PC",hex(u.reg_read(UC_X86_REG_EIP)), "stack",hex(u.reg_read(UC_X86_REG_ESP)))
   raise
  assert u.reg_read(UC_X86_REG_EIP)==exit
 pool=base+SCREENS
 u.mem_write(pool,b'\x02'*(60*CAPACITY))
 write(pool-4,0x12345678)
 run(0x418c00,0x418c1c)
 assert read(pool-4)==0x12345678
 assert not any(u.mem_read(pool+10,60*CAPACITY-10)[::60])
 for n in (0,1023,1024,1800,CAPACITY-1):
  u.mem_write(pool,b'\x02'*(60*n))
  run(0x418cc0,0x401000)
  assert u.reg_read(UC_X86_REG_EAX)==pool+60*n
 u.mem_write(pool,b'\x00'*(60*CAPACITY))
 # Drive native grid construction. Mock only UI factory and object methods.
 cards=[];ticks=[];links={};geometry=[]
 def capture(emu,pc,size,user):
  sp=emu.reg_read(UC_X86_REG_ESP)
  if pc==0x45be50:
   iscar=read(sp+4)==3
   row=cards if iscar else ticks
   obj=(0x8d3000 if iscar else 0x8d4000)+64*len(row)
   write(obj,0)
   assert read(sp+20)==len(row),(hex(pc),read(sp+20),len(row))
   if iscar:
    x,y=struct.unpack('<dd',emu.mem_read(sp+28,16))
    geometry.append((x,y))
   row.append(obj)
   emu.reg_write(UC_X86_REG_EAX,obj)
  else:
   links[(emu.reg_read(UC_X86_REG_EAX),pc)]=emu.reg_read(UC_X86_REG_EDX)
 for pc in (0x45be50,0x459aa0,0x8d0500,0x8d0510,0x8d0520,0x8d0530):
  u.mem_write(pc,b'\xc3')
  if pc!=0x459aa0:u.hook_add(UC_HOOK_CODE,capture,begin=pc,end=pc)
 for i,slot in enumerate((0x77a37c,0x77a310,0x77a3a0,0x77a1f0)):
  write(slot,0x8d0500+16*i)
 for i,(slot,operand) in enumerate(((0x779294,0x4775de),(0x779270,0x4775d4))):
  pc=0x8d0600+i*32
  write(slot,pc)
  u.mem_write(pc,b'\xdd\x05'+struct.pack('<I',pc+16)+b'\xc3')
  write(pc+16,read(operand+5));write(pc+20,read(operand))
 run(0x477588,0x477812)
 assert len(cards)==len(ticks)==15
 for j,obj in enumerate(cards):
  assert read(base+CARDS+4*j)==obj and read(base+BADGES+4*j)==ticks[j]
  r,c=divmod(j,5)
  for direction,k in enumerate([5*r+(c+1)%5,5*r+(c-1)%5,(j+5)%15,(j-5)%15]):
   assert links[obj,0x8d0500+16*direction]==cards[k]
  x,y=geometry[j]
  assert x>=.011 and x+.1035<.488 and y>.30 and y+.103<.636,(j,x,y)
 print('OK 15 cards + badges, 60 focus links, zoom bounds, 2048 screens')

 # Exercise the actual population, badge and clear loops on transitions.
 # Only the list provider and the UI object methods are replaced by fixtures.
 write(base+0x1000,0x8d0700)
 write(base+0x1fd4,1)
 write(0x52c988,0)
 write(0x77f48c,0x8d5000)
 for slot in (0x77b008,0x779cd8,0x77a1cc,0x779f20,0x77ae88):
  write(slot,0x8d0710 if slot not in (0x77a1cc,0x779f20) else 0x8d0720)
 write(0x779d68,0x8d0730)
 write(0x779d44,0x8d0740)
 u.mem_write(0x8d0720,b'\xc2\x04\x00')
 assigned={};args=[]
 def menu(emu,pc,size,user):
  eax=emu.reg_read(UC_X86_REG_EAX)
  if pc==0x8d0740:emu.reg_write(UC_X86_REG_EAX,group)
  if pc==0x8d0730:assigned[eax]=emu.reg_read(UC_X86_REG_EDX)
  if pc==0x8d0700:
   sp=emu.reg_read(UC_X86_REG_ESP)
   action,arg=read(sp+4),read(sp+8)
   if action==198:result=hostClass
   elif action==60:
    args.append(arg)
    result=nodes[0]
   elif action==61:result=(nodes+[0])[nodes.index(arg)+1]
   elif action in (62,63,191):result=0x8d5100
   else:result=0
   emu.reg_write(UC_X86_REG_EAX,result)
 for pc in (0x8d0700,0x8d0710,0x8d0730,0x8d0740):
  u.mem_write(pc,b'\xc3')
  u.hook_add(UC_HOOK_CODE,menu,begin=pc,end=pc)
 for group,count in ((1,15),(2,13),(3,11),(4,14),(1,2),(1,15)):
  nodes=[0x8d6000+0x240*i for i in range(count)]
  for node in nodes:write(node+16+0x140,group)
  assigned.clear()
  u.reg_write(UC_X86_REG_EAX,0x8d5200)
  u.reg_write(UC_X86_REG_EDX,0)
  run(0x477a30,0x401000)
  assert len(assigned)==15 and [assigned[i] for i in cards]==nodes+[0]*(15-count)
  assert read(0x52c990)==count
 print("OK class transitions 15/13/11/14/2/15, empty slots cleared")

 # Simulate the native first-row focus after event 18 maps class 6 to 1.
 # Execute the visibility switch, the real FR2 focus callback, card refresh
 # and the restored selection on the way back from the car picker.
 native,vintage=0x8db100,0x8db200
 title=read(base+0x9534)
 assert title
 write(0x779a2c,0x8d0710)
 write(0x77a5a0,0x477a30)
 write(0x779cd8,0x8db300)
 write(0x77ae88,0x8db310)
 write(base+0x1fc8,vintage)
 visible={};labels={}
 def record(emu,pc,size,user):
  row=emu.reg_read(UC_X86_REG_EAX)
  value=emu.reg_read(UC_X86_REG_EDX)
  if pc==0x8db300:visible[row]=value
  else:labels[row]=value
 for pc in (0x8db300,0x8db310):
  u.mem_write(pc,b'\xc3')
  u.hook_add(UC_HOOK_CODE,record,begin=pc,end=pc)
 for role,hostClass in [(2,6),(2,1),(2,6),(2,2),(2,3),(2,4),(2,5),(1,1),(0,1)]:
  group=1 if hostClass==6 else hostClass
  nodes=[0x8d6000+0x240*i for i in range(2 if hostClass==6 else 5)]
  for node in nodes:write(node+16+0x140,group)
  write(base+0x1030,role)
  write(base+0x9530,0)
  write(base+0x1fd0,native)
  write(0x52c730,native)
  write(0x52c984,group)
  visible[native]=1
  visible[vintage]=1
  assigned.clear();args.clear();labels.clear()
  run(base+0x69b7,base+0x69ec)
  selected=vintage if hostClass==6 else native
  assert visible[native]==int(hostClass!=6) and visible[vintage]==int(role!=2 or hostClass==6)
  assert read(0x52c730)==selected==read(base+0x1fd0)
  assert args==[257 if hostClass==6 else group],args
  assert [assigned[i] for i in cards]==nodes+[0]*(15-len(nodes))
  idx=labels[0x8d5000]
  assert (read(0x785990+4*idx)==title)==(hostClass==6)
  u.reg_write(UC_X86_REG_EDI,native)
  run(base+0x75540,0x4788e7)
  assert u.reg_read(UC_X86_REG_EDI)==selected
 write(base+0x1030,0)
 print("OK network class visibility, selected row, gallery, title and return: Historic, Classic, other groups, host and offline")
