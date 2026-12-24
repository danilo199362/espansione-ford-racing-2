"""Read-only validation of native backfire nodes against both local games."""
from pathlib import Path
import struct,sys,os
if len(sys.argv)!=3 or not __debug__:
    raise SystemExit('python -B Verifica-scarichi-2987.py "<expanded FR2>" "<FR3>"')
root=Path(sys.argv[1]).resolve()
os.environ['SOURCE_FR3']=str(Path(sys.argv[2]).resolve())
sys.path.insert(0,str(Path(__file__).resolve().parent/'Sorgenti/Generazione'))
import lights31 as mesh
from flames987 import frames,u,tex

def check(p):
    data=(p/'bininfo.bin').read_bytes()
    assert len(data)==u(data,0)
    keys=[data[q:data.index(0,q)].decode() for q in struct.unpack_from('<%dI'%u(data,12),data,16)]
    assert keys==mesh.sub(p)
    db=mesh.db(p)
    start=next(mesh.tree(p))[0]
    counts=[0,0]
    a,o=mesh.load(p,76)
    # A name may be reused at another depth. Check each occurrence before
    # reducing the tree to name -> frame (X21 has two right-hand banks).
    all_fire=[]
    def walk(cur,key=''):
        idx=u(db,cur)
        assert idx<len(o)
        if '_EXHAUST_' in key:
            all_fire.append(idx)
            if p.name.upper()=='X21':assert not any(o[idx]), (key,idx)
        cur+=32
        names=u(db,cur)
        children=u(db,cur+4+8*names)
        assert names<=children<=64
        counts[0]+=1
        counts[1]+=names
        for j in range(names):
            assert u(db,cur+4+8*j)<len(keys) and u(db,cur+8+8*j)<children
        order={u(db,cur+8*j+8):keys[u(db,cur+8*j+4)] for j in range(names)}
        cur+=8+8*names
        for j in range(children):cur=walk(cur,order.get(j,''))
        return cur
    at=start-32
    for _ in range(5):at=walk(at)
    assert len(db)-at==20 and tuple(counts)==struct.unpack_from('<II',db,36)
    assert struct.pack('<II',*counts) in db[start-112:start-32]
    if p.name.upper()=='X21':
        assert sorted(all_fire)==[*range(2,14),*range(32,44)]
        print('X21 Falcon XR8 verified, all 24 donor frames empty including nested duplicates')
    return o

total=0
for i in range(24):
    base,p=mesh.pair(i)
    dest=root/base
    objs=check(dest)
    source=frames(p)
    _,original=mesh.load(p,88)
    active=0
    for level,group in enumerate(frames(dest)):
        seen=set()
        for key,(idx,pos) in group.items():
            if not any(objs[idx]):continue
            expected=source[0]
            orig,loc=expected[key]
            assert pos==loc and not objs[idx][0] and len(objs[idx][1])==1
            c,v,t=objs[idx][1][0]
            oc,ov,ot=original[orig][1][0]
            assert v==ov and t==ot and c[0]==oc[0] and c[1]==oc[1]&15 and c[4:]==oc[4:]
            art=tex(dest)[u(c,0)>>16]
            assert art==tex(p)[u(oc,0)>>16] and art[0]==b'FLAME_ANIM'
            seen.add(key)
            active+=1
        assert seen==(set(source[0]) if level<2 else set())
    if active:print(i,p.name,active,'verified nodes')
    total+=active
assert total==24
print('OK 24 imports, complete model trees, 24 active fire nodes across two LODs, animation geometry, anchors, textures and no extra visible flames')
