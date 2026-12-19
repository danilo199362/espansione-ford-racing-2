typedef struct { int ground,seen; unsigned surfaces;float air,wet,extra; } Road32;
static Road32 road32[8];
static DWORD names32[48];
static float surface33[6][11];
static int imported33(void){
 DWORD p=U((raceBase+0x900c));
 return p>=(raceBase+0x8900)&&p<(raceBase+0x8f80)&&!(p&63);
}
static void surfaces33(void){
 U((raceBase+0x95e8))=0;
 if(!imported33())return;
 const int types[]={11,14,15,2,4,5};
 for(int j=0;j<6;j++){
  int id=types[j];
  float *src=(float*)0x799414+11*id,*d=surface33[j];
  if(*(BYTE*)src!=id)return;
  memcpy(d,src,44);
  if(j>=3){
   // Reduce drag asymmetry at the edge, retaining lower grip than asphalt.
   d[1]*=j==5?.50f:.72f;
   d[2]+=(.95f-d[2])*.27f;
   continue;
  }
  d[1]=j?(j==1?.38f:.80f):.68f;
  d[3]=fminf(d[3],j?.014f:.006f);
  d[5]=fminf(d[5],.006f);
  d[8]=j?.024f:.065f;
 }
 U((raceBase+0x95e8))=(DWORD)surface33;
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
 int n=0,sand=0,wet=0;

 s->surfaces=0;
 for(unsigned i=0;i<4;i++,cp+=0x104){
  if(!cp[0x74])continue;
  n++;unsigned type=cp[6];
  if(type<20)s->surfaces|=1u<<type;
  if(type==11)wet++;else if(type==14||type==15)sand++;

 }
 s->ground=n;
 float speed2=v[0]*v[0]+v[2]*v[2];
 if(n){
  s->seen=1;s->air=0;
  if((wet||sand)&&speed2>1.f){
   // Pacific A shoreline: symmetric horizontal resistance, proportional to wet contacts.
   DWORD route=U((raceBase+0x900c));
   float waterRate=(route==(raceBase+0x8e00)||route==(raceBase+0x8e40))?.080f:.0175f;
   float drag=(waterRate*wet+.014f*sand)*dt;
   v[0]*=1.f-drag;v[2]*=1.f-drag;if(wet)s->wet+=dt;
  }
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
