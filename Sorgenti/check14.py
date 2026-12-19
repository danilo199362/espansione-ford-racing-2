"""Run with the installed FR2 and original FR3 directories."""
import math,sys,hashlib
from pathlib import Path
def check(game,three):
    name='DATA/ASCII/TRACKS/PACBF.dat'
    original=(three/name).read_bytes()
    result=(game/name).read_bytes()
    assert original.count(b'2.125531')==1
    assert result==original.replace(b'2.125531',b'212.906654')
    data=result.split(b':TRACK_TOOL_RACING_LINE_POINTS_START')[1].split(b':TRACK_TOOL_RACING_LINE_POINTS_END')[0]
    fields=list(map(float,data.split()))
    assert len(fields)==301*12
    a,b,c=[(fields[i*12],fields[i*12+2]) for i in [299,300,0]]
    cross=(b[0]-a[0])*(c[1]-a[1])-(b[1]-a[1])*(c[0]-a[0])
    radius=math.dist(a,b)*math.dist(b,c)*math.dist(c,a)/(2*abs(cross))
    assert abs(radius-fields[-1])<1e-6
    # reverseLine keeps point 0, moves the last point to 1 and negates radii.
    points=[fields[i:i+12] for i in range(0,len(fields),12)]
    reverse=[points[0]]+list(reversed(points[1:]))
    assert points[1][2]>points[0][2]>reverse[1][2]
    assert -reverse[1][-1]<-200 and reverse[1][:3]==points[-1][:3]
    assert hashlib.sha256(result).hexdigest().upper() in (game/'FR2-Backup-Expansion/manifest.txt').read_text(encoding="utf-8-sig")
    print('OK Pacific B, unchanged geometry, radius',radius,'at forward 300 and reverse 1')
if __name__=='__main__':
    if not __debug__:raise SystemExit('Enable assertions')
    check(*map(Path,sys.argv[1:]))
