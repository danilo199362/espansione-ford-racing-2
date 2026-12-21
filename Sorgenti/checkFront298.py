"""Verify front-light submissions in the original 2004 transform."""
from pathlib import Path
import math,struct,re
from unicorn.x86_const import *

def verify_front(e,base):
    def put(a,*xs):e.mem_write(a,struct.pack('<%dI'%len(xs),*xs))
    def fl(a,*xs):e.mem_write(a,struct.pack('<%df'%len(xs),*xs))
    def u(a):return struct.unpack('<I',e.mem_read(a,4))[0]
    sp,cb,actor,entity,props,node,lamp=0x8ee000,0x8d3c00,0x8d4000,0x8d5000,0x8d5100,0x8d5400,0x8d5500
    put(base+0x1000,cb)
    put(entity,4,props)
    put(props+0x1b8,node,0,0)
    fl(props+0x1fc,0)
    put(0x6e7690,0x8d6000)
    e.mem_write(cb,b'\xb8'+struct.pack('<I',entity)+b'\xc3')
    tests=0
    for row in Path(__file__).with_name('positions64.h').read_text().splitlines()[35:]:
        front=row.split('}},',1)[0]+'}'
        pts=[tuple(map(float,p)) for p in re.findall(r'{([-\d.]+)f,([-\d.]+)f,([-\d.]+)f}',front)]
        assert len(pts)==int(row.split(',')[1])
        for j,(x,y,z) in enumerate(pts):
            put(node+12*j,lamp+64*j,0,node+12*(j+1) if j+1<len(pts) else 0)
            gain=(.97 if j<2 else .96) if row.startswith('{"X22"') else 1.
            fl(lamp+64*j,x,y,z,0,0,0,gain,0,0,0,0,0,1,1,1,1)
        model_a=row.startswith('{"X01"')
        if model_a:
            assert len(pts)==2 and all(abs(pt[2]-1.629814)<1e-6 for pt in pts)
        detailed=int(row[3:5]) in (1,2,3,4,5,9,11,12,13,14,15,16,17,18,19,20,22,23)
        for angle in ([0,.15,-.15,.45,-.45,.8,-.8,1.05,-1.05] if detailed else [0,.45,-.45]):
            c,s=math.cos(angle),math.sin(angle)
            fl(actor+8,c,0,-s,0,0,1,0,0,s,0,c,0,10,20,30,1)
            for strength in ([0,.09,.25,.5,1] if detailed else [0,.5,1]):
                fl(0x746db4,strength)
                put(0x7489b0,0)
                put(sp,0x8df000)
                for reg,val in [(UC_X86_REG_EDX,entity),(UC_X86_REG_EBX,actor),(UC_X86_REG_ESP,sp),(UC_X86_REG_EBP,0x8ef000)]:
                    e.reg_write(reg,val)
                e.emu_start(base+0x73c90,0x8df000,count=16000)
                assert e.reg_read(UC_X86_REG_EIP)==0x8df000 and e.reg_read(UC_X86_REG_ESP)==sp+4
                assert u(0x7489b0)==len(pts),(strength,len(pts),u(0x7489b0))
                for j,(x,y,z) in enumerate(pts):
                    addr=0x6e2a40+76*j
                    xyz=struct.unpack('<3f',e.mem_read(addr,12))
                    assert math.dist(xyz,(10+c*x+s*z,20+y,30-s*x+c*z))<.001,(angle,xyz)
                    assert u(addr+0x38)==2
                    if row.startswith('{"X22"'):
                        gain=.97 if j<2 else .96
                        direction=struct.unpack('<3f',e.mem_read(addr+32,12))
                        assert math.dist(direction,(s*gain,0,c*gain))<.00001
                        assert abs(struct.unpack('<f',e.mem_read(addr+48,4))[0]-1.2)<.00001
                    rgb=u(addr+0x41)&0xffffff
                    assert abs((rgb>>16)-255*strength)<2 and rgb==(rgb>>16)*65793,(hex(rgb),strength)
                    tests+=1
    put(0x7489b0,0);put(0x746db4,0);put(0x6e7690,0)
    print("OK",tests,"front lamp transforms, day/night, steering and RGB",hex(base))
