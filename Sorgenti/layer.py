"""Build only additions to the 25.1 host, including model and track hooks."""
from pathlib import Path
import tempfile,sys,os,re,struct
root=Path(__file__).resolve().parent
src=Path(os.environ.get('FR2_PATCH251_SRC',root/'Patch251')).resolve()
if not (src/"host251.h").exists():
    raise RuntimeError("Indica la cartella Sorgenti della patch 25.1 in FR2_PATCH251_SRC")
sys.path.insert(0,str(root));sys.path.append(str(src))
import core251
from layout84 import HOOKS12,NAV99,layout
from menu83 import text_operands,garage_refs
def baseline():
    _,seed,parts,baseRefs=core251.templates()
    addon=bytearray(0x78000)
    addon[:len(seed)]=seed
    for name in ('Expansion.txt','FR2004.txt','calls.map'):
        for line in (root/name).read_text().splitlines():
            a,v=line.split();i=int(a,16)
            if name=='calls.map':baseRefs.append((i,int(v,16)));continue
            val=bytes.fromhex(v)
            if name=='Expansion.txt':
                assert i+len(val)<=0x9000 or 0x71000<=i and i+len(val)<=len(addon)
                addon[i:i+len(val)]=val
            else:parts.append((i,val))
    refs=list(dict(baseRefs).items())
    assert len(refs)==225 and addon[0xe00:0xe1c]==b'FR2Mod\\FR2X82.dll'.ljust(28,b'\0')
    return addon,parts,refs

def flatten(parts):
    return {i+j:b for i,val in parts for j,b in enumerate(val)}
def ranges(diff):
    blocks=[]
    for i in sorted(diff):
        if not blocks or blocks[-1][0]+len(blocks[-1][1])!=i or len(blocks[-1][1])>=512:
            blocks.append((i,bytearray()))
        blocks[-1][1].append(diff[i])
    return blocks
def patches():
    with tempfile.TemporaryDirectory() as work:
        shared,original,ref0,abs0,ext0=core251.builddata(Path(work))
    extra,parts,refs=baseline()
    garage_refs(extra,refs,parts)
    pointers=layout(extra,parts)
    refs.extend([(0x9bc57,0x77aa0),(0xbbd42,0x77da0)])
    refs.extend((site+1,0x77ce0) for site in NAV99)
    refs.extend((site+1,dest) for site,(dest,_) in HOOKS12.items())
    # Additional sound banks, the three table pointers are queued at registration.
    parts.append((0xcfe88,struct.pack('<I',226)))
    word=lambda i:struct.unpack_from('<I',extra,i)[0]
    absolute=[i for i in range(len(extra)-3) if 0x7b0000<=(addr:=word(i))<0x7bb000 or 0x821000<=addr<0x827000]
    external=[m.end() for m in re.finditer(rb'[\xe8\xe9]|\x0f[\x80-\x8f]',extra)
              if 0x401000<=0x7b0004+m.end()+struct.unpack_from('<i',extra,m.end())[0]<0x4f1000]
    ids=list(text_operands(extra))
    assert len(absolute)==1197 and len(external)==509 and len(ids)==9,(len(absolute),len(external),len(ids))
    # Compare fully relocated operands, so even unchanged high bytes of a
    # relative address are correct for every load address.
    baseFix={**dict.fromkeys(abs0,1),**dict.fromkeys(ext0,2)}
    fix={**dict.fromkeys(absolute,1),**dict.fromkeys(external,2),**dict.fromkeys(ids,3)}
    changed={i for i in baseFix.keys()|fix.keys() if baseFix.get(i)!=fix.get(i) or shared[i:i+4]!=extra[i:i+4]}
    diff={i:b for i,b in enumerate(extra) if b!=shared[i]}
    for i in changed:
        for j in range(i,i+4):diff[j]=extra[j]
    # The patch's private callbacks stay resident. The expansion registers
    # its own dispatch routes for extended menus and driver slots.
    diff={k:v for k,v in diff.items() if not 0x4c00<=k<0x4da0}
    assert not any(0x77580<=k<0x77700 for k in diff)
    baseGame,game=flatten(original),flatten(parts)
    assert baseGame.keys()<=game.keys() and dict(ref0).keys()<=dict(refs).keys()
    hooks=[(i,t) for i,t in refs if dict(ref0).get(i)!=t]
    dynamic={j for i,_ in refs+pointers for j in range(i,i+4)}
    edits={i:b for i,b in game.items() if b!=baseGame.get(i) and i not in dynamic}
    assert not any(0x384dc<=i<0x384e1 or 0x3851d<=i<0x38522 for i in edits)
    assert all(0x1000<=i<0x136000 for i in edits)
    relocs=sorted((i,fix[i]) for i in changed if i in fix)
    blocks=ranges(diff)
    segments=ranges(edits)
    assert len(segments)+len(hooks)+len(pointers)+3<2048
    for addr in [0x1000000,0x2460000,0x37000000,0x69300000]:
        delta=addr-0x7b0000
        def relocate(buf,table):
            for i,kind in table:
                v=struct.unpack_from('<I',buf,i)[0]+(delta if kind==1 else -delta if kind==2 else delta//4)
                struct.pack_into('<I',buf,i,v&0xffffffff)
        merged=shared.copy();relocate(merged,baseFix.items())
        for i,v in blocks:merged[i:i+len(v)]=v
        relocate(merged,relocs)
        expected=extra.copy();relocate(expected,fix.items())
        assert merged[:0x4c00]==expected[:0x4c00] and merged[0x4da0:]==expected[0x4da0:]
        from checkRelay290 import check_start
        check_start(merged, addr, dict(refs))
        def targets(refs,ptr):
            return flatten([(i,struct.pack('<I',(addr+t-i-0x400004)&0xffffffff)) for i,t in refs]+[(i,struct.pack('<I',addr+t)) for i,t in ptr])
        assert baseGame|targets(ref0,[])|flatten(segments)|targets(hooks,pointers)==game|targets(refs,pointers)
    print("OK 25.1 composition at four addresses, extension-only edits",len(segments),"hooks",len(hooks))
    return blocks,segments,relocs,hooks,pointers
def generate(d):
    blocks,segments,relocs,hooks,pointers=patches()
    with (d/'layer.h').open('w') as f:
        for name,rows in [('blocks',blocks),('gameEdits251',segments)]:
            f.write('static const struct {DWORD pos,n;const BYTE *p;} '+name+'[]={\n')
            for i,v in rows:f.write('{%d,%d,(const BYTE[]){%s}},\n'%(i,len(v),','.join(map(str,v))))
            f.write('};\n')
        for name,rows in [('adjust',relocs),('routes',hooks),('pointers',pointers)]:
            f.write('static const struct {DWORD pos,target;} '+name+'[]={\n')
            for row in rows:f.write('{%d,%d},\n'%row)
            f.write('};\n')
if __name__=="__main__":patches()


