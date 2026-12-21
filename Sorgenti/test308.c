#define TEST308
#include "test307.c"
#undef main
static float hubsLive[4][2][16];
static DWORD lists308[4][2];
static void attach308(BYTE *records){
 for(unsigned k=0;k<4;k++){
  records[k*0x1c]=2;
  for(unsigned l=0;l<2;l++)lists308[k][l]=(DWORD)hubsLive[k][l];
  U(records+k*0x1c+4)=(DWORD)lists308[k];
 }
}
static Hub60 animated308(const Hub60 *base,int level,float front,float rear){
 Hub60 h=*base;
 for(int k=0;k<4;k++){
  h.xyz[k][1]+=k<2?front:rear;
  memcpy(&hubsLive[k][level][3],h.xyz[k],12);
 }
 return h;
}
#ifndef ROUTE308
int main(void){
 raceBase=(DWORD)world;baseEvent=empty91;probe994=surface307;init(3,240);
 patchDraw=NULL;humans=1;
 U(rigid307+0x6d8)=(DWORD)touch307;
 for(unsigned i=0;i<4;i++)touch307[i*0x104+0x74]=1;
 BYTE *props=props91[0];U(props+0xcc)=(DWORD)actor[0];
 float *m=(float*)(props+0x14);
 int count=0;float worst=0;
 for(unsigned id=0;id<24;id++)for(unsigned leg=0;leg<3;leg++)
 for(unsigned level=0;level<2;level++)for(int move=0;move<2;move++){
  clear151(0);net=leg==2;mode=leg?3:0;enabled=leg!=0;
  DWORD car=(DWORD)variants[id].car,live=(DWORD)actor[leg];
  U(props+0x134)=car;
  Relay91 *r=runner97(0);
  r->applied=leg;r->models[leg]=live;legs97(0)[leg]=car;
  BYTE *records=props+0x138;
  if(leg){
   unsigned change=leg+2;
   live296[leg-1]=change;
   visual296[0][change].actor=live;
   records=visual296[0][change].wheels;
   memset(props+0x138,0,0x70);
  }
  attach308(records);track151(0,props);
  char key[5];snprintf(key,sizeof key,"X%02u",id);
  const Hub60 *h=find60(key);assert(h);
  animated308(h,1-level,0,0);
  Hub60 a=animated308(h,level,-.108f,-.076f);
  basis307(m,0,0);m[13]=2.115f;
  memcpy((void*)(live+8),m,64);
  m[13]+=0.025f; // body and displayed actor need not have identical origins
  *(float*)(rigid307+0x638)=move*10.f;
  Request151 q={live,level,5};
  BYTE before[sizeof hubsLive];memcpy(before,hubsLive,sizeof before);
  for(unsigned i=0;i<90;i++){sample305(0,props,rigid307,1.f/60);draw151(&q);}
  Display305 *d=(void*)draw151(&q);assert(d&&rides305[0].ready);
  for(unsigned k=0;k<4;k++){
   float floor=move?support305[id][k]:standing308[id][level][k];
   float gap=measured307(d->m,&a,id,k)+support305[id][k]-floor;
   worst=fmaxf(worst,fabsf(gap));assert(fabsf(gap)<.001f);
  }
  assert(!memcmp(before,hubsLive,sizeof before));
  float old=d->m[13];
  hubsLive[1][level][4]=NAN;
  for(unsigned i=0;i<60;i++)sample305(0,props,rigid307,1.f/60);
  assert(draw151(&q)==(DWORD)d&&d->m[13]==old);
  records[0]=0;
  assert(hubs308(records,level,h,&a)<0);
  count++;
 }
 printf("OK 308: %d live hub poses, stationary and moving, both LODs, starter and relay, worst %.3f mm\n",count,worst*1000);
}

#endif
