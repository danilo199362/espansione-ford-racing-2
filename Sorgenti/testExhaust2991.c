#define EXHAUST_FIXTURE299
#include "testIndigo989.c"
static void setup2991(int j,int change,int singlePipe){
 prepare989(j,change);
 strcpy((char*)body[0]+0x58,singlePipe?"FR200":"GT90");
 *(float*)(component[0]+0x2c)=singlePipe?7000.f:12000.f;
 Visual296 *v=&visual296[j][change];
 if(singlePipe)for(unsigned b=4;b<8;b++){
  v->lights[4+b]=0;U(v->lights+0x1c+4*b)=0;
  // A non-existent right pipe must never be driven, even with stale lists.
  for(int l=0;l<2;l++)bits988[b][l][2]=0x40;
 }
}
static void check2991(int singlePipe,int phase){
 for(int b=0;b<8;b++)for(int l=0;l<2;l++){
  unsigned expected=singlePipe&&b>=4?0x40:0x50+((b%4+1)==phase);
  assert(bits988[b][l][2]==expected);
 }
}
int main(void){
 raceBase=(DWORD)world;
 for(int game=0;game<4;game++){
  int j=game==1;
  for(int first=0;first<=1;first++){
   init(3,244);started=1;net=game>=2?4:0;humans=game?2:1;
   room97.seat=game==3;
   for(int change=1;change<=8;change++){
    int singlePipe=first^(change&1);
    setup2991(j,change,singlePipe);
    float threshold=singlePipe?5250.f:9000.f;
    step989(j,threshold,0,.01f);check2991(singlePipe,0);
    step989(j,threshold+100,.5f,.01f);check2991(singlePipe,0);
    for(int k=0;k<4;k++){
     step989(j,threshold+100,0,.034f);
     check2991(singlePipe,k+1);
     for(int b=0;b<8;b++)for(int lod=0;lod<2;lod++)bits988[b][lod][2]&=~1u;
     Request151 q={(DWORD)actor[1],3,5};draw151(&q);
     assert(q.level==1);check2991(singlePipe,k+1);
    }
    step989(j,3000,1,.034f);check2991(singlePipe,0);
    assert(!liveExhaust299[j].pulse.active);
    step989(j,threshold+10,0,.01f);check2991(singlePipe,1);
    runner97(j)->appliedChange985++;
    assert(!drawLiveExhaust299((DWORD)actor[1]));
   }
  }
 }
 assert(!liveExhaust299[1].pulse.draw);
 puts("OK 2991: 64 GT90 / FR200 handovers across 8 exchanges, solo, split, LAN host/client, one vs two pipes, both LODs, cutoffs and clears");
 return 0;
}
