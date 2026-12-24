"""Run last in verify83. Scratch buffers only, never touch a player's save."""
import struct
from unicorn.x86_const import (UC_X86_REG_EAX as AX, UC_X86_REG_EDX as DX,
 UC_X86_REG_EBX as BX, UC_X86_REG_ECX as CX, UC_X86_REG_ESI as SI,
 UC_X86_REG_ESP as SP, UC_X86_REG_EIP as IP)

def records96(emu,base):
 def put(addr,value): emu.mem_write(addr,struct.pack('<I',value))
 def get(addr): return struct.unpack('<I',emu.mem_read(addr,4))[0]
 def bits(time):return struct.unpack('<I',struct.pack('<f',time))[0]
 sp,end,props,cb,out=0x8ef000,0x8dc200,0x8db000,0x8dc300,0x8dc400
 def run(addr,stop=end):
  emu.reg_write(SP,sp)
  put(sp,end)
  try: emu.emu_start(addr,stop,count=50000)
  except Exception:
   print('failed at',hex(emu.reg_read(IP)),hex(emu.reg_read(IP)-base))
   raise
  assert emu.reg_read(IP)==stop,hex(emu.reg_read(IP))
  return emu.reg_read(AX)
 put(base+0x1000,cb)
 # Simulate the C callback. Log action and return our chosen time.
 emu.mem_write(cb,b'\x8b\x44\x24\x04\xa3'+struct.pack('<I',cb+32)+b'\xa1'+struct.pack('<I',cb+36)+b'\xc3')
 put(props+0x124,bits(41))
 emu.ctl_flush_tb()
 for m in (0,1,3,2):
  put(base+0x9020,m)
  put(base+0x9024,m)
  assert run(0x47fe39,0x47fe3e)==(0x35d if m==2 else 0xea)
  for lap in (1,2):
   for t in (0,90.25):
    put(props+0x12e,lap)
    put(cb+32,0)
    put(cb+36,bits(t))
    emu.reg_write(AX,props)
    assert run(0x4b0d3a,0x4b0d40)==bits(t if m==2 else 41 if lap==2 else 0)
    assert get(cb+32)==(194 if m==2 else 0) and emu.reg_read(SP)==sp
 # Real FR2 entry check, sorter, save event and lookup. Stub profile/UI calls.
 for address,value in [(0x470bc0,2),(0x46ccc0,0),(0x4d68b0,0),(0x46cdd0,3)]:
  emu.mem_write(address,b'\xb8'+struct.pack('<I',value)+b'\xc3')
 for address in [0x4d5df0,0x42d2d0,0x401810,0x410510]:emu.mem_write(address,b'\xc3')
 emu.mem_write(0x470d10,b'\xc7\x02ABC\0\xc3')
 emu.ctl_flush_tb()
 # Unicorn has flat segments without Windows descriptors. Emulate the
 # sorter's segment restores as stack pops, preserving the flat mapping.
 from unicorn import UC_HOOK_CODE
 def restore(uc,addr,size,user):
  uc.reg_write(SP,uc.reg_read(SP)+4)
  uc.reg_write(IP,addr+size)
 for addr in [0x4e36e1,0x4e36e3,0x4e36e5,0x4e30e2,0x4e3104,0x4e35d7,0x4e35f9,0x4e362e,0x4e3650]:
  emu.hook_add(UC_HOOK_CODE,restore,begin=addr,end=addr)
 table=0x920000
 emu.mem_map(table,0x30000)
 put(base+0x95e0,0)
 put(props+0x38,7)
 put(props+0x140,4)
 for imported,historic,reverse in [(0,0,0),(0,0,1),(28,0,0),(0,1,1),(28,1,0)]:
  emu.mem_write(table,bytes(0x30000))
  track=5
  idx=(imported or track)+(32 if historic and imported else 0)
  row=table+2160*idx+4*60
  put(row+360+4,bits(20))
  put(row+1440+60,0x41424344)
  for offset,value in [(0x1e00,reverse),(0x9444,imported),(0x9448,2),(0x9440,imported),
                       (0x9520,historic),(0x9528,historic),(0x900c,0),(0x9020,2),(0x9024,2)]:
   put(base+offset,value)
  slot=0x9600+48 if historic else 0x9400+24 if imported else 0x9100+24
  put(base+slot+12*reverse+8,table+1080)
  put(base+0x9028,0)
  put(0x530058,0)
  for t in [90.25,80,0,70,100,60,120,75]:
   put(cb+36,bits(t))
   put(cb+32,0)
   emu.reg_write(AX,props)
   emu.reg_write(DX,props)
   emu.reg_write(SI,track)
   run(0x4b0d3a,0x4b0d67)
   assert emu.reg_read(SP)==sp
   assert emu.mem_read(0x530058,1)[0]==int(t not in (0,120)),(t,imported,historic,reverse)
   run(0x4e1220)
   assert get(cb+32)==(194 if t in (0,120) else 32 if reverse else 69),(get(cb+32),t)
  put(base+0x9028,1)
  put(base+0x9024,0)
  for n,t in enumerate((60,70,75,80,90.25)):
   emu.reg_write(AX,track)
   emu.reg_write(DX,1)
   emu.reg_write(BX,4)
   emu.reg_write(CX,n)
   put(sp+4,out)
   run(0x4e0ee0)
   assert get(out+40)==bits(t) and get(row+1440+12*n+4)==bits(t)
   assert get(row+360+4)==bits(20)
   assert get(row+1440+60)==0x41424344
 print('OK corrected time, first lap, timeout, translated header, fastest five, normal/reverse, imported and historic')
 # 3.1.92. Both time modes use the native sorter. The prior 61-byte copy
 # on stock tracks damaged the initials of the next car class.
 emu.mem_write(0x46cdd0,b'\xb8\x05\0\0\0\xc3')
 emu.ctl_flush_tb()
 for m in (1,3):
  for imported,historic,reverse in [(0,0,0),(0,0,1),(15,0,0),(16,0,0),(28,0,1),(0,1,1),(28,1,1)]:
   emu.mem_write(table,bytes(0x30000))
   idx=(imported or track)+(32 if historic and imported else 0)
   row=table+2160*idx+4*60+360
   put(row+60,0x41424344)
   for offset,value in [(0x1e00,reverse),(0x9444,imported),(0x9448,m),(0x9440,imported),
                        (0x9520,historic),(0x9528,historic),(0x900c,base+0x8900 if imported else 0),
                        (0x9020,m),(0x9024,m),(0x9028,0)]:
    put(base+offset,value)
   slot=0x9600+24*m if historic else 0x9400+12*m if imported else 0x9100+24*(m-1)
   put(base+slot+(0 if imported else 12*reverse)+8,table)
   put(0x530058,0)
   for t in (90.25,80,0,70,100,60,120,75):
    put(props+0x124,bits(t))
    put(props+0x12e,3)
    put(cb+32,0)
    emu.reg_write(AX,props);emu.reg_write(DX,props);emu.reg_write(SI,track)
    run(0x4b0d3a,0x4b0d67)
    accept=t not in (0,120)
    assert emu.mem_read(0x530058,1)[0]==int(accept)
    if accept:
     assert get(0x79ba38)==1 and get(0x79ba44)==0x4ae1c0 and get(0x79ba3c)==4
     assert get(0x79ba40)==bits(t)
    run(0x4e1220)
    assert get(cb+32)==(0 if not accept else 32 if reverse else 69)
    assert get(row+60)==0x41424344
   # View after the race has been unloaded.
   put(base+0x9028,1);put(base+0x9024,0);put(base+0x9444,0);put(base+0x9520,0)
   for n,t in enumerate((60,70,75,80,90.25)):
    emu.reg_write(AX,track);emu.reg_write(DX,1);emu.reg_write(BX,4);emu.reg_write(CX,n)
    put(sp+4,out)
    run(0x4e0ee0)
    assert get(out+40)==bits(t) and get(row+12*n+4)==bits(t)
 print('OK 392: Turbo and Relay native best five, original/imported/reverse/historic, neighbouring classes intact')
