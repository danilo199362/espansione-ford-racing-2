"""PC 2004 garage and graphics resource layout. All offsets are relative."""
import struct
from keystone import Ks, KS_ARCH_X86, KS_MODE_32
SIZE=0x97000
NAV99=(0x755b9,0x75669,0x75719,0x757c9)
CARDS=0x78040
BADGES=0x78080
SCREENS=0x79000
CAPACITY=2048
# PC 2004 cut selector, activation and track budget. Keep relocation entries shared
# between build.py and the x86 tests.
HOOKS12={0x8323a:(0x54b0,'e891010000'),0xdc27c:(0x77220,"e81ff6ffff"),
         0xdc0db:(0x743b0,"89c38b008945e0"),
         0x384dc:(0x77580,"e83f6effff"),
         0x3851d:(0x77620,"e8ae010000"),
         0x87b40:(0x77500,'31d28955ec85ff'),
         0x4c3d8:(0x77fc0,"b900040000"),
         0xa18ad:(0x77f00,"837e0c007466"),0xa1b40:(0x77f40,"8b72508b4604")}
def layout(extra,parts):
    from menu83 import turbo_descriptions
    turbo_descriptions(extra)
    ks=Ks(KS_ARCH_X86,KS_MODE_32)
    def data(rva,b):
        parts.append((rva,b))
    def word(rva,n):
        data(rva,struct.pack('<I',n))
    def byte(rva,n):
        data(rva,bytes([n]))
    def flt(rva,n):
        data(rva,struct.pack('<f',n))
    def real(rva,n):
        lo,hi=struct.unpack('<II',struct.pack('<d',n))
        word(rva,hi)
        word(rva+5,lo)
    # Centre the grid inside the same panel. Leave room for the enlarged card.
    scale=.092/.1078125
    flt(0x77589,.299+1.5*.1041667*(1-scale))
    flt(0x7759f,.014)
    flt(0xfeab4,-.0125*scale)
    flt(0xfeab8,-.0140625*scale)
    for rva,num in [(0x775be,.1291667),(0x775c8,.1359375),
                    (0x775d4,.1041667),(0x775de,.1078125),
                    (0x77633,.1041667),(0x7763d,.1078125)]:
        real(rva,num*scale)
    # Initialisation, wrap links, population, trailing slots and focus restore.
    for rva in (0x77711,0x777aa,0x7780f,0x77ba9,0x77c44):byte(rva,5)
    for rva in (0x77761,0x777b9,0x77bb6,0x77c4c,0x78aba,0x78abd):byte(rva,20)
    word(0x78a28,20)
    for rva in (0x77c55,0x78ac6):byte(rva,60)
    for rva in (0x777da,0x77c01):data(rva,bytes.fromhex('6b c9 14')) # imul ecx,ecx,20
    # The native arrays were adjacent to player selection. Relocate them
    # as a pair instead of writing three entries into their neighbours.
    pointers=[]
    def point(target,sites):
        for rva in sites:
            word(rva,0) # reserves the affected page for mod.c
            pointers.append((rva,target))
    point(CARDS,[0x77674,0x776d5,0x776ee,0x77731,0x77741,0x7776c,0x77779,
                 0x777e8,0x777f6,0x77826,0x77833,0x77a9d,0x77ab1,0x77ae8,
                 0x77afa,0x77b53,0x77b71,0x77c10,0x77c21,0x77c32,0x77cb8,
                 0x77cd7,0x78a3f,0x78a75,0x78a97,0x78ad2])
    point(CARDS-4,[0x77726,0x77749,0x777ad,0x7781e,0x7783b])
    point(CARDS-20,[0x77764,0x77781,0x777df])
    point(CARDS-24,[0x77801])
    point(BADGES,[0x776e8,0x77b91,0x77d0d])
    # The graphics pool has 60-byte descriptors. Use the same bounds for
    # init, allocation, device loss, restoration and reverse shutdown.
    point(SCREENS,[0x18ce3,0x198e0,0x1996c])
    point(SCREENS+10,[0x18c05,0x18cc4,0x18cdb,0x198c9,0x198eb,0x1990b])
    point(SCREENS-50,[0x18c11])
    point(SCREENS+28,[0x1991b])
    point(SCREENS+32,[0x19926])
    point(SCREENS+36,[0x19931])
    point(SCREENS+44,[0x1993c,0x19956,0x1997b])
    for rva in (0x18c16,0x18cd3,0x19945,0x19962,0x19984):word(rva,60*CAPACITY)
    word(0x198c3,60*(CAPACITY-1))
    # Both menu entry and colour changes need the same loaded thumbnail.
    at=0x77200
    adapter=bytes(ks.asm("""
      pushad
      push eax
      push 191
      call dword ptr [0x7b1000]
      add esp,8
      test eax,eax
      jz load
      mov [esp+28],eax
      popad
      ret
    load:
      popad
      jmp 0x422830
    """,0x7b0000+at)[0])
    if any(extra[at:at+len(adapter)]):raise ValueError("occupied thumbnail adapter")
    extra[at:at+len(adapter)]=adapter
    for pos in (0x6b34,0x75127):
        old=0x7b0005+pos+struct.unpack_from('<i',extra,pos+1)[0]
        if extra[pos]!=0xe8 or old!=0x422830:raise ValueError("unexpected thumbnail loader")
        struct.pack_into('<i',extra,pos+1,at-pos-5)
    # 0.85: mixed opponents only, after the existing Vintage override.
    # Preserve the default database walk for online, split, or invalid pools.
    site,at=0x75928,0x77300
    if extra[site:site+10]!=bytes.fromhex("8b45b831c9e990a9c4ff"):
        raise ValueError("unexpected opponent loader")
    adapter=bytes(ks.asm("""
      pushad
      push ebp
      push 192
      call dword ptr [0x7b1000]
      add esp,8
      test eax,eax
      jz native
      mov [esp+24],eax
      popad
      jmp 0x4702fb
    native:
      popad
      mov eax,[ebp-0x48]
      xor ecx,ecx
      jmp 0x82592d
    """,0x7b0000+at)[0])
    if any(extra[at:at+len(adapter)]):raise ValueError("occupied opponent adapter")
    extra[at:at+len(adapter)]=adapter
    extra[site:site+5]=b'\xe9'+struct.pack('<i',at-site-5)
    # Staffetta. Keep the native constructor at 0x82325b: the body selector
    # checks its return address. [ebp+8] in that constructor is our leg bit.
    # Two visual actors per entrant. No extra physics / scoring entries.
    def relay91(pos,expected,assembly):
        data=bytes(ks.asm(assembly,0x7b0000+pos)[0])
        old=bytes.fromhex(expected) if expected else bytes(len(data))
        if len(data)>len(old) or extra[pos:pos+len(old)]!=old:
            raise ValueError(f"Unexpected relay adapter {pos:x}")
        extra[pos:pos+len(old)]=data.ljust(len(old),b'\x90')
    relay91(0x73253,'8b55e4','jmp 0x82328b')
    relay91(0x7328b,None,'sub esp,12; push 0; mov edx,[ebp-0x1c]; jmp 0x823256')
    relay91(0x73260,'8b50048b4604','jmp 0x827700')
    relay91(0x77700,None,"""
        test eax,eax
        jz done
        mov edx,[eax+4]
        test edx,edx
        jz done
        mov eax,[esi+4]
        mov ecx,[eax+0xc8]
        test ecx,ecx
        jz fallback
        mov ecx,[ecx]
        test ecx,ecx
        jz fallback
        movzx ecx,byte ptr [ecx]
        cmp ecx,8
        jae fallback
        mov eax,ecx
        jmp tag
    fallback:
        cmp dword ptr [eax+0x114],4
        setne al
        movzx eax,al
    tag:
        lea eax,[eax*2+0x524c5900]
        add eax,[esp]
        mov [edx+0x120],eax
        cmp dword ptr [esp],0
        jne done
        inc dword ptr [esp]
        mov edx,[ebp-0x1c]
        jmp 0x823256
    done:
        add esp,16
        jmp 0x82327e
    """)
    relay91(0x72329,'605068bb000000','jmp 0x827760')
    relay91(0x77760,None,"""
        pushad
        push eax
        imul edx,[ebp+8],6
        add edx,187
        push edx
        jmp 0x822330
    """)
    # A reserve used to select palette zero independently of its seat.
    # Ask for the same leg as the body lookup before native materials load.
    relay91(0x72361,'31c0e9cabec7ff','jmp 0x822388')
    relay91(0x72388,None,"""
        pushad
        push dword ptr [ebx+4]
        mov eax,[ebp+8]
        add eax,217
        push eax
        call dword ptr [0x7b1000]
        add esp,8
        mov [esp+28],eax
        popad
        jmp 0x49e232
    """)
    relay91(0x7370a,'83e0fe','and eax,0xfffffff0')
    # Both outcomes of Overtake need the same teardown. The stock order
    # pushes Race Outro before clearing the active scene, which can remove
    # the new overlay along with the old one. Keep the order elsewhere.
    # Preserve registers and require exactly mode 2, result 1 or 2.
    finish93 = """
        cmp dword ptr [0x7b9024],2
        jne normal
        push eax
        mov eax,[0x7b95f4]
        dec eax
        cmp eax,1
        pop eax
        ja normal
    """
    relay91(0x72d80,'833d24907b0002751c833df4957b000275135052e8e737c8ff5a58e830e4bdffe94cc3c4ffe826e4bdffe93dc3c4ff'+'00'*17,finish93+"""
        push eax
        push edx
        call 0x4a6580
        pop edx
        pop eax
        call 0x4011d0
        jmp 0x46f0f1
    normal:
        call 0x4011d0
        jmp 0x46f0ec
    """)
    # Only reached if the native lookup could not find the requested
    # overlay. A repeated close of race HUD or outro is a no-op here.
    relay91(0x72dc0,'833d24907b00027521833df4957b0002751881fe60b146000f84bde5bdff81fe30a64a000f84b1e5bdffba67010000e9f1e4bdff'+'00'*12,finish93+"""
        cmp esi,0x46b160
        je 0x40139b
        cmp esi,0x4aa630
        je 0x40139b
    normal:
        mov edx,359
        jmp 0x4012e5
    """)
    # FR2 copies 61 bytes on stock tracks. Each expansion class has
    # exactly 5 x 12 bytes. Keep the next class's initials intact.
    relay91(0x74cc0,'b93d000000833d44947b0000740149e9c1c1cbff'+'00'*12,"""
        mov ecx,61
        cmp dword ptr [0x7b9444],0
        jne exact
        cmp dword ptr [0x7b9024],0
        je done
    exact:
        dec ecx
    done:
        jmp 0x4e0e95
    """)
    # Six pairs of 32-bit string pointers from results46.
    relay91(0x72e4b,'83ff10','cmp edi,48')
    # Overtake may finish before lap two. The callback returns a float
    # in EAX, zero for an incomplete race. Retain the native time sorter.
    relay91(0x75200,'80b82e01000002730731c0e930bbc8ff8b8024010000e925bbc8ff'+'00'*37,"""
        cmp dword ptr [0x7b9024],2
        jne original
        pushad
        push 0
        push 194
        call dword ptr [0x7b1000]
        add esp,8
        mov [esp+28],eax
        popad
        jmp done
    original:
        cmp byte ptr [eax+0x12e],2
        jae lap
        xor eax,eax
        jmp done
    lap:
        mov eax,[eax+0x124]
    done:
        jmp 0x4b0d40
    """)
    # Use the stock translated "Total time" label when browsing Overtake.
    relay91(0x777a0,None,"""
        mov eax,0xea
        cmp dword ptr [0x7b9020],2
        jne done
        mov eax,0x35d
    done:
        jmp 0x47fe3e
    """)
    # LAN uses the split-screen gallery, plus the host's track selector.
    for site,old in [(0x6950,"7565"),(0x838c,"7577"),(0x8519,"751c"),(0x71831,"7510")]:
        relay91(site,old,"nop; nop")
    # Left to right: the two native modes, Turbo, Relay. Overtake stays solo.
    relay91(0x5b46,'2b15ac1f7b00','nop')
    relay91(0x5d80,'83fb037409','cmp ebx,4; jne 0x7b5d8e')
    relay91(0x76000,'8b45dc833dac1f7b00017501408945e4',
            'mov eax,[0x7b1fac]; add eax,eax; add eax,[ebp-0x24]; mov [ebp-0x1c],eax')
    relay91(0x760b9,'89b794010000','jmp 0x827800')
    relay91(0x77800,None,"""
        mov [edi+0x194],esi
        mov eax,[0x7b1fc4]
        test eax,eax
        jz turbo
        mov [edi+0x194],eax
        mov [ebx+0x198],esi
        mov [ecx+0x198],eax
        mov edi,[0x7b9550]
        mov [ecx+0x194],edi
        mov edi,[eax+4]
        cmp [0x7b96d0],edi
        je cached
        mov [0x7b96d0],edi
        push edx
        mov edx,[edi+0x194]
        mov [0x7b96d4],edx
        mov edx,[edi+0x198]
        mov [0x7b96d8],edx
        pop edx
    cached:
        mov [edi+0x194],esi
        mov ebx,[0x7b1fb8]
        mov [edi+0x198],ebx
        push edx
        mov edx,[eax]
        push 0x3e75c28f
        call dword ptr [edx*4+0x77bb74]
        pop edx
        jmp 0x8260db
    turbo:
        jmp 0x8260bf
    """)
    # CMODE.UI uses pitch .1125 and width .105. The native window is
    # centred on four pitches. Add half the trailing gap to its translation.
    # Both custom buttons use absolute x minus the same window translation.
    pitch,width=.1125,.105
    halfGap=(pitch-width)/2
    def bits983(x):return struct.unpack('<I',struct.pack('<f',x))[0]
    relay91(0x7e00,'ff3424ff149550bb7700','jmp 0x827b80')
    relay91(0x77b80,None,f"""
        cmp dword ptr [0x7b1fac],1
        jne standard
        push {bits983(halfGap)}
        fld dword ptr [esp]
        add esp,4
        fadd dword ptr [esp]
        fstp dword ptr [esp]
    standard:
        push dword ptr [esp]
        call dword ptr [edx*4+0x77bb50]
        jmp 0x7b7e0a
    """)
    relay91(0x760ea,'d90508807b00','jmp 0x827bc0')
    relay91(0x77bc0,None,f"""
        push {bits983(.5+halfGap)}
        fld dword ptr [esp]
        add esp,4
        jmp 0x7b7e26
    """)
    relay91(0x7e7a,'d90508807b00','jmp 0x827be0')
    relay91(0x77be0,None,f"""
        cmp dword ptr [0x7b1fac],1
        jne solo
        push {bits983(.5+halfGap+pitch)}
        fld dword ptr [esp]
        add esp,4
        jmp 0x7b7e80
    solo:
        fld dword ptr [0x7b9e1c]
        jmp 0x7b7e80
    """)
    # Returning to solo must restore Relay as well as Turbo.
    relay91(0x760fd,'c70554957b0000000000','jmp 0x827980')
    relay91(0x77980,None,"""
        mov dword ptr [0x7b9554],0
        pushad
        mov eax,[0x7b1fc4]
        test eax,eax
        jz done
        mov edi,[eax+4]
        cmp [0x7b96d0],edi
        jne done
        mov edx,[0x7b96d4]
        mov [edi+0x194],edx
        mov edx,[0x7b96d8]
        mov [edi+0x198],edx
        mov edx,[eax]
        push 0x3ec7ae14
        call dword ptr [edx*4+0x77bb74]
    done:
        mov dword ptr [0x7b96d0],0
        popad
        jmp 0x826107
    """)
    # The Relay test is separate from the solo Overtake predicate.
    relay91(0x72f02,'e902300000','jmp 0x822f0f')
    relay91(0x72f02+5+8,None,"push eax; mov eax,[0x52c5d0]; test eax,eax; jz wrong; cmp dword ptr [eax],5; pop eax; ret; wrong: test esp,esp; pop eax; ret")
    # Preserve the number of seats agreed in the lobby.
    # Leave the native lap selector untouched, also during menu redraw.
    # FR2 passes the agreed race length in [ecx+0x48] to 0x4b0a40.
    # Drop the old Relay-only override between that load and the call.
    # Keep the separate timing reset at 0x75480 for every race.
    relay91(0x71d43,'833d24907b00037505b803000000','nop')
    relay91(0x72e93,'c705f4f8770003000000','nop')
    relay91(0x72e9d,'c705fcf8770001000000','jmp 0x827890')
    relay91(0x77890,None,'jmp 0x827b10')
    relay91(0x77b10,None,"""
        cmp dword ptr [0x7b1030],0
        jne done
        push eax
        mov eax,[0x52c5d0]
        cmp dword ptr [eax+0xb80],3
        je split
        cmp dword ptr [eax+0x58],2
        je split
        pop eax
        add esp,8
        jmp 0x827900
    split:
        pop eax
        mov dword ptr [0x77f8fc],1
    done:
        jmp 0x822ea7
    """)
    # Solo Relay: redraw with the persistent choices, including the first
    # frame after another mode. FR2 updates them before every redraw.
    # Do not change the mode descriptor shared with Standard races.
    relay91(0x77900,None,"""
        push eax
        mov eax,[0x77f8f4]
        cmp eax,2
        jge upper
        mov eax,2
    upper:
        cmp eax,9
        jle laps
        mov eax,9
    laps:
        mov [0x77f8f4],eax
        mov dword ptr [0x77f960],1
        mov dword ptr [0x77f918],7
        mov eax,[0x77f8fc]
        cmp eax,1
        jge bots
        mov eax,1
    bots:
        cmp eax,7
        jle redraw
        mov eax,7
    redraw:
        mov [0x77f8fc],eax
        pop eax
        jmp 0x825f71
    """)
    # 21 charge/label glyphs plus up to 18 fallback streaks. Shorter
    # lists (inactive Turbo and split Relay) still stop at the null entry.
    relay91(0x75e32,'bf1d000000','mov edi,39')
    # The lap widget supplies per-view bounds to Event(179) in split mode.
    relay91(0x75e89,'e912e3ffff','jmp 0x8278c0')
    relay91(0x778c0,None,"""
        cmp dword ptr [0x7b9024],3
        jne normal
        cmp dword ptr [0x7b1030],0
        jne normal
        mov eax,[0x52c5d0]
        test eax,eax
        je normal
        cmp dword ptr [eax+0xb80],3
        je 0x825e10
        cmp dword ptr [eax+0x58],2
        je 0x825e10
    normal:
        jmp 0x8241a0
    """)
    # Stage extra native cache entries without touching the actual grid.
    relay91(0x722bf,'85c9e95ad6c4ff','jmp 0x827a00')
    relay91(0x77a00,None,"""
        cmp dword ptr [0x7b1000],0
        je done
        pushad
        push ecx
        push 199
        call dword ptr [0x7b1000]
        add esp,8
        mov [esp+24],eax
        popad
    done:
        test ecx,ecx
        jmp 0x46f920
    """)
    # Alias directories share the mesh name inside the model archive.
    relay91(0x71028,'89ca89c689f8e9ce51cbff','jmp 0x827a50')
    relay91(0x77a50,None,"""
        mov edx,ecx
        mov esi,eax
        mov eax,edi
        cmp byte ptr [ebx],46
        jne canonical
        lea ebx,[esi+0x58]
    canonical:
        jmp 0x4d6201
    """)
    # Only the graphics constructor sees the temporary body. Restore the
    # original descriptor before physics, audio, results and relay setup.
    data(0x9bc56,b'\xe8'+struct.pack('<i',0x827aa0-0x49bc5b))
    # Also select paints on offline AI cars before the graphics constructor.
    relay91(0x77aa0,None,"""
        cmp dword ptr [0x7b1000],0
        je native
        pushad
        push edx
        push 200
        call dword ptr [0x7b1000]
        add esp,8
        test eax,eax
        je skip
        mov ecx,[esp+28]
        mov ecx,[ecx+4]
        mov [ecx+0x134],eax
        popad
        push edx
        call 0x49bfd0
        pop edx
        push eax
        mov eax,[ecx+4]
        mov edx,[edx]
        mov [eax+0x134],edx
        pop eax
        ret
    skip:
        popad
    native:
        jmp 0x49bfd0
    """)
    # 0.99. The engine counts a network grid as two local cars. Keep
    # EDX intact for the native detail branch at 46fc77 on both passes.
    relay91(0x850d,'83fa017525833d30107b0000909083b9800b0000039090',"""
        cmp edx,1
        je 0x7b8524
        cmp edx,2
        jne 0x7b8537
    """)
    # DIR18 also receives focus notifications with no input object.
    # Repaint immediately, just like the four built-in option callbacks.
    relay91(0x2090,'85d2740a833a027417833a037412c3','jmp 0x827c20')
    relay91(0x77c20,None,"""
        test edx,edx
        jz redraw
        cmp dword ptr [edx],2
        je 0x7b20b0
        cmp dword ptr [edx],3
        je 0x7b20b0
    redraw:
        pushad
        call 0x484ee0
        popad
        ret
    """)
    # A client waits on CMODE without any interactive choices. Keep
    # MODENAME for the localised wait message. Restore the window if the
    # same UI instance is reused offline or by a new host.
    assert not any(extra[0x58d0:0x58e2])
    extra[0x58d0:0x58e2]='MODEDESC\0'.encode('utf-16le')
    relay91(0x5c36,'e8c5feffff','call 0x827c60')
    relay91(0x77c60,None,"""
        call 0x7b5b00
        pushad
        xor edi,edi
        cmp dword ptr [0x7b1030],2
        sete al
        movzx edi,al
        mov [0x7b96dc],edi
        xor edi,1
        mov edx,0x4ff02c
        call visible
        mov edx,0x7b58d0
        call visible
        popad
        ret
    visible:
        mov eax,[0x52c9ac]
        test eax,eax
        jz done
        call 0x458e60
        test eax,eax
        jz done
        mov ebx,[eax]
        mov edx,edi
        call dword ptr [ebx*4+0x779cd8]
    done:
        ret
    """)
    # Suppress the four native repeat handlers (including gamepads)
    # only during client mode selection. Escape is handled separately.
    for site in NAV99:
        data(site,bytes(ks.asm('call 0x827ce0',0x400000+site)[0]))
    relay91(0x77ce0,None,"""
        cmp dword ptr [0x7b1030],2
        jne normal
        cmp dword ptr [0x7b96dc],0
        je normal
        xor eax,eax
        ret
    normal:
        jmp 0x475aa0
    """)
    # Native and added mode buttons share the same host-only rule.
    relay91(0x5500,'60bb02000000','jmp 0x827d10')
    relay91(0x77d10,None,"""
        cmp dword ptr [0x7b1030],2
        je blocked
        pushad
        mov ebx,2
        jmp 0x7b5506
    blocked:
        ret
    """)
    relay91(0x5d80,'83fb047509','jmp 0x827d30')
    relay91(0x77d30,None,"""
        cmp dword ptr [0x7b1030],2
        jne allowed
        popad
        ret
    allowed:
        cmp ebx,4
        jne 0x7b5d8e
        jmp 0x7b5d85
    """)
    # 1.0: the host's mode-description field can also show room occupancy.
    relay91(0x2cc,'83f8187505e8ea030000','call 0x827d60')
    relay91(0x77d60,None,"""
        cmp eax,24
        je 0x7b06c0
        cmp eax,25
        jne done
        mov eax,[0x77f518]
        test eax,eax
        jz displayed
        mov ebx,[eax]
        mov edx,0x7b9700
        call dword ptr [ebx*4+0x77aeac]
    displayed:
        mov eax,4
    done:
        ret
    """)
    # Keep FR2's native list stable. Skip a pair only if one registered
    # vehicle has retired. ESI and EDI are the two physics bodies.
    data(0xbbd41,bytes(ks.asm('call 0x827da0',0x4bbd41)[0]))
    relay91(0x77da0,None,"""
        cmp dword ptr [0x7b96e0],0
        je regular
        push ecx
        push edx
        mov edx,[0x7b96e0]
        mov ecx,0x78e7c0
    check:
        shr edx,1
        jnc advance
        cmp esi,[ecx]
        je skip
        cmp edi,[ecx]
        je skip
    advance:
        add ecx,0x14c
        test edx,edx
        jne check
        pop edx
        pop ecx
    regular:
        movzx eax,byte ptr [eax+2]
        ret
    skip:
        pop edx
        pop ecx
        xor eax,eax
        ret
    """)
    relay91(0x72f80,'833d24907b00030f85d2070000','jmp 0x827e00')
    relay91(0x77e00,None,"""
        cmp dword ptr [0x7b96e0],0
        jne 0x822f8d
        cmp dword ptr [0x7b9024],3
        jne 0x82375f
        jmp 0x822f8d
    """)
    # 1.0. FR2 maps historic to its Classic donor for the native menu
    # (event 18). Use the host's actual class (198) for visibility and
    # focus. Never replace the donor ID used to load the two cars.
    relay91(0x69be,'8b15d41f7b00','jmp 0x827e40')
    relay91(0x77e40,None,"""
        mov edx,[0x7b1fd4]
        cmp dword ptr [0x7b1030],2
        jne show
        test edx,edx
        jz show
        pushad
        push 0
        push 198
        call dword ptr [0x7b1000]
        add esp,8
        cmp eax,6
        popad
        je vintage
        xor edx,edx
    show:
        jmp 0x7b69c4
    vintage:
        call dword ptr [edi*4+0x779cd8]
        mov eax,[0x52c730]
        test eax,eax
        jz select
        cmp eax,[0x7b1fc8]
        je select
        mov edi,[eax]
        xor edx,edx
        call dword ptr [edi*4+0x779cd8]
    select:
        mov eax,[0x7b1fc8]
        mov [0x7b9530],eax
        mov dword ptr [0x52c984],1
        call 0x475870
        jmp 0x7b69ec
    """)
    # Turbo HUD after both driving views' widget lists. ECX points to the
    # adjusted viewport. Preserve native font and colour for the next pass.
    relay91(0x77220,None,'''pushfd
        pushad
        mov eax,[0x7b9024]
        dec eax
        cmp eax,1
        ja restore
        cmp dword ptr [0x7b1000],0
        je restore
        push ecx
        push 219
        call dword ptr [0x7b1000]
        add esp,8
        test eax,eax
        je restore
        mov esi,eax
        push dword ptr [0x54c150]
        push dword ptr [0x528f30]
        push dword ptr [0x528f28]
        mov edx,0x79b65c
        mov eax,1
        call 0x4dd5f0
        mov edi,39
    glyph:
        mov eax,[esi]
        test eax,eax
        je end
        mov edx,[esi+12]
        mov [0x54c150],edx
        push 0
        push dword ptr [esi+8]
        push dword ptr [esi+4]
        mov edx,0x79b658
        call 0x410c90
        fstp st(0)
        add esi,16
        dec edi
        jne glyph
    end:
        pop dword ptr [0x528f28]
        pop dword ptr [0x528f30]
        pop dword ptr [0x54c150]
    restore:
        popad
        popfd
        call 0x4db8a0
        jmp 0x4dc281''')
    # All PC 2004 hooks below use rel32 entries in both loader and tests.
    for site,(dest,pattern) in HOOKS12.items():
        data(site,bytes(ks.asm(f'jmp {0x7b0000+dest}',0x400000+site)[0]).ljust(len(bytes.fromhex(pattern)),bytes([0x90])))
    # TRACK BASE passes a 1024-page deduction into the usage audit at
    # 43c500. Only imported tracks use the standard undeducted 1216 KiB
    # ceiling, like the three other track groups. No allocations change.
    relay91(0x77fc0,None,"""
        pushfd
        mov ecx,0x400
        cmp dword ptr [0x7b900c],0
        je stock
        xor ecx,ecx
    stock:
        popfd
        jmp 0x44c3dd
    """)
    # 1.1. The native director lists track zones and calls 4a1b30 to
    # activate a shot. Imported CAR_* mounts differ from GENERIC_CAR.
    # Retain the game's timing and driver selection without resolving a
    # foreign mount or writing a substituted pointer into a shared zone.
    # The loader stores a live track token in 900c and clears it on
    # unload. +44 bit 0 enables automatic shots, set at 46f179 after
    # the race. Manual driving views and stock tracks stay native.
    def automatic(frame):
        return f"""
        cmp dword ptr [0x7b900c],0
        je native
        mov eax,[ebp-{frame}]
        mov eax,[eax+4]
        test byte ptr [eax+0x44],1
        jz native
        cmp dword ptr [eax+0x7c],0
        jne native
        """
    relay91(0x77f00,None,automatic(0x18)+"""
        jmp 0x4a18b9
    native:
        cmp dword ptr [esi+0xc],0
        je 0x4a1919
        jmp 0x4a18b3
    """)
    # Resolve CHASE against this viewport's current subject. Let FR2
    # bind the next driver, compare groups and perform the normal cut.
    # If there is no compatible node, retain the previous view.
    relay91(0x77f40,None,automatic(0x18)+"""
        mov eax,[ebp-0x18]
        xor edx,edx
        mov ebx,30003
        call 0x4a2900
        test eax,eax
        jz 0x4a1c32
        mov esi,eax
        jmp 0x4a1c00
    native:
        mov esi,[edx+0x50]
        mov eax,[esi+4]
        jmp 0x4a1b46
    """)
    # Both native material passes (count and populate) use the same
    # per-route resolver. Keep the existing route range and alignment checks.
    relay91(0x76421,'56575152e816feffff0fb60a85c9741b8d720289c7f3a674090fb60a8d540a02ebe70fb642015a595f5ec35a595f5e','''
        cmp dword ptr [0x7b1000],0
        je 0x826450
        pushad
        push eax
        push 216
        call dword ptr [0x7b1000]
        add esp,8
        mov [esp+28],eax
        popad
        ret''')
    # EDX = wheel material, EAX = id * 44. Preserve native out-of-range
    # handling and use the exact same stride for the imported table.
    relay91(0x76c09,'e972f6ffff83fa0e740583fa0f75142d3c0200000305e8957b005ac3a1e8957b005ac3','''
        cmp edx,18
        ja 0x826c2c
        add eax,[0x7b95e8]
        pop edx
        ret''')
    # Load the existing alpha sprite via the native HUD resource loader.
    # Shared with Relay. The existing texture teardown clears the handle.
    assert extra[0x8980:0x8987]==b'ALASBF\0' and extra[0x89c0:0x89c7]==b'ALASBR\0'
    relay91(0x72f40,'0f84d57fcbff','jmp 0x825330')
    relay91(0x75330,None,'''pushfd
        pushad
        call 0x8254a0
        popad
        popfd
        je 0x4daf1b
        jmp 0x822f46''')
    relay91(0x754a0,None,'''mov eax,[0x7b9024]
        cmp eax,1
        je snow
        cmp eax,3
        je snow
        mov eax,[0x7b900c]
        cmp eax,0x7b8980
        je snow
        cmp eax,0x7b89c0
        jne done
    snow:
        cmp dword ptr [0x7b95b0],0
        jne done
        mov eax,0x8244c0
        mov edx,0x7b95b0
        call 0x4db340
    done:
        ret''')
    # The native viewport has returned normalized L,T,R,B in EAX.
    # This is before the lap counter and other widgets, in all race modes.
    relay91(0x743b0,None,'''pushad
        cmp dword ptr [0x7b1000],0
        je restore
        mov edx,[0x7b9024]
        cmp edx,1
        je snow
        cmp edx,3
        je snow
        mov edx,[0x7b900c]
        cmp edx,0x7b8980
        je snow
        cmp edx,0x7b89c0
        jne restore
    snow:
        push eax
        push 215
        call dword ptr [0x7b1000]
        add esp,8
    restore:
        popad
        mov ebx,eax
        mov eax,[eax]
        mov [ebp-0x20],eax
        jmp 0x4dc0e2''')
    from menu150 import remember150
    remember150(relay91)
    from visual151 import draw151
    draw151(relay91)
    from drift315 import widgets
    widgets(extra, relay91)
    return pointers
