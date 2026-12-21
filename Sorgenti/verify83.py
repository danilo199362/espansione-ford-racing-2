"""Read-only FR2 2004 verification. Exercise the relocated language dispatcher."""
from pathlib import Path
import sys, struct, hashlib, re
sys.path.insert(0,str(Path(__file__).resolve().parent))
from layout84 import HOOKS12,NAV99,layout,SIZE
from menu83 import TEXT_TABLE, TEXT_REFS, text_operands, garage_refs, GARAGE_SITES
from unicorn import UcError, Uc, UC_ARCH_X86, UC_MODE_32
from unicorn.x86_const import UC_X86_REG_EIP,UC_X86_REG_EBP,UC_X86_REG_ESP,UC_X86_REG_EDI,UC_X86_REG_EAX

root=Path(__file__).resolve().parent
def entries(name):
 for row in (root/name).read_text().splitlines():
  a,v=row.split()
  yield int(a,16),v

def u32(b,i):return struct.unpack_from('<I',b,i)[0]
def store(b,i,v):struct.pack_into('<I',b,i,v&0xffffffff)

def availability(emu,base):
 from unicorn.x86_const import UC_X86_REG_EDX,UC_X86_REG_ECX,UC_X86_REG_ESI
 from keystone import Ks,KS_ARCH_X86,KS_MODE_32
 def write(addr,n):emu.mem_write(addr,struct.pack('<I',n))
 # Event(63) stand-in: match a car pointer only, never its borrowed ID.
 # Provide a locked original in the same slot and exercise all seven paths.
 node=0x8d1000
 write(base+0x1000,0x8d0100)
 stub=Ks(KS_ARCH_X86,KS_MODE_32).asm("""
  xor eax,eax
  cmp dword ptr [esp+4],63
  jne done
  cmp dword ptr [esp+8],0x8d1010
  sete al
 done: ret""")[0]
 emu.mem_write(0x8d0100,bytes(stub))
 for pos in GARAGE_SITES:
  for obj in (node,0x8d2000):
   regs={UC_X86_REG_EBP:0x8e0000,UC_X86_REG_ESP:0x8df000,
         UC_X86_REG_EAX:12,UC_X86_REG_ECX:obj+16,UC_X86_REG_EDI:obj,
         UC_X86_REG_EDX:obj+16 if pos==0x78da0 else obj,UC_X86_REG_ESI:obj+16}
   write(0x8e0000-20,obj)
   for reg,val in regs.items():emu.reg_write(reg,val)
   end=0x400004+pos if obj==node else 0x4e0180
   emu.emu_start(0x400000+pos-1,end,count=60)
   assert emu.reg_read(UC_X86_REG_EIP)==end
   regs[UC_X86_REG_EAX]=3 if obj==node else 12
   if obj!=node:regs[UC_X86_REG_ESP]-=4
   for reg,val in regs.items():assert emu.reg_read(reg)==val
 # All imported cards bypass the native save check. Original cards use it.
 write(base+0x9000,0x8d3000)
 write(0x77f9a8,0x8d3000)
 for idx in [1,3,5,7,9,11,13,15,17,19,20,21,23,25]:
  write(base+0x9460,idx)
  emu.reg_write(UC_X86_REG_ESP,0x8df000)
  emu.emu_start(0x48775a,0x487870,count=50)
  assert emu.reg_read(UC_X86_REG_EIP)==0x487870
  assert u32(emu.mem_read(base+0x9004,4),0)==idx
 write(base+0x9460,0)
 write(base+0x9200,0)
 emu.reg_write(UC_X86_REG_ESI,node)
 emu.emu_start(0x48775a,0x4e0280,count=50)
 assert emu.reg_read(UC_X86_REG_EIP)==0x4e0280

def test(stock,base):
 assert hashlib.sha256(stock).hexdigest()=='de0e88a1bda9df8aebd1ea1d27ce7bae500645aea9722e96b385324812e49768'
 image=bytearray(0x136000)
 image[0x1000:0xf0600]=stock[0x400:0xefa00]
 image[0xf2000:0x135400]=stock[0xf0a00:0x133e00]
 from layer import baseline
 addon,baseparts,refs=baseline()
 for i,data in baseparts:image[i:i+len(data)]=data
 parts=[]
 garage_refs(addon,refs,parts)
 for i,data in parts:
  assert image[i]==0xe8 and i+0x400005+u32(image,i+1)==0x4e0180
  image[i:i+len(data)]=data
 patch=[]
 assert image[0x9bc56:0x9bc5b]==bytes.fromhex("e875030000")
 assert image[0xbbd41:0xbbd46]==bytes.fromhex("e8dae4ffff")
 for i in NAV99:assert image[i]==0xe8 and 0x400005+i+u32(image,i+1)==0x475aa0
 for site,(_,pattern) in HOOKS12.items():
  expected=bytes.fromhex(pattern)
  assert image[site:site+len(expected)]==expected
 pointers=layout(addon,patch)
 refs.extend([(0x9bc57,0x77aa0),(0xbbd42,0x77da0)])
 refs.extend((site+1,0x77ce0) for site in NAV99)
 refs.extend((site+1,dest) for site,(dest,_) in HOOKS12.items())
 for i,data in patch:image[i:i+len(data)]=data
 for i,target in pointers:store(image,i,base+target)
 delta=base-0x7b0000
 changes={}
 for i in range(len(addon)-3):
  v=u32(addon,i)
  if 0x7b0000<=v<0x7bb000 or 0x821000<=v<0x827000:changes[i]=v+delta
 for m in re.finditer(rb'[\xe8\xe9]|\x0f[\x80-\x8f]',addon):
  i=m.end()
  if 0x401000<=(0x7b0004+i+u32(addon,i))&0xffffffff<0x4f1000:changes[i]=u32(addon,i)-delta
 assert len(changes)==1158+496,len(changes)  # layer.py: absolute + external
 for i,v in changes.items():store(addon,i,v)
 for off in text_operands(addon):
  store(addon,off,u32(addon,off)+delta//4)
 for i,target in refs:
  assert (0x400004+i+u32(image,i))&0xffffffff==0x7b0000+(0x75580 if i in GARAGE_SITES and i!=0x789fe else target)
  store(image,i,base+target-0x400004-i)
 for first,last in [(0x57900,0x57c00),(0x6a3d6,0x6a3dc),(0xcfe79,0xcfe7d)]:
  assert image[first:last]==stock[first-0xc00:last-0xc00]
 assert b'cars\\carset80\x00' in image
 emu=Uc(UC_ARCH_X86,UC_MODE_32)
 emu.mem_map(0x400000,0x3b0000)
 emu.mem_map(0x8d0000,0x20000)
 emu.mem_map(base,SIZE)
 emu.mem_write(0x400000,bytes(image))
 emu.mem_write(base,bytes(addon))
 from checkLights295 import verify_lights
 lights=Uc(UC_ARCH_X86,UC_MODE_32)
 lights.mem_map(0x400000,0x3b0000)
 lights.mem_map(0x8d0000,0x20000)
 lights.mem_map(base,SIZE)
 lights.mem_write(0x400000,bytes(image))
 lights.mem_write(base,bytes(addon))
 verify_lights(lights,base)
 from checkFront298 import verify_front
 verify_front(lights,base)
 from checkSnow28 import verify_snow
 verify_snow(emu,base)
 from checkTurbo281 import verify_turbo
 verify_turbo(emu,base)
 from checkTerrain284 import verify_terrain
 verify_terrain(emu,base)
 def lookup(index):
  emu.reg_write(UC_X86_REG_ESP,0x8df000)
  emu.mem_write(0x8df000,struct.pack('<I',0x401000))
  emu.reg_write(UC_X86_REG_EAX,index)
  emu.emu_start(0x4b4620,0x401000,count=30)
  assert emu.reg_read(UC_X86_REG_EIP)==0x401000
  return emu.reg_read(UC_X86_REG_EAX)

 # In 0.82 the Italian Turbo description pointed at an unmapped page.
 try:
  lookup(0xc525)
 except UcError:
  assert emu.reg_read(UC_X86_REG_EIP)==0x4b462e
  assert emu.reg_read(UC_X86_REG_EAX)+TEXT_TABLE==0x7b6e24
 else:
  raise AssertionError("Expected 0.82 fault")
 emu.mem_write(TEXT_TABLE+4,struct.pack('<I',0x510000))
 assert lookup(1)==0x510000
 def check_label(index,offset):
  ptr=lookup(index)
  assert ptr==u32(addon,offset) and base<=ptr<base+len(addon)
  text=bytes(emu.mem_read(ptr,512)).decode('utf-16le',errors='replace').split(chr(0))[0]
  assert text and chr(0xfffd) not in text
  return text
 for operand,slot in TEXT_REFS:
  assert TEXT_TABLE+4*u32(addon,operand)==base+slot
 for idx in range(24):
  check_label(u32(addon,0x599f)+idx,0x6650+4*idx)
 tracks=0
 for idx in range(1,26):
  offset=0x87fc+idx*4
  if u32(addon,offset):
   check_label(u32(addon,0x74f50)+idx,offset)
   tracks+=1
 assert tracks==14
 emu.mem_write(base+0x9534,struct.pack('<I',0x520000))
 for off in (0x755e2,0x75634):
  assert lookup(u32(addon,off))==0x520000
 for lang,index in [(7,1),(9,0),(12,2),(16,3),(10,4),(22,5),(100,0)]:
  emu.reg_write(UC_X86_REG_EBP,0x8e0000)
  emu.reg_write(UC_X86_REG_ESP,0x8df000)
  emu.reg_write(UC_X86_REG_EAX,0x1234)
  emu.mem_write(0x8e0000-40,struct.pack('<I',lang))
  emu.emu_start(0x40e07a,0x40e080,count=60)
  assert emu.reg_read(UC_X86_REG_EIP)==0x40e080
  assert emu.reg_read(UC_X86_REG_EAX)==0x1234 and emu.reg_read(UC_X86_REG_EDI)==lang
  assert emu.reg_read(UC_X86_REG_ESP)==0x8df000
  assert emu.mem_read(base+0x1ff0,4)==struct.pack('<I',index)
  for mode in range(3):
   emu.reg_write(UC_X86_REG_EDI,mode)
   emu.emu_start(base+0x6d00,base+0x6d1a,count=12)
   assert emu.reg_read(UC_X86_REG_EIP)==base+0x6d1a
   ident=emu.reg_read(UC_X86_REG_EDI)
   item=3*index+mode
   desc=check_label(ident,0x6e00+4*item)
   title=check_label(ident+18,0x6e48+4*item)
   if mode==0:
    assert '20' in desc
   if item==9:
    assert title=='TURBO' and desc.startswith('TIENI PREMUTO')
   for operand in (0x7131e,0x73101,0x739aa):
    assert lookup(u32(addon,operand)+item+int(operand==0x7131e))==lookup(ident+18)
   assert lookup(u32(addon,0x73a2a)+item)==lookup(ident)
 availability(emu,base)
 from check84 import exercise
 exercise(emu,base)
 from check85 import grid85
 grid85(emu,base)
 from check91 import pair91
 pair91(emu,base)
 from check97 import menus97
 menus97(emu,base)
 from check93 import finish93
 finish93(emu,base)
 from check95 import results95
 results95(emu,base)
 from check96 import records96
 records96(emu,base)
 from check98 import paint98
 paint98(emu,base)
 from check982 import cycles982
 cycles982(emu,base)
 from check983 import row983
 row983(emu,base)
 from check99 import multiplayer99
 multiplayer99(emu,base)
 from check12 import textures12
 textures12(emu,base)
 from check100 import lobby100
 lobby100(emu,base)
 from check11 import cameras11
 cameras11(emu,base)
 from check150 import menu150
 menu150(emu,base)
 from check151 import visual151
 visual151(emu,base)
 print("OK",hex(base),"0.82 reproduced, 0.83 menu, 6 languages + fallback, 24 cars, 14 track slots, historic category, availability + native fallback, audio")
if __name__=='__main__':
 if not __debug__:raise SystemExit("Require assertions")
 for addr in [0x2460000,0x1000000,0x37000000,0x69300000]:test(Path(sys.argv[1]).read_bytes(),addr)
