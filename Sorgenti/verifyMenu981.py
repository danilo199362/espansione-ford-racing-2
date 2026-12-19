"""Read the installed DXG blocks and compare the four body colours by model."""
from pathlib import Path
import zlib,struct,sys

def unpack(f):
 data=f.read_bytes()
 result=zlib.decompress(data[4:])
 if len(result)!=int.from_bytes(data[:4],"little"):
  raise ValueError(f)
 return result

def pixels(f):
 b=unpack(f);w,h,u,v=struct.unpack_from('<4I',b)
 def rgb(c):return (255*(c>>11)//31,255*((c>>5)&63)//63,255*(c&31)//31)
 ps=[]
 for p in range(36,len(b),16):
  al,a,d,ix=struct.unpack_from('<QHHI',b,p);a=rgb(a);d=rgb(d);pal=[a,d,tuple((2*x+y)//3 for x,y in zip(a,d)),tuple((x+2*y)//3 for x,y in zip(a,d))]
  for j in range(16):
   ps.append(pal[(ix>>(2*j))&3] if ((al>>(4*j))&15)>10 else (0,0,0))
 return ps
def colors(g,i,sub):
 ps=[pixels(g/sub/f'X{i:02}{k}.DXG') for k in 'DABC']
 mask=[p for p in zip(*ps) if max(sum(z) for z in p)-min(sum(z) for z in p)>90]
 def avg(seq):return tuple(round(sum(c)/len(c)) for c in zip(*seq))
 return [avg(seq) for seq in zip(*mask)]

def verify(path):
 g=path/'GRAPHICS/GAME'
 for i,expected in [(19,['white','black','silver','red']),(4,['yellow','green','blue','red'])]:
  def identify(c):
   r,g,b=c
   if r>g+25 and r>b+25:return 'red'
   if i==19:return 'white' if r>165 else 'black' if r<90 else 'silver'
   if b>r+30:return 'blue'
   if g>r+5:return 'green'
   if min(r,g)>b+35:return 'yellow'
   return 'unknown'
  for sub in ['MATRIX','CARS','LIVERY']:
   result=[identify(c) for c in colors(g,i,sub)]
   if result!=expected:raise ValueError((i,sub,result,expected))
   print('OK',i,sub,*result)
if __name__=='__main__':verify(Path(sys.argv[1]))
