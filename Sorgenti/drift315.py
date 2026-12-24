"""Ford Collection, fourth single-player selector. Addresses are relocated by layer."""
def widgets(extra, patch):
    # The host locks 0x2000..0x8fff RX after binding. Drift state,
    # button pointer, hint and positions all live on the writable data page.
    assert not any(extra[0x9e00:0x9e24])
    patch(0x76142,'d90500807b00','fld dword ptr [0x7b9e14]')
    patch(0x7e4d,'d90504807b00','fld dword ptr [0x7b9e18]')
    assert not any(extra[0x5f80:0x5fb0])
    extra[0x5f80:0x5f8e]='XDRIFT\0'.encode('utf-16le')
    extra[0x5f90:0x5f96]=b'DRIFT\0'
    patch(0x77c60,'e89bdef8ff','call 0x7b5b60')
    patch(0x5b60,None,"""
        call 0x7b5b00
        pushad
        mov eax,[0x52c9ac]
        mov edx,0x7b5f80
        call 0x458e60
        mov [0x7b9e08],eax
        test eax,eax
        je done
        mov esi,[eax]
        mov edx,0x7b5d60
        call [esi*4+0x77a72c]
        mov eax,[0x7b9e08]
        mov esi,[eax]
        mov edx,0x7b5e60
        call [esi*4+0x77a630]
        cmp dword ptr [0x7b1000],0
        je done
        push 0
        push 319
        call dword ptr [0x7b1000]
        add esp,8
        mov edx,eax
        mov eax,[0x7b9e08]
        mov esi,[eax]
        call [esi*4+0x779cd8]
    done:
        popad
        ret""")
    patch(0x5d60,None,"""cmp dword ptr [0x7b1030],2
        je done
        pushad
        mov ebx,6
        jmp 0x7b5d80
    done: ret""")
    patch(0x5e60,None,"""test edx,edx
        jne done
        pushad
        mov esi,eax
        jmp 0x7b5c50
    done: ret""")
    # CMODE uses numeric string IDs. Mirror the native title, description
    # and scrolling help assignments, including when leaving Relay.
    # Convert the relocated pointer slots to FR2 indices at runtime.
    extra[0x5f98:0x5f9c]=(0x7b5f82).to_bytes(4,'little')
    patch(0x5c50,None,"""
        push 0
        push 317
        call dword ptr [0x7b1000]
        add esp,8
        mov [0x7b9e0c],eax
        mov eax,[0x77f510]
        mov ebx,[eax]
        mov edx,0x7b5f98
        sub edx,0x785990
        shr edx,2
        call [ebx*4+0x77ae88]
        mov edi,0x7b9e0c
        sub edi,0x785990
        shr edi,2
        mov eax,[0x77f518]
        mov ebx,[eax]
        mov edx,edi
        call [ebx*4+0x77ae88]
        mov eax,[0x52c9ac]
        mov edx,edi
        call 0x474c10
        jmp 0x7b5ec3""")
    patch(0x7e0b,'8b35bc1f7b00','jmp 0x7b7d20')
    patch(0x7d20,None,"""
        pushad
        cmp dword ptr [0x7b1000],0
        je done
        push 0
        push 318
        call dword ptr [0x7b1000]
        add esp,8
        mov edx,eax
        mov eax,[0x7b9e08]
        test eax,eax
        je done
        mov ecx,[eax]
        call [ecx*4+0x779cd8]
    done:
        popad
        mov esi,[0x7b1fbc]
        jmp 0x7b7e11""")
    patch(0x7e91,'906183c404e94626ccff','jmp 0x7b7ea0')
    patch(0x7ea0,None,"""
        mov esi,[0x7b9e08]
        test esi,esi
        je done
        cmp dword ptr [0x7b1000],0
        je done
        pushad
        push 0
        push 320
        call dword ptr [0x7b1000]
        add esp,8
        test eax,eax
        popad
        je done
        pushad
        mov eax,esi
        mov edx,[esi]
        push dword ptr [0x7b9e10]
        call [edx*4+0x77bb74]
        call 0x7b7f80
        popad
        mov eax,esi
        mov edx,[esi]
        fld dword ptr [0x7b9e20]
        fsub dword ptr [esp+0x20]
        sub esp,4
        fstp dword ptr [esp]
        call [edx*4+0x77bb50]
    done:
        popad
        add esp,4
        jmp 0x47a4e1""")
    patch(0x75f55,'c705fcf8770007000000','jmp 0x7b5f40')
    patch(0x5f40,None,"""
        mov dword ptr [0x77f8fc],7
        cmp dword ptr [0x7b9e04],0
        je done
        mov dword ptr [0x77f8fc],0
    done:
        jmp 0x825f5f""")
    patch(0x7391a,'0500348200','jmp 0x7b5f00')
    patch(0x5f00,None,"""
        add eax,0x823400
        cmp dword ptr [0x7b9e04],0
        je done
        mov eax,0x7b5f90
    done:
        jmp 0x82391f""")

    # Only switch the two summary panels. The other three mode names and
    # their award descriptions remain independent even when backing out.
    patch(0x73093,'8d8200348200','jmp 0x7b5fb0')
    patch(0x5fb0,None,"""
        lea eax,[edx+0x823400]
        cmp dword ptr [0x7b9e04],0
        je done
        mov eax,0x7b5f90
    done: jmp 0x823099""")
    for start,addr,source in [(0x739b5,0x5128,'mov edx,0x7b5f98'),
                              (0x73a35,0x5160,'mov edx,0x7b9e0c'),
                              (0x7310b,0x51a0,'mov edx,0x7b5f98')]:
        patch(start,'ff14bd88ae7700',f'jmp {0x7b0000+addr:#x}')
        patch(addr,None,f"""
            cmp dword ptr [0x7b9e04],0
            je normal
            {source}
            sub edx,0x785990
            shr edx,2
        normal:
            call [edi*4+0x77ae88]
            jmp {0x7b0000+start+7:#x}""")

    # Native lap accounting stays active. Only the score board ends MP Drift.
    patch(0x71d05,'833d24907b0002','jmp 0x7b52a0')
    patch(0x52a0,None,"""
        cmp dword ptr [0x7b9e00],1
        jne original
        xor eax,eax
        jmp 0x821d24
    original:
        cmp dword ptr [0x7b9024],2
        jmp 0x821d0c""")

    # The existing solo menu already disables the first two controls.
    # Replace the lap number with a dash only in the Drift redraw.
    patch(0x75f8c,'c745e801000000','jmp 0x7b5470')
    patch(0x5470,None,'''
        mov dword ptr [ebp-0x18],1
        cmp esi,4
        jne done
        cmp dword ptr [0x7b9e04],1
        jne done
        mov dword ptr [ebp-0x64],0x2d
    done:
        jmp 0x825f93''')

    # FR2 draws the standard lap count at its original upper-right anchor.
    # Only replace the extra lap-time rows with our per-driver countdown.
    patch(0x742c0,'833d24907b0002','jmp 0x7b5450')
    patch(0x5450,None,"""
        cmp dword ptr [0x7b9e00],1
        je drift
        cmp dword ptr [0x7b9024],2
        jmp 0x8242c7
    drift: ret""")

    # Native Standard finish handover. The global results sequence remains
    # gated on the score board, independently of this local driver.
    patch(0x54a0,None,"""
        pushad
        mov eax,[esp+36]
        call 0x4a65e0
        popad
        ret""")

    # Read the timer's own viewport from Hud381, preserving the original.
    patch(0x7725d,'ba5cb67900','call 0x7b5340')
    patch(0x5340,None,'''
        cmp dword ptr [0x7b9024],2
        je drift
        cmp dword ptr [0x7b9e00],1
        jne restore
    drift:
        pushad
        lea ebp,[esi+64]
        sub esp,0x60
        mov eax,esp
        push eax
        push dword ptr [esi+48]
        call 0x4dd6a0
        mov eax,0x122
        call 0x4b4620
        mov ebx,eax
        mov ecx,esp
        mov edx,ebp
        push 0
        push 0
        call 0x4dbae0
        add esp,0x60
        popad
        mov eax,[esi+52]
        test eax,eax
        je restore
        pushad
        push 1
        push 0x3f800000
        push dword ptr [esi+60]
        push dword ptr [esi+56]
        call 0x4dbbe0
        popad
    restore:
        mov edx,0x79b65c
        ret''')

    # Let FR2 populate RCRES and clear its transient result state first.
    # Reuse the two list boxes and title. A null page keeps stock results.
    patch(0x54b0,None,"""
        call 0x4833d0
        pushad
        mov eax,321
        call 0x7b5550
        popad
        jmp 0x48323f""")
    # Solo Confirm follows FR2's own transition to HIGH.UI (Directions314).
    patch(0x5550,None,"""
        push 0
        push eax
        call dword ptr [0x7b1000]
        add esp,8
        test eax,eax
        jz done
        mov esi,eax
        mov eax,[0x77f8c0]
        call 0x467d90
        mov eax,[0x77f8c4]
        call 0x467d90
        mov eax,[0x77f8c8]
        mov edx,[esi]
        mov edi,[eax]
        call dword ptr [edi*4+0x77aeac]
        mov edi,4
    pair:
        mov eax,[esi+edi]
        test eax,eax
        jz success
        mov edx,[0x77f8c0]
        call 0x483ff0
        mov eax,[esi+edi+4]
        mov edx,[0x77f8c4]
        call 0x483ff0
        add edi,8
        cmp edi,68
        jb pair
    success:
        mov eax,1
    done:
        ret""")
    # Drift ends its summary with a null pair. Never walk past the
    # six original Overtake pairs.
    patch(0x72e4b,'83ff3072db','jmp 0x7b57a0')
    patch(0x57a0,None,"""
        cmp edi,48
        jae done
        cmp dword ptr [esi+edi],0
        jne 0x822e2b
    done:
        jmp 0x822e50""")
