#define TEST303
#define main unused303
#include "testModels91.c"
#undef main
#undef assert
#define assert(x) do { if(!(x)){fprintf(stderr,"Replay assertion line %d: %s\n",__LINE__,#x);return 1;} }while(0)
static Extra native296[35];
static int query296(int id,void *arg){
 if(id==196){*(Room97*)arg=(Room97){0};return 1;}
 if(id==201){memset(arg,0,sizeof(Paint98)*8);return 1;}
 if(id==214)return 9;
 return 0;
}
static BYTE entrants296[8][80] __attribute__((aligned(16)));


static DWORD car296(int m){return (DWORD)(m<8?native296[m].car:variants[(int[]){6,7,8,10,21}[m-8]].car);}
static DWORD ctrl[4];
static BYTE chassis303[8][0x700],driver303[8][0x200];
static int check303(void){
 for(int id=1;id<=3;id++){
  net=0;humans=1;init(id,100);relayLaps22=9;ctrl[2]=0;ctrl[3]=1;
  begin303("OVAL2",0);assert(tape303.active&&!playing303());
  assert(!step303(0,chassis303[0],driver303[0]));
  ctrl[3]=2;
  for(unsigned t=0;t<72000;t++)for(unsigned j=0;j<8;j++){
   BYTE *b=chassis303[j],*p=driver303[j];
   U(b+0x5e8)=t+j;U(b+0x638)=t*9+j;U(b+0x588)=t*7;
   U(p+0x10)=t%100<<16;U(p+0x68)=t+34;U(p+0x44)=j*200+t;
   U(b+0x38)=t+1;p[0x12e]=t/8000+1;
   Keys303 *k=step303(j,b,p);assert(k);
   k->turbo=(t%2048)==33;k->held=t%31;
   if(id==3){
    Relay91 *r=runner97(j);int lead=t>=8000&&t%8000<1300;
    r->lap=t/8000+1;r->completed=r->lap-1-lead;
    r->active=r->lead.valid=lead;r->lead.m[0]=r->lead.m[5]=r->lead.m[10]=1;
    r->lead.m[12]=(float)t;r->lead.m[14]=(float)j;
    handover303(k,r);
   }
  }

  for(int replay=0;replay<2;replay++){
   ctrl[2]=1;ctrl[3]=1;begin303("OVAL2",0);assert(playing303());
   assert(!step303(0,chassis303[0],driver303[0]));
   ctrl[3]=3;
   for(unsigned t=0;t<72000;t++)for(int j=7;j>=0;j--){
    BYTE *b=chassis303[j],*p=driver303[j];
    U(b+0x5e8)=0xdead;U(p+0xc8)=0x1254;U(b+8)=445;
    Keys303 *k=step303(j,b,p);assert(k);
    assert(k->turbo==((t%2048)==33)&&k->held==t%31);
    if(id==3){
     Relay91 *r=runner97(j);int lead=t>=8000&&t%8000<1300;
     r->completed=replay?8:0;r->active=!lead;r->lead.valid=0;
     handover303(k,r);
     assert(r->active==lead&&r->lap==t/8000+1&&r->completed==t/8000-lead);
     assert(r->lead.valid==lead);
     if(lead)assert(r->lead.m[12]==(float)t&&r->lead.m[14]==(float)j);
    }
    assert(U(p+0xc8)==0x1254&&U(b+8)==445);
    if(!(t%4)){
     assert(U(b+0x5e8)==t+j&&U(b+0x638)==t*9+j&&U(b+0x588)==t*7);
     assert(U(b+0x38)==t+1&&p[0x12e]==t/8000+1&&U(p+0x44)==j*200+t);
     assert(U(p+0x68)==t+34&&U(p+0x10)==(t%100<<16));
    }
   }
   assert(!step303(0,chassis303[0],driver303[0]));
  }
  begin303("OVAL2",1);assert(!playing303());
  begin303("OTHER",0);assert(!playing303());
  ctrl[2]=0;ctrl[3]=1;begin303("OVAL2",0);assert(!tape303.lane[0].count);
 }
 net=4;begin303("OVAL2",0);assert(!tape303.active);
 net=0;humans=2;begin303("OVAL2",0);assert(!tape303.active);
 humans=1;init(0,100);begin303("OVAL2",0);assert(!tape303.active);
 return 0;
}
int main(void){
 U(0x52febc)=(DWORD)ctrl;
 assert(!check303());
 static DWORD ctx[0xc00/4];
 DWORD db[]={0,35,(DWORD)native296,0};
 U(0x52f8b8)=(DWORD)db;U(0x52c5d0)=(DWORD)ctx;ctx[0]=5;ctx[0x58/4]=1;
 raceBase=(DWORD)world;baseEvent=query296;
 for(int m=0;m<35;m++)U(native296[m].node+12)=m==34?0:(DWORD)&native296[m+1];
 for(int m=0;m<13;m++){
  DWORD c=car296(m);Extra *e=(Extra*)(c-16);
  for(int n=0x174;n<=0x19c;n+=4)U(c+n)=(DWORD)component[0];
  U(c+0x174)=(DWORD)e->body;U(c+0x140)=2;
  *(BYTE*)(c+0x22)=m==7?1:4;
  for(int i=0;i<4;i++)U(c+0x4c+20*i)=1+3*i;
  int imp=variantId((void*)c);
  if(imp>=0){ready27|=1u<<imp;local97.node[imp]=c;}
 }


 component[0][0x14]=7;
 DWORD ref[8][9][2],lastSeed=0;
 int runs=0;
 for(unsigned field=0;field<2;field++)for(unsigned total=2;total<=8;total++)
 for(unsigned laps=2;laps<=9;laps++)for(int cycle=0;cycle<3;cycle++){
  init(3,240);selection=3;
  same292=cycle?!field:field;
  localLaps22=relayLaps22=cycle?3:laps;
  ctrl[2]=cycle?1:0;ctrl[3]=1;
  begin303("OVAL2",0);assert(playing303()==!!cycle);
  assert(same292==field&&relayLaps22==laps);
  for(unsigned j=0;j<total;j++){
   DWORD d=(DWORD)entrants296[j];
   U(d+12)=j+1==total?0:(DWORD)entrants296[j+1];
   U(d+16)=car296(field?0:j);U(d+20)=j==0?4:1;U(d+32)=j;
  }
  assert(prepare57((DWORD)entrants296)==(DWORD)load57);
  assert(Event(199,load57));
  assert(rotation296.last==(laps==2?2:laps-1));
  if(!cycle)assert(tape303.rotation!=lastSeed);
  lastSeed=tape303.rotation;
  for(unsigned j=0;j<total;j++)for(unsigned b=1;b<laps;b++){
   DWORD c=rotation296.deck[j][b],color=pick293(&palette296[j][b],0);
   if(!cycle){ref[j][b][0]=c;ref[j][b][1]=color;}
   else assert(ref[j][b][0]==c&&ref[j][b][1]==color);
  }
  ctrl[3]=cycle?3:2;
  assert(step303(0,chassis303[0],driver303[0]));runs++;
  tape303.active=0;
 }
 discard303();
 printf("OK 303: solo replay, %d Relay grids, 3 modes x 72000 ticks x 8 slots, two playbacks.\n",runs);
 return 0;
}

