"""Build route-specific FR2 contact tables from the local stock FR3 game."""
import re, struct

def rows(path, key):
    clean = [s.split('//')[0].strip() for s in path.read_text('latin1').splitlines()]
    result = {}
    row = None
    for s in clean:
        if not s.startswith(':'):
            continue
        parts = s[1:].split(None, 1)
        if len(parts) != 2:
            continue
        name, value = parts
        if name == key:
            tag = value.strip('"')
            assert tag not in result
            row = result[tag] = {}
        elif row is not None:
            row[name] = value
    return result

# Use valid FR2 effect IDs, never lava or a new ID outside its fixed arrays.
# Contact identity is local to the track. Slot 17 is FR2's unmarked road.
def allocate(used, default):
    preference = {
        'DIRT':10, 'SNOW':9, 'SNOW_DRIVEABLE':10, 'TARMAC':1,
        'GRASS':4, 'GRASS_SHORT':2, 'GRASS_LONG':4, 'GRASS_GRIPPY':2,
        'STREAM':11, 'STREAM_FAST':11, 'SAND_WET':15, 'SAND':14,
        'SEA_SHORE':9, 'SEA_BED':3, 'CONCRETE':1, 'WOOD':18,
        'GRAVEL':5, 'LEAVES':3, 'KERB':6, 'PAVING':12, 'STONE':16
    }
    slots = {17: default}
    free = [1,2,3,4,5,6,9,10,11,12,13,14,15,16,18]
    pending = []
    # Off-road materials with an explicit name keep their dust effect.
    for name in sorted(used, key=lambda x:(x.count('_')==0, x)):
        if name == default and name.startswith('TARMAC'):
            continue
        kind = re.sub('_(ALASKA|ENGLAND|JAPAN|OVAL|PACIFIC)$','', name)
        slot = preference.get(kind)
        if slot in free:
            slots[slot] = name
            free.remove(slot)
        else:
            pending.append(name)
    for name in pending:
        slot = next(i for i in [16,12,13,1,2,3,4,5,6,9,10,14,15,18,11] if i in free)
        slots[slot] = name
        free.remove(slot)
    assert set(slots.values()) == used | {default}
    return slots

def build(game):
    ascii_dir = game/'DATA/ASCII'
    profiles = rows(ascii_dir/'SURFACE.DAT','TYPE')
    routes = rows(ascii_dir/'TRACKS.DAT','TRACK')
    assert len(profiles)==43 and len(routes)==26
    names = sorted(profiles,key=lambda n:-len(n))
    out = bytearray(b'FR2T284\0')
    for tag, route in sorted(routes.items()):
        default = route['DEFAULT_TRACK_SURFACE']
        folder = game/'3DDATA/TRACKS'
        cfg = (folder/'CONFIGS'/(tag+'.cfg')).read_text('latin1')
        wet = float(re.search(r'(?m)^\s*TRACK_WETNESS:\s*([\d.]+)',cfg)[1])
        textures = (folder/tag/'3dmodels.txt').read_text('latin1').split('Valid texture names:')[-1]
        labels = re.findall(r'"([^"]+)"',textures)
        assert labels and 0 <= wet <= 1
        used = {next((n for n in names if label.upper().startswith(n)),default) for label in labels}
        slots = allocate(used,default)
        out += struct.pack('<8s',tag.encode('ascii'))
        for i in range(19):
            if i not in slots:
                out += bytes(76)
                continue
            name = slots[i]
            p = profiles[name]
            assert len(name)<32
            # FR2 surface record. FR3 has no secondary irregularity curve.
            out += struct.pack('<32s4B10f',name.encode('ascii'), i,
                int(p['SURFACE_SCALE_BUMPS']),int(p['VALID_RACING_SURFACE']),0,
                float(p['DRAG']),float(p['FRICTION']),float(p['BUMP_AMPLITUDE']),
                float(p['BUMP_FREQUENCY']),0.,0.,float(p['SURFACE_AI_GRIP_MODIFIER']),
                float(p['SURFACE_SINK_FACTOR']),0.,
                1. if p['EFFECT_TYPE']=='STREAM' or name=='SAND_WET_PACIFIC' else wet)
    assert len(out)==8+26*(8+19*76)
    return bytes(out)
