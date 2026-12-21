"""Convert the Model A and Classic front covers to FR2's lit lens material."""
import struct
from pathlib import Path
import lights31 as mesh
from wheels19 import tex

MODELS=(1,2,3,4,5,9,11,12)

def convert(i,base=Path('.')):
    if i not in MODELS:
        return {}
    rel,donor=mesh.pair(i)
    folder=base/rel
    header,objects=mesh.load(folder,76)
    _,parts=mesh.load(donor,88)
    src=tex(donor)
    dst=tex(folder)
    lights=mesh.lights(donor)
    def remap(ctrl):
        c=bytearray(ctrl)
        if c[:2]!=b'\x04\xf0' or c[16:20]!=b'\xff'*4:
            raise ValueError('Unexpected lit lens material in '+str(donor))
        c[1]&=15
        atlas=src[struct.unpack_from('<H',c,2)[0]]
        mat=next(j for j,t in enumerate(dst) if t[1:]==atlas[1:])
        struct.pack_into('<H',c,2,mat)
        return c
    db=mesh.db(folder)
    for level,(start,_,_) in enumerate(mesh.tree(folder)):
        root=struct.unpack_from('<I',db,start-32)[0]
        body=objects[root][0]
        # lights31 attaches the OFF mesh to FR2's body. FR2 has no native
        # switch for front covers. Match its fixed lens and separate flare.
        lamp=lights[level] if level<2 else lights[0]
        off,offset=lamp['HEADLIGHTS_OFF']
        on,position=lamp['HEADLIGHTS_ON']
        (oc,ov,ot),=parts[off][0]
        (lc,lv,lt),=parts[on][0]
        if ov!=lv or ot!=lt or max(abs(a-b) for a,b in zip(offset,position))>1.e-5:
            raise ValueError('Headlight states do not share the same lens')
        n=struct.unpack_from('<H',oc,4)[0]
        slot,=[j for j,(c,v,t) in enumerate(body) if t==ot and v[n*12:]==ov[n*12:] and
               c[0]==8 and c[4:]==oc[4:] and len(v)==len(ov)]
        c,v,t=body[slot]
        if level==2 and i!=5:
            # FR3 already baked the lit glass into these seven distant shells.
            # Do not overlay a second, high-detail cover at a different depth.
            a=list(mesh.tree(donor))[2][0]
            key=struct.unpack_from('<I',mesh.db(donor),a-32)[0]
            (lit,vertices,strips),=[b for b in parts[key][0] if b[0][0]==4]
            native,=[j for j,(_,verts,tris) in enumerate(body) if verts==vertices and tris==strips]
            body[native]=(remap(lit),vertices,strips)
            del body[slot]
            mesh.bounds(header,root,objects[root])
        else:
            body[slot]=(remap(lc),v,t)
    model,vertices=mesh.save(header,objects)
    return {str(rel/'3dobjs.xbx'): model, str(rel/'3dobjsp.xbx'): vertices}
