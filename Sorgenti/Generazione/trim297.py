"""Restore fixed rear lamp trim and keep each rim consistent across speed states."""
import struct
from pathlib import Path
import lights31 as mesh

# Verified unlabelled direct children in the two closest FR3 LODs.
# The far LOD already includes the trim in its shell.
TRIM = {6: (10, 29), 10: (6, 33)}

def wheel_pairs(folder):
    """Match siblings locally. Wheel labels can be reused by different hubs."""
    db = mesh.db(folder)
    labels = mesh.sub(folder)
    def u(o):
        return struct.unpack_from('<I', db, o)[0]
    found = []
    def walk(o):
        n = u(o)
        count = u(o+4+8*n)
        cur = o+8+8*n
        states = {}
        for j in range(count):
            if j < n:
                name = labels[u(o+4+8*j)]
                if name in ('WHEEL_STATIC', 'WHEEL_MOVING'):
                    states[name] = (u(cur), cur)
            cur = walk(cur+32)
        if states:
            si, s = states['WHEEL_STATIC']
            mi, m = states['WHEEL_MOVING']
            if not si or not mi or db[s+20:s+32] != db[m+20:m+32]:
                raise ValueError('Unexpected wheel transform in '+str(folder))
            offset = tuple(a-b for a,b in zip(struct.unpack_from('<3f',db,s+8),
                                               struct.unpack_from('<3f',db,m+8)))
            found.append((si, mi, offset))
        return cur
    for start, end, _ in mesh.tree(folder):
        if walk(start) != end:
            raise ValueError('Bad wheel hierarchy in '+str(folder))
    return found

def translate(batch, delta):
    c,v,t = (bytearray(x) for x in batch)
    if any(delta):
        for j,pt in enumerate(mesh.xyz(v,c)):
            struct.pack_into('<3f',v,12*j,*(a+b for a,b in zip(pt,delta)))
    return c,v,t

def add_trim(i, folder, donor, header, objects):
    data = mesh.db(donor)
    target = mesh.db(folder)
    _, parts = mesh.load(donor,88)
    lods = list(mesh.tree(donor))
    shells = list(mesh.tree(folder))
    for lod, expected in enumerate(TRIM[i]):
        start, end, _ = lods[lod]
        n, = struct.unpack_from('<I',data,start)
        children, = struct.unpack_from('<I',data,start+4+8*n)
        idx,flag,x,y,z,rx,ry,rz,a,b = struct.unpack_from('<II6fII',data,end-40)
        if (children != n+1 or idx != expected or flag != 1 or any((rx,ry,rz,a,b))
                or not parts[idx][0] or parts[idx][1]):
            raise ValueError('Unexpected rear lens in '+str(donor))
        root, = struct.unpack_from('<I',target,shells[lod][0]-32)
        opaque = objects[root][0]
        material = next(c[2:4] for c,v,t in opaque if c[2:4]!=b'\xff\xff')
        for batch in parts[idx][0]:
            c,v,t = translate(batch, (x,y,z))
            c[1] &= 15
            c[2:4] = material
            opaque.append((c,v,t))
        mesh.bounds(header,root,objects[root])

def convert(i, base=Path('.')):
    rel, donor = mesh.pair(i)
    folder = base/rel
    wheels = wheel_pairs(folder)
    if not wheels and i not in TRIM:
        return {}
    header, objects = mesh.load(folder,76)
    # Retain both nodes and their animated parent. Only replace the speed proxy.
    for still, moving, delta in wheels:
        objects[moving] = [[translate(batch,delta) for batch in part] for part in objects[still]]
        mesh.bounds(header,moving,objects[moving])
    if i in TRIM:
        add_trim(i,folder,donor,header,objects)
    model, vertices = mesh.save(header,objects)
    return {str(rel/'3dobjs.xbx'): model, str(rel/'3dobjsp.xbx'): vertices}
