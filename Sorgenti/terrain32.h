typedef struct { int ground,seen; unsigned surfaces;float air,wet,extra; } Road32;
static Road32 road32[8];
static DWORD names32[48];
#include "terrain284.h"
static int imported33(void){
 DWORD p=U((raceBase+0x900c));
 return p>=(raceBase+0x8900)&&p<(raceBase+0x8f80)&&!(p&63);
}
static const Route284 *surfaces33(void){
 if(!imported33()){
  U(raceBase+0x95e8)=0;selected284=NULL;
  return NULL;
 }
 if(!loaded284){
  loaded284=load284("FR2Mod\\Terrain284.dat")?1:-1;
  if(loaded284<0)report("Missing or invalid Terrain284.dat, using native surfaces");
 }
 DWORD token=U(raceBase+0x900c);
 const Route284 *r=loaded284>0?select284((const char*)token,(const Ground284*)0x799414):NULL;
 U(raceBase+0x95e8)=r?(DWORD)contacts284:0;
 return r;
}
static void start32(void){
 surfaces33();
 memset(road32,0,sizeof road32);
 for(int i=0;i<24;i++){
  names32[i*2]=(DWORD)variants[i].car;
  names32[i*2+1]=(DWORD)specs[i].title;
 }
 U((raceBase+0x95e0))=(DWORD)names32;
}
static void terrain32(unsigned j,BYTE *cp,float *v,float dt){
 Road32 *s=road32+j;
 if(!cp||!(dt>.001f&&dt<=.05f))return;
 // The native wheel solver now reads both grip and drag directly.
 // Retain contact telemetry without applying the old second shoreline brake.
 int n=0,wet=0;
 s->surfaces=0;
 for(unsigned i=0;i<4;i++,cp+=0x104){
  if(!cp[0x74])continue;
  n++;unsigned type=cp[6];
  if(type<20)s->surfaces|=1u<<type;
  if(selected284&&type<19&&contacts284[type].wet>=1.f)wet++;
 }
 s->ground=n;
 if(n){
  s->seen=1;s->air=0;
  if(wet&&v[0]*v[0]+v[2]*v[2]>1.f)s->wet+=dt;
 }else if(s->seen)s->air+=dt;
}
typedef struct {float x,z,window,total;int valid;} Slip35;
static Slip35 slip35[8];
static void stabilize35(unsigned j,float *v,float *forward,float dt){
 Slip35 *s=slip35+j;
 float x=forward[0],z=forward[2],len=x*x+z*z;
 if(!(dt>.001f&&dt<=.05f&&len>.74f&&len<1.1f)){s->valid=0;s->window=0;return;}
 float inv=1.f/sqrtf(len);x*=inv;z*=inv;
 float side=v[0]*z-v[2]*x,along=v[0]*x+v[2]*z;
 float shock=fabsf((v[0]-s->x)*z-(v[2]-s->z)*x);
 unsigned m=road32[j].surfaces;
 int mixed=(m&(1u<<17))&&(m&((1u<<2)|(1u<<4)|(1u<<5)|(1u<<11)|(1u<<14)|(1u<<15)));
 s->window=fmaxf(0,s->window-dt);
 if(road32[j].ground>=2&&s->valid&&shock>1.8f&&shock<16.f&&shock>dt*55.f)s->window=.28f;
 if(mixed)s->window=fmaxf(s->window,.16f);
 if(s->window>0&&road32[j].ground>=2&&along>5.f){
  float excess=fabsf(side)-fmaxf(1.3f,.095f*along);
  if(excess>0){
   float change=fminf(4.5f*dt,excess*dt*3.2f);
   s->total+=change;
   change=copysignf(change,side);
   v[0]-=change*z;v[2]+=change*x;
  }
 }
 s->valid=1;s->x=v[0];s->z=v[2];
}
