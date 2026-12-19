import re
def ui(t):
 start=t.index('\t\t\t:TYPE UI_TYPE_BUTTON')
 end=t.index('\t\t:E}',start)
 part=t[start:t.index('\t\t\t:TYPE UI_TYPE_BUTTON',start+1)]
 blocks=''
 for i in range(11):
  blocks+=part.replace('BUTTON1','BUTTON%d'%(i+1)).replace('0.270000','%.6f'%(.207+.052*i)).replace('0.085000','0.061000')
 t=t[:start]+blocks+t[end:]
 t=t.replace('"BUTTON1" "BUTTON6" "BUTTON2"','"BUTTON1" "BUTTON11" "BUTTON2"').replace('"BUTTON6" "BUTTON5" "BUTTON1"','"BUTTON6" "BUTTON5" "BUTTON7"')
 for i in range(7,12):t+=f'\n:CONNECTION "BUTTON{i}" "BUTTON{i-1}" "BUTTON{i%11+1}" "none" "none"'
 assert t.count(':CONNECTION')==11
 return (t+'\n').replace('\n','\r\n').encode()
