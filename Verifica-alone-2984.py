"""Read-only test of both original FR2 2004 glare calculations.
Run with the build environment and the path to the unmodified game executable.
"""
import struct,sys,hashlib
from pathlib import Path
if len(sys.argv)!=2 or not __debug__:raise SystemExit(__doc__)
stock=Path(sys.argv[1]).read_bytes()
assert hashlib.sha256(stock).hexdigest()=='de0e88a1bda9df8aebd1ea1d27ce7bae500645aea9722e96b385324812e49768'
buf=bytearray(0x136000)
buf[0x1000:0xf0600]=stock[0x400:0xefa00]
buf[0xf2000:0x135400]=stock[0xf0a00:0x133e00]
assert '>.61f?.96f:.97f' in (Path(__file__).parent/'Sorgenti/lights63.h').read_text()
from unicorn import Uc,UC_ARCH_X86,UC_MODE_32
from unicorn.x86_const import *
import math
e=Uc(UC_ARCH_X86,UC_MODE_32);e.mem_map(0x400000,0x500000);e.mem_write(0x400000,bytes(buf))
def put(a,*xs):e.mem_write(a,struct.pack('<%dI'%len(xs),*xs))
def fl(a,*xs):e.mem_write(a,struct.pack('<%df'%len(xs),*xs))
def size(dx,dy,vec):
 q=0x6e2a40;cam=0x8d0000;bp=0x8e0000
 put(0x6649a4,cam);put(0x52baf4,0x8d0200);fl(0x8d0204,1.)
 fl(cam+0x30,dx*5,dy*5,5)
 fl(q,0,0,0,1);fl(q+32,*vec,0)
 fl(q+48,1.2);put(q+64,1);fl(bp-0x24,.2)
 for reg,val in [(UC_X86_REG_ESI,q),(UC_X86_REG_EBP,bp),(UC_X86_REG_ESP,bp-0x400)]:e.reg_write(reg,val)
 e.emu_start(0x43f02a,0x43f149,count=500)
 assert e.reg_read(UC_X86_REG_EIP)==0x43f149
 return struct.unpack('<2f',e.mem_read(bp-0x2c,8))

def primary(dx,dy,gain):
    q=0x6e2a40;cam=0x8d0000;bp=0x8e0000
    put(0x6649a4,cam);put(0x52baf4,0x8d0200);fl(0x8d0204,1.)
    norm=math.hypot(dx,dy,1)
    fl(cam+0x20,-dx/norm,-dy/norm,-1/norm,0)
    fl(q+32,0,0,gain,0)
    put(q+64,1);fl(bp-0x20,.2);fl(bp-0x1c,1.2);put(bp-0x14,0xffffffff);put(bp-0x3c,1)
    for reg,val in [(UC_X86_REG_EDX,cam+32),(UC_X86_REG_ESI,q),(UC_X86_REG_EBP,bp),(UC_X86_REG_ESP,bp-0x400)]:e.reg_write(reg,val)
    e.emu_start(0x43e90b,0x43ea14,count=500)
    assert e.reg_read(UC_X86_REG_EIP)==0x43ea14
    u,w=[struct.unpack('<f',e.mem_read(bp-k,4))[0] for k in (0x28,0x30)]
    return math.hypot(u,w),struct.unpack('<B',e.mem_read(bp-0x11,1))[0]
for dx,dy in [(0,0),(0,.5),(.5,.2),(-1,.25),(-1.7,.5)]:
    o=primary(dx,dy,1.)
    s=size(dx,dy,(0,0,1.))[0]
    for k in (.97,.96):
        p=primary(dx,dy,k)
        assert abs(p[0]/o[0]-k**16)<.00001
        assert p[1]<=o[1]
        assert abs(size(dx,dy,(0,0,k))[0]/s-k**4)<.0001
        print("View slopes",dx,dy,"gain",k,"relative size",round(p[0]/o[0],3),"alpha (new, old)",p[1],o[1])
print("OK GT-R glow, both lamp pairs and both renderer calculations")
