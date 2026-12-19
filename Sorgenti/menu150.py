"""Restore an imported track after Back from race settings (PC 2004)."""

def remember150(relay91):
    # Keep only the confirmed track ID across screen destruction. The
    # mutable selection at 9004 is overwritten when the first row gets focus.
    relay91(0x8468,'c70500907b0000000000','jmp 0x827340')
    relay91(0x77340,None,"""
        mov dword ptr [0x7b9000],0
        push eax
        mov eax,[0x7b9004]
        mov [0x7b96e4],eax
        pop eax
        jmp 0x7b8472
    """)
    # Starting a race or leaving the mode invalidates the return trip.
    relay91(0x8503,'c7050c907b0000000000','jmp 0x827370')
    relay91(0x77370,None,"""
        mov dword ptr [0x7b900c],0
        mov dword ptr [0x7b96e4],0
        jmp 0x7b850d
    """)
    relay91(0x84b5,'c70504907b0000000000','jmp 0x827390')
    relay91(0x77390,None,"""
        mov dword ptr [0x7b9004],0
        mov dword ptr [0x7b96e4],0
        jmp 0x7b84bf
    """)
    # Reuse the group table and the newly bound buttons. IDs 19/20
    # are the ovals. Normal/reverse pairs elsewhere share one card.
    relay91(0x718d9,'e862b4c4ff','call 0x8273c0')
    relay91(0x773c0,None,"""
        pushad
        xor eax,eax
        mov [0x7b96e8],eax
        xchg [0x7b96e4],eax
        test eax,eax
        jz native
        cmp eax,26
        ja native
        cmp dword ptr [0x7b9208],1
        jne native
        cmp dword ptr [0x7b1030],2
        je native
        mov ecx,4
    find:
        mov edx,[ecx*4+0x822280]
        cmp eax,edx
        jae group
        dec ecx
        jns find
        jmp native
    group:
        cmp edx,19
        je oval
        dec eax
        or eax,1
    oval:
        mov edi,[ecx*4+0x7b9210]
        test edi,edi
        jz native
        mov [0x7b9204],edi
        mov [0x7b96e8],eax
        popad
        mov eax,1
        ret
    native:
        popad
        jmp 0x46cd40
    """)
    # After the normal group callback has refreshed the visible cards,
    # focus the matching live card. Never use a stale hidden third oval.
    relay91(0x77500,None,"""
        pushad
        xor eax,eax
        xchg [0x7b96e8],eax
        test eax,eax
        jz native
        mov ecx,[0x7b9200]
        test ecx,ecx
        jz native
        mov edx,eax
        sub edx,ecx
        cmp ecx,19
        je oval
        shr edx,1
        jmp check
    oval:
        cmp edx,1
        ja native
    check:
        cmp edx,2
        ja native
        cmp eax,[edx*4+0x7b9460]
        jne native
        mov eax,[edx*4+0x77f9a8]
        test eax,eax
        jz native
        call 0x475870
        popad
        jmp 0x487b9a
    native:
        popad
        xor edx,edx
        mov [ebp-0x14],edx
        test edi,edi
        jmp 0x487b47
    """)
