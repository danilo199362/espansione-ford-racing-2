// Shared drift physics; solo and multiplayer keep independent race state.
static int support316;
static DWORD splitLaps316,splitBots316,splitLevel316;
#define picked315 U(raceBase+0x9e04)
typedef struct {
 int active,goal,mult,rank,notice,valid,lap,win;
 float pts,chain,pause,quiet,prevX,prevZ,progress,wrong,skid;
 DWORD best[5];
 int axisSign,lastNotice;
 float peakAngle,groundTime;
 float flash;
} Drift315;
static Drift315 drift315;
static float soloMeters398;
static const wchar_t *rules316(int versus){
 static const wchar_t *const text[]={
 L"REACH THE SCORE AND CROSS THE LINE BEFORE TIME RUNS OUT.",
 L"ERREICHE DIE PUNKTE UND FAHRE RECHTZEITIG INS ZIEL.",
 L"ATTEIGNEZ LE SCORE ET PASSEZ LA LIGNE AVANT LA FIN DU TEMPS.",
 L"DERAPA PER FARE PUNTI. RAGGIUNGI L'OBIETTIVO E TAGLIA IL TRAGUARDO PRIMA CHE SCADA IL TEMPO.",
 L"LOGRA LOS PUNTOS Y CRUZA LA META ANTES DE AGOTAR EL TIEMPO.",
 L"ATINGE OS PONTOS E CRUZA A META ANTES DE ESGOTAR O TEMPO.",
 L"ZÍSKEJ POTŘEBNÉ BODY A PROJEĎ CÍLEM V ČASOVÉM LIMITU.",
 L"ZDOBĄDŹ WYMAGANE PUNKTY I PRZEKROCZ METĘ W LIMICIE CZASU.",
 L"НАБЕРИ НУЖНОЕ КОЛИЧЕСТВО ОЧКОВ И ФИНИШИРУЙ ДО ИСТЕЧЕНИЯ ВРЕМЕНИ."};
 static const wchar_t *const multi[]={
 L"HIGHEST SCORE WINS. OVERTIME LAPS SCORE ZERO.",
 L"MEISTE PUNKTE GEWINNEN. BEI ZEITABLAUF NULL RUNDENPUNKTE.",
 L"MEILLEUR SCORE GAGNANT. TOUR HORS DELAI = ZERO.",
 L"DERAPA PER FARE PUNTI. VINCE IL PUNTEGGIO MIGLIORE. UN GIRO FUORI TEMPO VALE ZERO.",
 L"GANA LA MAYOR PUNTUACION. VUELTA FUERA DE TIEMPO = CERO.",
 L"VENCE A MAIOR PONTUACAO. VOLTA FORA DO TEMPO = ZERO.",
 L"VYHRÁVÁ NEJVÍCE BODŮ. KOLO PO LIMITU JE ZA NULU.",
 L"WYGRYWA NAJWYŻSZY WYNIK. ZA OKRĄŻENIE PO CZASIE ZERO PUNKTÓW.",
 L"ПОБЕЖДАЕТ НАБРАВШИЙ БОЛЬШЕ ОЧКОВ. ЗА КРУГ ВНЕ ЛИМИТА НОЛЬ ОЧКОВ."};
 return (versus?multi:text)[locale77()];
}
static const wchar_t *brief315(void){
 return rules316(U(raceBase+0x1030)||U(raceBase+0x1fac)||picked315==2);
}
static void select315(int active){
 picked315=active;
 if(active)U(raceBase+0x9e0c)=(DWORD)brief315();
}
static int layout315(void){
 int solo=support316||(!U(raceBase+0x1030)&&!U(raceBase+0x1fac));
 DWORD drift=U(raceBase+0x9e08),turbo=U(raceBase+0x1fbc),relay=U(raceBase+0x1fc4);
 if(!drift||!turbo||!relay)return 0;
 DWORD left=U(turbo+4),right=U(relay+4);
 if(!left||!right)return 0;
 if(solo){
  U(left+0x194)=drift;U(right+0x198)=drift;
 }else{
  if(U(left+0x194)==drift)U(left+0x194)=relay;
  if(U(right+0x198)==drift)U(right+0x198)=turbo;
 }
 float *x=(float*)(raceBase+0x9e14);
 for(int i=0;i<4;i++)x[i]=(solo?.27875f:.335f)+i*.1125f;
 return solo;
}
static int place316(void){
 DWORD drift=U(raceBase+0x9e08),first=U(raceBase+0x1fb8),relay=U(raceBase+0x1fc4);
 if(!drift||!U(drift+4))return 0;
 int split=U(raceBase+0x1fac)==1;
 if(!support316&&(split||U(raceBase+0x1030)))return 0;
 *(float*)(raceBase+0x9e10)=split?.24f:.39f;
 if(split){
  if(!first||!relay||!U(first+4)||!U(relay+4))return 0;
  DWORD last=U(raceBase+0x9550),turbo=U(raceBase+0x1fbc);
  if(last&&turbo&&U(turbo+4))U(U(turbo+4)+0x194)=last;
  U(U(relay+4)+0x198)=drift;U(U(first+4)+0x194)=drift;
  U(U(drift+4)+0x194)=relay;U(U(drift+4)+0x198)=first;
  *(float*)(raceBase+0x9e20)=.72875f;
 }else{
  DWORD turbo=U(raceBase+0x1fbc);
  if(!relay||!turbo||!U(relay+4)||!U(turbo+4))return 0;
  U(U(turbo+4)+0x194)=drift;U(U(relay+4)+0x198)=drift;
  U(U(drift+4)+0x194)=relay;U(U(drift+4)+0x198)=turbo;
 }
 return 1;
}
// Shared by the solo deadline and the multiplayer lap timer.
// Extend the actual 3.1.90 centiseconds by 20%, rounding to nearest.
static float deadline383(float meters,float pace,int level){
 float previous=ceilf(15.f+.85f*(meters/pace)*(1.85f-.13f*level));
 unsigned priorCs=(unsigned)previous*56u;
 unsigned cs390=(priorCs*11u+5u)/10u;
 return ((cs390*6u+2u)/5u)/100.f;
}
// Match the active track, never its donor, car category or UI language.
// Imported layouts have F/R suffixes. The catalog also uses the bare ID.
static int dirt398(const char *id){
 if(!id)return 0;
 int n=(!strncmp(id,"ALAS",4))?4:(!strncmp(id,"PAC",3)||!strncmp(id,"DES",3))?3:!strncmp(id,"JUNG",4)?4:0;
 if(!n||id[n]<'A'||id[n]>'C')return 0;
 char suffix=id[n+1];
 return !suffix||((suffix=='F'||suffix=='R')&&!id[n+2]);
}
static float driftClock398(float meters,float pace,int level){
 float standard=deadline383(meters,pace,level);
 if(!dirt398(track18))return standard;
 return level>=3?150.f:fmaxf(150.f,standard);
}
static int driftTarget398(float meters,int level){
 float scale=fminf(1.7f,fmaxf(.45f,meters/3500.f));
 if(!dirt398(track18))return 100*(int)roundf(60*level*scale);
 // Keep Easy. Round the midpoint up to the nearest hundred on Medium.
 int easy=(int)roundf(60*scale);
 if(easy>99)easy=99;
 return level==1?100*easy:level==2?100*((easy+100)/2):9900;
}
static void begin315(float meters,int level,float mph){
 drift315=(Drift315){.active=1,.mult=1};
 if(level<1||level>4)level=2;
 if(!(mph>=15&&mph<330))mph=130;
 soloMeters398=meters;
 drift315.goal=driftTarget398(meters,level);
 float pace=fminf(37,fmaxf(9,mph*.44704f*.52f));
 end19=driftClock398(meters,pace,level);
 char msg[110];snprintf(msg,sizeof msg,"Drift %.0fm level=%d target=%d limit=%.2f s",meters,level,drift315.goal,end19);report(msg);
}
static void resetChain315(Drift315 *d){
 d->mult=1;d->chain=d->pause=d->skid=0;d->rank=d->notice=0;
}
// The displayed transform starts at props+0x14, not at the start of
// the rigid body. Its third row is the longitudinal vehicle axis.
// Resolve the model's axis sign on forward travel, never during a spin.
static const float *nose318(const BYTE *props){
 return (const float*)(props+0x14)+8;
}
static float progress318(const BYTE *props){
 return segments>0?(float)U(props+0x10)/(segments*65536.f):0.f;
}
static void earn316(Drift315 *d,float dt,float pos,const float *v,const float *f,int ground,int reverse,int impact){
 d->flash=fmaxf(0,d->flash-dt);
 float vx=v[0],vz=v[2],speed=hypotf(vx,vz),len=hypotf(f[0],f[2]);
 if(!(speed>=0&&speed<180&&len>.7f&&len<1.2f&&pos>=0&&pos<=1)){
  d->valid=0;resetChain315(d);return;
 }
 float along=(vx*f[0]+vz*f[2])/len;
 float side=fabsf(vx*f[2]-vz*f[0])/len;
 if(!d->axisSign&&!reverse&&ground>=2&&speed>=4&&fabsf(along)>.75f*speed)
  d->axisSign=along<0?-1:1;
 if(!d->axisSign){resetChain315(d);return;}
 float angle=atan2f(side,d->axisSign*along)*57.29578f;
 if(ground>=2&&!reverse&&speed>=9&&angle<=67){
  d->peakAngle=fmaxf(d->peakAngle,angle);d->groundTime+=dt;
 }
 float delta=pos-d->progress;
 if(delta<-.5f)delta+=1;
 if(delta>.5f)delta-=1;
 if(d->valid){
  if(hypotf(vx-d->prevX,vz-d->prevZ)>2.0f+dt*35||fabsf(delta)>.08f)impact=1;
  d->wrong=delta<-.00001f?d->wrong+dt:delta>.00001f?0:d->wrong;
 }
 d->progress=pos;d->prevX=vx;d->prevZ=vz;d->valid=1;
 d->quiet=fmaxf(0,d->quiet-dt);
 if(impact||reverse||angle>67||ground<2||d->wrong>.15f||speed<4){
  resetChain315(d);if(impact)d->quiet=.4f;
  return;
 }
 if(d->quiet>0||speed<9||side<1.4f||angle<(d->skid>0?4.5f:6.5f)){
  d->skid=0;d->pause+=dt;
  if(d->pause>.85f)resetChain315(d);
  return;
 }
 d->skid+=dt;
 if(d->skid<.10f)return;
 d->pause=0;d->chain+=dt;
 d->mult=1+(int)fminf(4,d->chain/1.1f);
 float rate=fminf(speed,55)*fminf(angle,45)*.86f;
 d->pts=fminf(999999,d->pts+rate*dt*d->mult);
 int rank=d->chain>=4.4f?3:d->chain>=2.2f?2:d->chain>=.45f?1:0;
 if(rank>d->rank){
  d->lastNotice=d->notice=d->rank=rank;d->flash=.55f;
 }
}
static void step315(float dt,float pos,int lap,const float *v,const float *f,int ground,int reverse,int impact){
 Drift315 *d=&drift315;
 if(!d->active||finished||!(dt>0&&dt<=.25f))return;
 float speed=hypotf(v[0],v[2]);
 if(!started){if(!(speed>2&&speed<180))return;started=1;}
 elapsed+=dt;
 // A single deadline covers all laps. Only a new forward crossing can win.
 if(elapsed>=end19){
  elapsed=end19;finished=1;d->win=0;score=0;return;
 }
 earn316(d,dt,pos,v,f,ground,reverse,impact);
 if(!d->lap&&lap==1)d->lap=1;
 else if(d->lap&&lap==d->lap+1){
  d->lap=lap;
  if(!reverse&&d->pts>=d->goal){
   finished=1;d->win=1;score=goal39;
  }
 }
}
#include "Drift316.h"
static const wchar_t *praise318(int index){
 static const wchar_t *const praise[9][3]={
 {L"NICE DRIFT!",L"FANTASTIC!",L"INCREDIBLE!"},{L"GUTER DRIFT!",L"FANTASTISCH!",L"UNGLAUBLICH!"},
 {L"BEAU DRIFT !",L"FANTASTIQUE !",L"INCROYABLE !"},{L"BELLA DERAPATA!",L"FANTASTICO!",L"INCREDIBILE!"},
 {L"BUEN DERRAPE!",L"FANTASTICO!",L"INCREIBLE!"},{L"BOA DERRAPAGEM!",L"FANTASTICO!",L"INCRIVEL!"},
 {L"PĚKNÝ DRIFT!",L"FANTASTICKÉ!",L"NEUVĚŘITELNÉ!"},
 {L"DOBRY DRIFT!",L"FANTASTYCZNIE!",L"NIESAMOWITE!"},
 {L"ОТЛИЧНЫЙ ЗАНОС!",L"ФАНТАСТИКА!",L"НЕВЕРОЯТНО!"}};
 return index>=1&&index<=3?praise[locale77()][index-1]:NULL;
}
#include "Drift318.h"
static const wchar_t **results315(void){
 static wchar_t value[32];
 static const wchar_t *rows[]={L"DRIFT",NULL,NULL,NULL};
 swprintf(value,32,L"%d/%d",(int)drift315.pts,drift315.goal);
 rows[1]=value;
 return rows;
}
