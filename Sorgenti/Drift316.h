// Scores are local to the driver until the base patch merges them by LAN seat.
typedef struct {
 Drift315 slide;
 float elapsed,lapTime;
 DWORD bank,completed,rank;
 int finishNotice,handed;
} Driver316;
static Driver316 drivers316[8];
static DWORD laps316;
static float limit316;
static void begin316(float meters,DWORD laps,DWORD bots,DWORD level){
 if(level<1||level>4)level=2;
 limit316=driftClock398(meters,29.f,level);
 DWORD opt[]={laps,bots};
 laps316=baseEvent(221,opt)?laps:0;
 memset(drivers316,0,sizeof drivers316);
 for(int j=0;j<8;j++)drivers316[j].slide.mult=1;
 char s[120];snprintf(s,sizeof s,"Drift MP laps=%lu bots=%lu level=%lu limit=%.2f s",laps316,net?room97.total-room97.players:bots,level,limit316);report(s);
}
static DWORD total316(const Driver316 *d){
 return d->bank+(d->lapTime>limit316?0:(DWORD)d->slide.pts);
}
static void drive316(Driver316 *d,float dt,float pos,int lap,const float *v,const float *f,int ground,int reverse){
 if(d->completed>=laps316||!(dt>0&&dt<=.25f))return;
 if(!started){if(!(hypotf(v[0],v[2])>2))return;started=1;}
 d->elapsed+=dt;d->lapTime+=dt;
 if(lap==(int)d->completed+2){
  d->bank=total316(d);
  d->completed++;
  if(d->completed<laps316)d->lapTime=0;
  else d->finishNotice=1;
  d->slide=(Drift315){.mult=1,.axisSign=d->slide.axisSign};
  return;
 }
 if(d->lapTime>limit316){
  d->slide.pts=0;resetChain315(&d->slide);return;
 }
 earn316(&d->slide,dt,pos,v,f,ground,reverse,0);

}
// Only the local driving seats become CPU cars. Keep publishing the
// frozen mark through event 222 while the other cars complete their laps.
static int arrival383(unsigned j,BYTE *props,DWORD actor){
 Driver316 *d=drivers316+j;
 if(!laps316||d->completed!=laps316||d->handed||j>=(net?1u:2u)||
    !actor||U(actor+4)!=(DWORD)props||actor!=U(0x785290+j*4))return 0;
 d->handed=1;
 props[0x12c]=1;
 return 1;
}
static void step316(unsigned j,BYTE *props,BYTE *body,BYTE *w){
 Driver316 *d=drivers316+j;
 float pos=progress318(props);
 drive316(d,*(float*)0x52e810,pos,props[0x12e],(const float*)(body+0x638),nose318(props),
          *(BYTE**)(body+0x6d8)?road32[j].ground:0,w[0x11]==255);
 DWORD actor=j<2?U(0x785290+j*4):0;
 if(arrival383(j,props,actor)){
  ((void (__cdecl *)(DWORD))(raceBase+0x54a0))(actor);
 }
 d->rank=props[0x12d];
 DWORD u[]={j,(DWORD)props,total316(d),(DWORD)(1000*d->elapsed),d->completed,d->completed==laps316};
 if(baseEvent(222,u)&&!j&&!finished&&U(0x785290)){
  finished=1;
  if(U(0x785288)==2&&U(0x785294)&&U(U(0x785294)+4))
   *(BYTE*)(U(U(0x785294)+4)+0x12c)=1;
  ((void (__cdecl *)(void))(raceBase+0x71ed0))();
 }
}
