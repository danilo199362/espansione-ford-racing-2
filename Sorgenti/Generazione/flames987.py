"""Generate animated backfire meshes from the player's own car banks.
The EXHAUST locators used for smoke are separate and remain unchanged.
"""
import struct
import lights31 as mesh
from wheels28 import raw,pack
from wheels19 import tex

def u(b,o):
    return struct.unpack_from('<I',b,o)[0]

def names22(d,keys):
    b=(d/'bininfo.bin').read_bytes()
    pos=4
    groups=[]
    for _ in range(10):
        count=u(b,pos)
        groups.append([b[q:b.index(b'\0',q)] for q in struct.unpack_from('<%dI'%count,b,pos+4)])
        pos+=4*(1+count)
    assert pos==u(b,8) and groups[1]==[k.encode() for k in mesh.sub(d)]
    groups[1].extend(k.encode() for k in keys)
    start=4+4*sum(len(g)+1 for g in groups)
    head=bytearray(4)
    data=bytearray()
    for g in groups:
        head+=struct.pack('<I',len(g))
        for name in g:
            head+=struct.pack('<I',start+len(data))
            data+=name+b'\0'
    assert len(head)==start
    struct.pack_into('<I',head,0,start+len(data))
    text=(d/'3dmodels.txt').read_bytes()
    last=b'\t"'+groups[1][-len(keys)-1]+b'"\n'
    assert text.count(last)==1
    text=text.replace(last,last+b''.join(b'\t"'+k.encode()+b'"\n' for k in keys))
    return head+data,text

def texture22(d,p):
    bank=raw(d/'textures.dxt')
    first,n,third=struct.unpack_from('<3I',bank)
    start=12+1024*(first+third)+64*n
    slot,size=struct.unpack_from('<II',bank,start)
    assert slot==len(tex(d))==21
    art=raw(p/'textures.dxt')
    label=b'FLAME_ANIM\0'
    i=art.index(label)
    assert u(art,i-8)==0x1680 and u(art,i-4)==len(label)
    assert tex(p)[1][:5]==(label[:-1],1,0,64,64)
    bank.extend(art[i-8:i+len(label)+28+2048])
    struct.pack_into('<II',bank,start,slot+1,size+len(label))
    return slot,pack(bank)

def mount22(d,p,out,base,objects,header):
    # Append independent nodes for the two detailed bodies. Preserve every
    # existing slot, sub-object ID, paint index and wheel hierarchy.
    db=bytearray(mesh.db(d))
    source=mesh.db(p)
    anchor=next(mesh.tree(p))[0]
    trees=list(mesh.tree(d))
    keys=mesh.sub(p)[:8]
    assert keys==[side+'_EXHAUST_'+str(n) for side in ('RIGHT','LEFT') for n in (4,3,2,1)]
    label=len(mesh.sub(d))
    out[base/'bininfo.bin'],out[base/'3dmodels.txt']=names22(d,keys)
    slot,out[base/'textures.dxt']=texture22(d,p)
    start=trees[0][0]
    for off in (36,start-84):
        assert struct.unpack_from('<II',db,off)==(66,61)
        struct.pack_into('<II',db,off,82,77)
    target={}
    entries=anchor+8+8*u(source,anchor)
    for a,end,ids in reversed(trees[:2]):
        n=u(db,a)
        cur=a+4+8*n
        assert n==u(db,cur)==9
        pairs=bytearray()
        children=bytearray()
        for j,key in enumerate(keys):
            idx=len(objects)
            off=entries+40*j
            node=bytearray(source[off:off+40])
            assert u(node,0)==2+j and u(node,4)==1 and not any(node[32:])
            struct.pack_into('<I',node,0,idx)
            children+=node
            pairs+=struct.pack('<II',label+j,n+j)
            objects.append([[],[]])
            header.extend(bytes(76))
            target[idx]=key
        db[a:end]=struct.pack('<I',n+8)+db[a+4:cur]+pairs+struct.pack('<I',n+8)+db[cur+4:end]+children
    struct.pack_into('<I',header,0,len(objects))
    out[base/'3dobjdb.bin']=db
    return slot,target

def frames(folder):
    return [{k:v for k,v in ids.items() if '_EXHAUST_' in k}
            for a,b,ids in mesh.tree(folder)]

def convert(i,root):
    base,p=mesh.pair(i)
    d=root/base
    src,dst=frames(p),frames(d)
    if not any(src) and not any(dst):
        return {}
    header,objects=mesh.load(d,76)
    out={}
    if any(src):
        assert i in (17,22)
        _,models=mesh.load(p,88)
        if i==22:
            assert not any(dst)
            slot,target=mount22(d,p,out,base,objects,header)
        else:
            assert all(dst[j].keys()==src[j].keys() for j in (0,1))
            slot=2
            assert tex(d)[slot][-1]==tex(p)[slot][-1]
            target={idx:k for ids in dst for k,(idx,pos) in ids.items()}
        for idx,key in target.items():
            source_id,where=src[0][key]
            if i==17:
                assert all(ids[key][1]==where for ids in dst[:2])
            obj=[[],[]]
            for part,items in enumerate(models[source_id]):
                for c,v,t in items:
                    c=bytearray(c)
                    assert part==1 and u(c,0)&0xfff==5
                    c[1]&=15
                    struct.pack_into('<H',c,2,slot)
                    obj[part].append((c,v,t))
            assert obj[1]
            objects[idx]=obj
            mesh.bounds(header,idx,obj)
    else:
        # The Escort, GT70 and Falcon donors have unrelated fire meshes.
        # Leave their transform records intact, but submit no triangles.
        assert i in (18,20,21)
        for group in dst:
            for idx,_ in group.values():
                assert not objects[idx][0] and objects[idx][1]
                objects[idx]=[[],[]]
    out[base/'3dobjs.xbx'],out[base/'3dobjsp.xbx']=mesh.save(header,objects)
    return out

