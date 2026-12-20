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
 for(int leg=1;leg<=2;leg++)for(int j=0;j<8;j++)for(int k=0;k<j;k++)
  assert(picks[j][leg]!=picks[k][leg]);
 // Compare independently built schedules for each seat, even with
 // identical starting cars. Fake descriptors never leave the given pool.
 DWORD pool[15],last=0;int changes=0;
 for(int count=2;count<=8;count++)for(int seed=1;seed<=64;seed++){
  for(int seat=0;seat<count;seat++){
   for(int j=0;j<count;j++)legs97(j)[0]=1+(seed%2?0:seat97(j,seat));
   for(int i=0;i<15;i++)pool[i]=i+1;
   assert(plan213(pool,15,count,seat,seed));
   for(int j=0;j<count;j++){
    DWORD *leg=legs97(j),id=seat97(j,seat);
    if(!seat)memcpy(picks[id],leg,12);
    else assert(!memcmp(picks[id],leg,12));
    assert(leg[1]!=leg[2]&&leg[1]!=leg[0]&&leg[2]!=leg[0]);
    for(int b=1;b<=2;b++){
     assert(leg[b]>=1&&leg[b]<=15);
     for(int k=0;k<j;k++)assert(leg[b]!=legs97(k)[b]);
     if(count==2)for(int k=0;k<2;k++){
      assert(leg[b]!=legs97(k)[0]);
      if(b==2)assert(leg[b]!=legs97(k)[1]);
     }
    }
   }
  }
  if(count==8){changes+=picks[0][1]!=last;last=picks[0][1];}
 }
 assert(changes>32);
 for(int j=0;j<8;j++)legs97(j)[0]=1+(j&1);
 pool[0]=1;pool[1]=2;
 assert(plan213(pool,2,8,0,123));
 for(int j=0;j<8;j++)assert(legs97(j)[1]==2-(j&1)&&legs97(j)[2]==legs97(j)[0]);
 puts("OK relay 448 grids, 2240 seat schedules, distinct replacements and two-model fallback");
 for(int j=0;j<8;j++)memcpy(legs97(j),picks[j],12);
 for(int length=1;length<=10;length++){
 init(3,240);humans=2;net=0;relayLaps22=length;
 float m[16]={1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1},v[]={0,0,30},stop[]={0,0,0};
 for(int n=0;n<600;n++)for(int j=0;j<8;j++){
  m[12]=j;m[14]=1.5f*n;
  race97(j,1,n/600.f,.05f,m,v);
  assert(!runner97(j)->active);
 }
 for(int lap=2;lap<=length;lap++){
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
  ghost.leg=length;assert(!accept97(&clone,&ghost));
  for(int n=0;n<1010;n++){
   m[12]=0;m[14]=relay.lead.m[14]-6;
   race97(0,lap,.1f,.05f,m,v);
   for(int j=1;j<8;j++)race97(j,lap,.1f,.05f,m,stop);
   if(n==100)assert(relay.completed==lap-1&&!relay.active&&!hud97(0,0,1)&&cpu91.active&&cpu91.left>44);
  }
  for(int j=0;j<8;j++)assert(runner97(j)->completed==lap-1&&!runner97(j)->active);
  ghost=encode97(&relay);assert(accept97(&clone,&ghost)&&!clone.active&&clone.completed==lap-1);
 }
 for(int j=0;j<8;j++){
  Relay91 *r=runner97(j);
  assert(r->completed==length-1&&reserve22(r->completed)<=2);
  race97(j,length+1,0,.05f,m,v);
  assert(!r->active&&r->completed==length-1);
 }
 }
 puts("OK relay 1..10 laps, eight seats, long-race replication and finish");
 init(3,240);
 for(int j=0;j<8;j++)assert(!runner97(j)->completed&&!counts97[j]);
 puts("OK 8 roster permutations, individual ghosts, switches on draft/timeout, split HUD and restart");
 return 0;
}
