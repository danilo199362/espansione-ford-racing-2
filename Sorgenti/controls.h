static int turbo=64,turbo2=65,selection;
static char ini[MAX_PATH];
static wchar_t caption[2][80],modeText[64];
static int valid(int code){return code>1&&code<256&&code!=14;}
static void settings(void){
 int s=GetPrivateProfileIntA("Game","TurboScan",64,ini);
 turbo=valid(s)?s:64;
 int second=GetPrivateProfileIntA("Game","TurboScan2",0,ini);
 turbo2=valid(second)&&second!=turbo?second:(turbo==65?66:65);
 selection=GetPrivateProfileIntA("Game","Mode",0,ini);
 if(selection<0||selection>3)selection=0;
}
static int save(const char *name,int val){
 char buf[12];sprintf(buf,"%d",val);
 return WritePrivateProfileStringA("Game",name,buf,ini);
}
static int scan77(int player){return player==1?turbo2:turbo;}
static int bind77(int player,int action,int val){
 if(action==51)return (int)L"[ ... ]";
 if(action==52&&valid(val)&&val!=scan77(1-player)){
  if(!save(player?"TurboScan2":"TurboScan",val))return (int)L"!";
  if(player)turbo2=val;else turbo=val;
 }
 int scan=scan77(player);
 wchar_t key[40]={0};
 if(!GetKeyNameTextW(((scan&127)<<16)|((scan&128)<<17),key,39))
  swprintf(key,40,L"#%d",scan);
 CharUpperBuffW(key,lstrlenW(key));
 swprintf(caption[player],80,L"%ls",key);
 return (int)caption[player];
}
static int configure(int action,int val){
 if(action<=52){
  int player=0;
#ifndef LAB
  // Same zero-based selector as native keyboard screen (46d250).
  DWORD ctx=U(0x52c5d0);
  if(ctx&&U(ctx+0xb8c)==1)player=1;
#endif
  return bind77(player,action,val);
 }
 static const wchar_t *names[9][5]={
 {L"MODE",L"STANDARD",L"TURBO",L"OVERTAKE",L"RELAY"},
 {L"MODUS",L"STANDARD",L"TURBO",L"UEBERHOLEN",L"STAFFEL"},
 {L"MODE",L"STANDARD",L"TURBO",L"DEPASSEMENT",L"RELAIS"},
 {L"MODALITA",L"STANDARD",L"TURBO",L"SORPASSO",L"STAFFETTA"},
 {L"MODO",L"ESTANDAR",L"TURBO",L"ADELANTAR",L"RELEVOS"},
 {L"MODO",L"NORMAL",L"TURBO",L"ULTRAPASSAR",L"REVEZAMENTO"},
 {L"REŽIM",L"STANDARD",L"TURBO",L"PŘEDJÍŽDĚNÍ",L"ŠTAFETA"},
 {L"TRYB",L"STANDARD",L"TURBO",L"WYPRZEDZANIE",L"SZTAFETA"},
 {L"РЕЖИМ",L"ОБЫЧНАЯ",L"ТУРБО",L"ОБГОН",L"ЭСТАФЕТА"}};
#ifndef LAB
 if(action==55&&val==4&&U((raceBase+0x1030)))return (int)names[locale77()][selection+1];
#endif
 if(action==55&&val>=2&&val<=5){selection=val-2;save("Mode",selection);}
 if(action==54){
  int next=(selection+(val==2?3:1))%4;
  if(save("Mode",next))selection=next;
 }
 if(action==53&&!val)return (int)L" ";
 unsigned lang=locale77();
 if(action==55)return (int)names[lang][selection+1];
 swprintf(modeText,64,L"%ls   < %ls >",names[lang][0],names[lang][1+selection]);
 return (int)modeText;
}
