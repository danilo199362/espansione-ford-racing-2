#define main models988
#include "testModels91.c"
#undef main
static DWORD bits988[8][2][3],list988[8][2],spare988[2];
static void check988(unsigned phase,unsigned banks){
 for(int i=0;i<8;i++)for(int k=0;k<2;k++)
  assert(bits988[i][k][2]==(i>=banks*4?0x40:0x50+((i%4+1)==phase)));
}
static BYTE chassis302[2][0x700];
static void speed302(unsigned j,BYTE *p,BYTE *w,float speed,float dt){
 BYTE *b=chassis302[j];U(w)=U(0x78e7c0+j*0x14c)=(DWORD)b;
 w[0x11]=3;*(float*)(b+0x638)=speed;sampleHuman302(j,p,b,w,dt);
}
static void run988(int j,int change,const char *name,int banks){
 Relay91 *r=runner97(j);
 DWORD slot=0x78e7c0+j*0x14c;
 BYTE *p=props91[j],*w=drive91[j],*g=ghost91[j];
 DWORD start=(DWORD)actor[0],live=change?(DWORD)actor[1]:start;
 r->owner=(DWORD)node[0];node[0][1]=(DWORD)p;
 r->applied=reserve22(change);r->appliedChange985=change;
 r->models[0]=start;r->models[r->applied]=live;r->player.valid=1;
 U(p+0xcc)=start;U(p+0xc8)=(DWORD)w;
 U(slot)=U(w)=(DWORD)body[1];
 U(p+0x134)=U(slot+0xb0)=(DWORD)model[0];
 U(model[0]+0x174)=(DWORD)body[0];
 strcpy((char*)body[0]+0x58,name);
 U(slot+0xc4)=(DWORD)component[0];
 float maxRpm=exhaustModel299((DWORD)model[0])->limit;
 *(float*)(component[0]+0x2c)=maxRpm;
 U(0x794108)=1;U(0x78ff60)=live;U(0x78ff60+12)=(DWORD)spare988;
 spare988[1]=(DWORD)g;U(g+0xac)=live;U(g+0x120)=0x524c5900+2*j+r->applied-1;
 for(int i=0;i<8;i++){
  p[0x1b0+i]=g[0x15404+i]=i<4*banks?2:0;
  U(p+0x1d4+4*i)=U(g+0x1541c+4*i)=(DWORD)list988[i];
  for(int k=0;k<2;k++){
   bits988[i][k][2]=0x40;list988[i][k]=(DWORD)bits988[i][k];
  }
 }
 // Stale native clocks, a real release, subsequent throttle,
 // two render passes per step and both reserve registrations.
 U(slot+0xf8)=1;
 *(float*)(p+0x204)=*(float*)(p+0x208)=5.f;
 *(float*)(w+0x70)=maxRpm*.75f;*(float*)(w+0x30)=1;
 fire987[j]=(Fire987){0};speed302(j,p,w,50,.01f);
 playerTick988(j,p,w,.01f);assert(!playerFire988[j].active);
 *(float*)(w+0x70)=maxRpm*.9f;
 for(unsigned step=0;step<5;step++){
  *(float*)(w+0x30)=step>=4?1:0;
  speed302(j,p,w,49.8f-.2f*step,.034f);
  playerTick988(j,p,w,.034f);
  if(change)playerDraw988(live,live);
  for(unsigned pass=0;pass<2;pass++){
   playerDraw988(start,live);check988((step+1)%5,banks);
  }
  assert(*(float*)(w+0x70)==maxRpm*.9f);
 }
 assert(!playerFire988[j].active);
}
#ifndef INDIGO_FIXTURE989
static void cameraTest988(const char *name,DWORD chase,DWORD bonnet){
 float m[16]={0},car[16]={0};m[10]=car[10]=1;
 Camera988 c={0};
 for(unsigned slot=1;slot<=2;slot++) {
 legs57[slot]=(DWORD)model[0];U(model[0]+0x174)=(DWORD)body[0];
 relay.applied=slot;
 strcpy((char*)body[0]+0x58,"X24");assert(!view996());
 strcpy((char*)body[0]+0x58,"INDIGO2");assert(!view996());
 strcpy((char*)body[0]+0x58,"X150");assert(!view996());
 strcpy((char*)body[0]+0x58,name);assert(view996());
 assert(pair996(view996(),CHASE65)==chase&&pair996(view996(),BONNET65)==bonnet);
 assert(!pair996(view996(),0)&&!pair996(NULL,CHASE65));
 for(unsigned lap=0;lap<8;lap++){
  DWORD now=1000+lap*1200;
  DWORD before=lap%2?CHASE65:BONNET65,after=lap%2?BONNET65:CHASE65;
  m[14]=lap%2?-6:1;
  observe988(&c,m,car,now);assert(c.shown==before);
  assert(!request988(&c,before,0,now));
  assert(!request988(&c,before,1,now+10));
  m[10]=-1;observe988(&c,m,car,now+50);assert(c.shown==before);m[10]=1;
  if(lap%3==0)m[14]=lap%2?1:-6;
  observe988(&c,m,car,now+165);
  assert(request988(&c,after,0,now+170)==(lap%3==0?0:after));
  if(lap%3==1)m[14]=lap%2?1:-6;
  observe988(&c,m,car,now+480);
  assert(request988(&c,after,0,now+500)==(lap%3==2?after:0));
  assert(!request988(&c,after,0,now+900));
 }
 relay.applied=0;assert(!view996());
 }
}
int main(void){
 raceBase=(DWORD)world;
 const char *names[]={"FORDGT","INDIGO","GT90","FR200"};
 for(int game=0;game<4;game++){
  init(3,240);started=1;net=game>=2?4:0;humans=game?2:1;
  room97.seat=game==3;
  assert(local988(0)&&local988(1)==(game==1)&&!local988(2));
  for(int change=0;change<=8;change++)for(int i=0;i<4;i++)
   run988(game==1,change,names[i],i==3?1:2);
  if(game!=1){
   assert(watch986(0,net,humans)&&!watch986(1,net,humans));
   assert(NATIVE_VIEWS997==35 && sizeof specs/sizeof *specs==24);
   for(unsigned k=0;k<NATIVE_VIEWS997;k++){
    const ViewPair996 *p=cameras996+k;
    assert(p->chase>=70100&&p->chase<=70139&&p->bonnet>=71001&&p->bonnet<=71003);
    for(unsigned n=0;n<k;n++)assert(strcmp(p->name,cameras996[n].name));
    cameraTest988(p->name,p->chase,p->bonnet);
   }
   static const DWORD imports[24][2]={
    {70110,71002}, // X00
    {70111,71002}, // X01
    {70119,71002}, // X02
    {70120,71002}, // X03
    {70131,71002}, // X04
    {70124,71002}, // X05
    {70109,71002}, // X06
    {70113,71002}, // X07
    {70115,71002}, // X08
    {70117,71002}, // X09
    {70107,71001}, // X10
    {70106,71001}, // X11
    {70125,71002}, // X12
    {70100,71001}, // X13
    {70103,71001}, // X14
    {70138,71001}, // X15
    {70133,71001}, // X16
    {70116,71002}, // X17
    {70114,71002}, // X18
    {70118,71002}, // X19
    {70127,71003}, // X20
    {70128,71003}, // X21
    {70122,71002}, // X22
    {70132,71002}, // X23
   };
   for(unsigned k=0;k<24;k++){
    char code[4];snprintf(code,sizeof code,"X%02u",k);
    cameraTest988(code,imports[k][0],imports[k][1]);
   }
   cameraTest988("INDIGO",70129,71003);
   cameraTest988("F100_65",70133,71001);
  }
 }
 assert(!hasFire988("X23")&&!hasFire988("GT900"));
 // Release durations in 55 ms samples from the Ford GT run.
 const int n[]={3,7,7,20,3,4,2,6,15,2,2,3,2,1,2,3,6,4,2,3,1,4,6,4,11};
 for(int i=0;i<25;i++){
  Lift302 p={0};
  advance304(&p,4,3,50,7200,9000,1,.055f);
  for(int k=0;k<n[i];k++){
   advance304(&p,4,3,49.8f-.2f*k,7200,9000,0,.055f);
   if(!k)assert(p.phase==1);
   if(k>=3)assert(!p.phase);
  }
  advance304(&p,4,3,50,7100,9000,1,.055f);
  assert(!p.phase);
 }
 puts("OK 997: cameras 35 native + 24 imports, solo/LAN host/client, both reserves, 144 player exhaust scenarios, 25 Ford GT lift durations");
 return 0;
}
#endif
