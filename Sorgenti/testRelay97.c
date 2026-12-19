// No game or profile access. Simulate all permutations of the race order.
#define main legacy97
#include "testModels91.c"
#undef main
#undef assert
#define assert(x) do{if(!(x)){fprintf(stderr,"failed at %d: %s\n",__LINE__,#x);return 1;}}while(0)
static Extra originals[35];
static BYTE grid97[8][64] __attribute__((aligned(16)));
int main(void){
 raceBase=(DWORD)world;baseEvent=empty91;
 DWORD db[]={0,35,(DWORD)originals,0},picks[8][3];
 U(0x52f8b8)=(DWORD)db;
 for(int i=0;i<35;i++){
  Extra *e=originals+i;
  U(e->node+12)=i==34?0:(DWORD)(e+1);
  U(e->car+0x140)=i<8?4:1;
  for(int n=0x174;n<=0x19c;n+=4)U(e->car+n)=(DWORD)component[0];
 }
 for(int seat=0;seat<8;seat++){
  Room97 room={12345,seat,8,8};
  for(int j=0;j<8;j++){
   BYTE *entry=grid97[j];
   U(entry+12)=j<7?(DWORD)grid97[j+1]:0;
   U(entry+16)=(DWORD)originals[seat97(j,seat)].car;
   U(entry+32)=j;
  }
  assert(prepareRoom97((DWORD)grid97,&room)==(DWORD)load57);
  DWORD q=(DWORD)load57;
  for(int j=0;j<8;j++){
   DWORD *leg=legs97(j),id=seat97(j,seat);
   assert(leg[1]!=leg[0]&&leg[2]!=leg[0]&&leg[1]!=leg[2]);
   if(!seat)memcpy(picks[id],leg,12);
   else assert(!memcmp(picks[id],leg,12));
   for(int b=1;b<=2;b++){
    assert(U(q+16)==leg[b]&&U(leg[b]+0x140)==4);
    q=U(q+12);
   }
  }
  assert(q==(DWORD)grid97);
 }
 init(3,240);humans=2;net=0;
 float m[16]={1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1},v[]={0,0,30},stop[]={0,0,0};
 for(int n=0;n<600;n++)for(int j=0;j<8;j++){
  m[12]=j;m[14]=1.5f*n;
  race97(j,1,n/600.f,.05f,m,v);
  assert(!runner97(j)->active);
 }
 for(int lap=2;lap<=3;lap++){
  m[14]=0;
  for(int j=0;j<8;j++){
   m[12]=j;race97(j,lap,0,.05f,m,v);
   assert(runner97(j)->active&&runner97(j)->lead.m[12]==j);
   if(j<7)assert(!runner97(j+1)->active);
  }
  assert(hud97(0,0,1)!=hud97(1,.5,1));
  Relay91 clone={0};Ghost97 ghost=encode97(&relay);
  assert(accept97(&clone,&ghost)&&clone.active&&clone.lap==lap);
  ghost.xyz[0]=NAN;assert(!accept97(&clone,&ghost));
  ghost.leg=3;assert(!accept97(&clone,&ghost));
  for(int n=0;n<1010;n++){
   m[12]=0;m[14]=relay.lead.m[14]-6;
   race97(0,lap,.1f,.05f,m,v);
   for(int j=1;j<8;j++)race97(j,lap,.1f,.05f,m,stop);
   if(n==100)assert(relay.completed==lap-1&&!relay.active&&!hud97(0,0,1)&&cpu91.active&&cpu91.left>44);
  }
  for(int j=0;j<8;j++)assert(runner97(j)->completed==lap-1&&!runner97(j)->active);
  ghost=encode97(&relay);assert(accept97(&clone,&ghost)&&!clone.active&&clone.completed==lap-1);
 }
 init(3,240);
 for(int j=0;j<8;j++)assert(!runner97(j)->completed&&!counts97[j]);
 puts("OK 8 roster permutations, individual ghosts, switches on draft/timeout, split HUD and restart");
 return 0;
}
