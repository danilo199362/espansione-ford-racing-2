"""python -B Verifica-contagiri-2992.py <expanded FR2> <FR3>"""
from pathlib import Path
import sys, hashlib, csv, re, struct, zlib
from collections import Counter
if len(sys.argv)!=3 or not __debug__: raise SystemExit(__doc__)
new,three=map(Path,sys.argv[1:])
src=Path(__file__).resolve().parent/'Sorgenti'
sys.path[:0]=[str(src),str(src/'Generazione')]
import balance84 as lib, dials26, profiles27 as g
old=new
import math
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
    if i in (13,14,15):
        assert groups[i]==3
        orig=g.field(original[int(labels[15][0])],'CAR_OVERLAY_TYPE')
        assert orig=='OLD_STYLE_7'
    if i==16:
        assert groups[i]==4 and title=='2003 FR100 CONCEPT' and rpm==7000
        orig=g.field(original[26],'CAR_OVERLAY_TYPE')
        assert orig=='MODERN_STYLE_240_10'
        assert [g.field(over[orig],k).lower() for k in ('BEZEL','ANALOG_SPEEDO_MPH','ANALOG_SPEEDO_KPH','REV_COUNTER_IN_CAR','REV_COUNTER_OUT_CAR')]==['_bezel','_spd240','_spd400','_rvin10','_rvout10']
        for name in ('_bezel','_spd240','_spd400'):
            assert (new/('GRAPHICS/SPEEDO/'+name+'.utg')).is_file(),name
    bezel='_oldbzl' if groups[i]==1 else g.field(over[orig],'BEZEL').lower()
    for v in ['in','out']:
        assert (new/('GRAPHICS/SPEEDO/_rv%s%d.utg'%(v,scale//1000))).is_file()
    rows.append(['X%02d'%i,title,rpm,before,bezel,scale])
assert [row[2]//1000 for row in rows]==list(map(int,re.search(r'rpm\[\]=\{([\d,]+)\}',(src/'testDials26.c').read_text(encoding='utf-8-sig'))[1].split(',')))
with (src.parent/'Contagiri-2.9.92.csv').open(encoding='utf-8-sig') as f:
    assert list(csv.reader(f,delimiter=';'))[1:]==[list(map(str,row)) for row in rows]
print('OK',len(rows),'imports',Counter(row[-1] for row in rows),groups.count(1),'Classic imports')

for i in [9,11,12,13,14,15,16]:
    key='X%02d'%i
    assert groups[i]==(4 if i==16 else 3 if i>=13 else 1)
    setup=lib.table(new/g.base,'CARSET80')[key]
    ratios=[float(q) for q in re.findall(r'(?m)^\s*[0-9],\s*([0-9.]+)',setup.split(':GEARING_ARRAY')[-1])]
    tyre=lib.resolve(g.blocks(new,'TYREDATA'),'Y'+key[1:])
    radius=float(lib.field(tyre,'RADIUS'))
    kmh=rows[i][2]*.12*math.pi*radius/(ratios[0]*ratios[-1])
    if i==16:
        assert kmh<400 and kmh/1.609344<240
        print(rows[i][1],'modern 7000/8000 rpm, top gear %.2f km/h, %.2f mph'%(kmh,kmh/1.609344))
        continue
    template=g.field(original[18 if i>=13 else 0 if i==9 else 7],'CAR_OVERLAY_TYPE')
    rec=over[template]
    assert g.field(rec,'SET')=='OLD' and g.field(rec,'BEZEL')=='_OLDBZL'
    assert g.field(rec,'ANALOG_SPEEDO_KPH')=='_OLD280' and g.field(rec,'ANALOG_SPEEDO_MPH')=='_OLD160'
    assert 'REV_COUNTER_IN_CAR' not in rec
    if i==13:assert rows[i][2:3]==[7000] and rows[i][-1]==8000
    else:assert int(g.field(rec,'REV_COUNTER_OUT_CAR')[6:])*1000==rows[i][-1]
    assert kmh<280 and kmh/1.609344<160
    print(rows[i][1],template,'top gear at rev limit %.2f km/h, %.2f mph'%(kmh,kmh/1.609344))
