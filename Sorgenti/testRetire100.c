#define main models91
#include "testModels91.c"
#undef main
static int __cdecl simulated100(int action,void *entity){return action==9?100:0;}
int main(void){
 raceBase=(DWORD)world;baseEvent=simulated100;
 U(0x52c5d0)=(DWORD)db91;
 BYTE *driver[2]={NULL,props91[1]};
 U(props91[1]+0xc8)=(DWORD)drive91[1];
 U(props91[1]+0xcc)=(DWORD)actor[3];
 U(drive91[1])=(DWORD)body[1];
 for(int j=1;j<=7;j++){
  body[1][0]=j;
  U(0x78e7c0+j*0x14c)=(DWORD)body[1];
  Event(0,NULL);
  assert(!U(raceBase+0x96e0));
  mode=0;enabled=0;
  assert(Event(185,actor[3])==(int)actor[3]);
  Event(9,driver);
  assert(U(raceBase+0x96e0)==(1u<<j));
  assert(!Event(185,actor[3])&&Event(185,actor[0])==(int)actor[0]);
  mode=3;enabled=1;
  Relay91 *r=runner97(j);
  for(unsigned k=0;k<3;k++){
   r->models[k]=(DWORD)actor[3+k];
   assert(!Event(185,actor[3+k]));
  }
 }
 puts("OK removed remote actor and both relay ghosts, local actor retained");
}
