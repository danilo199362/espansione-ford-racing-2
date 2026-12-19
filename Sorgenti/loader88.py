"""FR2 2004 engine loader test. Emulate the stock roster and SPC parser,
substituting disk I/O, heap allocation and DirectSound submission."""
from pathlib import Path
import sys,struct,hashlib,pefile,re
from unicorn import Uc,UC_ARCH_X86,UC_MODE_32,UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_EAX as AX, UC_X86_REG_EDX as DX, UC_X86_REG_ECX as CX, UC_X86_REG_EBX as BX, UC_X86_REG_ESP as SP, UC_X86_REG_EIP as IP
def check(game):
 exe=(game/'fr2.exe').read_bytes()
 assert hashlib.sha256(exe).hexdigest().upper()=='DE0E88A1BDA9DF8AEBD1EA1D27CE7BAE500645AEA9722E96B385324812E49768'
 u=Uc(UC_ARCH_X86,UC_MODE_32)
 u.mem_map(0x400000,0x1000000)
 u.mem_write(0x400000,pefile.PE(data=exe).get_memory_mapped_image())
 def put(a,x):u.mem_write(a,struct.pack('<I',x))
 def get(a):return struct.unpack('<I',u.mem_read(a,4))[0]
 def string(a):return bytes(u.mem_read(a,96)).split(b'\0')[0].decode()
 assert get(0x46f9ea)==0x52f3d4 and get(0x4cfe88)==206
 assert get(0x4d0083)==get(0x4d0873)==0x52f454
 table=0x800000
 u.mem_write(table,bytes(u.mem_read(0x52f3d4,128)))
 extra=re.findall(r'banks88\[(\d+)\]="(sounds[^"]+)"',Path(__file__).with_name('mod.c').read_text())
 assert len(extra)==4
 for n,name in extra:
  addr=table+256+64*int(n)
  u.mem_write(addr,name.replace('\\\\','\\').encode()+b'\0')
  put(table+4*int(n),addr)
 put(0x46f9ea,table)
 put(0x52c5d0,0x820000);put(0x820070,0x821000);put(0x821008,0x822000)
 pool=0x840000
 put(0x52bc88,pool);put(0x52bc90,1);put(0x757c00,0x3fb24489)
 got=[];files=[];blob=None;pos=0;free=0
 def hook(uc,addr,size,user):
  nonlocal blob,pos,free
  a,b,c,d=map(u.reg_read,(AX,BX,CX,DX))
  if addr==0x4e1818: # Watcom sscanf needs its own TLS
   fields=[get(u.reg_read(SP)+4*j) for j in range(1,7)]
   assert string(fields[1])=='%[^:]:%d:%d:%d'
   name,*values=string(fields[0]).split(':')
   u.mem_write(fields[2],name.encode()+b'\0')
   for p,v in zip(fields[3:],values):put(p,int(v))
   u.reg_write(AX,4)
  elif addr==0x40dc00:
   name=string(a)
   files.append(name)
   blob=(game/name).read_bytes();pos=0;u.reg_write(AX,1)
  elif addr==0x40de30:
   u.mem_write(a,blob[pos:pos+b*d]);pos+=b*d;u.reg_write(AX,b)
  elif addr==0x40deb0:pos=0
  elif addr==0x40d480:
   u.reg_write(AX,free);free+=(a+15)&~15
  elif addr==0x4555f0:
   dst=get(0x757c14)
   assert (dst-pool)%84==0 and get(dst+12)==5
   assert get(a)==0x61746164 and get(a+4)>0
   got.append((dst-pool)//84)
  elif addr not in (0x40dd30,0x40d540):return
  sp=u.reg_read(SP);u.reg_write(IP,get(sp));u.reg_write(SP,sp+4)
 for p in (0x4e1818,0x40dc00,0x40de30,0x40deb0,0x40d480,0x4555f0,0x40dd30,0x40d540):u.hook_add(UC_HOOK_CODE,hook,begin=p,end=p)
 for ids in [[0,1,2,3,4,5,6,7],[26,27,28,29,26,2,7,28],[7,7,26,27],[0,29,28,29]]:
  got.clear();files.clear();free=0x900000
  for i,num in enumerate(ids):
   node=0x822000+i*0x400
   put(node+12,node+0x400 if i+1<len(ids) else 0)
   put(node+16,node+32);put(node+32+0x180,node+0x210);put(node+0x250,num)
  put(0x8ff000,0x401000);u.reg_write(SP,0x8ff000)
  u.emu_start(0x46f990,0x401000,count=400000)
  assert u.reg_read(IP)==0x401000,hex(u.reg_read(IP))
  expected=[(k*5 if k<8 else 206+(k-26)*5)+j for k in dict.fromkeys(ids) for j in range(5)]
  assert got==expected and max(got)<226,(got,expected)
  assert all(get(pool+84*k+0x24) in (22050,44100) for k in got)
  print('OK native SPC',ids,len(got),'samples')
if __name__=='__main__':check(Path(sys.argv[1]))
