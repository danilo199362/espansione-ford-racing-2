"""Offline regression check. Run with the path to the updated Italian PC 2004 installation. Does not launch FR2."""
from pathlib import Path
import sys,hashlib,struct,pefile,re
root=Path(sys.argv[1])
src=Path(__file__).resolve().with_name('Collection311.c')
exe=root/'fr2.exe'
assert hashlib.sha256(exe.read_bytes()).hexdigest().upper()=='DE0E88A1BDA9DF8AEBD1EA1D27CE7BAE500645AEA9722E96B385324812E49768'
b=pefile.PE(str(exe)).get_memory_mapped_image()
sites={}
for a,v,n,op in re.findall(r'\{(0x\w+),(0x\w+),(\w+)(?:,(0x\w+))?\}',src.read_text()):
 a=int(a,16); v=int(v,16); op=int(op or "e8",16)
 raw=struct.unpack_from('<I',b,a+1-0x400000)[0];real=raw if op!=0xe8 else (a+5+raw)&0xffffffff
 assert op==b[a-0x400000] and real==v,(hex(a),hex(real),hex(v))
 sites[a]=(v,op,n)
print(len(sites),'FR2 call sites verified')
cfile=root/'plugins/FR2Collection311.asi'
q=pefile.PE(str(cfile));blob=q.get_memory_mapped_image();base=q.OPTIONAL_HEADER.ImageBase
def le(a):return struct.pack("<I",a)
hooks={}
for a,(v,op,n) in sites.items():
 pos=blob.index(le(a)+le(v))
 hooks[a]=struct.unpack_from('<I',blob,pos+8)[0]
print('actual ASI hooks',len(hooks),'exports',[s.name for s in q.DIRECTORY_ENTRY_EXPORT.symbols])

import unicorn as uni
from unicorn.x86_const import *
e=uni.Uc(uni.UC_ARCH_X86,uni.UC_MODE_32)
e.mem_map(0x400000,0x600000)
e.mem_write(0x400000,b)
e.mem_map(base,(len(blob)+4095)&~4095)
e.mem_write(base,blob)
for site,new in hooks.items():
 if b[site-0x400000]==0xe8:e.mem_write(site+1,le(new-site-5))
def put(a,x):e.mem_write(a,le(x))
def read(a):return struct.unpack("<I",e.mem_read(a,4))[0]

lang=(root/'LANGUAGE/tlate_it.dat').read_text(encoding="utf-16").splitlines()
label=next(x.split(' ',1)[1] for x in lang if x.startswith('TXT_INRACE_ELIMINATED '))
names=re.findall(r'L"([^"]+)"',src.with_name('models.inc').read_text())
car=0x800000
def wide(a,s):e.mem_write(a,(s+'\0').encode("utf-16le"))
def string(a):return bytes(e.mem_read(a,160)).decode('utf-16le',errors='ignore').split('\0')[0]
put(0x785990+0x112*4,0x810000);wide(0x810000,label)
put(0x785990+0x80*4,0x811000);wide(0x811000,'GRAN TORINO')
put(car+0x174,car+0x500);put(car+0x38,0x80)
print('catalog:',len(names))
for i,name in enumerate(names+["GRAN TORINO"]):
 e.mem_write(car+0x558, (('X%02d'%i if i<24 else 'G_TORINO')+'\0').encode())
 for start,end in [(0x4afa47,0x4afa69),(0x4afb41,0x4afb63),(0x4b2383,0x4b23a5)]:
    e.reg_write(UC_X86_REG_EDX,car)
    e.reg_write(UC_X86_REG_ESP,0x9fe000)
    e.reg_write(UC_X86_REG_EBP,0x9ff000)
    e.emu_start(start,end,count=900)
    sp=e.reg_read(UC_X86_REG_ESP)
    fmt,first,second=[string(read(sp+x)) for x in (8,12,16)]
    assert fmt=='%s %s' and first==label and second==name,(hex(start),fmt,first,second)
    if i==19:print(hex(start),fmt%(first,second))
 for start in (0x4b2330,0x4af3a1):
    e.reg_write(UC_X86_REG_EDX,car);e.reg_write(UC_X86_REG_ESP,0x9fe000)
    e.emu_start(start,0x4b2338 if start==0x4b2330 else 0x4af3af,count=500)
    assert string(e.reg_read(UC_X86_REG_EAX))==name
print("OK: 24 imports and native fallback, both eliminations, Duel x2 and Catch")

e.hook_add(uni.UC_HOOK_MEM_INVALID, lambda em,kind,a,size,v,u: print(hex(em.reg_read(UC_X86_REG_EIP)),hex(a),kind))
e.mem_map(0x10000,0x1000)
e.mem_write(0x10008,bytes.fromhex("ffff00000092cf00"))
e.reg_write(UC_X86_REG_GDTR,(0,0x10000,0x17,0))
for sreg in (UC_X86_REG_DS,UC_X86_REG_SS,UC_X86_REG_ES):e.reg_write(sreg,8)
for ptr,start,stop in [(0x7851f4,0x4af809,0x4af849),(0x7853f0,0x4b270f,0x4b2755)]:
 put(ptr,0x820000);put(0x820004,0x821000);put(0x821134,car)
 for j,name in enumerate(names+["GRAN TORINO"]):
    e.mem_write(car+0x558, (('.\\X%02d'%j if j<24 else 'G_TORINO')+'\0').encode())
    e.reg_write(UC_X86_REG_ESP,0x9fe000)
    e.reg_write(UC_X86_REG_EBP,0x9ff000)
    e.emu_start(start,stop,count=50000)
    value=string(e.reg_read(UC_X86_REG_EAX))
    assert e.reg_read(UC_X86_REG_EIP)==stop and value==(name[5:] if j==17 else name),(hex(start),hex(e.reg_read(UC_X86_REG_EIP)),name,value)
    if j in [17,19,24]:print(hex(start),value)
 put(ptr,0)
print("HUD OK")
def select(data,distance,bias):
    desc=0x8a0000
    e.mem_write(desc+0x11,b'\x05\x05')
    put(desc+0x4c,desc+256)
    e.mem_write(desc+256,data)
    put(0x52bb00,bias)
    put(0x52bafc,bias)
    put(0x52baf4,0)
    sp=0x9fe000
    put(sp,0x401000)
    e.mem_write(sp+4,struct.pack('<f',distance))
    e.reg_write(UC_X86_REG_EAX,desc)
    e.reg_write(UC_X86_REG_ESP,sp)
    e.emu_start(0x42f320,0x401000,count=150)
    assert e.reg_read(UC_X86_REG_EIP)==0x401000
    return e.reg_read(UC_X86_REG_EAX)
records={r.split(';')[0]:r.split(';')[-1] for r in src.with_name('manifest.txt').read_text(encoding="utf-8-sig").splitlines()}
for i in range(24):
    key=r'3DDATA\CARS\X%02d\3DOBJDB.BIN'%i
    data=(root/key).read_bytes()
    marker=struct.pack('<fff',380,380,380)
    assert data.count(marker)==1,key
    o=data.index(marker)-8
    assert struct.unpack_from('<I',data,o-4)[0]==5
    near=struct.unpack_from('<f',data,o+4)[0]
    assert near in (10,15)
    # Require exactly the original bank apart from the two upper bounds.
    old,=[alt for mid in (35,45,50) for far in (65,70)
          if hashlib.sha256(alt:=data[:o+8]+struct.pack('<ff',mid,far)+data[o+16:]).hexdigest().upper()==records[key]]
    for bias in (0,1):
        for d in (1,10,11,15,16,35,45,49,50,51,65,66,70,71,100,379,380,381):
            got=select(data[o:o+20],d,bias)
            assert got==(4 if d>380 else bias+int(d>near)),(i,d,bias,got)
    if i==19:
        print("Sierra RS500 at 49 and 66 m, before/after:",[[select(a[o:o+20],d,0) for d in (49,66)] for a in (old,data)])
print("24 detail tables, native LOD selection with and without bias, 864 cases OK")
