// Isolate the race globals for both sets of vehicle components.
#ifdef NDEBUG
#undef NDEBUG
#endif
#define LABX
#include <stdint.h>
static uint32_t slots91[0x20000/4],db91[0x10000/4];
static uintptr_t address91(uintptr_t a){
 if(a>=0x780000&&a<0x7a0000)return (uintptr_t)slots91+(a-0x780000);
 if(a>=0x520000&&a<0x530000)return (uintptr_t)db91+(a-0x520000);
 return a;
}
#define U(a) (*(DWORD*)address91((uintptr_t)(a)))
#include "events.c"
#include <assert.h>
static int __cdecl empty91(int a,void *b){assert(0);return 0;}
static BYTE world[0xa000],body[6][0x100],model[6][0x200],component[6][0x100];
static BYTE actor[6][0x100],props91[2][0x300],drive91[2][0x200],ghost91[4][0x15500];
static DWORD node[6][2];
static void submit91(int k){
 Relay91 *r=k?&cpu91:&relay;
 int live=3*k;
 assert(render51((DWORD)actor[live])==(DWORD)actor[live+r->applied]);
 for(int b=1;b<=2;b++){
  int i=live+b;
  int shown=r->active&&r->lap==b+1;
  assert(render51((DWORD)actor[i])==(shown?(DWORD)actor[i]:0));
  if(shown)assert(U(0x78ff60+0x164*i+0x15c)==0x3ee66666);
 }
}
int main(void){
 raceBase=(DWORD)world;baseEvent=empty91;
 init(3,240);
 U(0x794108)=6;
 for(int i=0;i<6;i++){
  int k=i/3,b=i%3;
  Relay91 *r=k?&cpu91:&relay;
  (k?other91:legs57)[b]=(DWORD)model[i];
  for(int n=0x174;n<=0x19c;n+=4)U(model[i]+n)=(DWORD)component[i];
  U(model[i]+0x174)=(DWORD)body[i];component[i][0x14]=7;
  U(0x78ff60+i*0x164)=(DWORD)actor[i];U(0x78ff60+i*0x164+12)=(DWORD)node[i];
  actor[i][0x68]=1;
  if(!b){
   node[i][1]=(DWORD)props91[k];r->owner=(DWORD)node[i];
   if(!k)U(0x785290)=r->owner;
   U(props91[k]+0x114)=k?1:4;
   r->player.valid=1;r->models[0]=(DWORD)actor[i];
   continue;
  }
  int j=k*2+b-1;BYTE *g=ghost91[j];
  node[i][1]=(DWORD)g;U(g+0xac)=(DWORD)actor[i];U(g+0x120)=0x524c5900+j;
  assert((DWORD)Event(b==1?187:193,props91[k])==(DWORD)body[i]);
  assert(!Event(184,node[i])&&r->models[b]==(DWORD)actor[i]);
 }
 for(int lap=2;lap<=3;lap++){
  relay.lap=cpu91.lap=lap;
  relay.active=cpu91.active=relay.lead.valid=cpu91.lead.valid=1;
  for(int k=0;k<2;k++)assert(Event(184,node[3*k+lap-1])==0x3ee66666);
  submit91(0);submit91(1);
  for(int n=0;n<2;n++){
   int k=lap==2?1-n:n;
   Relay91 *r=k?&cpu91:&relay;
   complete91(r);swap57(props91[k],drive91[k],r);
   int i=3*k+lap-1;
   assert(r->applied==lap-1&&U(0x78e7c0+k*0x14c+0xb0)==(DWORD)model[i]);
   assert(U(0x78e7c0+k*0x14c+0xc4)==(DWORD)component[i]);
   assert(Event(184,node[i])==0x3f800000);
   submit91(0);submit91(1);
   assert(U(0x78ff60+i*0x164+0x15c)==0x3f800000);
   assert(U(raceBase+0x95fc)==(relay.applied?(DWORD)component[relay.applied]:0));
  }
 }
 finished=1;submit91(0);submit91(1);
 init(3,240);assert(!relay.applied&&!cpu91.applied&&!cpu91.models[1]);
 puts("OK independent drivers, tags, ghosts, engine slots, finish and restart");
 return 0;
}
