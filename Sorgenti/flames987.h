// 4c2e87: the engine sets slot+f8 on lift-off. 49a9a0 advances the
// driver clocks even when its original mesh has no exhaust nodes.
// The live Relay mesh belongs to a different object, with its own arrays.
#include "lift302.h"
typedef struct {
 Lift302 lift;
 int human;
 DWORD actor,props,body,car;
 float time;
 int fallback;
} Fire987;
static Fire987 fire987[8];

static void advance987(Fire987 *f,DWORD actor,DWORD props,DWORD body,DWORD car,
                       int signal,float rpm,float limit,float gas,float dt){
 if(f->actor!=actor||f->props!=props||f->body!=body||f->car!=car)
  *f=(Fire987){.actor=actor,.props=props,.body=body,.car=car};
 // On a remote car the native engine pulse can be absent. Use the same
 // two inputs and strict thresholds. Never write back to the drivetrain.
 int lift=limit>0&&limit<40000&&rpm>limit*.75f&&rpm<40000&&gas>=0&&gas<.5f;
 if(!signal&&!lift){f->time=0;return;}
 if(dt>0&&dt<1)f->time+=fminf(dt,1.f/30.f);
}
static unsigned phase987(float time){
 return time>0&&time<36000.f?(unsigned)(time*30.f)%5:0;
}
static void parts987(BYTE *counts,DWORD arrays,unsigned left,unsigned right){
 // Each group can occur at more than one LOD. Frame zero is dark.
 for(int i=0;i<8;i++){
  unsigned n=counts[i];
  if(!n||n>32)continue;
  DWORD list=U(arrays+i*4);
  if(!list)continue;
  unsigned visible=(i<4?left:right)==1u+(i&3);
  for(unsigned k=0;k<n;k++){
   DWORD part=U(list+k*4);
   if(part)U(part+8)=(U(part+8)&~1u)|0x10u|visible;
  }
 }
}
static void sampleBot987(unsigned j,BYTE *props,BYTE *body,BYTE *drive,float dt){
 DWORD slot=0x78e7c0+j*0x14c;
 DWORD motor=U(slot+0xc4);
 advance987(fire987+j,U(props+0xcc),(DWORD)props,(DWORD)body,U(props+0x134),
            U(slot+0xf8)==1,*(float*)(drive+0x70),motor?*(float*)(motor+0x2c):0,
            *(float*)(drive+0x30),dt);
}
// Called once per draw. Both split-screen passes read the same phase.
static void drawPass302(DWORD original,DWORD visible,int allowAI){
 if(!original||visible!=original)return;
 for(unsigned j=0;j<8;j++){
  Fire987 *f=fire987+j;
  if(f->actor!=original||(!allowAI&&!f->human))continue;
  DWORD slot=0x78e7c0+j*0x14c;
  if(!f->body||U(slot)!=f->body||!U(f->body+8)||U(U(f->body+8)+4)!=f->props)return;
  BYTE *p=(BYTE*)f->props;
  if(!p||U(p+0xcc)!=original||U(p+0x134)!=f->car)return;
  if(f->human){
   parts987(p+0x1b0,(DWORD)p+0x1d4,f->lift.phase,f->lift.phase);
   return;
  }
  // Leave native animation alone whenever FR2 is driving it.
  if(U(slot+0xf8)==1&&(*(float*)(p+0x204)>0||*(float*)(p+0x208)>0)){
   f->fallback=0;return;
  }
  if(f->time>0||f->fallback){
   unsigned frame=phase987(f->time);
   parts987(p+0x1b0,(DWORD)p+0x1d4,frame,frame);
   f->fallback=f->time>0;
  }
  return;
 }
}
static void drawFire987(DWORD original,DWORD visible){
 drawPass302(original,visible,net||humans==2);
}
static void reserveFire987(unsigned j,DWORD entity,DWORD draw,int driver){
 if(!entity||j>=8)return;
 DWORD g=U(entity+4);
 if(!g||U(g+0xac)!=draw||((U(g+0x120)&~1u)!=(0x524c5900u+2*j)))return;
 Fire987 *f=fire987+j;
 unsigned left=0,right=0;
 if(driver&&f->props&&f->body&&U(0x78e7c0+j*0x14c)==f->body&&
    U(f->body+8)&&U(U(f->body+8)+4)==f->props&&U(f->props+0x134)==f->car){
  if(f->human){
   parts987((BYTE*)g+0x15404,g+0x1541c,f->lift.phase,f->lift.phase);
   return;
  }
  left=right=phase987(f->time);
  if(U(0x78e8b8+j*0x14c)==1){
   float a=*(float*)(f->props+0x204),b=*(float*)(f->props+0x208);
   if(a>0)left=phase987(a);
   if(b>0)right=phase987(b);
  }
 }
 parts987((BYTE*)g+0x15404,g+0x1541c,left,right);
}
