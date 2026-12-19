from collection import *
def carui(raw):
 t=raw.decode('ascii').replace('\r\n','\n')
 start=t.rindex('\t\t\t:TYPE UI_TYPE_BUTTON',0,t.index(':OBJECT_ID BUTTON1\n'))
 block=t[start:t.index('\n',t.index(':WORD_WRAP 0',start))+1]
 t=t[:start]+block.replace('BUTTON1','VINTAGE').replace('0.270000','0.190000')+'\n'+t[start:]
 return (t.replace('"BUTTON1" "BUTTON5" "BUTTON2"','"BUTTON1" "VINTAGE" "BUTTON2"').replace('"BUTTON5" "BUTTON4" "BUTTON1"','"BUTTON5" "BUTTON4" "VINTAGE"')+'\n:CONNECTION "VINTAGE" "BUTTON5" "BUTTON1" "none" "none"\n').replace('\n','\r\n').encode('ascii')
