"""Read-only check. python -B Verifica-RS200.py <FR2-2.3> <FR2-2.4>"""
from pathlib import Path
import hashlib, os, struct, sys
if len(sys.argv)!=3 or not __debug__: raise SystemExit(__doc__)
old,new=map(Path,sys.argv[1:])
os.environ.setdefault('SOURCE_FR3','.')
sys.path.insert(0,str(Path(__file__).resolve().parent/'Sorgenti/Generazione'))
import driver36 as dr
def hashes(game):
    listing=(game/'FR2-Backup-Expansion/manifest.txt').read_text(encoding='utf-8-sig')
    entries={}
    for line in listing.splitlines()[1:]:
        rel,_,expected=line.split('|')
        if rel=='Expansion.ini': continue
        actual=hashlib.sha256((game/rel).read_bytes()).hexdigest().upper()
        assert actual==expected.upper(),rel
        entries[Path(rel)]=actual
    return entries
a,b=hashes(old),hashes(new)
p=Path('3DDATA/CARS/X13')
assert a.keys()==b.keys()
assert {k for k in a if a[k]!=b[k]}=={p/'3DOBJDB.BIN',Path('FR2Mod/FR2X82.dll')}
before,after=dr.db(old/p),dr.db(new/p)
assert len(before)==len(after)
levels=list(dr.tree(new/p))
assert levels==list(dr.tree(old/p)) and len(levels)==3
assert list(dr.w.anchors(before))==list(dr.w.anchors(after))
_,mesh=dr.load(new/p,76)
_,donor=dr.load(new/p.parent/'EX',76)
assert not list(dr.tris(mesh[0]))
diff=set()
for k,(start,end,nodes) in enumerate(levels):
    root=struct.unpack_from('<I',after,start-32)[0]
    helmet,offset=nodes['HELMET']
    assert helmet and list(dr.tris(mesh[helmet]))
    assert len([name for name in nodes if name.startswith('HUB_')])==4
    body=list(dr.tris(mesh[root]))
    points={pt for tri in dr.tris(mesh[helmet]) for pt in tri}
    gap=min(dr.roof(body,x+offset[0],z+offset[2])-y-offset[1] for x,y,z in points)
    assert gap>0,(k,gap)
    print('LOD',k,'helmet clearance at rest (cm)',round(100*gap,2))
    if k==2:
        assert before[start:end]==after[start:end]
        continue
    for pos,idx in zip((end-80,end-40),((20,21),(42,43))[k]):
        assert struct.unpack_from('<II',before,pos)==(idx,1)
        assert struct.unpack_from('<II',after,pos)==(0,1)
        assert list(dr.tris(mesh[idx]))==list(dr.tris(donor[idx]))
        diff.add(pos)
    assert any(len(group)==(49,42)[k] and all(-.68<x<0 and .4<y<.88 and -.22<z<.54 for x,y,z in group)
               for group in dr.groups(mesh[root]))
assert {i for i,(l,r) in enumerate(zip(before,after)) if l!=r}==diff
print('OK 1985 RS200, all 3 detail levels. EX duplicates detached. Only four model references changed.')
