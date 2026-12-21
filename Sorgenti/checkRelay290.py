"""Exercise the relocated race initializer without needing any game files."""
import struct
from unicorn import Uc, UC_ARCH_X86, UC_MODE_32
from unicorn.x86_const import UC_X86_REG_EAX, UC_X86_REG_ECX, UC_X86_REG_ESP

def check_start(image, base, routes):
    u = Uc(UC_ARCH_X86, UC_MODE_32)
    u.mem_map(0x400000, 0x400000)
    u.mem_map(base, (len(image)+4095) & ~4095)
    u.mem_write(base, bytes(image))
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
    print("OK Relay menu solo, split and LAN",hex(base))
    print("OK committed lap count at FR2 race start", hex(base))
