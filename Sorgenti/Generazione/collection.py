from pathlib import Path
import struct,re,zlib,hashlib
def encode(b):return struct.pack('<I',len(b))+zlib.compress(b,9)
def screen(src):
 t=src.decode('ascii').replace('\r\n','\n')
 start=t.rindex('\t\t:TYPE UI_TYPE_BUTTON',0,t.index(':OBJECT_ID BUTTON1\n'))
 block=t[start:t.index('\n',t.index(':WORD_WRAP 0',start))+1]
 assert 'RACING.PSD' in block
 # Keep the new tiles on the screen, outside the automatically centred window.
 rows=''
 for id,x in zip(labels,['0.335000','0.447500','0.560000']):
  rows+=block.replace('BUTTON1','X'+id).replace('0.062500 0.240000',x+' 0.390000').replace('RACING.PSD',id+'.PSD').replace(':DRAWABLE 0',':DRAWABLE 1')+'\n'
 t=t.replace('0.415000','0.544000').replace('0.360000','0.278000').replace('0.44000\n','0.55000\n').replace('0.54000\n','0.62200\n').replace('0.700000 0.270000','0.700000 0.202000')
 pos=t.index('\t:READ_SCRIPT_FILE')
 t=t[:pos]+rows+t[pos:]
 t=re.sub('(?m)^:CONNECTION "(BUTTON[1-8])" "none" "none"',r':CONNECTION "\1" "none" "XBOOST"',t)
 for j,id in enumerate(labels):
  t+=':CONNECTION "X%s" "BUTTON1" "none" "X%s" "X%s"\n'%(id,labels[j-1],labels[(j+1)%3])
 assert t.count('"XBOOST"')==11
 return t.replace('\n','\r\n').encode('ascii')
def textures(raw):
 row=b':CREATE_TEXTURE_GRAPHIC "GRAPHICS\\GAME\\MODEICON\\RACING.PSD" 1 0'
 assert row in raw
 return raw+b'\r\n'+b''.join(row.replace(b'RACING',name.encode())+b'\r\n' for name in labels)

labels=('BOOST','OVERT','RELAY')
