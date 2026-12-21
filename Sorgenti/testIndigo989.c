#define INDIGO_FIXTURE989
#include "testRelay988.c"

static void prepare989(unsigned j,int change){
 run988(j,change,"INDIGO",2);
 Relay91 *r=runner97(j);
 legs97(j)[r->applied]=(DWORD)model[0];
 U(model[0]+0x188)=(DWORD)component[0];
 *(float*)(component[0]+0x2c)=14000;
 rotation296.last=8;
 capture296(&visual296[j][change],ghost91[j]);
 // Reuse a reserve whose original exhaust arrays no longer point
 // at the live model. Keep the driver's active snapshot intact.
 memset(ghost91[j]+0x15404,0,8);
 memset(ghost91[j]+0x1541c,0,32);
}
static void step989(unsigned j,float rpm,float gas,float dt){
 BYTE *drive=drive91[j];
 *(float*)(drive+0x70)=rpm;*(float*)(drive+0x30)=gas;
 float speed=gas>=.5f?50:*(float*)(chassis302[j]+0x638)-.25f;
 speed302(j,props91[j],drive,speed,dt);
 playerTick988(j,props91[j],drive,dt);
 tickLiveExhaust299(j,drive,dt);
 DWORD origin=(DWORD)actor[0],draw=render51(origin);
 assert(draw==(DWORD)actor[1]);
 playerDraw988(origin,draw);
 drawLiveExhaust299(draw);
 assert(!drawLiveExhaust299((DWORD)actor[2]));
 assert(*(float*)(drive+0x70)==rpm&&*(float*)(drive+0x30)==gas);
}
#ifndef EXHAUST_FIXTURE299
int main(void){
 raceBase=(DWORD)world;
 for(int game=0;game<4;game++){
  unsigned j=game==1;
  for(int change=1;change<=8;change++){
   init(3,240);started=1;net=game>=2?4:0;humans=game?2:1;
   room97.seat=game==3;
   prepare989(j,change);
   step989(j,10500,0,.01f);check988(0,2);
   step989(j,12500,.5f,.01f);check988(0,2);
   for(int k=0;k<4;k++){
    step989(j,12500,0,.034f);check988(k+1,2);
    // Simulate native per-view clearing before drawing the car.
    for(int b=0;b<8;b++)for(int l=0;l<2;l++)bits988[b][l][2]&=~1u;
    Request151 q={(DWORD)actor[1],3,5};draw151(&q);
    assert(q.level==1);check988(k+1,2);
   }
   step989(j,5500,1,.034f);check988(0,2);
   step989(j,13200,0,.01f);check988(1,2);
   runner97(j)->appliedChange985++;
   assert(!drawLiveExhaust299((DWORD)actor[1]));
   strcpy((char*)body[0]+0x58,"FR500");
   tickLiveExhaust299(j,drive91[j],.01f);
   assert(!liveExhaust299[j].pulse.draw);
   resetLiveExhaust299();
  }
 }
 puts("OK 989: Indigo 32 local handovers, solo/split/LAN, both exhausts, thresholds, stale arrays, repeated draw and next car");
 return 0;
}
#endif
