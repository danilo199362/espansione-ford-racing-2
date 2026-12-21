"""Read-only check. python -B Verifica-cerchi-297.py <expanded FR2> <FR3>"""
import math, os, struct, sys
from pathlib import Path
if not __debug__ or len(sys.argv)!=3:
    raise SystemExit('python -B Verifica-cerchi-297.py <expanded FR2> <FR3>')
os.environ['SOURCE_FR3'] = str(Path(sys.argv[2]).resolve())
src = Path(__file__).resolve().parent/'Sorgenti'
sys.path[:0] = [str(src),str(src/'Generazione')]
import trim297, lights31 as l, lenses295
lenses295.l = l

def compare(original, installed, offset):
    c,v,t = original
    h,w,s = installed
    assert h==c and t==s
    a,b = l.xyz(v,c),l.xyz(w,h)
    assert len(a)==len(b) and v[12*len(a):]==w[12*len(a):]
    for pt,converted in zip(a,b):
        assert math.dist([n+d for n,d in zip(pt,offset)],converted)<1e-6

def projection(obj, origin, slope):
    # Compare projected areas on each side, including oblique rear views.
    areas = [0.,0.]
    for tri in lenses295.triangles(obj,origin):
        (x,y),(a,b),(c,d) = [(x+z*slope,y+z*.18) for x,y,z in tri]
        areas[tri[0][0]>0] += abs((a-x)*(d-y)-(c-x)*(b-y))*.5
    return areas

levels = rims = inserts = views = 0
for i in range(24):
    local, donor = l.pair(i)
    folder = Path(sys.argv[1])/local
    _, dest = l.load(folder,76)
    _, parts = l.load(donor,88)
    lods = list(l.tree(folder))
    assert len(lods)==3
    levels += len(lods)
    wheels = trim297.wheel_pairs(folder)
    assert len(wheels)==(0 if i==3 else 8 if i in (6,16,23) else 12), (i,len(wheels))
    for still,moving,offset in wheels:
        assert any(dest[still])
        for a,b in zip(dest[still],dest[moving]):
            assert len(a)==len(b)
            for before,after in zip(a,b):
                compare(before,after,offset)
        rims += 1
    data = l.db(donor)
    for level,(start,end,nodes) in enumerate(l.tree(donor)):
        n, = struct.unpack_from('<I',data,start)
        total, = struct.unpack_from('<I',data,start+4+n*8)
        if total==n:
            continue
        idx,flag,x,y,z,rx,ry,rz,a,b = struct.unpack_from('<II6fII',data,end-40)
        assert i in (6,10) and level<2 and n+1==total and parts[idx][0] and not parts[idx][1]
        root, = struct.unpack_from('<I',l.db(folder),lods[level][0]-32)
        lens = dest[root][0][-1]
        ctrl,buf,strip = parts[idx][0][0]
        ctrl = bytearray(ctrl)
        ctrl[1] &= 15
        ctrl[2:4] = dest[l.lights(folder)[level]['BRAKE_LIGHTS_OFF'][0]][0][0][0][2:4]
        compare((ctrl,buf,strip),lens,(x,y,z))
        for slope in (-1.,-.5,0.,.5,1.):
            left = projection(parts[idx],(x,y,z),slope)
            right = projection([[lens],[]],(0,0,0),slope)
            assert min(right)>0 and math.dist(left,right)<1e-6
            views += 1
        inserts += 1
assert (levels,rims,inserts,views)==(72,264,4,20)
print('OK: 24 imports, 72 detail levels, 264 wheel pairs, 4 fixed lens inserts, 20 projection comparisons')
