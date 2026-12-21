"""Read-only comparison of installed FR2 wheel geometry and paints with local FR3."""
from pathlib import Path
import math, os, struct, sys, zlib
if len(sys.argv)!=3 or not __debug__:
    raise SystemExit('python -B Verifica-cerchi-2982.py "<expanded FR2>" "<FR3>"')
os.environ['SOURCE_FR3']=str(Path(sys.argv[2]).resolve())
src=Path(__file__).resolve().parent/'Sorgenti'
sys.path.insert(0,str(src/'Generazione'))
import lights31 as mesh, rims2982 as rims
def flatten(nodes,objects,state):
    out=[]
    for role in ('hub','wheel',state):
        if role not in nodes:continue
        idx,offset=nodes[role]
        if not idx:continue
        for k,batches in enumerate(objects[idx]):
            for c,b,t in batches:
                pts=mesh.xyz(b,c)
                xyz=[tuple(a+d for a,d in zip(p,offset)) for p in pts]
                header=bytearray(c)
                header[1]&=15
                tex=struct.unpack_from('<H',header,2)[0]
                header[2:4]=bytes(2)
                out.append((k,header,t,b[12*len(pts):],xyz,tex))
    return sorted(out, key=lambda x:x[:4])

def pixels(path):
    b=zlib.decompress(path.read_bytes()[4:])
    a,k,c=struct.unpack_from('<III',b)
    off=12+1024*(a+c)+64*k
    n,chars=struct.unpack_from('<II',b,off)
    off+=8
    for _ in range(n):
        size=struct.unpack_from('<I',b,off+4)[0]
        off+=size+8
        chars-=size
        kind,levels,_,w,h=struct.unpack_from('<5I',b,off)
        off+=28
        assert kind in (1,3)
        length=sum(max(4,w>>j)*max(4,h>>j) for j in range(levels+1))//(2 if kind==1 else 1)
        yield w,h,b[off:off+length]
        off+=length
    assert chars==0 and off==len(b),(path,chars,off,len(b))

count=states=paints=0
for i in range(24):
    rel,donor=mesh.pair(i)
    folder=Path(sys.argv[1])/rel
    _,a=mesh.load(donor,88)
    _,b=mesh.load(folder,76)
    source=rims.wheel_nodes(donor)
    target=rims.wheel_nodes(folder)
    assert len(target)==3
    links=set()
    for level,dst in enumerate(target):
        orig=source[min(level,len(source)-1)]
        assert set(orig)==set(dst) and len(dst)==4
        for side,wheel in dst.items():
            ref=orig[side]
            expect=flatten(ref,a,'WHEEL_STATIC' if 'WHEEL_STATIC' in ref else 'WHEEL_MOVING')
            assert expect
            for key in ('WHEEL_STATIC','WHEEL_MOVING'):
                got=flatten(wheel,b,key)
                assert len(got)==len(expect),(i,level,side,key)
                for x,y in zip(expect,got):
                    assert x[:4]==y[:4] and len(x[4])==len(y[4]),(i,level,side,key)
                    assert max(map(math.dist,x[4],y[4]))<1e-6
                    assert max(math.hypot(*pt) for pt in y[4])<.85
                    if x[5]!=65535:links.add((x[5],y[5]))
                    else:assert y[5]==65535
                states+=1
            count+=1
    original=mesh.w.w.tex(donor)
    files=[folder/'textures.dxt',*sorted(folder.glob('paint?.dxt'))]
    for path in files:
        palette=list(pixels(path))
        variant=0 if path==files[0] else 'DCBA'.index(path.stem[-1].upper())
        for s,t in links:
            assert original[s+variant][3:]==palette[t],(i,path,s,t,variant)
        paints+=1
    print(donor.name,'OK',len(files),'texture files')
assert (count,states,paints)==(288,576,96)
print('OK 24 models, 288 wheels across 3 detail levels, 576 speed states, 96 texture files')


