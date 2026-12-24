"""Exercise the relocated race initializer without needing any game files."""
import struct
from unicorn import Uc, UC_ARCH_X86, UC_MODE_32
from unicorn.x86_const import UC_X86_REG_EAX, UC_X86_REG_ECX, UC_X86_REG_ESP

def check_start(image, base, routes):
    from checkResults384 import check_results
    check_results(image,base,routes)
    u = Uc(UC_ARCH_X86, UC_MODE_32)
    u.mem_map(0x400000, 0x400000)
    u.mem_map(base, (len(image)+4095) & ~4095)
    u.mem_write(base, bytes(image))
    from unicorn import UC_PROT_READ, UC_PROT_EXEC
    for start,size in [(0,0x1000),(0x2000,0x7000),(0x71000,0x7000)]:
        u.mem_protect(base+start,size,UC_PROT_READ|UC_PROT_EXEC)
    ctx, stack = 0x610000, 0x620000
    def write(addr, n):
        u.mem_write(addr, struct.pack('<I', n))
    # Stop at FR2's lap initializer. Its argument must come from the
    # committed options even if the previous menu value is still 3.
    write(0x77f8f4, 3)
    for mode in (3, 0, 1, 2):
        write(base+0x9024, mode)
        for network, local_players in ((0,1), (0,2), (4,1)):
            write(base+0x1030, network)
            write(ctx+0x58, local_players)
            for laps in (2, 5, 1, 3, 10, 4, 99):
                write(ctx+0x48, laps)
                u.reg_write(UC_X86_REG_EAX, 0)
                u.reg_write(UC_X86_REG_ECX, ctx)
                u.reg_write(UC_X86_REG_ESP, stack)
                u.emu_start(base+routes[0xad6f7], 0x4b0a40, count=32)
                assert u.reg_read(UC_X86_REG_ESP) == stack-4
                assert u.reg_read(UC_X86_REG_EAX) == laps, (mode, network, local_players, laps)
                assert u.mem_read(stack-4,4) == struct.pack('<I',base+0x71d56)
    # Stop at the native renderer and record the options it actually sees.
    u.mem_write(base+0x75f71,bytes.fromhex("a1f4f87700a300006300a1fcf87700a304006300c3"))
    write(base+0x1000,1)
    write(0x52c5d0,ctx)
    write(ctx,5)
    write(base+0x9034,3)
    for network,players,split in [(0,1,0),(0,2,0),(0,1,3),(4,1,0)]:
        write(base+0x1030,network)
        write(ctx+0x58,players)
        write(ctx+0xb80,split)
        for laps in range(1,11):
            for bots in range(9):
                write(0x77f8f4,laps)
                write(0x77f8fc,bots)
                write(stack,0x640000)
                u.reg_write(UC_X86_REG_ESP,stack)
                u.emu_start(base+0x75f38,0x640000,count=160)
                assert u.reg_read(UC_X86_REG_ESP)==stack+4
                solo=not network and players==1 and not split
                saved=(max(2,min(9,laps)),max(1,min(7,bots))) if solo else (laps,bots)
                shown=(laps,1) if players==2 or split else saved
                assert struct.unpack("<II",u.mem_read(0x630000,8))==shown,(network,players,split,laps,bots,shown)
                assert tuple(struct.unpack("<I",u.mem_read(x,4))[0] for x in (0x77f8f4,0x77f8fc))==saved
                if solo:
                    assert u.mem_read(0x77f960,4)==struct.pack("<I",1)
                    assert u.mem_read(0x77f918,4)==struct.pack("<I",7)
    write(base+0x9034,2)
    write(base+0x1030,0)
    write(ctx+0x58,1)
    write(ctx+0xb80,2)
    for drift in (0,1,0):
        write(base+0x9e04,drift)
        write(0x77f8f4,4)
        write(0x77f8fc,5)
        write(stack,0x640000)
        u.reg_write(UC_X86_REG_ESP,stack)
        u.emu_start(base+0x75f38,0x640000,count=160)
        shown=struct.unpack("<II",u.mem_read(0x630000,8))
        assert shown==((2,0) if drift else (2,7)),shown
        assert [struct.unpack("<I",u.mem_read(x,4))[0] for x in (0x77f8f4,0x77f8fc)]==[4,5]
    for requested in [1,2,3,9]:
        write(base+0x9e04,1)
        write(0x77f8f4,requested)
        write(stack,0x640000)
        u.reg_write(UC_X86_REG_ESP,stack)
        u.emu_start(base+0x75f38,0x640000,count=160)
        assert struct.unpack("<II",u.mem_read(0x630000,8))==(2,0)
    from unicorn.x86_const import UC_X86_REG_EBP, UC_X86_REG_ESI
    # Restore the bytes at the end of the temporary option reader.
    u.mem_write(base+0x75f71,bytes(image[0x75f71:0x75f90]))
    u.ctl_flush_tb()
    for drift,row in [(1,4),(1,8),(0,4)]:
        write(base+0x9e04,drift)
        write(ctx+0x200-0x64,ord("2"))
        u.reg_write(UC_X86_REG_EBP,ctx+0x200)
        u.reg_write(UC_X86_REG_ESI,row)
        u.reg_write(UC_X86_REG_ESP,stack)
        u.emu_start(base+0x75f80,0x484f3a,count=60)
        assert u.mem_read(ctx+0x200-0x64,4)==struct.pack('<I',45 if drift and row==4 else 50)
    for multi in (0,1,0):
        write(base+0x9e00,multi)
        write(base+0x9024,1)
        u.reg_write(UC_X86_REG_EAX,1)
        u.emu_start(base+0x71d05,0x4b0b98,count=30)
        assert u.reg_read(UC_X86_REG_EAX)==1-multi
    # Exercise callbacks in the relocated image, with stubs for FR2 widgets.
    from unicorn.x86_const import UC_X86_REG_EDX, UC_X86_REG_EIP
    end,widget=0x640000,0x640100
    def run(off):
        write(stack,end)
        u.reg_write(UC_X86_REG_ESP,stack)
        u.emu_start(base+off,end,count=400)
        assert u.reg_read(UC_X86_REG_EIP)==end and u.reg_read(UC_X86_REG_ESP)==stack+4
    def stub(at,code):
        u.mem_write(at,bytes.fromhex(code))
    stub(0x458e60,"b800016400c3")
    for site,code in [(0x77a72c,"891510016400c3"),(0x77a630,"891514016400c3"),(0x779cd8,"891518016400c3")]:
        write(site,site-0x100000)
        stub(site-0x100000,code)
    write(base+0x1000,0x651000)
    stub(0x651000,"8b442404a3200164008b442408a324016400b801000000c3")
    run(0x5b60)
    action,focus,visible=struct.unpack('<III',u.mem_read(widget+16,12))
    assert action==base+0x5d60 and focus==base+0x5e60 and visible==1
    assert u.mem_read(base+0x9e08,4)==struct.pack('<I',widget)
    # Start with stale Relay IDs and confirm the three numeric selectors.
    name,desc,helpbar=0x640400,0x640500,0x640600
    for site,w in [(0x77f510,name),(0x77f518,desc),(0x77f514,widget),(0x52c9ac,helpbar)]:
        write(site,w)
        write(w+4,0xc531)
    write(0x77ae88,0x652010)
    stub(0x652010,'895004c3')
    stub(0x474c10,'895004c3')
    for at in (0x4748d0,0x45d210,0x47a5e0):stub(at,'c3')
    stub(0x474f20,'c20800')
    u.reg_write(UC_X86_REG_EDX,0)
    u.reg_write(UC_X86_REG_EAX,widget)
    run(0x5e60)
    assert u.mem_read(widget+32,4)==struct.pack('<I',317)
    def label(w):
        index=struct.unpack('<I',u.mem_read(w+4,4))[0]
        return struct.unpack('<I',u.mem_read(0x785990+4*index,4))[0]
    assert label(name)==base+0x5f82
    assert u.mem_read(label(name),12)=='DRIFT\0'.encode('utf-16le')
    assert label(desc)==label(helpbar)==1
    from unicorn.x86_const import UC_X86_REG_EDI
    for off,target,w,ptr in [(0x5128,0x739bc,name,base+0x5f82),(0x5160,0x73a3c,desc,1),(0x51a0,0x73112,name,base+0x5f82)]:
        for active in (1,2,0):
            write(base+0x9e04,active)
            u.reg_write(UC_X86_REG_EDI,0)
            u.reg_write(UC_X86_REG_EDX,0xc531)
            u.reg_write(UC_X86_REG_EAX,w)
            u.reg_write(UC_X86_REG_ESP,stack)
            u.emu_start(base+off,base+target,count=60)
            assert u.reg_read(UC_X86_REG_EIP)==base+target and u.reg_read(UC_X86_REG_ESP)==stack
            if active:assert label(w)==ptr
            else:assert u.mem_read(w+4,4)==struct.pack('<I',0xc531)
    print("OK Drift 387 CMODE name, description, help, briefing, result and Relay fallback")
    write(base+0x1fb8,widget)
    stub(base+0x5540,'c3')
    for split,lan in [(1,0),(0,1),(0,2),(0,0)]:
        write(base+0x1fac,split)
        write(base+0x1030,lan)
        write(widget+32,0)
        run(0x5d60)
        if lan==2:assert not any(u.mem_read(widget+32,4))
        else:assert struct.unpack('<II',u.mem_read(widget+32,8))==(55,6)
    # The lap HUD and the old Sorpasso panel are separate native paths.
    # Check that a solo Drift race reaches the same viewport callback as
    # multiplayer, preserving the caller's stack and drawing each row once.
    stub(0x4dd5f0,'c3')
    stub(0x4db8a0,'c3')
    stub(0x410c90,'ff0530016400d9eec20c00')
    stub(0x651000,'8b442404a3200164008b442408a324016400b880016400c3')
    u.ctl_flush_tb()
    # Record native timer parameters and elimination-style calls.
    stub(0x4dd6a0,'8b442404a340016400c20800')
    stub(0x4b4620,'c3')
    stub(0x4dbae0,'891544016400891d48016400c20800')
    stub(0x4dbbe0,'a34c0164008b442404a3500164008b442408a3540164008b44240ca3580164008b442410a35c016400c21000')
    u.ctl_flush_tb()
    for i in range(2):write(0x640180+16*i,0x640300)
    write(0x640180+32,0)
    u.mem_write(0x640180+48,struct.pack('<fIff',71.5,0x640310,.5,.32))
    for mp in (0,1):
        write(base+0x9e00,mp)
        write(base+0x9024,1 if mp else 2)
        if mp:
            # FR2's normal lap wrapper resumes at its original call.
            u.mem_write(0x4b0dc7,b'\xe8'+struct.pack('<i',0x4dc4b0-0x4b0dcc)+b'\x5b\xc3')
            stub(0x4dc4b0,'a360016400891d640164008b4208a3680164008b4204a36c016400c3')
            write(0x785280,5)
            u.mem_write(0x640210,struct.pack('<ffff',.05,.95,.075,.925))
            u.reg_write(UC_X86_REG_EAX,ctx)
            u.reg_write(UC_X86_REG_EDX,0x640210)
            run(0x72c00)
            who,laps,top,right=struct.unpack('<IIff',u.mem_read(widget+96,16))
            assert (who,laps)==(ctx,5) and abs(top-.075)<1e-5 and abs(right-.95)<1e-5
            assert u.mem_read(0x640210,16)==struct.pack('<ffff',.05,.95,.075,.925)
            run(0x742c0)
            stub(0x4a65e0,'a370016400c3')
            write(stack+4,ctx)
            u.reg_write(UC_X86_REG_EAX,77)
            run(0x54a0)
            assert u.mem_read(widget+112,4)==struct.pack('<I',ctx) and u.reg_read(UC_X86_REG_EAX)==77
        for msg in (0x640310,0):
            write(0x640180+52,msg)
            u.mem_write(widget+64,bytes(32))
            u.reg_write(UC_X86_REG_ECX,0x640120)
            u.reg_write(UC_X86_REG_ESP,stack)
            u.emu_start(base+0x77220,0x4dc281,count=260)
            assert u.reg_read(UC_X86_REG_ESP)==stack and u.reg_read(UC_X86_REG_EIP)==0x4dc281
            assert struct.unpack('<fIII',u.mem_read(widget+64,16))==(71.5,0x640180+64,0x122,msg)
            if msg:assert u.mem_read(widget+80,16)==struct.pack('<fffI',.5,.32,1.,1)
    write(base+0x9e00,0)
    print("OK 3.1.92 driver handover, native Drift clock, viewport, message style and stack",hex(base))
    for i in range(3):write(0x640180+16*i,0x640300)
    write(0x640180+48,0)
    for mode in [0,1,2,3]:
        write(base+0x9024,mode)
        for offset in (32,36,48):write(widget+offset,0)
        u.reg_write(UC_X86_REG_ECX,0x640120)
        u.reg_write(UC_X86_REG_ESP,stack)
        u.emu_start(base+0x77220,0x4dc281,count=260)
        assert u.reg_read(UC_X86_REG_EIP)==0x4dc281 and u.reg_read(UC_X86_REG_ESP)==stack
        expected=(219,0x640120) if mode in (1,2) else (0,0)
        assert struct.unpack('<II',u.mem_read(widget+32,8))==expected
        assert struct.unpack('<I',u.mem_read(widget+48,4))[0]==(3 if mode in (1,2) else 0)
    print("OK 318 HUD viewport callback and drawing",hex(base))
    print("OK Drift solo disabled lap selector, native MP laps, LAN host, split, Overtake and settings restored",hex(base))
    print("OK Relay menu solo, split and LAN",hex(base))
    print("OK committed lap count at FR2 race start", hex(base))
