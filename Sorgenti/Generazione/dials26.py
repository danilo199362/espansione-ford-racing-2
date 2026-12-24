"""Build the two missing 5000 rpm dials from local FR2 graphics.

The 10k faces have the correct arc and ticks. Keep the 0 and x1000 legend,
use the half-thousand ticks, and place the 1..5 labels at the even marks.
Boxes cover the visible strokes, inclusive. Native shadows extend one
pixel to the right and below. Treat both as one glyph on both planes.
"""
import struct, zlib
from pathlib import Path
boxes={
 'in':[(19,80,24,87),(24,58,31,64),(37,37,45,44),(57,23,65,29),(81,19,88,25),
       (104,23,112,29),(124,36,131,43),(138,57,146,63),(144,81,151,87),(131,105,147,112)],
 'out':[(49,142,55,150),(32,124,42,131),(22,100,31,108),(23,75,33,83),(32,52,42,59),
        (52,34,61,42),(74,23,83,31),(98,23,107,31),(122,30,131,38),(132,48,151,56)]
}
def inputs(view):
 return [Path('GRAPHICS/SPEEDO')/('_rv%s%d.utg'%(view,i)) for i in [8,6,7,10,14,16]]
def target(view):return Path('GRAPHICS/SPEEDO')/('_rv%s5.utg'%view)
def build(game,view):
 sources=[zlib.decompress((game/p).read_bytes()[4:]) for p in inputs(view)]
 base=sources[3]
 if any(len(d)!=36+2*256*256*4 or d[:36]!=base[:36] for d in sources):
  raise ValueError('Unexpected tachometer layout')
 out=bytearray(base)
 def offset(x,y):return 36+4*(256*y+x)
 def clear(x,y):
  # Every donor ends with a two-digit label or puts a tick over its
  # right digit. No donor has clean background there. The inner face
  # is flat across each row. The outer face has a shallow radial ramp.
  if view=='in' and 105<=y<=113 and 143<=x<=148:
   return clear(142,y)
  if view=='out' and 49<=y<=57 and 142<=x<=151:
   return ((152-x)*clear(141,y)+(x-141)*clear(152,y)+5)//11
  i=offset(x,y)
  # The most transparent background sample excludes strokes on other scales.
  return max(d[i+3] for d in sources)
 def write(x,y,rgb,alpha):
  i=offset(x,y)
  for j,a in [(i,alpha),(i+256*256*4,255-alpha)]:
   out[j:j+4]=rgb+bytes([a])
 labels=boxes[view]
 def footprint(box):
  left,top,right,bottom=box
  for y in range(top,bottom+2):
   for x in range(left,right+2):
    yield x,y
 for box in labels:
  for x,y in footprint(box):
   write(x,y,bytes(3),clear(x,y))
 for src,dst in zip(labels[:5],labels[1::2]):
  dx=(dst[0]+dst[2]-src[0]-src[2])//2
  dy=(dst[1]+dst[3]-src[1]-src[3])//2
  for x,y in footprint(src):
   i=offset(x,y)
   denom=max(1,clear(x,y))
   alpha=round(clear(x+dx,y+dy)*base[i+3]/denom)
   write(x+dx,y+dy,base[i:i+3],alpha)
 # The native 10k dial turns red at 9. Include ticks 8..9 so the
 # half-scale red zone starts at 4. Keep lettering and transparency intact.
 import math
 outer=view=='out'
 cx,cy,radius,start=(95,96,74,-.470) if outer else (85,85,69,-.149)
 for y in range(120):
  for x in range(cx,185):
   if (x-cx)**2+(y-cy)**2<radius**2:continue
   angle=math.atan2(y-cy,x-cx)/math.pi
   if not start<=angle<(-.35 if outer else -.025):continue
   i=offset(x,y)
   value=out[i]
   if value and out[i+1]==value==out[i+2]:
    write(x,y,bytes(round(value*c/220) for c in (181,72,26)),out[i+3])
 return struct.pack('<I',len(out))+zlib.compress(out,9)

if __name__=='__main__':
 # Incremental installation. Only write the two generated faces to staging.
 import os
 for view in ('in','out'):
  dest=Path(os.environ['FR2_WORK'])/'files'/target(view)
  dest.parent.mkdir(parents=True,exist_ok=True)
  dest.write_bytes(build(Path(os.environ['FR2_INPUT']),view))
