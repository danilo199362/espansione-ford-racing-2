"""Read-only comparison. Run with python -B Verifica-sterzo.py <FR2-2.2> <FR2-2.8.6>."""
from pathlib import Path
import math, struct, hashlib, sys
if len(sys.argv)!=3 or not __debug__: raise SystemExit(__doc__)
games=list(map(Path,sys.argv[1:]))
def check(folder):
    lines=(folder/'FR2-Backup-Expansion/manifest.txt').read_text(encoding="utf-8-sig").splitlines()[1:]
    result={}
    for line in lines:
        name,_,expected=line.split('|')
        if name=='Expansion.ini': continue
        data=(folder/name).read_bytes()
        result[Path(name)]=hashlib.sha256(data).hexdigest()
        assert result[Path(name)]==expected.lower(),name
    return result
a,b=map(check,games)
path=Path('DATA/ASCII/CARS/FR3INFO.DAT')
assert a.keys()|{Path('GRAPHICS/SPEEDO/_rvin5.utg'),Path('GRAPHICS/SPEEDO/_rvout5.utg')}==b.keys()
assert {k for k in a if a[k]!=b[k]}=={path,Path('FR2Mod/FR2X82.dll'),Path('3DDATA/TRACKS/JAPAF/3dobjs.xbx'),Path('3DDATA/TRACKS/JAPAR/3dobjs.xbx'),Path('3DDATA/CARS/X13/3DOBJDB.BIN'),Path('3DDATA/TRACKS/JAPAF/3DOBJDB.BIN'),Path('3DDATA/TRACKS/JAPAR/3DOBJDB.BIN')}
for k in ['CTRLDATA','ENGDATA','CARSET80','BODYDATA','TYREDATA','CARDATA']:
    assert len({(p/path.parent/(k+'.DAT')).read_bytes() for p in games})==1,k
old,new=[(p/path).read_bytes() for p in games]
assert len(old)==len(new)==5380 and old[:4]==new[:4]==b'F212'
def sample(c,s):
    t=min(9.,10*s/c[51])
    j=min(8,int(t))
    return c[41+j]+(t-j)*(c[42+j]-c[41+j])
drops=[]
for i in range(24):
    x,y=[struct.unpack_from('<56f',data,4+i*224) for data in (old,new)]
    assert x[53:]==y[53:] and x[40]==y[40] and y[52]>x[52]
    assert all(0<=n<=o for o,n in zip(x[:40],y[:40]))
    for s in range(301):
        assert sample(y,s)<=sample(x,s)
        assert (sample(y,s)==sample(x,s))==(i==15)
    assert y[52]==(10 if i in (0,1,13,14,15) else 15)
    drops.append(100*(1-y[39]/x[39]))
    print('X%02d  full lock reduction at end of speed curve %.2f%%  return %.1f -> %.1f'%(i,drops[-1],x[52],y[52]))
print('OK 24 imports, %d rate samples, full lock reduction %.1f%% to %.1f%%'%(24*301,min(drops),max(drops)))
