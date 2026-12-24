"""Uso: python -B Verifica-contagiri-3193.py <cartella FR2 aggiornata>"""
import csv
import hashlib
from pathlib import Path
import struct
import sys
import zlib

if not __debug__ or len(sys.argv)!=2:
    raise SystemExit(__doc__)
root=Path(__file__).resolve().parent
game=Path(sys.argv[1])
sys.path.insert(0,str(root/'Sorgenti/Generazione'))
import dials26

with (root/'Contagiri-2.9.92.csv').open(encoding='utf-8-sig') as f:
    rows=list(csv.reader(f,delimiter=';'))[1:]
assert len(rows)==24
assert [(r[0],r[2]) for r in rows if r[-1]=='5000']==[('X00','4000'),('X01','4000')]
recipes={r[0]:r[-1] for r in (line.split(';') for line in
         (root/'Sorgenti/manifest.txt').read_text(encoding='utf-8-sig').splitlines())}

for view in ('in','out'):
    path=dials26.target(view)
    raw=(game/path).read_bytes()
    assert hashlib.sha256(raw).hexdigest().upper()==recipes[str(path)],path
    face=zlib.decompress(raw[4:])
    assert struct.unpack_from('<I',raw)[0]==len(face)==36+2*256*256*4
    planes=[zlib.decompress((game/p).read_bytes()[4:]) for p in dials26.inputs(view)]
    def at(x,y):
        return 36+4*(256*y+x)
    def background(x,y):
        return max(s[at(x,y)+3] for s in planes)
    # Obsolete odd labels including the original shadow must match the clean ramp.
    regions=set()
    for n,(x,y,X,Y) in enumerate(dials26.boxes[view],1):
        for j in range(y,Y+2):
            for i in range(x,X+2):
                k=at(i,j)
                regions.add(k)
                if n%2:
                    assert face[k:k+4]==bytes((0,0,0,background(i,j))),(view,n,i,j)
                assert face[k+3]+face[k+3+256*256*4]==255
    # The former final zero used to leave a dark crescent past the new 5.
    for j in (range(105,114) if view=='in' else range(49,58)):
        for i in (range(144,149) if view=='in' else range(148,153)):
            k=at(i,j)
            # Compare towards the clean right edge, away from the new 5's shadow.
            ref=background(142,j) if view=='in' else background(152,j)
            assert face[k:k+3]==bytes(3) and abs(face[k+3]-ref)<=2*max(0,152-i),(view,i,j)
    # A centered replacement can be one pixel taller than the original.
    for src,dst in zip(dials26.boxes[view][:5],dials26.boxes[view][1::2]):
        dx=(dst[0]+dst[2]-src[0]-src[2])//2
        dy=(dst[1]+dst[3]-src[1]-src[3])//2
        for j in range(src[1],src[3]+2):
            for i in range(src[0],src[2]+2):
                regions.add(at(i+dx,j+dy))
    # Ensure ticks, 0, hub, window and x1000 remain unchanged from the 10k donor.
    for k in range(36,36+256*256*4,4):
        if k not in regions:
            assert face[k+3]==planes[3][k+3],(view,k)
    print(view,'OK')
