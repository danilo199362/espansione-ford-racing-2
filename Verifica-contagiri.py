"""python -B Verifica-contagiri.py <FR2-2.6.1> <FR2-2.8.6> <FR3>"""
from pathlib import Path
import sys, hashlib, csv, re, struct, zlib
from collections import Counter
if len(sys.argv)!=4 or not __debug__: raise SystemExit(__doc__)
old,new,three=map(Path,sys.argv[1:])
src=Path(__file__).resolve().parent/'Sorgenti'
sys.path[:0]=[str(src),str(src/'Generazione')]
import balance84 as lib, dials26, profiles27 as g
def check(game):
    result={}
    for line in (game/'FR2-Backup-Expansion/manifest.txt').read_text(encoding='utf-8-sig').splitlines()[1:]:
        rel,_,expected=line.split('|')
        if rel=='Expansion.ini': continue
        actual=hashlib.sha256((game/rel).read_bytes()).hexdigest().upper()
        assert actual==expected.upper(),rel
        result[Path(rel)]=actual
    return result
a,b=check(old),check(new)
assert a.keys()==b.keys()
assert {k for k in a.keys()&b.keys() if b[k]!=a[k]}=={Path('FR2Mod/FR2X82.dll'),Path('3DDATA/TRACKS/JAPAF/3dobjs.xbx'),Path('3DDATA/TRACKS/JAPAR/3dobjs.xbx'),*(Path('3DDATA/TRACKS')/tag/'3DOBJDB.BIN' for tag in ('JAPAF','JAPAR'))}
for view in ['in','out']:
    data=(new/dials26.target(view)).read_bytes()
    assert data==dials26.build(old,view)
    assert len(zlib.decompress(data[4:]))==struct.unpack_from('<I',data)[0]==524324
# The entire native database and all original instrument textures stay intact.
for p in (old/'GRAPHICS/SPEEDO').iterdir():
    if p.is_file():
        assert p.read_bytes()==(new/'GRAPHICS/SPEEDO'/p.name).read_bytes()
import math
for view in ['in','out']:
    for dial in [5,6,7,8]:
        raw=zlib.decompress((new/f'GRAPHICS/SPEEDO/_rv{view}{dial}.utg').read_bytes()[4:])[36:]
        x,y=(95,96) if view=='out' else (85,85)
        red=[math.atan2(i//256-y,i%256-x)/math.pi for i in range(256*187) if raw[4*i]>100 and raw[4*i+2]<raw[4*i]//2]
        assert len(red)>80
        # First red tick within a stroke width of the rated engine maximum.
        span=1.192 if view=='out' else 1.234
        assert abs((max(red)-min(red))-span/dial)<0.019,(view,dial)
for file in ['ENGDATA','GEARDATA','CARSET80','OVERDATA','CARDATA']:
    rel=g.base+file+'.DAT'
    assert (old/rel).read_bytes()==(new/rel).read_bytes()
cars=g.blocks(three,'CARDATA')
eng=g.blocks(three,'ENGDATA')
current=g.blocks(new,'ENGDATA')
original=list(g.blocks(old,'CARDATA').values())
groups=list(map(int,re.findall(r'\{\d+,(\d+),',(src/'models.inc').read_text())))
labels=re.findall(r'\{(\d+),\d+,"[^"]+",L"([^"]+)"', (src/'models.inc').read_text())
assert len(labels)==len(g.names)==24
over=g.blocks(old,'OVERDATA')
rows=[]
for i,(name,(donor,title)) in enumerate(zip(g.names,labels)):
    engine=g.field(cars[name],'CAR_ENGINE_TYPE')
    rpm=int(float(lib.field(lib.resolve(eng,engine),'MAX_RPM')))
    assert rpm==float(lib.field(lib.resolve(current,'X%02d'%i),'MAX_RPM'))
    before=next(k for k in [4000,6000,7000] if rpm<=k)
    scale=rpm+1000
    assert scale in (5000,6000,7000,8000)
    orig=g.field(original[int(donor)],'CAR_OVERLAY_TYPE')
    bezel='_oldbzl' if groups[i]==1 else g.field(over[orig],'BEZEL').lower()
    for v in ['in','out']:
        assert (new/('GRAPHICS/SPEEDO/_rv%s%d.utg'%(v,scale//1000))).is_file()
    rows.append(['X%02d'%i,title,rpm,before,bezel,scale])
assert [row[2]//1000 for row in rows]==list(map(int,re.search(r'rpm\[\]=\{([\d,]+)\}',(src/'testDials26.c').read_text(encoding='utf-8-sig'))[1].split(',')))
with (src.parent/'Contagiri-2.6.2.csv').open(encoding='utf-8-sig') as f:
    assert list(csv.reader(f,delimiter=';'))[1:]==[list(map(str,row)) for row in rows]
print('OK',len(rows),'imports',Counter(row[-1] for row in rows),groups.count(1),'Classic imports')

for i in [9,11,12]:
    key='X%02d'%i
    assert groups[i]==1
    setup=lib.table(new/g.base,'CARSET80')[key]
    ratios=[float(q) for q in re.findall(r'(?m)^\s*[0-9],\s*([0-9.]+)',setup.split(':GEARING_ARRAY')[-1])]
    tyre=lib.resolve(g.blocks(new,'TYREDATA'),'Y'+key[1:])
    radius=float(lib.field(tyre,'RADIUS'))
    kmh=rows[i][2]*.12*math.pi*radius/(ratios[0]*ratios[-1])
    template=g.field(original[0 if i==9 else 7],'CAR_OVERLAY_TYPE')
    rec=over[template]
    assert g.field(rec,'SET')=='OLD' and g.field(rec,'BEZEL')=='_OLDBZL'
    assert g.field(rec,'ANALOG_SPEEDO_KPH')=='_OLD280' and g.field(rec,'ANALOG_SPEEDO_MPH')=='_OLD160'
    assert 'REV_COUNTER_IN_CAR' not in rec
    assert int(g.field(rec,'REV_COUNTER_OUT_CAR')[6:])*1000==rows[i][-1]
    assert kmh<280 and kmh/1.609344<160
    print(rows[i][1],template,'top gear at rev limit %.2f km/h, %.2f mph'%(kmh,kmh/1.609344))
