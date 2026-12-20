"""Remove only the duplicate EX cockpit nodes from the 1985 RS200."""
import struct
import lights31 as l

def fix():
    car, source = l.pair(13)
    assert source.name.upper() == 'RS200'
    raw = bytearray(l.db(car))
    levels = list(l.tree(car))
    assert len(levels) == 3
    # The FR3 body contains the seated driver and steering wheel.
    # The EX donor has two additional unnamed leaf nodes after HELMET.
    # Zero is the game's empty mesh. Keep node offsets and all named
    # attachments (including the adapted helmet) intact.
    for (start, end, nodes), pair in zip(levels[:2], ((20,21),(42,43))):
        assert struct.unpack_from('<I',raw,start)[0] == 7
        assert struct.unpack_from('<I',raw,start+60)[0] == 9
        assert struct.unpack_from('<II',raw,end-120) == (nodes['HELMET'][0],1)
        for pos, index in zip((end-80,end-40),pair):
            assert struct.unpack_from('<II',raw,pos) == (index,1)
            assert struct.unpack_from('<II',raw,pos+32) == (0,0)
            assert not any(mesh == index for mesh, _ in nodes.values())
            struct.pack_into('<I',raw,pos,0)
    return car/'3dobjdb.bin',bytes(raw)
