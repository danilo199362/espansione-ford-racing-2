"""Exercise FR2's actual mixed draw in emulation, after the C pool unit test."""
import struct
from unicorn.x86_const import *
from unicorn import UC_HOOK_CODE
def grid85(u,base):
 def put(a,n):u.mem_write(a,struct.pack('<I',n))
 def get(a):return struct.unpack('<I',u.mem_read(a,4))[0]
 frame=0x8e0000
 start=0x8e1100
 ctx=0x8e2000
 stub=0x8e4000
 put(base+0x1000,stub)
 put(base+0x1030,0)
 put(frame-0x28,ctx+0x500)
 put(ctx+0x70,ctx+0x500)
 put(ctx+0x508,start)
 put(ctx+0x58,1)
 for i in range(8):
  node=start+i*128
  put(node+12,node+128 if i<7 else 0)
  put(node+20,1 if i else 4)
 pool=[]
 def event(emu,pc,size,user):
  sp=u.reg_read(UC_X86_REG_ESP)
  assert get(sp+4)==192 and get(sp+8)==frame
  for i,car in enumerate(pool):put(frame-0x98+i*4,car)
  if pool:put(frame-0x30,pool.index(get(frame-0x34)))
  u.reg_write(UC_X86_REG_EAX,len(pool))
 u.mem_write(stub,b'\xc3')
 h=u.hook_add(UC_HOOK_CODE,event,begin=stub,end=stub)
 def run(player,seed,end=0x470333):
  put(frame-0x34,player)
  put(start+16,player)
  put(0x52d184,seed)
  u.mem_write(frame-0xe8,bytes(160))
  for reg,n in [(UC_X86_REG_EBP,frame),(UC_X86_REG_ESP,frame-0x100),(UC_X86_REG_ESI,ctx)]:
   u.reg_write(reg,n)
  u.emu_start(0x4702bd,end,count=20000)
  assert u.reg_read(UC_X86_REG_EIP)==end and u.reg_read(UC_X86_REG_ESP)==frame-0x100
  return [get(start+16+i*128) for i in range(1,8)]
 put(frame-0x48,ctx+0x800)
 run(ctx,17,0x4702c2)
 assert u.reg_read(UC_X86_REG_EAX)==ctx+0x800 and not u.reg_read(UC_X86_REG_ECX)
 for n in (15,13,11,14):
  pool=[0x8d0000+i*0x200 for i in range(n)]
  for i,d in enumerate(pool):
   u.mem_write(d,bytes(0x1a0))
   u.mem_write(d+0x22,bytes([1 if i%3==0 else 4]))
   for j in range(4):put(d+0x4c+j*20,0 if i>=8 else j)
  for player in [pool[0],pool[-1]]:
   drawn=set()
   for seed in range(32):
    grid=run(player,seed*799)
    # FR2 rerolls once if the first pick matches the player or
    # occurred twice. The second pick is final, even if it matches.
    state=seed*799
    reference=[]
    for slot in range(7):
     for attempt in range(2):
      state=(state*0x41c64e6d+12345)&0xffffffff
      index=int(((state>>16)&32767)*3.0518509447574615e-05*n)%n
      choice=pool[index]
      if choice!=player and reference.count(choice)<2:break
     reference.append(choice)
     if not slot:state=(state*0x41c64e6d+12345)&0xffffffff # first paint
    assert grid==reference,(n,seed,player,grid,reference)
    drawn.update(grid)
   assert set(pool)-{player}<=drawn<=set(pool)
 put(base+0x9540,pool[0]);put(base+0x9544,pool[1])
 for player in pool[:2]:
  assert run(player,17)==[pool[1-pool.index(player)],player]*3+[pool[1-pool.index(player)]]
 u.hook_del(h)
 print('OK 256 mixed grids, stock and imported players, Vintage and fallback')
