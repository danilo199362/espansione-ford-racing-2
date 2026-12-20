"""Read-only comparison. python -B Verifica-City.py <FR2-2.6.3> <FR2-2.8.6>"""
from pathlib import Path
from collections import Counter
import hashlib, math, re, struct, sys
if len(sys.argv)!=3 or not __debug__: raise SystemExit(__doc__)
old,new=map(Path,sys.argv[1:])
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
tracks={'JAPAF':216,'JAPAR':218}
def scene(tag):return Path('3DDATA/TRACKS')/tag/'3DOBJDB.BIN'
import json
# Compare the two City scenes only. Later releases also change other tracks.
changed={k for k in a.keys()|b.keys() if k.parent in {scene(tag).parent for tag in tracks} and a.get(k)!=b.get(k)}
assert changed=={scene(tag).with_name(name) for tag in tracks for name in ('3dobjs.xbx','3dobjdb.bin')}
pairs=json.loads((Path(__file__).parent/'Sorgenti/Generazione/scenery285.json').read_text())
for tag,single in tracks.items():
    raw=(new/scene(tag)).read_bytes()
    before=(old/scene(tag)).read_bytes()
    def u(i):return struct.unpack_from('<I',raw,i)[0]
    def distance(data,i):return struct.unpack_from('<f',data,i)[0]
    marks=[m.start() for m in re.finditer(b'\xff'*16,raw)]
    heads=[i for i in marks if single<=u(i+16)<=single+2]
    assert [u(i+16) for i in heads]==[single,single+1,single+2]
    assert [u(i+44) for i in heads]==[4,4,2]
    off=heads[2]+52
    assert distance(before,off-64)==495
    assert distance(raw,off)==760 and distance(raw,heads[0]+60)==distance(raw,heads[1]+60)==740
    block,end=next((i,j) for i,j in zip(marks,marks[1:]) if j-i>25000)
    row=block+356+8*u(block+352)
    assert row+4+32*u(row)+40==end
    points=[struct.unpack_from('<II6f',raw,row+4+i*32) for i in range(u(row))]
    poles=[p for p in points if p[0] in (single,single+1)]
    lights=[p for p in points if p[0]==single+2]
    assert len(lights)==242 and len(poles)==201
    assert all(p[1]==65535 for p in poles+lights)
    assert [a[scene(tag)].lower(),b[scene(tag)].lower()]==pairs[tag+'/3dobjdb.bin']
    assert raw[block:row]==before[block:row]
    assert raw[row+4:end-104]==before[row+4:end-104]
    assert u(row)==struct.unpack_from('<I',before,row)[0]+2
    assert u(12)==struct.unpack_from('<I',before,12)[0]+2
    for start in heads:
        stop=marks[marks.index(start)+1]
        cut=52 if start==heads[-1] else 60
        assert raw[start:start+cut]==before[start-64:start-64+cut]
        assert raw[start+cut+4:stop]==before[start-64+cut+4:stop-64]
    import os,zlib
    os.environ.setdefault('SOURCE_FR3','.')
    sys.path.insert(0,str(Path(__file__).resolve().parent/'Sorgenti/Generazione'))
    import sectors34 as sec
    target=u(heads[2]+88)
    def inspect(root):
        p=root/scene(tag).parent
        buf=sec.raw(p/'3dobjs.xbx')
        batches=[r for r in sec.mesh(p) if r[0]==target]
        assert len(batches)==1 and batches[0][1]==1
        off=batches[0][4]+6
        ls=list(r[9] for r in sec.parse(p) if r[3]==target)
        assert len(ls)==1
        return buf,off,ls[0]
    prev,h,front=inspect(old)
    buf,pos,allfaces=inspect(new)
    assert h==pos and front==[(0,1,2,3),(4,5,6,7)]
    assert allfaces[:2]==front and len(allfaces)==4
    def triangles(strips):
        return [(a,b,c) for a,b,c,d in strips]+[(c,b,d) for a,b,c,d in strips]
    def canonical(t):return min(t,t[1:]+t[:1],t[2:]+t[:2])
    assert Counter(canonical(t[::-1]) for t in triangles(front))==Counter(canonical(t) for t in triangles(allfaces[2:]))
    meshdir=old/scene(tag).parent
    start=4+76*struct.unpack_from('<I',prev)[0]+sum(x[5] for x in sec.mesh(meshdir))
    for item in sec.parse(meshdir):
        if item[3]==target:break
        start+=len(item[10])
    # Verify the full stream, including unrelated objects and their original indices.
    assert buf[:h]==prev[:h] and buf[h:h+2]==b'\x04\x00'
    assert buf[h+2:start+20]==prev[h+2:start+20] and buf[start+40:]==prev[start+20:]
    hits=Counter()
    for f in lights:
        def horizontal(p):return math.hypot(p[2]-f[2],p[4]-f[4])
        pole=min(poles,key=horizontal)
        assert horizontal(pole)<5 and 0<f[3]-pole[3]<19
        hits[pole]+=1
    assert Counter((p[0]-single,hits[p]) for p in poles)=={(0,1):160,(1,2):41}
    print(tag,'OK, 242 lights, opposite faces verified, 740/760 range')
