#define main previous300
#include "testModels91.c"
#undef main
static Extra stockCars[35];
static Room97 testRoom;
static unsigned rounds,hits;
static BYTE drivers[8][80] __attribute__((aligned(16)));
static DWORD paints[8][9];
static int query300(int action,void *arg){
 if(action==196){*(Room97*)arg=testRoom;return 1;}
 if(action==214)return rounds;
 if(action==201){
  for(unsigned i=0;i<testRoom.total;i++)
   ((Paint98*)arg)[i]=(Paint98){0,1+seat97(i,testRoom.seat)};
  return 1;
 }
 return 0;
}
static void __stdcall mark300(float a,float b,float c,float d,float x,float y,float angle,DWORD tex,DWORD color){
 assert(tex==88&&x>.45f&&x<.55f&&y>.20f&&y<.99f);
 hits++;
}
static void views300(void){
 float front[16]={1,0,0,0,0,1,0,0,0,0,1,0,0,1,1,1};
 float back[16],chase[16],box[]={0,0,1,1};
 memcpy(back,front,64);back[0]=back[10]=-1;
 memcpy(chase,front,64);chase[14]=-6;
 for(int split=0;split<2;split++){
  reset49();
  for(int j=0;j<=split;j++){
   Relay91 *r=runner97(j);
   memcpy(r->player.m,front,64);memcpy(r->lead.m,front,64);
   r->player.m[12]=r->lead.m[12]=j*15;
   r->lead.m[14]=32;r->player.valid=r->lead.valid=r->active=1;
   front[12]=back[12]=chase[12]=j*15;
   sample300(chase,1.3f,1.7f,split);assert(!r->marker);
   sample300(back,1.3f,1.7f,split);assert(!r->marker);
   sample300(front,1.3f,1.7f,split);assert(r->marker==2);
   float y=r->markerY;
   sample300(back,1.3f,1.7f,split);assert(r->marker==2&&r->markerY==y);
   box[1]=j*.5f;box[3]=split?box[1]+.5f:1;
   forwardHUD300(r,box,88,mark300);assert(!r->marker);
   forwardHUD300(r,box,88,mark300);
   r->lead.m[14]=-2;
   sample300(front,1.3f,1.7f,split);assert(!r->marker);
   r->active=0;
   sample300(front,1.3f,1.7f,split);assert(!r->marker);
  }
 }
 assert(hits==12);
}
int main(void){
 static DWORD ctx[0xc00/4];
 DWORD db[]={0,35,(DWORD)stockCars,0};
 U(0x52f8b8)=(DWORD)db;U(0x52c5d0)=(DWORD)ctx;ctx[0]=5;
 raceBase=(DWORD)world;baseEvent=query300;
 views300();
 for(int i=0;i<35;i++){
  Extra *e=stockCars+i;
  U(e->node)=i;e->car[0]=i;U(e->node+12)=i==34?0:(DWORD)(e+1);
  U(e->car+0x140)=i>=31?5:1;U(e->car+0x174)=(DWORD)e->body;
  e->car[0x22]=8;
  for(int k=0;k<8;k++)U(e->car+0x4c+20*k)=k+1;
 }
 unsigned runs=0,exchanges=0;
 for(unsigned model=31;model<35;model++){
  DWORD plan[]={1,5,1,model+1};
  DWORD first=garage(60,(void*)5);
  assert(countGallery==4&&first==(DWORD)(stockCars+31));
  DWORD target=restrict300(first,stockPick300(plan));
  assert(target==(DWORD)(stockCars+model)&&countGallery==1&&!garage(61,(void*)target));
  assert(stockCars[model].car[0x22]==8);
  plan[0]=0;assert(!stockPick300(plan));
  plan[0]=1;plan[3]=31;assert(!stockPick300(plan));
  for(rounds=2;rounds<=9;rounds++)for(unsigned n=2;n<=8;n++)
  for(int role=-2;role<(int)n;role++){
   unsigned seat=role>0?role:0;
   testRoom=(Room97){12345+rounds,seat,rounds%2?2:n,n};
   U(world+0x1030)=role<0?0:role?2:1;
   ctx[0x58/4]=role==-1?2:1;
   localLaps22=rounds;same292=rounds&1;init(3,240);
   DWORD car=(DWORD)stockCars[model].car;
   for(unsigned j=0;j<n;j++){
    DWORD d=(DWORD)drivers[j],k=seat97(j,seat);
    U(d+12)=j+1==n?0:(DWORD)drivers[j+1];
    U(d+16)=k?(DWORD)stockCars[31+k%4].car:car;
    U(d+20)=!j||(role==-1&&j==1)?4:1;U(d+32)=j;
    U(d+16+0x24)=1+k;
   }
   assert(prepare57((DWORD)drivers)==(DWORD)load57);
   assert((DWORD)Event(199,load57)==(DWORD)load57&&rotation296.last>=rounds-1);
   for(unsigned j=0;j<n;j++){
    assert(U(drivers[j]+16)==car&&legs97(j)[0]==car);
    for(int leg=1;leg<=2;leg++)assert(legs97(j)[leg]==car&&load57[2*j+leg-1].car==car);
   }
   for(unsigned b=1;b<rounds;b++){
    unsigned mask=0;
    for(unsigned j=0;j<n;j++){
     unsigned k=seat97(j,seat);
     assert(rotation296.deck[j][b]==car&&palette296[j][b].car==car);
     DWORD paint=pick293(&palette296[j][b],0);
     assert(paint>=1&&paint<=8&&!(mask&(1u<<paint)));mask|=1u<<paint;
     if(!role)paints[k][b]=paint;
     if(role>0&&role<(int)testRoom.players)assert(paints[k][b]==paint);
     exchanges++;
    }
   }
   runs++;
  }
 }
 printf("OK 300: Stock A-D, %u grids, %u exchanges, independent colours, solo/split/LAN, forward and rear passes\n",runs,exchanges);
 return 0;
}

