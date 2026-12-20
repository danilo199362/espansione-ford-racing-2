"""City Highway, after the 2.8.5 scenery pass. Reuse FR3's local flare."""
import math
import struct

POST_END = 740.
LIGHT_END = 760.  # cover the offset from pole foot to head, under FR2's 768 threshold
CITY = {'JAPAF':(216,115484,1072,212), 'JAPAR':(218,105636,999,214)}

def build(tag,source):
    first,row,count,sectors = CITY[tag]
    def u(pos):
        return struct.unpack_from('<I',source,pos)[0]
    assert u(12)==sectors+count and u(row)==count
    end = row+4+32*count
    assert source[end:end+56]==bytes(40)+bytes([255])*16
    out = bytearray(source)
    # The next objects are unmodified. All three distance fields occur
    # after this table, so write them before extending the placement list.
    for rel,key,new in ((780,first,POST_END),(892,first+1,POST_END),
                        (1100,first+2,LIGHT_END)):
        pos = end+40+rel
        start = pos-(52 if key==first+2 else 60)
        assert source[start:start+16]==bytes([255])*16 and u(start+16)==key
        assert struct.unpack_from('<f',source,pos)[0]==495.
        struct.pack_into('<f',out,pos,new)

    lamps,posts = [],[]
    for off in range(row+4,end,32):
        key,flag,x,y,z,yaw,pitch,roll = struct.unpack_from('<II6f',source,off)
        if not first<=key<=first+2:
            continue
        assert flag==0xffff
        if key==first+2:
            lamps.append((x,y,z))
        else:
            posts.append((key,x,y,z,yaw))
    assert len(lamps)==240 and len(posts)==201
    extra = bytearray()
    for key,x,y,z,yaw in posts:
        if any(math.hypot(X-x,Z-z)<5 and 0<Y-y<19 for X,Y,Z in lamps):
            continue
        # The two unlit single heads opposite one another near x=570.
        # Use the dimensions of adjacent heads. Orient the existing two-sided
        # glow along the road like the adjacent sprites, preserving all IDs.
        assert key==first and 570<x<571 and 338<z<366 and 8<y<9
        angle=math.remainder(yaw,math.pi)-math.pi/2
        extra.extend(struct.pack('<II6f',first+2,0xffff,
                    x-4.68*math.sin(yaw),y+18.,z+4.68*math.cos(yaw),angle,0.,0.))
    assert len(extra)==64
    struct.pack_into('<I',out,12,sectors+count+2)
    struct.pack_into('<I',out,row,count+2)
    out[end:end]=extra
    return bytes(out)

