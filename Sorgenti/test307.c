#define main legacy307
#include "testModels91.c"
#undef main
static BYTE rigid307[0x800],touch307[4*0x104];
static float sx307,sz307;
static int edge307;
static int surface307(float x,float z,float *y,float *n,void *cache){
 assert(cache&&U(cache)==0);
 *y=2.f+sx307*x+sz307*z+(edge307&&x>0&&z>0?.09f:0);
 n[0]=-sx307;n[1]=1;n[2]=-sz307;
 return 1;
}
static void basis307(float *m,float pitch,float roll){
 memset(m,0,64);
 m[0]=cosf(roll);m[1]=sinf(roll)*cosf(pitch);m[2]=-sinf(roll)*sinf(pitch);
 m[4]=-sinf(roll);m[5]=cosf(roll)*cosf(pitch);m[6]=-cosf(roll)*sinf(pitch);
 m[9]=sinf(pitch);m[10]=cosf(pitch);m[15]=1;
}
static float measured307(const float *m,const Hub60 *h,int id,int k){
 const float *p=h->xyz[k];float t[3];
 for(int i=0;i<3;i++)t[i]=m[12+i]+m[i]*p[0]+m[i+4]*p[1]+m[i+8]*p[2];
 return (t[1]-2-sx307*t[0]-sz307*t[2])/sqrtf(1+sx307*sx307+sz307*sz307)-support305[id][k];
}
#ifndef TEST308
int main(void){
 raceBase=(DWORD)world;baseEvent=empty91;probe994=surface307;init(3,240);
 net=enabled=0;humans=1;patchDraw=NULL;
 U(rigid307+0x6d8)=(DWORD)touch307;
 for(unsigned i=0;i<4;i++)touch307[i*0x104+0x74]=1;
 BYTE *props=props91[0];U(props+0xcc)=(DWORD)actor[0];float *m=(float*)(props+0x14);
 int count=0;float worst=0,axle=0;
 for(unsigned id=0;id<24;id++){
  U(props+0x134)=(DWORD)variants[id].car;
  for(int elev=-1;elev<=1;elev++)
  for(int slope=-1;slope<=1;slope++)
  for(int tilt=-1;tilt<=1;tilt++)
  for(int hz=30;hz<=120;hz*=2){
   clear151(0);track151(0,props);
   sx307=.006f*slope;sz307=.014f*slope;
   basis307(m,atanf(sz307)+.031f*tilt,atanf(sx307)-.009f*tilt);
   m[13]=2+(elev<0?-.062f:elev*.119f);
   memcpy(actor[0]+8,m,64);
   for(int n=0;n<hz;n++)sample305(0,props,rigid307,1.f/hz);
   Ride305 *r=rides305;
   assert(r->ready&&r->id==id);
   Request151 q={(DWORD)actor[0],id%4,5};
   Display305 *d=(void*)draw151(&q);assert(d);
   float avg[2]={0};
   for(unsigned k=0;k<4;k++){
    float gap=measured307(d->m,r->hubs,id,k);
    float err=fabsf(gap);worst=fmaxf(worst,err);
    avg[k/2]+=.5f*gap;
    assert(err<.003f);
   }
   for(int k=0;k<2;k++){
    axle=fmaxf(axle,fabsf(avg[k]));
    assert(fabsf(avg[k])<.001f);
   }
   for(int a=0;a<3;a++)for(int b=0;b<3;b++){
    float dot=0;for(int k=0;k<3;k++)dot+=d->m[a*4+k]*d->m[b*4+k];
    assert(fabsf(dot-(a==b))<.00001f);
   }
   assert(!memcmp(actor[0]+8,m,64));
   // An isolated raised corner must not tip the model.
   float saved[16];memcpy(saved,d->m,64);edge307=1;
   for(int n=0;n<hz;n++)sample305(0,props,rigid307,1.f/hz);
   assert(draw151(&q)==(DWORD)d&&!memcmp(saved,d->m,64));edge307=0;
   count++;
  }
 }
 printf("OK 307: 24 models, %d poses, zero target, worst wheel error %.3f mm, axle %.3f mm\n",count,worst*1000,axle*1000);
}

#endif
