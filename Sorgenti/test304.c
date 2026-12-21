#define main testBase304
#include "testModels91.c"
#undef main
static BYTE rigid[8][0x700],drive[8][0x150],props[8][0x240],packet[7];
static DWORD carEntity[8][2];
static BYTE *flags(unsigned j){return (BYTE*)&U(0x78e7c0+0x14c*j+0x12c);}
static int exchange304(int action,void *entity){
 assert(action==9);
 BYTE *p=((BYTE**)entity)[1],*w=*(BYTE**)(p+0xc8);
 unsigned j=**(BYTE**)w;
 if(!j)memcpy(packet,flags(j),7);
 else if(j<room97.players)memcpy(flags(j),packet,7);
 return 91;
}
static void setup304(void){
 raceBase=(DWORD)world;baseEvent=exchange304;
 for(int j=0;j<8;j++){
  BYTE *p=props[j],*w=drive[j],*b=rigid[j];
  DWORD slot=0x78e7c0+j*0x14c;
  U(slot)=U(w)=(DWORD)b;*b=j;
  carEntity[j][1]=(DWORD)p;U(b+8)=(DWORD)carEntity[j];U(p+0xc8)=(DWORD)w;
  U(p+0xcc)=(DWORD)p;U(p+0x134)=(DWORD)model[0];
  U(slot+0xc4)=(DWORD)component[0];*(float*)(component[0]+0x2c)=8000;
  memset(flags(j),1,7);
 }
}
static void humanStep(unsigned j,float speed,float rpm,float gas,int gear,float dt){
 BYTE *w=drive[j],*b=rigid[j];
 *(float*)(b+0x638)=speed;*(float*)(w+0x30)=gas;
 *(float*)(w+0x70)=rpm;w[0x11]=(BYTE)gear;
 sampleHuman302(j,props[j],b,w,dt);
 assert(*(float*)(b+0x638)==speed&&*(float*)(w+0x70)==rpm&&w[0x11]==(BYTE)gear);
}
int main(void){
 int packets=0;
 setup304();
 for(int hz=30;hz<=240;hz*=2){
  float dt=1.f/hz;
  for(unsigned change=0;change<=8;change++)for(int kind=0;kind<=4;kind++){
   init(change?3:kind%2,220);started=1;net=mode+1;humans=2;
   room97=(Room97){1,kind,8,8};
   for(unsigned j=0;j<8;j++)runner97(j)->appliedChange985=change;
   int count=0,last=0;
   float rpm=(float[]){5900,6200,7150,7860,7600}[kind];
   humanStep(0,40,rpm,1,3,dt);
   for(int t=0;t<hz;t++){
    int shift=kind==4;
    humanStep(0,40+(shift?1:-1)*t*6*dt,shift?5100:rpm,shift?1:0,shift?4:3,dt);
    int now=fire987[0].lift.phase;
    if(now&&!last)count++;
    last=now;
    assert(dispatch304(carEntity[0])==91&&flags(0)[2]==1);
    for(unsigned j=1;j<8;j++){
     assert(dispatch304(carEntity[j])==91);
     humanStep(j,30+t*dt,3000,0,1,dt);
     assert(fire987[j].lift.phase==now);
     for(int k=0;k<7;k++)assert(flags(j)[k]==1);
     packets++;
    }
   }
   assert(count==(kind==4?1:kind));
  }
  Lift302 f={0};
  advance304(&f,0,4,50,7800,8000,1,dt);
  for(int t=0;t<hz;t++){advance304(&f,0,4,50,7800,8000,0,dt);assert(!f.phase);}
  advance304(&f,0,4,48,7800,8000,0,dt);assert(!f.phase);
  advance304(&f,0,4,51,7800,8000,1,dt);
  advance304(&f,0,4,50,7800,8000,0,dt);assert(f.phase);
  advance304(&f,0,4,51,7800,8000,1,dt);assert(!f.phase);
  advance304(&f,0,3,49,7800,8000,0,dt);assert(!f.phase);
  advance304(&f,0,255,41,7800,8000,1,dt);assert(!f.phase);
  advance304(&f,1,3,40,7800,8000,0,dt);assert(!f.phase);
  receive304(&f,1,pack304(0,2),dt);assert(!f.phase);
  for(int k=0;k<hz;k++)receive304(&f,1,pack304(1,2),dt);
  assert(!f.phase);
  room97.players=2;flags(3)[2]=0;
  assert(dispatch304(carEntity[3])==91&&!flags(3)[2]);
  flags(3)[2]=1;
  drive[0][4]=8;*(float*)(drive[0]+0x14)=1;
  humanStep(0,40,7800,1,3,dt);
  humanStep(0,39,7800,0,3,dt);assert(!fire987[0].lift.phase);
  drive[0][4]=0;
 }
 printf("OK 304: human shifts, lift counts 0/1/2/3, power return, repeated packets, 30-240Hz, %d remote samples\n",packets);
 return 0;
}
