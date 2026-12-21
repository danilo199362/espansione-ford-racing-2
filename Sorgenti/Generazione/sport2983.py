"""Headlamp conversion limited to imported Off-road and Performance vehicles."""
import struct
from pathlib import Path
import lights31 as mesh
from wheels19 import tex
from trim297 import translate

MODELS=(13,14,15,16,17,18,19,20,22,23)
BAKED=(13,14,15,18,19,23)

def convert(i,base=Path('.')):
    if i not in MODELS:return {}
    rel,p=mesh.pair(i)
    folder=base/rel
    header,objects=mesh.load(folder,76)
    _,parts=mesh.load(p,88)
    src,dst=tex(p),tex(folder)
    lights=mesh.lights(p)
    db=mesh.db(folder)
    def mapped(batch,pos):
        c,b,t=translate(batch,pos)
        c[1]&=15
        k=struct.unpack_from('<H',c,2)[0]
        if k!=65535:
            idx=next(j for j,item in enumerate(dst) if item[1:]==src[k][1:])
            struct.pack_into('<H',c,2,idx)
        return c,b,t
    for level,(start,_,_) in enumerate(mesh.tree(folder)):
        root=struct.unpack_from('<I',db,start-32)[0]
        body=objects[root]
        lamp=lights[min(level,len(lights)-1)]
        off,offset=lamp.get('HEADLIGHTS_OFF',lights[0]['HEADLIGHTS_OFF'])
        # Match only the OFF geometry added by lights31, including both
        # far GT70 covers. Never remove another part by material alone.
        for group,part in enumerate(parts[off]):
            for batch in part:
                oc,ov,ot=translate(batch,offset)
                slot,=[j for j,(c,b,t) in enumerate(body[group]) if
                       t==ot and b==ov and oc[4:]==c[4:] and oc[0]==c[0]]
                del body[group][slot]
        if level==2 and i in BAKED:
            # The far shell already has lit glass. Keep its own texture.
            if not any(c[0]==4 and min(z for x,y,z in mesh.xyz(b,c))>1 for c,b,t in body[0]):
                raise ValueError('Missing distant headlight '+p.name)
        else:
            # GT70 uses the complete raised assembly, not just its bright discs.
            source=lights[min(level,1)] if i!=20 else lamp
            on,pos=source['HEADLIGHTS_ON']
            for group,part in enumerate(parts[on]):
                for batch in part:
                    c,b,t=mapped(batch,pos)
                    if i==14 and level==0:
                        # Both lenses share topology and UVs. Only the medium
                        # vertices sit in the sockets, 445 mm further forward.
                        j,delta=lights[1]['HEADLIGHTS_ON']
                        _,fixed,tris=translate(parts[j][0][0],delta)
                        n=len(mesh.xyz(b,c))*12
                        if t!=tris or fixed[n:]!=b[n:]:raise ValueError('Escort lens mismatch')
                        b[:n]=fixed[:n]
                    if (i==16 and level>0) or (level==2 and i in (17,22)):
                        # Clear the simplified, opaque face at long distance.
                        for j,(x,y,z) in enumerate(mesh.xyz(b,c)):
                            dz=.003 if i==16 else .134 if i==17 else (.068 if y>.61 else .045)
                            struct.pack_into('<f',b,12*j+8,z+dz)
                    body[group].append((c,b,t))
        mesh.bounds(header,root,body)
    model,vertices=mesh.save(header,objects)
    return {str(rel/'3dobjs.xbx'):model,str(rel/'3dobjsp.xbx'):vertices}
