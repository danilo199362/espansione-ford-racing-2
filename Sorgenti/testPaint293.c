// Exercise the actual race selectors, including each ghost-to-live transition.
#define main previous98
#include "testPaint98.c"
#undef main
static Room97 room293;
static Extra stock293;
static int __cdecl query293(int e,void *arg){
 if(e==196){*(Room97*)arg=room293;return 1;}
 return query98(e,arg);
}
static BYTE ghost293[16][0x300],draw293[16][0x100];
static DWORD node293[16][2],ref293[9][8];
static DWORD bank293(unsigned paint){return (1+paint)<<20;}
int main(void){
 raceBase=(DWORD)world;baseEvent=query293;ctx98=(DWORD)context98;
 enabled=1;mode=3;
 Extra *start=variants+23,*imp=variants+19;
 for(int i=0;i<24;i++){
  Extra *v=variants+i;
  sprintf((char*)v->body+0x58,"X%02d",i);
  U(v->car+0x174)=(DWORD)v->body;
 }
 DWORD native=(DWORD)stock293.car;
 U(native+0x174)=(DWORD)stock293.body;
 stock293.car[0x22]=4;
 for(int a=0;a<4;a++)U(native+0x4c+20*a)=1+a*3;
 for(int t=0;t<16;t++){
  load57[t].node[3]=t==15?(DWORD)entrants98:(DWORD)(load57+t+1);
  node293[t][1]=(DWORD)ghost293[t];
  U(ghost293[t]+0xac)=(DWORD)draw293[t];U(ghost293[t]+0x120)=0x524c5900+t;
 }
 int tested=0,rerolled=0;
 for(unsigned field=0;field<2;field++)for(unsigned run=1;run<=24;run++)
 for(int role=-2;role<7;role++){
  unsigned seat=role>0?role:0,people=role==-2?1:role==-1?2:7;
  U(world+0x1030)=role<0?0:role?2:1;
  U(ctx98+0xb80)=role==-1?3:0;
  room293=(Room97){run*7001,seat,people,8};
  colour24[23]=0;splitColours98[0][23]=0;splitColours98[1][23]=1;
  reset49();
  for(unsigned j=0;j<8;j++){
   unsigned k=seat97(j,seat);
   BYTE *n=entrants98[j];
   U(n+12)=j<7?(DWORD)entrants98[j+1]:0;
   U(n+16)=(DWORD)start->car;U(n+20)=j<2&&k<people?4:1;U(n+32)=j;
   plan98[j]=(Paint98){123,k<people?k%4:0};
   for(unsigned b=0;b<2;b++){
    unsigned t=2*j+b;
    load57[t].car=legs97(j)[1+b]=(b^(field&&(k&1)))?native:(DWORD)imp->car;
   }
  }
  DWORD out=Event(199,load57);
  assert(used98==6&&out!=(DWORD)load57);
  for(unsigned q=0;q<used98;q++){
   Skin98 *s=skins98+q;
   assert(texture98(s->path)==format98[s->paint]);
   U(s->visual.body+0x6c)=bank293(s->paint);
  }
  assert(texture98("3ddata\\cars\\X19")==format98[primary293[19]]);
  U(imp->body+0x6c)=bank293(primary293[19]);
  unsigned mask=0;
  for(unsigned j=0;j<8;j++){
   unsigned k=seat97(j,seat);
   DWORD d=(DWORD)entrants98[j]+16;
   DWORD visual=Event(200,(void*)d);
   unsigned paint=visual?(U(U(visual+0x174)+0x6c)>>20)-1:0;
   assert(paint<4&&U(d)==(DWORD)start->car);
   if(k<people)assert(paint==k%4);
   if(role<=0)ref293[0][k]=paint;else assert(ref293[0][k]==paint);
   mask|=1u<<paint;
  }
  assert(mask==15&&!loading293&&colour24[23]==0);
  for(int lap=2;lap<=9;lap++){
   unsigned colors[2]={0};
   for(unsigned j=0;j<8;j++){
    unsigned k=seat97(j,seat),leg=reserve22(lap-1),t=j*2+leg-1;
    Relay91 *r=runner97(j);r->player.valid=r->lead.valid=r->active=1;r->lap=lap;
    BYTE props[0x140]={0},id=j;
    DWORD seatPtr=(DWORD)&id;U(props+0xc8)=(DWORD)&seatPtr;
    DWORD expected=pick293(&reserve293[t],(lap-2)/2);
    if(lap<=3){
     DWORD chosen=Event(leg==1?187:193,props);
     DWORD material=Event(216+leg,props);
     if(load57[t].car==native){
      assert(chosen==(DWORD)stock293.body&&material==expected);
     }else{
      assert(U(chosen+0x6c)==bank293(expected)&&!material);
     }
    }
    assert(Event(184,node293[t])==0x3ee66666);
    DWORD actor=(DWORD)draw293[t];
    unsigned stock=load57[t].car==native;
    unsigned paint=stock?(U(actor+0x6c)-1)/3:(U(actor+4)>>20)-1;
    assert(paint<4&&applied293[t]==lap-1);
    colors[stock]|=1u<<paint;
    if(role<=0){
     if(lap>3&&paint!=ref293[lap-3][k])rerolled++;
     ref293[lap-1][k]=paint;
    }else assert(paint==ref293[lap-1][k]);
    // Simulate FR2 restoring the shared default when transferring control.
    if(stock)U(actor+0x6c)=0;else U(actor+4)=bank293((paint+1)%4);
    complete91(r);r->applied=leg;
    assert(Event(184,node293[t])==0x3f800000);
    assert(paint==(stock?(U(actor+0x6c)-1)/3:(U(actor+4)>>20)-1));
    tested++;
   }
   assert(field?(colors[0]==15&&colors[1]==15):(colors[(lap-2)%2]==15));
  }
 }
 assert(rerolled>1000);
 // Ordinary offline races use the same event, even without Relay reserves.
 U(world+0x1030)=0;U(ctx98+0xb80)=0;
 for(mode=0;mode<10;mode++){
  for(int j=0;j<8;j++){
   BYTE *n=entrants98[j];U(n+16)=native;U(n+20)=j?1:4;U(n+16+0x24)=4;
  }
  assert((DWORD)Event(199,entrants98)==(DWORD)entrants98&&!used98);
  unsigned mask=0;
  for(int j=0;j<8;j++){
   DWORD d=(DWORD)entrants98[j]+16;assert(!Event(200,(void*)d));
   DWORD p=U(d+0x24);
   assert(p<=10&&p%3==1);
   if(!j)assert(p==4);
   if(j>0&&j<4)assert(p!=4);
   mask|=1u<<p;
  }
  assert(mask==0x492);
 }
 for(int i=0;i<24;i++){
  for(int j=0;j<8;j++)U(entrants98[j]+16)=(DWORD)variants[i].car;
  Event(199,entrants98);
  assert(used98==count24(i)-1&&!byDriver98[0]);
  for(int j=1;j<8;j++)assert(grid293[j].colour[0]<count24(i));
 }
 printf("OK 294: %d Relay ghost/live pairs, Same/Mixed, solo/split/LAN, 10 mode values, 24 imported palettes\n",tested);
 return 0;
}

