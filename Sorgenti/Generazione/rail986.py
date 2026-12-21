"""Smooth the concrete lip at the outside wall of The Railroad.
Work on the converted stream, after the 2.8.5 scenery hash checks.
All materials, barrier positions, face indices and bank sizes stay intact.
"""
import hashlib, struct
from sectors34 import parse,raw,pack

original={
 'ENGBF':'6edb25bb3fee6562450b90d0e22fafa89b044a6b5900eb94346aa552dd2dd5cb',
 'ENGBR':'02417dcc91f1b6f6fa42a881fd4a894c62825ed3c0535683854d9a7b165116e0'}
def ramp(x,y,z):
    # Match shared concrete/grass vertices across the z=96 cell edge.
    # A small x setback opens the vertical faces into a shallow bevel.
    if not (-756.5<x<-737.9 and 86<z<97 and 29.95<y<30.4):
        return x,y,z
    if y>30.2:
        return x,29.94,z
    if x<-756:
        return x,29.965,z
    if x<-754:
        return x-.35,29.947,z
    if x<-749 and z>92 or -745<x<-742 and z>=95.99:
        return x,29.914,z
    if abs(x+739.29)<.01 and y<30:
        return x-.35,29.895,z
    return x-.55,29.904,z

def build(folder):
    stream=folder/'3dobjsp.xbx'
    data=bytearray(raw(stream))
    assert hashlib.sha256(data).hexdigest()==original[folder.name]
    at=0
    count=0
    for desc,cells,c,j,k,f,hdr,v,n,strips,idx in parse(folder):
        if j in (245,256) and not k and f>>16 in (7,25):
            for i,(x,y,z) in enumerate(struct.iter_unpack('<fff',v[:12*n])):
                a,b,h=x+c[j][0],y,z+c[j][1]
                u,w,r=ramp(a,b,h)
                if (a,b,h)==(u,w,r):continue
                struct.pack_into('<fff',data,at+12*i,u-c[j][0],w,r-c[j][1])
                count+=1
        at+=len(v)
    assert at==len(data) and count>0
    return pack(data),count
