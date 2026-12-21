"""Run the actual FR2 2004 transform and rear-light submission."""
import struct
from unicorn.x86_const import *
def verify_lights(e,base):
    def put(a,*xs):e.mem_write(a,struct.pack('<%dI'%len(xs),*xs))
    def fl(a,*xs):e.mem_write(a,struct.pack('<%df'%len(xs),*xs))
    def u(a):return struct.unpack('<I',e.mem_read(a,4))[0]
    sp,cb,actor,entity,props,node,lamp=0x8ee000,0x8d3000,0x8d4000,0x8d5000,0x8d5100,0x8d5400,0x8d5500
    put(base+0x1000,cb)
    put(entity,4,props)
    put(props+0x1c0,node)
    put(node,lamp,0,0)
    fl(lamp,.75,1.04,-2.67,0,0,0,-1,0)
    fl(actor+8,1,0,0,0,0,1,0,0,0,0,1,0,10,20,30,1)
    put(0x6e7690,0x8d6000)
    for strength in [0,.2,.5,.75,1]:
        for white in (0,1):
            fl(0x746db4,strength)
            fl(props+0x1fc,max(1,.65/max(.2,strength)))
            fl(lamp+48,1,white,white,1)
            put(0x7489b0,0)
            cb+=16;put(base+0x1000,cb)
            e.mem_write(cb,b'\xb8'+struct.pack('<I',entity)+b'\xc3')
            put(sp,0x8df000)
            for reg,val in [(UC_X86_REG_EDX,entity),(UC_X86_REG_EBX,actor),(UC_X86_REG_ESP,sp),(UC_X86_REG_EBP,0x8ef000)]:
                e.reg_write(reg,val)
            e.emu_start(base+0x73c90,0x8df000,count=4000)
            assert e.reg_read(UC_X86_REG_EIP)==0x8df000 and e.reg_read(UC_X86_REG_ESP)==sp+4
            assert e.reg_read(UC_X86_REG_EBP)==0x8ef000
            assert u(0x7489b0)==1
            if u(0x7489b0):
                xyz=struct.unpack('<3f',e.mem_read(0x6e2a40,12))
                assert max(abs(x-y) for x,y in zip(xyz,(10.75,21.04,27.33)))<.001,xyz
                rgb=u(0x6e2a40+0x41)&0xffffff
                assert abs((rgb>>16)-255*max(strength,.65))<2 and (rgb&65535)==((rgb>>16)*257 if white else 0),hex(rgb)
            assert u(0x746db4)==struct.unpack('<I',struct.pack('<f',strength))[0]
    put(0x7489b0,0);put(0x746db4,0);put(0x6e7690,0)
    print("OK rear light adapter, day/night, RGB, placement and stack",hex(base))

