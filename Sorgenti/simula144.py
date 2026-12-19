"""Simulazione ripetibile sulle linee locali di FR2 con espansione 2.1."""
from pathlib import Path
import math
import re
import subprocess
import sys
import tempfile

src = Path(__file__).resolve().parent
# Velocità di ingresso di riferimento, per zona, in km/h.
routes = [
    ('ENGAF',225,False,'ENG_A149',[214,210,237]),
    ('ENGAF',225,True,'ENG_AR149',[215,232,263,200]),
    ('JAPAF',308,False,'JAP_A148',[186]),
    ('ENGCF',228,False,'ENG_C148',[182]),
    ('JAPCF',256,True,'JAP_CR147',[167,214,267,137,180]),
    ('OVAL2F',253,False,'OVAL_B144',[219,169,209,172]),
    ('JAPCF',256,False,'JAP_C144',[227,206,212]),
    ('ENGBF',261,False,'ENG_B143',[183,197,159,223]),
    ('ENGBF',261,True,'ENG_BR143',[223,155,215,168,229]),
    ('JAPAF',308,True,'JAP_AR143',[236,167,134,203]),
    ('JAPBF',327,False,'JAP_B143',[202,179]),
    ('JAPBF',327,True,'JAP_BR143',[250,176,238,172,206,166]),
    ('OVAL2F',253,True,'OVAL_BR143',[208,211,179,156,175,194]),
]

def line(folder, track, count, reverse):
    text = (folder/'DATA'/'ASCII'/'TRACKS'/(track+'.DAT')).read_text('latin1')
    lines = text.split(':TRACK_TOOL_RACING_LINE_POINTS_START',1)[1].splitlines()
    points = [row for row in lines if row.strip() and not row.startswith('//')]
    result = []
    for i in range(count):
        x, y, z = map(float, points[i*6].split())
        if not math.isfinite(x+z):
            raise ValueError(track)
        result.append(f'{x} {z}')
    if reverse:
        result[1:] = result[:0:-1]
    return result

def main(folder):
    header = (src/'pacific141.h').read_text()
    payload, expected = [], []
    for track, n, rev, route, speeds in routes:
        zones = re.findall(r'\{'+route+r',(-?\d+),(\d+),(\d+),(\d+),',header)
        runs = []
        for zone, entry in zip(zones, speeds, strict=True):
            start, target, end, limit = map(int, zone)
            side = 0
            for hz in (30,60,120):
                for accel in (0,3.5,5):
                    for extra in (0,15):
                        for stop in (target,target+15,end-8):
                            contacts = '4' * (stop-start)
                            runs.append(f'{start} {stop} {entry+extra} {hz} {accel} {side} {contacts}')
                            expected.append((route,target,limit))
        payload.append(f'{track} {n} {int(rev)} {len(runs)}')
        payload.extend(line(folder,track,n,rev))
        payload.extend(runs)
    with tempfile.TemporaryDirectory() as work:
        exe = Path(work)/'sim143.exe'
        subprocess.run([sys.executable,'-m','ziglang','cc','-target','x86-windows-gnu',
                        '-O2','-mstackrealign',src/'sim142.c','-o',exe],check=True)
        result = subprocess.run([exe],input='\n'.join(payload)+'\n',text=True,
                                capture_output=True,check=True)
    for (route,target,limit), value in zip(expected,result.stdout.split(),strict=True):
        if not 0 < float(value) <= limit + 7:
            raise ValueError((route,target,limit,value))
    print(f'OK {len(expected)} controlli di velocità a quattro ruote a terra')

if __name__ == '__main__':
    main(Path(sys.argv[1]))

