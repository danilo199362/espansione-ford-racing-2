"""Adjust the final scenery cutoffs only in Colonial Run and Asuka Battle.
All coordinates and distances are in scene units. No extra scene instances.
"""
import collections
import math
import re
import struct
import sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parent))
if __name__ == '__main__':
    import os
    os.environ['SOURCE_FR3'] = os.environ['FR3_INPUT']
import england
import sectors34

ROUTES = tuple(prefix + variant + direction for prefix in ('ENG', 'JAP')
               for variant in 'ABC' for direction in 'FR')

def scenery(db):
    def u(o):
        return struct.unpack_from('<I', db, o)[0]
    marks = [m.start() for m in re.finditer(b'\xff'*16, db)] + [len(db)]
    starts = {u(o+16):o for o in marks[:-1]}
    assert len(starts) == u(4) == len(marks)-1
    # The converted OBJECTS list follows its component and property tables.
    (start, end), = [(a,b) for a,b in zip(marks,marks[1:-1]) if b-a > 13000]
    row = start+32+80*u(start+20)
    row += 4+8*u(row)
    assert row+4+32*u(row)+40 == end
    for q in range(row+4, end-40, 32):
        key, group = u(q), u(q+4)
        if group not in (0xfffc, 0xffff):
            continue
        o = starts[key]
        h = o+80*u(o+20)
        n = u(h+44)
        assert 2 <= n <= 7 and u(h+76+4*n) == n
        lod = struct.unpack_from('<%dI'%n, db, h+80+4*n)
        # Harbour Side also has a compound definition with transforms
        # interleaved with the mesh IDs. Keep this special record intact.
        if lod[-1] and lod!=(lod[0],lod[0]):
            assert n==4 and lod[1]==1 and key==30
            continue
        assert lod[0] and u(h+48)==0
        yield key, q, group, lod, h+44+4*n

def shift_tree(db, head, data, q, mid, parts, cells):
    # A linked tree cluster is submitted with the sector of its pivot. Some
    # pivots are hundreds of units away, even in completely empty sectors.
    # Move the pivot to an occupied sector and apply the inverse translation
    # locally. This is restricted to single-use upright tree meshes.
    off = 4+76*mid
    x,y,z,yaw,pitch,roll = struct.unpack_from('<6f',db,q+8)
    assert pitch == roll == 0 and struct.unpack_from('<2f',head,off+68)==(0.,0.)
    c,s = struct.unpack('<2f',struct.pack('<2f',math.cos(yaw),math.sin(yaw)))
    vertices = [(base+12*i,v) for base,n,_,_ in parts
                for i,v in enumerate(struct.iter_unpack('<3f',data[base:base+12*n]))]
    cx,_,cz = [(min(a)+max(a))/2 for a in zip(*(v for _,v in vertices))]
    centre = x+c*cx-s*cz, z+s*cx+c*cz
    tx,tz = min(cells, key=lambda cell:math.dist(cell,centre))
    # Stay a little inside the cell even after float rounding.
    X,Z = (max(t-29.,min(t+29.,v)) for t,v in zip((tx,tz),centre))
    X,Z = struct.unpack('<2f',struct.pack('<2f',X,Z))
    assert (round(X/64)*64,round(Z/64)*64) in cells
    dx,dz = c*(X-x)+s*(Z-z), c*(Z-z)-s*(X-x)
    points = []
    for addr,(a,b,d) in vertices:
        struct.pack_into('<3f',data,addr,a-dx,b,d-dz)
        A,B,D = struct.unpack_from('<3f',data,addr)
        assert math.dist((x+c*a-s*d,z+s*a+c*d),(X+c*A-s*D,Z+s*A+c*D)) < .0005
        points.append((A,B,D))
    radius = max(math.hypot(*v) for v in points)+1.
    assert radius < struct.unpack_from('<f',head,off)[0]
    bounds = [v for a in zip(*points) for v in (min(a)-1,max(a)+1)]
    struct.pack_into('<7f',head,off,radius,*bounds)
    struct.pack_into('<3f',db,q+8,X,y,Z)

def build(p):
    tag = p.name.upper()
    assert tag in ROUTES
    database, mesh, stream = [p/n for n in ('3dobjdb.bin','3dobjs.xbx','3dobjsp.xbx')]
    db = bytearray(database.read_bytes())
    head, data = england.w.raw(mesh), england.w.raw(stream)
    names = england.textures(p)
    parts = collections.defaultdict(list)
    offset = 0
    for desc,cells,centres,j,_,flags,_,v,n,_,_ in sectors34.parse(p):
        tex = flags>>16
        parts[j].append((offset,n,flags, names[tex] if tex!=65535 else ''))
        offset += len(v)
    assert offset == len(data)
    placements = list(scenery(db))
    uses = collections.Counter(m for _,_,_,ids,_ in placements for m in ids if m)
    changed = set()
    moved = set()
    for key,q,group,ids,limit in placements:
        mid = ids[0]
        if group==0xfffc and ids==(mid,0) and uses[mid]==1 and parts[mid]:
            bounds = struct.unpack_from('<7f',head,4+76*mid)
            shift = math.hypot(bounds[1]+bounds[2],bounds[5]+bounds[6])*.5
            if shift>40 and all('TREE' in name and not flags&0xe00
                                for _,_,flags,name in parts[mid]):
                shift_tree(db,head,data,q,mid,parts[mid],cells)
                moved.add(mid)
        if limit in changed:
            continue
        old = struct.unpack_from('<f',db,limit)[0]
        assert math.isfinite(old) and old>0
        # The lamp flare and two post types share an already aligned limit.
        first = {'JAPAF':216,'JAPAR':218}.get(tag,-10)
        if first<=key<=first+2:
            continue
        # Extend only the last visible LOD. Intermediate quality transitions
        # and the near/far draw lists are retained. The radial margin covers
        # either direction and is evaluated by FR2 for each local camera.
        radius = max(struct.unpack_from('<f',head,4+76*m)[0] for m in ids if m)
        assert 0<radius<5000
        reach = 400 if radius<8 else 480 if radius<35 else 540
        target = max(old,math.ceil(reach+radius))
        # FR2 uses a separate queue beyond 768 for static scenery. Reserve
        # that for large backdrops whose actual geometry extends off-cell.
        if group==0xffff and old<=768 and radius<260:
            target = min(target,760) if old<=760 else old
        if target>old:
            struct.pack_into('<f',db,limit,target)
            changed.add(limit)
    assert changed
    print(tag,'extended',len(changed),'recentered',sorted(moved),flush=True)
    if tag in ('JAPAF','JAPAR'):
        import lamps286
        db = lamps286.build(tag,db)
    out = {database:bytes(db)}
    if moved:
        out[mesh] = england.w.pack(head)
        out[stream] = england.w.pack(data)
    return out

if __name__ == '__main__':
    # Run after Harbour149 and JapanC145, on the temporary installation only.
    import hashlib, json, os
    from pathlib import Path
    root = Path(os.environ['FR2_WORK'])/'files'/'3DDATA'/'TRACKS'
    fingerprints = json.loads(Path(__file__).with_name('scenery285.json').read_text())
    seen = set()
    for tag in ROUTES:
        for path, content in build(root/tag).items():
            key = tag+'/'+path.name.lower()
            before, after = fingerprints[key]
            if hashlib.sha256(path.read_bytes()).hexdigest()!=before:
                raise ValueError('Unexpected input scenery '+key)
            path.write_bytes(content)
            if hashlib.sha256(path.read_bytes()).hexdigest()!=after:
                raise ValueError('Unexpected output scenery '+key)
            seen.add(key)
    assert len(seen)==28 and seen==fingerprints.keys()
    import trees288
    digests = json.loads(Path(__file__).with_name('trees288.json').read_text())
    for tag in ('JAPCF','JAPCR'):
        folder = root/tag
        db = (folder/'3dobjdb.bin').read_bytes()
        mesh = trees288.build(folder,list(scenery(db)),db)
        if hashlib.sha256(mesh).hexdigest()!=digests[tag]:
            raise ValueError('Unexpected tree geometry '+tag)
        (folder/'3dobjs.xbx').write_bytes(mesh)


    # Keep the original scenery checks. The bevel is applied only once,
    # after verification of the full incoming vertex stream in each direction.
    import rail986
    checks = {'ENGBF':'36fe86dfee190222845e438a934c898b09363dad69646eaa0ab3aab95469e7b9',
              'ENGBR':'cc527451cff874aa9bd25308c280bae92e750e2cc823bab1c5d67e0a85eff49b'}
    for tag,digest in checks.items():
        data,n = rail986.build(root/tag)
        if n!=47 or hashlib.sha256(data).hexdigest()!=digest:
            raise ValueError('Invalid Railroad verge '+tag)
        (root/tag/'3dobjsp.xbx').write_bytes(data)
