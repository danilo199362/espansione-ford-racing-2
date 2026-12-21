"""Optional offline check of FR2's lap initializer and finish comparison.

Run with Python 3.12 and Sorgenti/requirements.txt. Reads the supported
2004 executable as data. Does not launch FR2 or connect to a network.
The finish test accepts raw lap settings, including legacy values. No lobby or real players are used.
"""
from pathlib import Path
import hashlib, sys, struct
if not __debug__:
    raise SystemExit("Run with assertions enabled")
if len(sys.argv)!=2:
    raise SystemExit("Usage: python -B Verifica-Staffetta-2981.py <FR2 folder>")
game=Path(sys.argv[1]).resolve()
sys.path.insert(0,str(Path(__file__).resolve().parent/'Sorgenti'))
import layer
def sha(file):
    return hashlib.sha256(file.read_bytes()).hexdigest().upper()
import pefile
from unicorn import Uc,UC_ARCH_X86,UC_MODE_32
from unicorn.x86_const import *
buf,parts,refs=layer.baseline()
layer.layout(buf,parts)
assert sha(game/'fr2.exe')=='DE0E88A1BDA9DF8AEBD1EA1D27CE7BAE500645AEA9722E96B385324812E49768'
image=pefile.PE(str(game/'fr2.exe')).get_memory_mapped_image()
u=Uc(UC_ARCH_X86,UC_MODE_32)
u.mem_map(0x400000,0x600000)
u.mem_write(0x400000,image)
u.mem_write(0x7b0000,bytes(buf))
def w(a,n):u.mem_write(a,struct.pack('<I',n))
def r(a):return struct.unpack('<I',u.mem_read(a,4))[0]
for off,b in parts:
 if off in (0xad6f6,0xb0b93):u.mem_write(0x400000+off,b)
for off in (0xad6f7,0xb0b94):
 w(0x400000+off,0x7b0000+dict(refs)[off]-0x400004-off)
def run(start,end):
 u.reg_write(UC_X86_REG_ESP,0x900000)
 u.reg_write(UC_X86_REG_EBP,0x901000)
 u.emu_start(start,end,count=400)
 assert u.reg_read(UC_X86_REG_EIP)==end
ctx=0x880000
w(0x52c5d0,ctx)
races=drivers=0
for mode in (3,1,0):
 for profile,lan,locals_,count in [('host',4,1,8),('client',4,1,8),('split',0,2,2),('solo',0,1,2)]:
  w(0x7b9024,mode);w(0x7b1030,lan);w(ctx+0x58,locals_)
  results=[]
  for n in (2,5,3,1,4,10,6,7,8,9,2):
   w(ctx+0x48,n);w(0x77f8f4,3 if profile=='client' else n)
   u.reg_write(UC_X86_REG_ECX,ctx)
   w(0x785280,0xff)
   run(0x4ad6f6,0x4b0a5c)
   expected=n
   assert r(0x785280)==expected
   for seat in range(count):
    actor=0x910000+0x2000*seat
    props=actor+0x100
    w(actor+4,props)
    w(props+0x12c,0x10000)
    for lap in range(1,expected+1):
     u.reg_write(UC_X86_REG_ESI,actor)
     run(0x4b0b8b,0x4b0ba4)
     assert u.mem_read(props+0x12e,1)[0]==lap+1
     assert u.mem_read(props+0x12c,1)[0]==(lap==expected),(n,lap)
    drivers+=1
   races+=1
   results.append(expected)
  if mode==3:print(profile,'selected 2,5,3,1,4,10,6,7,8,9,2 finish', results)
print('OK',races,'initializations',drivers,'drivers')

# Check the actual left/right handlers. Replace audio and UI drawing
# with returns. The options row dispatcher and redraw hook run as installed.
for off,b in parts:
 if off in (0x84ee0,0x8525a):u.mem_write(0x400000+off,b)
for off in (0x84ee1,0x8525b):
 w(0x400000+off,0x7b0000+dict(refs)[off]-0x400004-off)
for addr in (0x4d02b0,0x825f71):u.mem_write(addr,bytes([195]))
w(0x7b9034,3);w(0x7b1000,1);w(0x7b1030,0)
w(ctx,5);w(ctx+0xb80,0);w(ctx+0x58,1)
w(0x52cb7c,0x885000);w(0x885084,9)
w(0x77f960,1);w(0x77f918,7)
for n in range(2,10):
 for rivals in range(1,8):
  for row in (1,2):
   for key,step in [(2,-1),(3,1)]:
    w(0x77f8f4,n);w(0x77f8fc,rivals)
    w(0x890000,key);w(0x900010,0x999000)
    u.reg_write(UC_X86_REG_EAX,0x890000)
    u.reg_write(UC_X86_REG_ECX,row)
    run(0x48525a,0x999000)
    got=r(0x77f8f4),r(0x77f8fc)
    want=max(2,min(9,n+step*(row==1))),max(1,min(7,rivals+step*(row==2)))
    assert got==want,(row,key,n,rivals,got,want)
   # Exercise Same/Mixed through the game's row dispatcher as well.
  for field in (1,2):
   for key in (2,3):
    w(0x77f91c,field);w(0x77f8f4,n);w(0x77f8fc,rivals)
    w(0x890000,key);w(0x900010,0x999000)
    u.reg_write(UC_X86_REG_EAX,0x890000)
    u.reg_write(UC_X86_REG_ECX,3)
    run(0x48525a,0x999000)
    assert (r(0x77f91c),r(0x77f8f4),r(0x77f8fc))==(3-field,n,rivals)
print("OK Solo Relay 448 menu transitions, including Same and Mixed")

# Run the native reserve setup for a player and seven computer drivers.
# The same harness also tests the network roles in verify83.py.
from check91 import pair91
solo=Uc(UC_ARCH_X86,UC_MODE_32)
solo.mem_map(0x400000,0x600000)
solo.mem_write(0x400000,image)
solo.mem_write(0x7b0000,bytes(buf))
for i,b in parts:solo.mem_write(0x400000+i,b)
for off,o in refs:solo.mem_write(0x400000+off,struct.pack('<I',(0x7b0000+o-0x400004-off)&0xffffffff))
pair91(solo,0x7b0000,solo_grid=True)
