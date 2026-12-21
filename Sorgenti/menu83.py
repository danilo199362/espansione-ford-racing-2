"""FR2 2004. Text IDs are indices into a pointer table, not absolute pointers."""
import struct

TEXT_TABLE = 0x785990
OLD_BASE = 0x7b0000
# Offsets in Expansion.txt: operand and first entry it addresses.
TEXT_REFS = (
    (0x599f, 0x6650),   # vehicle names
    (0x6d16, 0x6e00),   # mode descriptions followed by titles
    (0x7131e, 0x6e44),
    (0x73101, 0x6e48),
    (0x739aa, 0x6e48),
    (0x73a2a, 0x6e00),
    (0x74f50, 0x87fc),  # track names
    (0x755e2, 0x9534),  # reserved for the dynamic historic category
    (0x75634, 0x9534),
)

def turbo_descriptions(block):
    descriptions = (
        "HOLD TURBO TO BOOST. RELEASE TO SAVE THE REST. EACH LAP STARTS WITH 20 SECONDS.",
        "TURBO GEDRÜCKT HALTEN. LOSLASSEN SPART DEN REST. JEDE RUNDE BEGINNT MIT 20 SEKUNDEN.",
        "MAINTENEZ LE TURBO POUR ACCÉLÉRER. RELÂCHEZ POUR GARDER LA RÉSERVE. 20 SECONDES PAR TOUR.",
        "TIENI PREMUTO IL TURBO PER ACCELERARE. RILASCIA PER CONSERVARE LA RISERVA. HAI 20 SECONDI PER GIRO.",
        "MANTÉN PULSADO EL TURBO. SUÉLTALO PARA GUARDAR LA RESERVA. TIENES 20 SEGUNDOS POR VUELTA.",
        "MANTÉM O TURBO PREMIDO. LARGA PARA POUPAR A RESERVA. TENS 20 SEGUNDOS POR VOLTA.",
    )
    for language, text in enumerate(descriptions):
        start = struct.unpack_from('<I', block, 0x6e00 + 12 * language)[0] - OLD_BASE
        end = start
        while block[end:end+2] != bytes(2):
            end += 2
        encoded = text.encode('utf-16le')
        assert len(encoded) <= end-start
        block[start:end] = encoded.ljust(end-start, bytes(1))

def text_operands(block):
    for operand, slot in TEXT_REFS:
        index, = struct.unpack_from('<I', block, operand)
        if TEXT_TABLE + 4 * index != OLD_BASE + slot:
            raise ValueError(f'Unexpected menu operand at {operand:#x}')
        yield operand

# The borrowed FR2 numeric ID is not a unique identifier. Resolve the actual
# garage object using the existing pointer-only Event(63) title lookup.
# These are the six existing availability calls and the final button check.
# For a node the embedded car starts at +16 (see Extra in garage.h).
GARAGE_SITES = {
    0x77b0e: "mov eax, ecx",
    0x77d75: "lea eax, [edx+16]",
    0x784a2: "lea eax, [edx+16]",
    0x78722: "mov eax, esi",
    0x78cc1: "mov eax, [ebp-20]; add eax,16",
    0x78da0: "mov eax, edx",
    0x789fe: "lea eax, [edi+16]",
}

def garage_refs(extra, refs, parts):
    from keystone import Ks, KS_ARCH_X86, KS_MODE_32
    ks=Ks(KS_ARCH_X86,KS_MODE_32)
    new=[]
    for j,(pos,get_car) in enumerate(GARAGE_SITES.items()):
        offset=0x77000+j*64
        target=OLD_BASE+offset
        if pos==0x789fe:
            # Final selection used the donor ID directly, including on a fresh save.
            fallback=0x4e0180
            parts.append((pos-1,bytes([0xe8])+struct.pack('<i',target-0x400004-pos)))
        else:
            refs.remove((pos,0x75580))
            fallback=OLD_BASE+0x75580
        # PUSHAD preserves the game's register calling convention. The result
        # is availability level 3 only for a car owned by the expansion.
        code=bytes(ks.asm(f"""
            pushad
            {get_car}
            push eax
            push 63
            call dword ptr [0x7b1000]
            add esp,8
            test eax,eax
            popad
            jz original
            mov eax,3
            ret
        original:
            jmp {fallback}
        """,target)[0])
        if len(code)>64 or any(extra[offset:offset+64]):
            raise ValueError("Invalid garage adapter")
        extra[offset:offset+len(code)]=code
        new.append((pos,offset))
    refs.extend(new)
