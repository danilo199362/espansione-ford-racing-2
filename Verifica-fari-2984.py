"""Read-only comparison of local FR2 front lights with FR3 and converted shells."""
from pathlib import Path
import math,os,re,sys,struct
if len(sys.argv)!=3 or not __debug__:
    raise SystemExit('python -B Verifica-fari-2984.py "<expanded FR2>" "<FR3>"')
game=Path(sys.argv[1]).resolve()
os.environ['SOURCE_FR3']=str(Path(sys.argv[2]).resolve())
src=Path(__file__).resolve().parent/'Sorgenti'
sys.path[:0]=[str(src),str(src/'Generazione')]
import lights31 as l,front298 as f
f.l=l
dll=(game/'FR2Mod/FR2X82.dll').read_bytes()
rows=(src/'positions64.h').read_text()
assert f.calculate(game,False)==rows
checks=lamps=occluded=0
for i in range(24):
    tag='X%02d'%i
    row=next(r for r in rows.splitlines() if r.startswith('{"'+tag+'"'))
    pts=[tuple(map(float,p)) for p in re.findall(r'{([-\d.]+)f,([-\d.]+)f,([-\d.]+)f}',row.split('}},',1)[0]+'}')]
    data=struct.pack('<20s3I',tag.encode(),*map(int,row.split(',')[1:4]))+b''.join(struct.pack('<3f',*pt) for pt in pts)
    assert dll.count(data)==1,(tag,'installed module does not match these lights')
    old,lenses,shells=f.geometry(i,game)
    assert len(pts)==len(old)==len(set(pts))
    lamps+=len(pts)
    for j,(x,y,z) in enumerate(pts):
        assert x*old[j][0]>0
        face=max(max(f.depth(tri,x,y),default=0.) for tri in lenses+shells)
        if i in f.CLASSIC:
            assert abs(z-face-(.020 if i==5 else .010 if i in (2,4) else .015))<.00001
            assert min(math.dist((x,y),p) for p in f.classic_centres(lenses[0]))<.00001
        elif i==22:
            assert abs(z-face-.002)<.00001
            for glass in (lenses[0],lenses[2]):
                local={p for tri in glass for p in tri if math.dist((x,y),p[:2])<.030}
                assert len(local)==13
                peak=max(local,key=lambda p:p[2])
                assert math.dist((x,y,z-.002),peak)<.000002
        elif i in f.SPORT:
            assert abs(z-face-(.024 if i==23 and abs(x)>.5 else .012))<.00001
            if not (i==19 and y<.5):
                assert min(math.dist((x,y),p) for p in f.classic_centres(lenses[0]))<.00001
                for mesh in (lenses[0],lenses[2]):
                    assert max(f.depth(mesh,x,y))>1.
        else:
            assert .0179<z-face<.0351,(tag,j,z-face)
    views=f.ANGLES
    if i in f.CLASSIC:
        rel,donor=l.pair(i)
        folder=game/rel
        _,objects=l.load(folder,76)
        _,source=l.load(donor,88)
        atlas=l.w.w.tex(folder)
        stock=l.w.w.tex(donor)
        for level,(a,_,_) in enumerate(l.tree(folder)):
            idx=struct.unpack_from('<I',l.db(folder),a-32)[0]
            opaque=objects[idx][0]
            # Require exactly one lit lens at every marker. No overlapping OFF cover.
            if level<2 or i==5:
                key=l.lights(donor)[level%2]['HEADLIGHTS_ON'][0]
                (control,vertices,tris),=source[key][0]
            else:
                start=list(l.tree(donor))[2][0]
                key=struct.unpack_from('<I',l.db(donor),start-32)[0]
                (control,vertices,tris),=[batch for batch in source[key][0] if batch[0][0]==4]
            n=len(l.xyz(vertices,control))
            (c,b,t),=[batch for batch in opaque if batch[2]==tris and batch[1][12*n:]==vertices[12*n:]]
            assert c[:2]==bytes((4,0)) and c[4:]==control[4:]
            original=stock[struct.unpack_from('<H',control,2)[0]]
            assert atlas[struct.unpack_from('<H',c,2)[0]][1:]==original[1:]
            lit=list(f.triangles([[(c,b,t)]]))
            for x,y,z in pts:
                depth=max(f.depth(lit,x,y))
                assert z>depth and z-depth<.075,(i,level,z-depth)
                assert abs(max(f.depth(shells[level],x,y))-depth)<1.e-5,(i,level,x,y)
        views=[(x,y) for x in (-1.7,-1.,-.5,0,.5,1.,1.7) for y in (0,.25,.5)]
    if i in f.SPORT:
        rel,donor=l.pair(i)
        folder=game/rel
        _,objects=l.load(folder,76)
        _,source=l.load(donor,88)
        atlas=l.w.w.tex(folder)
        stock=l.w.w.tex(donor)
        for level,(a,_,_) in enumerate(l.tree(folder)):
            idx=struct.unpack_from('<I',l.db(folder),a-32)[0]
            opaque=objects[idx][0]
            # Focus Air has separate luminous trim around the reflector.
            glass,=[b for b in opaque if b[0][0]&4 and min(p[2] for p in l.xyz(b[1],b[0]))>1.
                    and (i!=17 or any(f.depth(list(f.triangles([[b]])),*pts[0][:2])))]
            c,b,t=glass
            if level<2 or i in (16,17,20,22):
                k=l.lights(donor)[level if i==20 else min(level,1)]['HEADLIGHTS_ON'][0]
                control,vertices,tris=next(part for part in source[k][0] if part[0][0]&4)
                n=len(l.xyz(vertices,control))
                assert c[0]==control[0] and c[4:]==control[4:] and t==tris and b[n*12:]==vertices[n*12:]
                original=stock[struct.unpack_from('<H',control,2)[0]]
                assert atlas[struct.unpack_from('<H',c,2)[0]][1:]==original[1:]
            lit=list(f.triangles([[glass]]))
            for x,y,z in pts:
                if i==19 and y<.5:continue # painted bumper
                if i==23 and level==2 and abs(x)>.5:
                    # At range the GT's outer reflector sits further out behind the cover.
                    x,y=min(f.classic_centres(lit),key=lambda q:math.dist(q,(x,y)))
                    assert abs(x)>.70
                zlit=max(f.depth(lit,x,y))
                assert zlit>1
                if level<2 and i not in (17,19,23):
                    assert abs(max(f.depth(shells[level],x,y))-zlit)<.00001,(i,level,x,y)
        views=[(x,y) for x in (-1.7,-1.,-.5,0,.5,1.,1.7) for y in (0,.25,.5)]
    for j,lod,dx,dy,gap in f.rays(shells,pts,views):
        if i==22:
            # From the side, the rim must be allowed to cover the recessed
            # lamp. Check against the same ray from the actual lens tip.
            x,y,z=pts[j]
            tip=(x,y,z-.002)
            px,py,_=f.project(tip,dx,dy)
            ax,ay,_=f.project(pts[j],dx,dy)
            assert math.dist((px,py),(ax,ay))<.0036
            if gap<0:
                visible=max(f.depth([tuple(f.project(p,dx,dy) for p in tri) for tri in shells[lod]],px,py),default=0)
                assert visible>tip[2] and (dx or dy),(tag,j,lod,dx,dy,visible,tip)
                occluded+=1
            else:
                assert gap>.0001
        else:
            assert gap>.001,(tag,j,lod,dx,dy,gap)
        checks+=1
assert (lamps,checks)==(78,28*3*21+28*2*21+22*2*11)
print("OK 24 imports, 78 lights verified in the installed DLL,",checks,"rays,",occluded,"GT-R trim occlusions, 28 Classic/Vintage lamps, 28 Performance/Off-road lamps at both active detail levels")
