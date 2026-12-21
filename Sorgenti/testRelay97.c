// No game or profile access. Simulate all permutations of the race order.
#define main legacy97
#include "testModels91.c"
#undef main
#undef assert
#define assert(x) do{if(!(x)){fprintf(stderr,"failed at %d: %s\n",__LINE__,#x);return 1;}}while(0)
static Extra originals[35];
static BYTE grid97[8][64] __attribute__((aligned(16)));
static Room97 testRoom292;
static DWORD testField292;
static int __cdecl network292(int a,void *entity){
 if(a==196){*(Room97*)entity=testRoom292;return 1;}
 if(a!=17)return 0;
 DWORD *t=(DWORD*)((DWORD*)entity)[2];t[61]=testField292;
 return 2;
}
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
  for(int n=0;n<610;n++){
   m[12]=0;m[14]=relay.lead.m[14]-6;
   race97(0,lap,.1f,.05f,m,v);
   for(int j=1;j<8;j++)race97(j,lap,.1f,.05f,m,stop);
   if(n==100)assert(relay.completed==lap-1&&!relay.active&&!hud97(0,0,1)&&cpu91.active&&cpu91.left>24&&fabsf(cpu91.left+cpu91.bonus-24.9f)<.01f);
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
 static DWORD ctx[0xc00/4];
 DWORD t[82]={37,4,39};t[22]=40;t[62]=26;t[81]=2;
 U(0x52c5d0)=(DWORD)ctx;ctx[0]=5;ctx[0x58/4]=1;
 selection=3;
 for(int k=0;k<2;k++){
  t[21]=k?10:1;t[41]=k?8:0;
  Event(180,t);assert(t[21]==(k?9:2)&&t[41]==(k?7:1));
 }
 ctx[0x58/4]=2;t[21]=1;t[41]=4;Event(180,t);
 assert(t[21]==1&&t[41]==0);
 ctx[0x58/4]=1;
 for(int bots=7;bots>=1;bots--)for(int length=2;length<=9;length++){
  selection=3;t[21]=length;t[41]=bots;
  Event(180,t);assert(t[21]==length&&t[41]==bots&&localLaps22==length);
  for(int j=0;j<=bots;j++){
   BYTE *entry=grid97[j];
   U(entry+12)=j<bots?(DWORD)grid97[j+1]:0;
   U(entry+16)=(DWORD)originals[j].car;
   U(entry+20)=j?1:4;U(entry+32)=j;
  }
  DWORD q=prepare57((DWORD)grid97);
  assert(q==(DWORD)load57&&soloGrid291==(bots>1));
  for(int j=0;j<=bots;j++)for(int b=1;b<=2;b++){
   assert(legs97(j)[0]==(DWORD)originals[j].car&&U(q+16)==legs97(j)[b]);q=U(q+12);
  }
  assert(q==(DWORD)grid97);
  if(bots==1)continue; // paired chase covered by test91
  init(3,240);humans=1;net=0;relayLaps22=localLaps22;
  float m[16]={1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1},speed[]={0,0,30};
  for(int n=0;n<600;n++)for(int j=0;j<=bots;j++){
   m[12]=j;m[14]=1.5f*n;race97(j,1,n/600.f,.05f,m,speed);
   assert(!runner97(j)->active);
  }
  for(int lap=2;lap<=length;lap++)for(int j=0;j<=bots;j++){
   Relay91 *r=runner97(j);
   m[12]=j;m[14]=0;race97(j,lap,0,.05f,m,speed);
   assert(r->active&&r->lap==lap&&r->lead.valid);
   for(int n=0;n<150&&r->active;n++){
    m[12]=r->lead.m[12];m[14]=r->lead.m[14]-6;
    race97(j,lap,.1f,.05f,m,speed);
   }
   assert(!r->active&&r->completed==lap-1);
  }
  for(int j=0;j<=bots;j++){
   race97(j,length+1,0,.05f,m,speed);
   assert(!runner97(j)->active&&runner97(j)->completed==length-1);
  }
 }
 puts("OK Solo Relay 56 option pairs, reserve lists, individual exchanges and last lap");
 // Same is an explicit setting. Even identical starters can request Mixed.
 t[42]=41;component[0][0x14]=7;
 // Body +0x14 is a parent pointer, unlike the gear count at gear +0x14.
 for(int i=0;i<35;i++)U(originals[i].car+0x174)=(DWORD)body[0];
 for(int bots=1;bots<=7;bots++)for(int length=2;length<=9;length++){
  selection=3;t[21]=length;t[41]=bots;t[61]=2;
  Event(180,t);assert(same292);
  for(int j=0;j<=bots;j++){
   BYTE *entry=grid97[j];
   U(entry+12)=j<bots?(DWORD)grid97[j+1]:0;
   U(entry+16)=(DWORD)originals[0].car;
   U(entry+20)=j?1:4;U(entry+32)=j;
  }
  for(int retry=0;retry<2;retry++){
   init(3,240);humans=1;net=0;relayLaps22=length;
   DWORD q=prepare57((DWORD)grid97);
   assert(q==(DWORD)load57&&soloGrid291==(bots>1));
   assert(legs57[1]!=legs57[0]&&legs57[2]!=legs57[0]&&legs57[1]!=legs57[2]);
   for(int j=0;j<=bots;j++)for(int b=1;b<=2;b++){
    assert(legs97(j)[b]==legs57[b]&&U(q+16)==legs57[b]);q=U(q+12);
    runner97(j)->models[b]=1+2*j+b;
   }
   assert(q==(DWORD)grid97);
   for(int lap=2;lap<=length;lap++)for(int j=bots;j>=0;j--){
    Relay91 *r=runner97(j);r->lap=lap;complete91(r);
    BYTE props[0x300]={0},drive[0x200]={0};
    swap57(props,drive,r);
    assert(r->applied==reserve22(lap-1));
    assert(U(props+0x134)==legs57[reserve22(lap-1)]);
    assert(U(0x78e7c0+j*0x14c+0xb0)==U(props+0x134));
   }
  }
  t[61]=1;Event(180,t);assert(!same292);
  assert(prepare57((DWORD)grid97)==(DWORD)load57);
  for(int b=1;b<=2;b++){
   int unique=0;
   for(int j=0;j<=bots;j++){
    int k=0;while(k<j&&legs97(k)[b]!=legs97(j)[b])k++;
    if(k==j)unique++;
   }
   // Eight models in this class, minus the common starting model.
   assert(unique==(bots==7?7:bots+1));
  }
 }
 puts("OK Same/Mixed solo 56 grids, retries, actual swaps per slot");
 ctx[0x58/4]=2;U(grid97[1]+12)=0;U(grid97[1]+16)=(DWORD)originals[1].car;
 t[61]=2;Event(180,t);assert(same292&&prepare57((DWORD)grid97)==(DWORD)load57);
 for(int b=1;b<=2;b++)assert(legs57[b]==other91[b]&&legs57[b]!=legs57[0]&&legs57[b]!=other91[0]);
 ctx[0x58/4]=1;
 DWORD args[]={37,2,(DWORD)t};baseEvent=network292;
 for(int total=2;total<=8;total++)for(int seed=1;seed<=32;seed++){
  DWORD expected[3]={0};
  for(int seat=0;seat<total;seat++){
   U(raceBase+0x1030)=seat?2:1;
   testRoom292=(Room97){seed,seat,2,total};
   t[61]=1;testField292=2;
   assert(Event(17,args)==2&&same292);
   for(int j=0;j<total;j++){
    U(grid97[j]+12)=j+1<total?(DWORD)grid97[j+1]:0;
    U(grid97[j]+16)=(DWORD)originals[seat97(j,seat)].car;
   }
   assert(prepare57((DWORD)grid97)==(DWORD)load57);
   for(int b=1;b<=2;b++){
    if(!seat)expected[b]=legs57[b];
    for(int j=0;j<total;j++)assert(legs97(j)[b]==expected[b]);
   }
   assert(expected[1]!=(DWORD)originals[0].car&&expected[2]!=expected[1]);
   testField292=1;assert(Event(17,args)==2&&!same292);
   assert(prepare57((DWORD)grid97)==(DWORD)load57&&legs57[1]!=other91[1]);
  }
 }
 same292=1;
 for(int j=0;j<8;j++)legs97(j)[0]=1;
 pool[0]=1;pool[1]=2;
 assert(schedule292(pool,2,8,0,123));
 for(int j=0;j<8;j++)assert(legs97(j)[1]==2&&legs97(j)[2]==1);
 puts("OK Same/Mixed split, LAN commit and 1120 seat schedules, two-model class");

 return 0;
}
