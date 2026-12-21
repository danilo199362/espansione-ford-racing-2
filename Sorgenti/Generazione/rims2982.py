"""Convert wheels from local FR3 data without changing FR2 physics or animation nodes."""
from pathlib import Path
import struct
import lights31 as mesh
from trim297 import translate
from wheels28 import raw,pack
from wheels19 import tex

# FR2's Mercury and Forty-Nine material tables lack these FR3 atlas sizes.
# Append dedicated DXT1 records. Existing colour and body indices stay fixed.
EXTRA={1:(0,),9:(6,10)}
def extra_textures(i,folder,rel,source,out):
    for name in ['textures.dxt']+['paint'+ch+'.dxt' for ch in 'DCBA']:
        b=raw(folder/name)
        a,k,c=struct.unpack_from('<3I',b)
        pos=12+1024*(a+c)+64*k
        count,chars=struct.unpack_from('<2I',b,pos)
        start=pos+8
        assert count==(4 if i==1 else 17)
        n=struct.unpack_from('<I',b,start+4)[0]
        template=start+8+n
        variant=0 if name=='textures.dxt' else 'DCBA'.index(name[5])
        for slot in EXTRA[i]:
            _,kind,levels,w,h,pixels=source[slot+variant]
            if (kind,levels,len(pixels))!=(1,0,w*h//2):
                raise ValueError('Unexpected wheel texture in '+name)
            label=('X%02d_RIM_%d'%(i,w)).encode()+b'\0'
            header=b[template:template+28]
            struct.pack_into('<II',header,12,w,h)
            # Single skin per paint file, same flags as a single FR2 paint.
            b.extend(struct.pack('<II',0x1080,len(label))+label+header+pixels)
            chars+=len(label)
            count+=1
        struct.pack_into('<II',b,pos,count,chars)
        out[str(rel/name)]=pack(b)

def wheel_nodes(folder):
    """Report each node relative to its own hub, independent of sibling order."""
    data=mesh.db(folder)
    names=mesh.sub(folder)
    def u(o):return struct.unpack_from('<I',data,o)[0]
    def walk(o,hub=None,origin=(0.,0.,0.)):
        n=u(o)
        count=u(o+4+8*n)
        cur=o+8+8*n
        for j in range(count):
            key=names[u(o+4+8*j)] if j<n else ''
            active=hub
            loc=struct.unpack_from('<3f',data,cur+8)
            offset=tuple(a+b for a,b in zip(origin,loc))
            if key.startswith('HUB_'):
                active=key[4:]
                offset=(0.,0.,0.)
            if active and (key.startswith('HUB_') or key.startswith('WHEEL_')):
                kind='hub' if key.startswith('HUB_') else 'wheel' if key.startswith(('WHEEL_FRONT_','WHEEL_BACK_')) else key
                if any(struct.unpack_from('<3f',data,cur+20)) and key!='WHEEL_MOVING':
                    raise ValueError('Unexpected wheel rotation in '+str(folder))
                group=found.setdefault(active,{})
                if kind in group:raise ValueError('Duplicate wheel part '+key)
                group[kind]=u(cur),offset
            cur=walk(cur+32,active,offset)
        return cur
    result=[]
    for start,end,_ in mesh.tree(folder):
        found={}
        assert walk(start)==end and len(found)==4
        result.append(found)
    # The Puma and Mustang GT-R far meshes attach directly to the body.
    if len(result)==2 and folder.name.upper() in ('PUMA_AL','MUSTGTR'):
        start=end+32
        assert u(start)==u(start+36)==4
        far={}
        for j in range(4):
            assert names[u(start+4+j*8)].startswith('WHEEL_MOVING')
            cur=start+40+j*40
            x,y,z=struct.unpack_from('<3f',data,cur+8)
            assert not any(struct.unpack_from('<3f',data,cur+20))
            side=('FRONT' if z>0 else 'BACK')+('_RIGHT' if x>0 else '_LEFT')
            far[side]={'WHEEL_MOVING':(u(cur),(0.,0.,0.))}
        assert len(far)==4
        result.append(far)
    return result

def convert(i,base=Path('.')):
    rel,donor=mesh.pair(i)
    folder=base/rel
    header,objects=mesh.load(folder,76)
    _,parts=mesh.load(donor,88)
    original=wheel_nodes(donor)
    target=wheel_nodes(folder)
    assert len(target)==3 and len(original)==(2 if i in (7,23) else 3)
    source=tex(donor)
    dest=tex(folder)
    out={}
    if i in EXTRA:extra_textures(i,folder,rel,source,out)
    def material(index):
        if index==65535:return index
        if index in EXTRA.get(i,()):return len(dest)+EXTRA[i].index(index)
        return next(n for n,entry in enumerate(dest) if entry[1:]==source[index][1:])
    seen=set()
    def assign(node,items):
        idx,where=node
        if not idx or idx in seen:raise ValueError('Invalid FR2 wheel slot')
        seen.add(idx)
        obj=[[],[]]
        for part,local in items:
            delta=tuple(a-b for a,b in zip(local,where))
            for k,group in enumerate(parts[part]):
                for batch in group:
                    c,v,t=translate(batch,delta)
                    c[1]&=15
                    struct.pack_into('<H',c,2,material(struct.unpack_from('<H',c,2)[0]))
                    obj[k].append((c,v,t))
        objects[idx]=obj
        # An empty transform still has children. Retain its parent bounds.
        if any(obj):mesh.bounds(header,idx,obj)
    for lod,wheels in enumerate(target):
        # Mondeo and Mustang '05 bake the last set into a single body.
        # Use the last separate FR3 wheels to retain independent steering.
        for side,dst in wheels.items():
            src=original[min(lod,len(original)-1)][side]
            rim=src.get('WHEEL_STATIC') or src.get('WHEEL_MOVING')
            assert rim and rim[0] and any(parts[rim[0]])
            extra=[]
            for kind in ('hub','wheel'):
                piece=src.get(kind)
                items=[piece] if piece and piece[0] else []
                if dst[kind][0] and (kind=='hub' or 'WHEEL_STATIC' in dst):
                    assign(dst[kind],items)
                else:
                    extra.extend(items)
            # Keep FR3 spokes and UVs at speed, never switch to a generic blur.
            if 'WHEEL_STATIC' in dst:
                for key in ('WHEEL_STATIC','WHEEL_MOVING'):
                    assign(dst[key],extra+[rim])
            else:
                assign(dst['wheel'],extra+[rim])
    model,vertices=mesh.save(header,objects)
    out[str(rel/'3dobjs.xbx')]=model
    out[str(rel/'3dobjsp.xbx')]=vertices
    return out

