"""Verify imported headlight placement using local FR2 and FR3 data."""
from lenses295 import depth,fmt
from pathlib import Path
import math,sys,struct,os,re
here=Path(__file__).resolve().parent
def triangles(mesh,offset=(0,0,0)):
    for part in mesh:
        for c,b,t in part:
            pts=[tuple(a+b for a,b in zip(pt,offset)) for pt in l.xyz(b,c)]
            while t:
                n=struct.unpack_from('<H',t)[0]
                ids=struct.unpack_from('<%dH'%n,t,2)
                t=t[2*n+2:]
                for j in range(2,n):
                    tri=[pts[h] for h in ids[j-2:j+1]]
                    if max(p[2] for p in tri)>0:yield tuple(tri)
def points(folder):
    b=l.db(folder)
    a=[struct.unpack_from('<3f',b,96+j*84) for j in range(struct.unpack_from('<I',b,92)[0])]
    return [p for p in a if p[2]>0]
SPORT=(13,14,15,16,17,18,19,20,22,23)
CLASSIC=(1,2,3,4,5,9,11,12)
def classic_centres(near):
    # Split the closest lens mesh into separate connected lamps.
    pieces=[]
    for tri in near:
        pts=set(tri)
        for group in pieces[:]:
            if pts.intersection(group):
                pieces.remove(group)
                pts.update(group)
        pieces.append(pts)
    return [tuple((min(q)+max(q))*.5 for q in list(zip(*g))[:2]) for g in pieces if len(g)>=3]

def geometry(i,game):
    d,p=l.pair(i)
    d=game/d
    _,dest=l.load(d,76)
    _,data=l.load(p,88)
    front=l.lights(p)
    shells=[]
    lens=[]
    for level,(a,_,_) in enumerate(list(l.tree(d))[:2]):
        root=struct.unpack_from('<I',l.db(d),a-32)[0]
        shell=list(triangles(dest[root]))
        for key in ('HEADLIGHTS_ON','HEADLIGHTS_OFF'):
            if key in l.lights(d)[level]:
                j,loc=l.lights(d)[level][key]
                shell+=list(triangles(dest[j],loc))
            j,loc=front[level].get(key,front[0][key])
            if i in SPORT:
                # The converted headlight is part of the shell. Read the lit
                # surface only, excluding GT70 housings and transparent covers.
                glass=[batch for batch in dest[root][0] if batch[0][0]&4 and
                       min(pt[2] for pt in l.xyz(batch[1],batch[0]))>0]
                lens.append(list(triangles([glass])))
            else:
                lens.append(list(triangles(data[j],loc)))
        shells.append(shell)
    if i in CLASSIC:
        start=list(l.tree(d))[2][0]
        body=struct.unpack_from('<I',l.db(d),start-32)[0]
        shells.append(list(triangles(dest[body])))
    return points(p),lens,shells


def target(i,x,y):
    # FR3 spot markers that miss a lens, or land at its very edge.
    # Work in body-local metres. Preserve independent left/right lamps.
    side=math.copysign(1,x)
    if i==6:return side*(.596 if abs(x)>.51 else .428),.649
    if i==7 and y<.5:return side*.637,.367
    if i==10:return side*.757,.949
    if i==15:return side*.502,.739
    if i==21 and y>.5:
        return (side*.654,.621) if abs(x)>.57 else (side*.501,.603)
    if i==23:return (side*.661,.632) if abs(x)>.5 else (side*.350,.645)
    return x,y

def project(pt,dx,dy):
    x,y,z=pt
    return x-z*dx,y-z*dy,z

def rays(surfaces,pts,angles):
    for dx,dy in angles:
        for lod,shell in enumerate(surfaces):
            triangles=[tuple(project(p,dx,dy) for p in tri) for tri in shell]
            for j,p in enumerate(pts):
                x,y,z=project(p,dx,dy)
                yield j,lod,dx,dy,z-max(depth(triangles,x,y),default=0)

ANGLES=[(0,0),(0,.2),(0,.4)]+[(s*a,b) for a,b in [(.25,.15),(.5,.2),(.8,.3),(1,.18)] for s in [-1,1]]

def align(i,old,lens,shells):
    result=[]
    for j,(x,y,z) in enumerate(old):
        a,b=target(i,x,y)
        if i in CLASSIC:
            centres=classic_centres(lens[0])
            assert len(centres)==len(old),(i,centres)
            a,b=min(centres,key=lambda pt:math.dist(pt,(x,y)))
            assert math.dist((x,y),(a,b))<.035
        if i==22:
            # FR3 GT-R has four small domed lenses recessed in the nose.
            # The central fan vertex, not the bounding box, is the optical axis.
            # Keep the light on the glass even when trim hides it from the side.
            peaks=[]
            for glass in (lens[0],lens[2]):
                local={p for tri in glass for p in tri if math.dist((x,y),p[:2])<.030}
                assert len(local)==13,(i,j,len(local))
                peak=max(local,key=lambda p:p[2])
                assert math.dist((x,y),peak[:2])<.0001
                peaks.append(peak)
            assert math.dist(*peaks)<.0001
            a,b,tip=peaks[0]
            assert all(max(depth(s,a,b),default=0)<=tip+.0001 for s in shells)
            result.append((a,b,tip+.002))
            continue
        if i in SPORT and not (i==19 and y<.5):
            centres=classic_centres(lens[0])
            a,b=min(centres,key=lambda pt:math.dist(pt,(x,y)))
            assert math.dist((a,b),(x,y))<.12,(i,a,b)
        surfaces=[max(depth(tri,a,b),default=0) for tri in lens+shells]
        # The Sierra's low fog lights are painted on the bumper. The
        # GT70 pop-up lights are only present in the raised (ON) assembly.
        if not (i==19 and y<.5):
            assert surfaces[0]>.3 or i==14,(i,j,surfaces)
            assert surfaces[2]>.3,(i,j,surfaces)
        face=max(surfaces)
        assert face>.5 and abs(face-z)<.30,(i,j,face,z)
        if i in CLASSIC:
            # FR2 projects the flare from this point. Keep it close to the glass
            # in oblique views while clearing the frontmost of all three shells.
            # Extra 5 mm clears the Thunderbird trim at steep angles.
            # On the Galaxie and Capri the farther shell projects
            # 18-23 mm past the near glass. Keep their extra gap to 10 mm.
            gap=.020 if i==5 else .010 if i in (2,4) else .015
            result.append((a,b,face+gap))
            continue
        if i in SPORT:
            # draw151 clamps imported bodies to levels 0/1. The unused
            # far shell can protrude past the active glass (both Mustangs).
            # Extra clearance for the recessed Mustang lamps at oblique angles.
            gap=.024 if i==23 and abs(a)>.5 else .012
            result.append((a,b,face+gap))
            continue
        # Keep valid factory positions. Move recessed or floating points
        # just in front of the outer cover, including the second LOD.
        front=z if .018<=z-face<=.035 else face+.025
        result.append((a,b,front))
    return result

def calculate(game,verbose=True):
    rows=(here/'positions64.h').read_text().splitlines(keepends=True)
    total=0
    for i in range(24):
        d,p=l.pair(i)
        old,lens,shells=geometry(i,game)
        new=align(i,old,lens,shells)
        assert len(new)==len(old) and 2<=len(new)<=10
        idx=next(j for j,r in enumerate(rows) if r.startswith('{"X%02d"'%i))
        prefix,rear=rows[idx].split('}},',1)
        assert int(prefix.split(',')[1])==len(new)
        rows[idx]=prefix.split('{{')[0]+fmt(new)+','+rear
        total+=len(new)
        if verbose:print(i,p.name,len(new),'front lamps')
    if verbose:print('Verified',total,'front lamps')
    return ''.join(rows)

if __name__=='__main__':
    os.environ['SOURCE_FR3']=str(Path(sys.argv[2]).resolve())
    sys.path.insert(0,str(here/'Generazione'))
    import lights31 as l
    assert calculate(Path(sys.argv[1]))==(here/'positions64.h').read_text()

