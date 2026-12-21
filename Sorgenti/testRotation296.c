// Execute the race list, ghost visibility, handover, paint and engine paths.
#define main prior296
#include "testModels91.c"
#undef main
#undef assert
#define assert(x) do{if(!(x)){fprintf(stderr,"296 failed at %d: %s\n",__LINE__,#x);return 1;}}while(0)
static Extra native296[35];
static Room97 room296;
static int query296(int id,void *arg){
 if(id==196){*(Room97*)arg=room296;return 1;}
 if(id==201){memset(arg,0,sizeof(Paint98)*8);return 1;}
 if(id==214)return 9;
 return 0;
}
static BYTE entrants296[8][80] __attribute__((aligned(16)));
static BYTE ghost296[16][0x15440],draw296[8][9][0x100];
static DWORD ref296[8][9][2],nodes296[16][2];
static DWORD car296(int m){return (DWORD)(m<8?native296[m].car:variants[(int[]){6,7,8,10,21}[m-8]].car);}
static int cycles985(void){
 unsigned schedules=0,all[14]={0};
 for(int n=2;n<=13;n++)for(int field=0;field<2;field++)
 for(int laps=2;laps<=9;laps++)for(int drivers=2;drivers<=8;drivers++)
 for(int seed=1;seed<=32;seed++){
  DWORD pool[13];for(int i=0;i<n;i++)pool[i]=car296(i);
  same292=field;
  for(int j=0;j<drivers;j++){
   legs97(j)[0]=pool[field?0:(seed%3==0?0:j%n)];
  }
  candidates296(pool,n,drivers,0,seed*12839u);
  assert(plan296(laps)&&rotation296.last>=laps-1);
  for(int j=0;j<drivers;j++){
   DWORD *row=rotation296.deck[j];
   assert(row[0]==legs97(j)[0]);
   for(int b=1;b<laps;b++){
    int i=index296(pool,n,row[b]);
    assert(i<n);
    if(field)assert(row[b]==rotation296.deck[0][b]);
    if(field&&b==1)all[n]|=1u<<i;
    for(int q=0;q<b;q++){
     if(q/n==b/n||((b-q)<=3&&(b-q)<n))assert(row[q]!=row[b]);
    }
   }
  }
  schedules++;
 }
 for(int n=2;n<=13;n++)assert(__builtin_popcount(all[n])>=(n<5?n-1:4));
 printf("OK 985: %u schedules, classes 2..13, 2..9 laps, 2..8 drivers, full cycles and recent-model exclusion\n",schedules);
 return 0;
}
int main(void){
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
 assert(!cycles985());
 component[0][0x14]=7;
 unsigned tested=0,puma=0,movie=0,painted=0,fieldMask[2]={0},identical=0;
 for(unsigned field=0;field<2;field++)for(unsigned total=2;total<=8;total++)
 for(unsigned seed=1;seed<=32;seed++)for(int role=-2;role<(int)total;role++){
  unsigned seat=role>0?role:0;
  U(world+0x1030)=role<0?0:role?2:1;
  ctx[0x58/4]=role==-1?2:1;
  room296=(Room97){seed*4177,seat,total,total};
  localLaps22=9;selection=3;same292=field;
  init(3,240);relayLaps22=9;
  for(unsigned j=0;j<total;j++){
   DWORD d=(DWORD)entrants296[j],k=seat97(j,seat);
   U(d+12)=j+1==total?0:(DWORD)entrants296[j+1];
   U(d+16)=car296(field?0:seed%4==0?0:seed%4==1?k%3:k);U(d+20)=j==0||(role==-1&&j==1)?4:1;U(d+32)=j;
  }
  assert(prepare57((DWORD)entrants296)==(DWORD)load57);
  DWORD list=Event(199,load57);
  assert(rotation296.last==8);
  int links=0;DWORD loaded[11];int size=0;
  for(DWORD q=list;q;q=U(q+12)){
   DWORD c=U(q+16);assert(++links<48&&c);
   if(index296(loaded,size,c)==size){assert(size<11);loaded[size++]=c;}
  }
  for(unsigned z=0;z<used98;z++)U(skins98[z].visual.body+0x6c)=(1+skins98[z].paint)<<20;
  for(int m=8;m<13;m++)U(U(car296(m)+0x174)+0x6c)=(1+primary293[variantId((void*)car296(m))])<<20;
  U(0x794108)=total*2;
  for(unsigned j=0;j<total;j++){
   Relay91 *r=runner97(j);r->models[0]=(DWORD)draw296[j][0];r->player.valid=1;
   for(int b=1;b<=8;b++){
    DWORD a=(DWORD)draw296[j][b];
    U(a+4)=0;U(a+0x6c)=0;
    if(b>2){visual296[j][b].actor=a;visual296[j][b].wheels[0]=b;continue;}
    int t=2*j+b-1;DWORD entry=0x78ff60+0x164*t;
    U(entry)=a;U(entry+12)=(DWORD)nodes296[t];
    nodes296[t][1]=(DWORD)ghost296[t];U(ghost296[t]+0xac)=a;U(ghost296[t]+0x120)=0x524c5900+t;
    assert(!Event(184,nodes296[t])); // initial invisible holder
   }
  }
  for(int b=1;b<=8;b++){
   DWORD cars=0,paints=0;
   for(int j=total-1;j>=0;j--){
    unsigned k=seat97(j,seat);
    int leg=reserve22(b),t=2*j+leg-1;
    Relay91 *r=runner97(j);r->active=1;r->lap=b+1;r->lead.valid=1;
    DWORD c=rotation296.deck[j][b],a=(DWORD)draw296[j][b];
    int m=0;while(m<13&&car296(m)!=c)m++;
    assert(m<13&&index296(loaded,size,c)<size);
    assert(index296(rotation296.deck[j],b,c)==b);
    if(field)assert(c==rotation296.deck[0][b]);
    if(!field&&cars&(1u<<m))identical++;
    cars|=1u<<m;fieldMask[field]|=1u<<m;
    // Exercise both callback interleavings. Suppress every second
    // ghost after registration, as in the reported nine-lap run.
    BYTE props[0x300]={0},drive[0x200]={0};
    if(b&1)assert(Event(184,nodes296[t])==0x3ee66666);
    else swap57(props,drive,r);
    assert(applied293[t]==b&&live296[t]==b);
    assert(legs97(j)[leg]==c&&r->models[leg]==a&&U(ghost296[t]+0xac)==a);
    assert(render51(a)==a);
    if(b>2)assert(ghost296[t][0xb0]==b);
    unsigned paint=m<8?U(a+0x6c):(U(a+4)>>20)-1;
    assert(paint<13);paints|=1u<<paint;
    if(role<=0){ref296[k][b][0]=c;ref296[k][b][1]=paint;}
    else assert(c==ref296[k][b][0]&&paint==ref296[k][b][1]);
    complete91(r);
    // A LAN update can jump two exchanges while keeping the same holder.
    if(role>0&&b>2&&seed%3==0){
     r->applied=leg;r->appliedChange985=b-2;
    }
    swap57(props,drive,r);
    assert(r->appliedChange985==b);
    assert(r->applied==leg&&U(props+0x134)==c&&render51(r->models[0])==a);
    if(b&1)assert(Event(184,nodes296[t])==0x3f800000);
    else assert(Event(185,(void*)r->models[0])==a);
    assert(paint==(m<8?U(a+0x6c):(U(a+4)>>20)-1));
    tested++;
   }
   for(unsigned j=0;j<total;j++){
    Palette293 *p=&palette296[j][b];
    unsigned lo=99,hi=0;
    for(unsigned a=0;a<p->n;a++){
     unsigned uses=0;
     for(unsigned k=0;k<total;k++){
      Palette293 *other=&palette296[k][b];
      if(other->car==p->car&&pick293(other,0)==p->colour[a])uses++;
     }
     if(uses<lo)lo=uses;
     if(uses>hi)hi=uses;
    }
    assert(hi<=lo+1);
   }
   if(field){
    if(cars==(1u<<10)){assert(paints==1);puma++;}
    else if(cars==(1u<<7)){assert(paints==2);movie++;}
    else{assert(__builtin_popcount(paints)>=2);painted++;}
   }
  }
 }
 assert(!identical);
 assert(fieldMask[0]==8191&&fieldMask[1]==8190&&movie&&puma&&painted);
 printf("OK 296: %u exchanges, nine distinct Modern cars per driver, solo/split/LAN, Same and Mixed. Single paints Puma %u, Movie %u, multicolour %u. Mixed overlaps %u\n",tested,puma,movie,painted,identical);
 return 0;
}
