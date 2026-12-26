static float length39(const char *track){
 char path[96],line[256];
 snprintf(path,sizeof path,"DATA\\ASCII\\TRACKS\\%.8s.dat",track);
 FILE *f=fopen(path,"r");
 float meters=0;
 if(f){
  while(fgets(line,sizeof line,f)){
   if(sscanf(line," :TRACK_TOOL_RACING_LINE_LENGTH %f",&meters)==1)break;
  }
  fclose(f);
 }
 return meters>200&&meters<30000?meters:fmaxf(600,segments*14.5f);
}
static void clock39(const char *track,float mph){
 if(!(mph>15&&mph<330))mph=130;
 avg39=fminf(43,fmaxf(9,mph*.44704f*.56f));
 float length=length39(track);
 meters39=length;
 gap39=fminf(length/7.35f,TRAFFIC_SPACING_M);
 for(int i=1;i<=7;i++)lanes39[i]=(35.f+(7-i)*gap39)/length;
 // The old clock still budgeted for 150 m gaps. Allow for slower cars
 // and a modest course adjustment, without scaling the entire clock by lap length.
 float margin=fmaxf(-8.f,fminf(12.f,(length-3500.f)/125.f));
 float seconds=difficulty39==1?190.f:difficulty39==2?185.f:180.f;
 end19=ceilf((seconds+margin)*powf(43.f/avg39,.72f));
 char msg[128];snprintf(msg,sizeof msg,"Sorpasso %.0fm %.0fmph %.0fs level=%d target=%d AI=%d%% player",length,mph,end19,difficulty39,goal39,TRAFFIC_PACE_PERCENT);report(msg);
}
typedef struct {
 const wchar_t *passes,*total,*clean,*count,*notice,*loss;
 float seconds;
} Panel43;
static Panel43 *panel43(void){
 static wchar_t total[24],count[24],notice[40];
 static Panel43 panel;
 if(!enabled||mode!=2)return NULL;
 const HudText77 *txt=hud77();
 swprintf(total,24,L"%d/%d",score,goal39);
 swprintf(count,24,L"%d",clean19);
 panel=(Panel43){txt->passes,total,txt->clean,count,NULL,NULL,fmaxf(0,end19-elapsed)};
 if(finished&&score<goal39)panel.loss=txt->loss;
 if(!finished&&notice19&&elapsed<until19){
  swprintf(notice,40,L"%+d %ls",notice19,txt->seconds);
  panel.notice=notice;
 }
 notice19=0; // the native animated message queue owns the copy after this frame
 return &panel;
}
static float target39(unsigned j){
 if(!j||!remaining39||!passed39[j]||!seen39[0]||!seen39[j])return -1;
 // passed39 is set only once clear of the other car. Reuse at next physics update.
 float order[7];int n=0;
 for(int k=1;k<=7;k++)if(k!=j&&seen39[k]&&!passed39[k]){
  float a=ahead47(path39[0],path39[k]);
  if(a>=meters39*.91f)continue;
  int m=n++;
  while(m&&order[m-1]>a){order[m]=order[m-1];m--;}
  order[m]=a;
 }
 // Fill large holes first. Leave space around the player and the next bot.
 float at=gap39;
 for(int k=0;k<n;k++){
  if(order[k]-at>=.95f*gap39)break;
  at=order[k]+gap39;
 }
 float ahead=at/meters39;
 if(ahead>.96f)return -1;
 float target=path39[0]+ahead;target-=floorf(target);
 for(int k=1;k<=7;k++)if(k!=j&&seen39[k]){
  float d=fabsf(target-path39[k]);
  if(fminf(d,1-d)*meters39<22)return -1;
 }
 return target;
}
static void recycle39(unsigned j,BYTE *drive,BYTE *props,BYTE *body){
 float pos=*(float*)(props+0x68);
 if(!(pos>=0&&pos<=1))return;
 seen39[j]=1;path39[j]=pos;
 float target=target39(j);
 if(target<0||!U(0x7997a0)||U(body+8)==0||U(U(body+8)+4)!=(DWORD)props||!U(body+0x6d8))return;
 float pace=spawn46(j);
#ifndef LABX
 if(!((int (__cdecl *)(BYTE*,float,float))(raceBase+0x75940))(drive,target,pace))return;
#endif
 hits40&=~(1u<<j);path39[j]=target;passed39[j]=0;remaining39--;
 memset(&encounter[j],0,sizeof(Encounter));
 cars[j].init=0;
 char msg[100];snprintf(msg,sizeof msg,"Traffic %d/%d slot %u pos %.4f kmh %.1f ahead %.1fm",goal39-remaining39,goal39,j,target,pace*3.6f,ahead47(path39[0],target));report(msg);
}

// Anchor once to the player's actual start, after native grid initialization.
static void grid41(unsigned j,BYTE *drive,BYTE *props,BYTE *body){
 if(placed41&(1u<<j))return;
 float pos=*(float*)(props+0x68);
 if(!(pos>=0&&pos<=1))return;
 if(!j){origin41=pos;placed41=1;return;}
 if(!placed41||elapsed>1)return;
 float dest=origin41+lanes39[j];dest-=floorf(dest);
 if(!U(0x7997a0)||!U(body+8)||U(U(body+8)+4)!=(DWORD)props||!U(body+0x6d8))return;
#ifndef LABX
 if(!((int (__cdecl *)(BYTE*,float,float))(raceBase+0x75940))(drive,dest,.01f))return;
 memset(body+0x638,0,12);
#endif
 placed41|=1u<<j;
 seen39[j]=1;path39[j]=dest;
 cars[j].init=0;
 memset(encounter+j,0,sizeof(Encounter));
 hits40&=~(1u<<j);
 if(placed41==255){
  char msg[100];snprintf(msg,sizeof msg,"Grid 7 bots start %.4f gap %.1fm first %.1fm",origin41,gap39,35.f);report(msg);
 }
}

typedef struct {const wchar_t *points,*passes,*totalClean,*bonus,*penalties;} Labels95;
static const Labels95 *labels95(void){
 static const Labels95 labels[]={
  {L"POINTS",L"PASSES",L"CLEAN PASSES",L"TIME BONUS",L"PENALTIES"},
  {L"PUNKTE",L"UEBERHOLMANOEVER",L"DAVON SAUBER",L"ZEITBONUS",L"STRAFEN"},
  {L"POINTS",L"DEPASSEMENTS",L"SANS CONTACT",L"TEMPS BONUS",L"PENALITES"},
  {L"PUNTI",L"SORPASSI",L"SORPASSI PULITI",L"TEMPO BONUS",L"PENALITA'"},
  {L"PUNTOS",L"ADELANTAMIENTOS",L"SIN CONTACTO",L"TIEMPO EXTRA",L"PENALIZACIONES"},
  {L"PONTOS",L"ULTRAPASSAGENS",L"SEM CONTATO",L"TEMPO EXTRA",L"PENALIDADES"},
  {L"BODY",L"PŘEDJETÍ",L"BEZ KONTAKTU",L"ČAS NAVÍC",L"PENALIZACE"},
  {L"PUNKTY",L"WYPRZEDZENIA",L"BEZ KONTAKTU",L"BONUS CZASOWY",L"KARY"},
  {L"ОЧКИ",L"ОБГОНЫ",L"БЕЗ КОНТАКТА",L"БОНУС ВРЕМЕНИ",L"ШТРАФЫ"}
 };
 return &labels[locale77()];
}
// Results can be drawn after the scene has unloaded. Keep counts until init.
static const wchar_t **results46(void){
 // The result adapter emits six pairs into FR2's label and value columns.
 static wchar_t points[12],passes[16],clean[24],bonus[16],penalties[24],total[16];
 static const wchar_t *rows[12];
 static const wchar_t *titles[]={L"TOTAL TIME",L"GESAMTZEIT",L"TEMPS TOTAL",L"TEMPO TOTALE",L"TIEMPO TOTAL",L"TEMPO TOTAL",L"CELKOVÝ ČAS",L"ŁĄCZNY CZAS",L"ОБЩЕЕ ВРЕМЯ"};
 if(mode!=2)return NULL;
 const Labels95 *t=labels95();
 swprintf(points,12,L"%d",points95());
 swprintf(passes,16,L"%d/%d",score,goal39);
 int percent=score?(100*cleanTotal95+score/2)/score:0;
 swprintf(clean,24,L"%d (%d%%)",cleanTotal95,percent);
 float seconds=adjusted96();
 int cs=(int)((double)seconds*100.);
 if(seconds>0.f)swprintf(total,16,L"%02d:%02d.%02d",cs/6000,cs/100%60,cs%100);
 else wcscpy(total,L"--:--.--");
 swprintf(bonus,16,L"+%d S",bonus19);
 swprintf(penalties,24,L"%d / %d S",penalty19/PENALTY_SECONDS95,-penalty19);
 rows[0]=t->points;rows[1]=points;
 rows[2]=t->passes;rows[3]=passes;
 rows[4]=t->totalClean;rows[5]=clean;
 rows[6]=t->bonus;rows[7]=bonus;
 rows[8]=t->penalties;rows[9]=penalties;
 rows[10]=titles[locale77()];rows[11]=total;
 return rows;
}
