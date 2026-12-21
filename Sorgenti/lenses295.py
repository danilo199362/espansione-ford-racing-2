"""Verify the imported rear lamp table against local FR2 + expansion and FR3.
python -B lenses295.py <expanded FR2 directory> <FR3 directory>
No game files are written. Front lights and FR2 rows are kept verbatim.
"""
from pathlib import Path
import math, os, re, struct, sys
here=Path(__file__).resolve().parent
def triangles(mesh,offset):
    for part in mesh:
        for c,b,t in part:
            pts=[tuple(a+b for a,b in zip(pt,offset)) for pt in l.xyz(b,c)]
            while t:
                n=struct.unpack_from('<H',t)[0]
                ids=struct.unpack_from('<%dH'%n,t,2)
                t=t[2*n+2:]
                for j in range(2,n):
                    a,b,c1=[pts[h] for h in ids[j-2:j+1]]
                    if max(a[2],b[2],c1[2])<0:yield a,b,c1
def depth(tri,x,y):
    # Cast a ray from behind the car parallel to the longitudinal axis.
    for (a,b,c),(d,e,f),(g,h,k) in tri:
        if not (min(a,d,g)<=x<=max(a,d,g) and min(b,e,h)<=y<=max(b,e,h)):continue
        det=(d-a)*(h-b)-(e-b)*(g-a)
        if abs(det)<1e-10:continue
        u=((x-a)*(h-b)-(y-b)*(g-a))/det
        v=((y-b)*(d-a)-(x-a)*(e-b))/det
        if u>=-1e-7 and v>=-1e-7 and u+v<=1.0000001:yield c+u*(f-c)+v*(k-c)
def points(i,white,lenses,shell):
    if not lenses:return []
    # Keep one-sided lamps, the Thunderbird's centre lamp, high-mounted
    # stops and the separate sections of the Mustang and RS200 lenses.
    centers=[-.60,.60]
    if i==15:centers=[-.75]
    if white and i in (4,5):centers=[.22] if i==4 else [0]
    if not white:
        if i==21:centers=[-.69,0,.69]
        if i==22:centers=[-.69,-.50,-.31,.31,.50,.69]
        if i==23:centers=[-.70,-.58,-.45,0,.45,.58,.70]
        if i==13:centers=[-.53,-.40,.40,.53]
    out=[]
    for cx in centers:
        pts=[p for tri in lenses for p in tri if min(centers,key=lambda z:abs(z-p[0]))==cx]
        assert pts,(i,white,cx)
        xx,yy,zz=zip(*pts)
        x0,x1=min(xx),max(xx)
        y0,y1=min(yy),max(yy)
        # Aim at the rear-facing portion of curved tail lamps.
        back=[p[0] for p in pts if p[2]<=min(zz)+.045]
        target=(min(back)+max(back))*.5 if max(back)-min(back)>.025 else (x0+x1)*.5
        if i==2 and not white:target=math.copysign(.845,cx) # red ring around the reverse lamp
        if i==12 and not white:target=math.copysign(.936,cx)
        if i==5 and white:target=(x0+x1)*.5
        candidates=[]
        for a in range(1,20):
            for b in range(1,20):
                x=x0+(x1-x0)*a/20
                y=y0+(y1-y0)*b/20
                z=min(depth(lenses,x,y),default=0)
                if z>=0:continue
                score=abs(x-target)+abs(y-(y0+y1)*.5)+.6*abs(z-min(zz))
                candidates.append((score,x,y,z))
        assert candidates,(i,white,cx)
        _,x,y,z=min(candidates)
        surface=min(depth(shell,x,y),default=0)
        znew=min(z,surface)-.030
        assert z-znew<.13,(i,x,y,z,surface)
        out.append((x,y,znew))
    return out
def fmt(a):
    return '{'+(','.join('{'+','.join('%.6ff'%v for v in p)+'}' for p in a) or '{0}')+'}'
def calculate(game):
    rows=(here/'positions64.h').read_text().splitlines(keepends=True)
    total=0
    for i in range(24):
        d,p=l.pair(i)
        d=game/d
        _,mesh=l.load(d,76)
        _,source=l.load(p,88)
        shell=[]
        for a,_,_ in list(l.tree(d))[:2]:
            root=struct.unpack_from('<I',l.db(d),a-32)[0]
            shell.extend(triangles(mesh[root],(0,0,0)))
        lamps=l.lights(p)[0]
        def resolve(key,white):
            if key not in lamps:return []
            j,loc=lamps[key]
            tri=list(triangles(source[j],loc))
            result=points(i,white,tri,shell)
            # Verify coverage on the converted lens if the donor has a node.
            node=l.lights(d)[0].get(key)
            if node:
                dest=list(triangles(mesh[node[0]],node[1]))
                for x,y,z in result:
                    assert min(depth(dest,x,y),default=-100)>z+.01,(i,key,x,y,z)
            return result
        rear=resolve('BRAKE_LIGHTS_ON',False)
        white=resolve('REVERSE_LIGHTS_ON',True)
        total+=bool(white)
        idx=next(j for j,r in enumerate(rows) if r.startswith('{"X%02d"'%i))
        if i: # Model T uses its two original effect anchors without an ON mesh.
            tag,front,_,_,rest=rows[idx].split(',',4)
            head=rest.split('}},')[0]+'}}'
            assert 0<len(rear)<=8 and len(white)<=2
            rows[idx]=f'{tag},{front},{len(rear)},{len(white)},{head},{fmt(rear)},{fmt(white)}}},\n'
        print(i,p.name,len(rear) if i else 2,len(white))
    assert total==17
    return ''.join(rows)
if __name__=='__main__':
    os.environ['SOURCE_FR3']=sys.argv[2]
    sys.path.insert(0,str(here/'Generazione'))
    import lights31 as l
    assert calculate(Path(sys.argv[1]))==(here/'positions64.h').read_text()

