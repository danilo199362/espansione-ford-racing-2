"""Local bounds and reverse leaf faces for the two Japan C approaches."""
import collections
import math
import struct
import england
import sectors34

# The same group IDs and placements are present on both driving lines.
# The centre of a group can be in a different sector than its outer trees.
zones = ({783, 784, 790, 791, 792, 794}, {751, 752, 760, 828, 829, 830, 833})
models = set.union(*zones)
leaves = {'TREE_07', 'TREE_07A', 'BAYA_TREEPAGE'}

def expand(desc, points, pad):
    values = list(struct.unpack_from('<7f', desc))
    for axis, coords in enumerate(zip(*points)):
        lo = 1+2*axis
        values[lo] = min(values[lo], min(coords)-pad)
        values[lo+1] = max(values[lo+1], max(coords)+pad)
    values[0] = max(values[0],math.hypot(*(max(abs(a),abs(b))
                    for a,b in zip(values[1::2],values[2::2])))+.01)
    assert values[0] < 200
    struct.pack_into('<7f',desc,0,*values)

def build(folder, placements, db):
    assert folder.name.upper() in ('JAPCF','JAPCR')
    textures = england.textures(folder)
    headers, indices = [], []
    points = collections.defaultdict(list)
    changed = set()
    for desc,cells,centres,j,k,flags,hdr,vs,n,strips,idx in sectors34.parse(folder):
        if j in models:
            name = textures[flags>>16]
            assert name in leaves or name == 'TREE_07BARK'
            assert len(vs)==20*n and not flags & 0x600
            points[j].extend(struct.iter_unpack('<fff',vs[:12*n]))
            if name in leaves:
                # Duplicate the first index to reverse triangle-strip parity.
                # No additional batches, materials, texture slots or vertices.
                assert 0 < 2*len(strips) < 256
                hdr = bytearray(hdr)
                struct.pack_into('<H',hdr,6,2*len(strips))
                idx += b''.join(struct.pack('<%dH'%(len(t)+2),len(t)+1,t[0],*t)
                                for t in strips)
                changed.add(j)
        headers.append(hdr)
        indices.append(idx)
    assert changed == models == points.keys()
    done = set()
    for key,q,group,ids,limit in placements:
        j = ids[0]
        if j not in models:
            continue
        assert j not in done and group == 0xfffc and ids == (j,0)
        x,y,z,yaw,pitch,roll = struct.unpack_from('<6f',db,q+8)
        assert pitch == roll == 0 and struct.unpack_from('<f',db,limit)[0] >= 480
        cell = round(x/64)*64, round(z/64)*64
        c,s = math.cos(yaw),math.sin(yaw)
        local = [(x-cell[0]+c*a-s*d, y+b, z-cell[1]+s*a+c*d)
                 for a,b,d in points[j]]
        # Include the entire transformed canopy in the sector's volume.
        # Pad both culling passes for the offset of the chase camera.
        expand(desc[cells[cell]],local,12)
        expand(desc[j],points[j],12)
        done.add(j)
    assert done == models
    head = struct.pack('<I',len(desc))+b''.join(desc)+b''.join(headers)+b''.join(indices)
    assert len(head)<0x400000
    return england.w.pack(head)
