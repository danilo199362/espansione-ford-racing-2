"""Exercise RCRES, including its stock fallback and the second Confirm."""
import struct
from unicorn import Uc, UC_ARCH_X86, UC_MODE_32, UC_HOOK_CODE
from unicorn.x86_const import (UC_X86_REG_EAX as AX, UC_X86_REG_EDX as DX,
    UC_X86_REG_ECX as CX, UC_X86_REG_EIP as IP, UC_X86_REG_ESP as SP)

def check_results(image,base,routes):
    u=Uc(UC_ARCH_X86,UC_MODE_32)
    u.mem_map(0x400000,0x400000)
    u.mem_map(base,len(image))
    u.mem_write(base,bytes(image))
    def write(addr,n): u.mem_write(addr,struct.pack('<I',n))
    def read(addr): return struct.unpack('<I',u.mem_read(addr,4))[0]
    stack=0x620000
    screen=0x630000
    callback=0x640000
    stop=0x650000
    title=0x660000
    write(base+0x1000,callback)
    write(0x77f8c0,101);write(0x77f8c4,102)
    write(0x77f8c8,title);write(title,1);write(0x77aeac+4,callback+16)
    for i in range(17):write(screen+i*4,1000+i)
    for site in [callback,callback+16,0x467d90,0x483ff0,0x4833d0,0x475e90]:
        u.mem_write(site,b'\xc3')
    def calls(u,a,sz,unused):
        if a==callback:
            action=read(u.reg_read(SP)+4)
            assert action in (321,322)
            seen.append(action)
            u.reg_write(AX,screen if action==page else 0)
        elif a==0x475e90:u.reg_write(AX,read(0x52c838))
        elif a==0x4833d0:seen.append('stock')
        elif a==callback+16:seen.append(('title',u.reg_read(DX)))
        elif a==0x467d90:seen.append(('clear',u.reg_read(AX)))
        elif a==0x483ff0:seen.append((u.reg_read(DX),u.reg_read(AX)))
    u.hook_add(UC_HOOK_CODE,calls)
    def run(start,end,is_call):
        u.reg_write(SP,stack-int(is_call)*4);write(stack-4,end)
        u.emu_start(start,end,count=600)
        assert u.reg_read(IP)==end and u.reg_read(SP)==stack
    def rows(n):
        return [('clear',101),('clear',102),('title',1000)]+[(101+i%2,1001+i) for i in range(n*2)]
    for page in [0,321]:
        seen=[]
        run(base+routes[0x8323b],0x48323f,False)
        assert seen==['stock',321]+(rows(8) if page else []),seen
    # RCRES never consumes Confirm, even when Drift solo is selected.
    seen=[];page=322;write(0x52c838,2);u.reg_write(CX,38)
    run(base+0x75ea0,stop,True)
    assert not seen and u.reg_read(AX)==read(0x52c838)==2
    print("OK RCRES multiplayer rows, stock Confirm, fallback and native stack",hex(base))
