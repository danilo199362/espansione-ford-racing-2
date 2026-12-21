#define EXHAUST_FIXTURE299
#include "testIndigo989.c"
static void mustang2993(int j,int change){
 prepare989(j,change);
 strcpy((char*)body[0]+0x58,"X22");
 strcpy((char*)component[0],"X22");
 *(float*)(component[0]+0x2c)=7000.f;
 assert(!hasFire988("X22"));
}
int main(void){
 raceBase=(DWORD)world;
 for(int game=0;game<4;game++){
  int j=game==1;
  init(3,244);started=1;net=game>=2?4:0;humans=game?2:1;
  room97.seat=game==3;
  for(int change=1;change<=8;change++){
   mustang2993(j,change);
   step989(j,5250.f,0,.01f);check988(0,2);
   step989(j,6000.f,.5f,.01f);check988(0,2);
   for(int f=1;f<=4;f++){
    step989(j,6000.f,0.f,.034f);
    check988(f,2);
    assert(liveExhaust299[j].bound==1);
    for(int k=0;k<8;k++)for(int l=0;l<2;l++)bits988[k][l][2]&=~1u;
    Request151 q={(DWORD)actor[1],3,5};draw151(&q);
    check988(f,2);
   }
   step989(j,3000,1,.034f);check988(0,2);
   assert(!liveExhaust299[j].pulse.active);
   step989(j,5251,0,.01f);check988(1,2);
   runner97(j)->appliedChange985++;
   assert(!drawLiveExhaust299((DWORD)actor[1]));
   strcpy((char*)body[0]+0x58,"X23");
   tickLiveExhaust299(j,drive91[j],.01f);
   assert(!liveExhaust299[j].pulse.draw);
   assert(*(float*)(component[0]+0x2c)==7000.f);
  }
 }
 puts("OK 2993: Mustang GT-R 32 handovers solo/split/LAN host/client, left and right side pipes, both LODs, 5250 rpm threshold, re-draw and reset");
 return 0;
}
