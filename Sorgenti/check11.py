"""Verify the 2004 automatic director in the relocated image. Run last."""
import struct
from unicorn.x86_const import *
from keystone import Ks,KS_ARCH_X86,KS_MODE_32

def cameras11(cpu,base):
 ks=Ks(KS_ARCH_X86,KS_MODE_32)
 def code(a,s):cpu.mem_write(a,bytes(ks.asm(s,a)[0]))
 def write(a,i):cpu.mem_write(a,struct.pack('<I',i))
 def read(a):return struct.unpack('<I',cpu.mem_read(a,4))[0]
 def run(addr,end):
  cpu.emu_start(addr,end,count=500)
  assert cpu.reg_read(UC_X86_REG_EIP)==end,hex(cpu.reg_read(UC_X86_REG_EIP))
 sp=0x8edf00
 frame=sp-0x100
 zone=0x8ee000
 rig=0x8ee300
 prop=0x8ee400
 trackCam=0x8ee600
 current=0x8ee800
 chase=0x8eea00
 method=0x8eec00
 write(rig,0)
 write(rig+4,prop)
 for node,group in ((trackCam,60001),(current,30014),(chase,30003)):
  write(node,0)
  write(node+4,node+16)
  write(node+16+0xa8,group)
 write(zone+0x50,trackCam)
 # Simulated object list and subject match. The real 4a2900 scans the
 # list and the native director decides whether a cut is necessary.
 write(0x78156c,method)
 write(0x78225c,method+16)
 code(method,f'mov eax,{trackCam};ret')
 code(method+16,f'cmp eax,{trackCam};jne last;mov eax,{chase};ret;last:xor eax,eax;ret')
 code(0x4a2b00,'mov eax,[edx+4];cmp [eax+0xa8],ebx;sete al;movzx eax,al;and eax,[0x8eee00];ret')
 code(0x4a5690,'mov eax,[0x8eee04];ret')
 code(0x4a5a90,'mov [0x8eee08],edx;mov [0x8eee0c],eax;ret 4')
 cpu.ctl_flush_tb()
 cases=0
 for token in [*range(1,27),0]:
  write(base+0x900c,base+0x8900+64*(token-1) if token else 0)
  for flags,sequence in ((0,0),(1,0),(0x21,0),(1,1)):
   write(prop+0x44,flags)
   write(prop+0x7c,sequence)
   auto=bool(token and flags&1 and not sequence)
   # Mobile and fixed zones. Only the automatic post-race camera
   # skips the track-specific lookup. The selected zone stays intact.
   for mobile in (0,1):
    write(zone+12,mobile)
    write(frame-0x18,rig)
    write(frame+0x14,0)
    cpu.reg_write(UC_X86_REG_EBP,frame)
    cpu.reg_write(UC_X86_REG_ESI,zone)
    cpu.reg_write(UC_X86_REG_ESP,frame-0x230)
    run(0x4a18ad,0x4a18b9 if auto or mobile else 0x4a1919)
   for available,active in [(1,current),(1,chase),(0,current)]:
    write(0x8eee00,available)
    write(0x8eee04,active)
    write(0x8eee08,0)
    write(0x8eee0c,0)
    write(sp,0x401000)
    cpu.reg_write(UC_X86_REG_ESP,sp)
    cpu.reg_write(UC_X86_REG_EAX,rig)
    cpu.reg_write(UC_X86_REG_EDX,zone)
    run(0x4a1b30,0x401000 if auto else 0x4a1b56)
    cut=auto and available and active!=chase
    assert read(0x8eee08)==(chase if cut else 0)
    assert read(0x8eee0c)==(rig if cut else 0)
    if auto:assert cpu.reg_read(UC_X86_REG_ESP)==sp+4
    assert read(zone+0x50)==trackCam
    cases+=1
 print('OK',cases,'director checks, 26 variants, stock reset, chase switch, fallback, driving and scripted cameras')

