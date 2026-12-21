// Both runners chase the first-lap line, with separate clocks, models and poses.
typedef struct {float m[16];int valid;} Pose49;
typedef struct {float m[16],time;} Sample51;
static Sample51 lineStorage97[8][8192];
static Sample51 *line91=lineStorage97[0];
static int count91;
static float clock91;
typedef struct {
 Pose49 lead,player;
 float speed,segmentDistance;
 float left,elapsed,bar,drafting,bonus,quality,phase;
 int lap,active,index,rival,armed,started,completed;
 int braking,brakeParts,reverse; WORD view63;
 DWORD camera65,pending65,last65,changed65,deadline65;
 int held65,ready65;
 DWORD logged,models[3],applied,soundPending,owner;
 int appliedChange985;
 float markerX,markerY;
 int marker;
} Relay91;
static Relay91 relay,cpu91,more97[6];
static Relay91 *runner97(int k){return k==0?&relay:k==1?&cpu91:&more97[k-2];}
static int slot97(Relay91 *r){return r==&relay?0:r==&cpu91?1:2+(int)(r-more97);}
static int counts97[8];
static float clocks97[8];
static void resetGuide994(void);
static void reset49(void){
 resetGuide994();
 memset(&relay,0,sizeof relay);
 memset(&cpu91,0,sizeof cpu91);
 count91=0;clock91=0;line91=lineStorage97[0];
 memset(counts97,0,sizeof counts97);memset(clocks97,0,sizeof clocks97);
 memset(more97,0,sizeof more97);
 for(int j=2;j<8;j++)runner97(j)->lap=runner97(j)->rival=1;
 relay.lap=relay.rival=cpu91.lap=cpu91.rival=1;
}
static void blend49(float *out,const float *a,const float *b,float t){
 for(int i=0;i<16;i++)out[i]=a[i]+t*(b[i]-a[i]);
}
static int valid51(int lap,float dt,const float *m){
 if(!(dt>0&&dt<=.15f)||lap<1||lap>relayLaps22+1)return 0;
 for(int k=0;k<16;k++)if(!isfinite(m[k]))return 0;
 return 1;
}
static const float relaySeconds54=30.f, maxDraft59=10.f, ghostLimit306=120.f/3.6f;
static float clamp511(float x){return fmaxf(0,fminf(1,x));}
static void complete91(Relay91 *r){
 r->completed=r->lap-1;
 r->active=r->lead.valid=r->marker=0;
 r->left=r->bar=0;
 if(r==&relay){score=r->completed;holder=score%2;baton=score;}
 char msg[108];snprintf(msg,sizeof msg,"Relay %s switch %d after %.2fs draft %.2fs",
   r==&relay?"player":"CPU",r->completed,r->elapsed,r->drafting);
 report(msg);
}
static float pace91(int i){
 // Estimate local road pace over several samples rather than replaying
 // every throttle fluctuation. Slow classes must still catch the target.
 int a=i>4?i-4:0,b=i+5<count91?i+5:count91-1;
 // The recording starts on the grid, subsequent laps arrive at speed.
 if(line91[i].time<6.f){
  float fastest=0;
  for(int j=1;j<count91 && line91[j].time<12.f;j++){
   float t=line91[j].time-line91[j-1].time;
   if(t>.001f){
    float s=hypotf(line91[j].m[12]-line91[j-1].m[12],line91[j].m[14]-line91[j-1].m[14])/t;
    if(s<100&&s>fastest)fastest=s;
   }
  }
  return fminf(ghostLimit306,fmaxf(7.f,fastest*.82f));
 }
 float dt=line91[b].time-line91[a].time;
 if(dt<.01f)return ghostLimit306;
 float speed=hypotf(line91[b].m[12]-line91[a].m[12],line91[b].m[14]-line91[a].m[14])/dt;
 return fminf(ghostLimit306,fmaxf(7.f,speed*.82f));
}
#include "guide2994.h"
static void resetGuide994(void){
 size994=0;memset(guides994,0,sizeof guides994);
}
static void advance91(Relay91 *r,float dt){
 Guide994 *guide=guides994+slot97(r);
 if(guide->on){advance994(r,guide,dt);return;}
 float *g=r->lead.m;
 float desired=pace91(r->index<count91?r->index:0);
 r->speed+=fmaxf(-10.f*dt,fminf(6.f*dt,desired-r->speed));
 r->segmentDistance+=dt*r->speed;
 for(int n=0;n<count91;n++){
  if(r->index+1>=count91)r->index=0;
  Sample51 *a=line91+r->index,*b=a+1;
  float dx=b->m[12]-a->m[12],dz=b->m[14]-a->m[14],len=hypotf(dx,dz);
  if(len>.0001f&&len<18.f){
   if(r->segmentDistance<len){
    blend49(g,a->m,b->m,r->segmentDistance/len);
    // Fallback recordings already include the road bank. Never move a
    // target sideways at a fixed world height on a sloped surface.
    r->lead.valid=1;return;
   }
   r->segmentDistance-=len;
  }
  r->index++;
 }
 r->lead.valid=0;
}
static void start91(Relay91 *r,int lap,int index,float lead){
 if(r->active)complete91(r);
 r->lap=lap;r->left=relaySeconds54;r->bar=1;r->active=1;
 r->quality=r->phase=r->elapsed=r->drafting=r->bonus=0;
 r->marker=0;r->index=index;r->segmentDistance=lead;r->speed=pace91(index);
 start994(r,lead);
 advance91(r,0);
}
static void crossing91(Relay91 *r,int lap,float pos,const float *m,float speed){
 if(pos>.65f&&pos<.9f)r->armed=1;
 if(lap>r->rival&&lap<=relayLaps22){r->rival=lap;r->armed=0;}
 else if(r->armed&&pos>=0&&pos<.04f&&r->rival<relayLaps22){
  r->rival++;r->armed=0;
 }
 if(r->rival<=relay.lap||count91<3||clock91<5)return;
 int index=0;
 float best=1e30f;
 for(int k=0;k<count91-1&&line91[k].time<10;k++){
  const float *a=line91[k].m;
  float x=a[12]-m[12],y=a[13]-m[13],z=a[14]-m[14],d=x*x+y*y+z*z;
  if(d<best){best=d;index=k;}
 }
 // Launch the pair at the leader's crossing. Leave braking space at fast finishes.
 float closing=fmaxf(0,speed-pace91(index));
 float gap=fminf(100.f,23.f+closing*closing/26.f);
 start91(&relay,r->rival,index,gap);
 start91(&cpu91,r->rival,index,gap+9);
 char lapMsg[54];snprintf(lapMsg,sizeof lapMsg,"Relay pair lap %d of %d",relay.lap,relayLaps22);report(lapMsg);
}
static float quality511(float gap,float side,float cosine,float height){
 float depth=clamp511((32-gap)/24)*clamp511((gap-1)/3);
 float center=clamp511((3.8f-side)/3.35f);
 return depth*center*clamp511((cosine-.65f)/.33f)*clamp511((4-height)/2);
}
static void chase91(Relay91 *r,float dt,const float *m,float *v){
 if(!r->active||count91<2)return;
 r->elapsed+=dt;
 advance91(r,dt);
 float speed=hypotf(v[0],v[2]),intensity=0;
 if(r->lead.valid&&speed>3&&r->index+1<count91){
  float *g=r->lead.m,*a=line91[r->index].m,*b=line91[r->index+1].m;
  float dx=b[12]-a[12],dz=b[14]-a[14],norm=hypotf(dx,dz);
  Guide994 *guide=guides994+slot97(r);
  if(guide->on){
   dx=g[8]*guide->sign;dz=g[10]*guide->sign;norm=hypotf(dx,dz);
  }
  float x=g[12]-m[12],z=g[14]-m[14],height=fabsf(g[13]-m[13]);
  float gap=(x*v[0]+z*v[2])/speed,side=fabsf(x*v[2]-z*v[0])/speed;
  float cosine=norm>.001f?(dx*v[0]+dz*v[2])/(speed*norm):0;
  intensity=quality511(gap,side,cosine,height);
  if(intensity>0)r->drafting+=dt;
  r->bonus+=dt*(maxDraft59-1.f)*intensity;
  if((net?slot97(r)>=room97.players:slot97(r)>=humans)&&cosine>.45f&&side<16&&height<6&&gap>-48&&gap<120){
   // Let native AI steer. Approach a 6 m drafting gap and allow the
   // target to pull ahead again after a slight overshoot.
   float limit=r->speed+fmaxf(-12.f,fminf((gap-6)*1.4f,sqrtf(fmaxf(0,22.f*(gap-6)))));
   limit=fmaxf(4.f,limit);
   if(speed>limit){
    float out=fmaxf(limit,speed-16.f*dt);
    v[0]*=out/speed;v[2]*=out/speed;
   }
  }
 }
 r->quality+=(intensity-r->quality)*fminf(1,dt*10);
 r->phase=fmodf(r->phase+dt*(1.4f+r->quality*2),1);
 r->left=fmaxf(0,relaySeconds54-r->elapsed-r->bonus);
 r->bar=r->left/relaySeconds54;
 if(r->left<.001f)complete91(r);
}
static void run91(Relay91 *r,int lap,float pos,float dt,const float *m,float *v){
 if(finished||!valid51(lap,dt,m))return;
 memcpy(r->player.m,m,64);r->player.valid=1;
 if(lap>relayLaps22){
  r->active=r->lead.valid=0;
  if(r==&relay){finished=1;cpu91.active=cpu91.lead.valid=0;}
  return;
 }
 float speed=hypotf(v[0],v[2]);
 if(!isfinite(speed))return;
 if(speed>2)r->started=1;
 if(!r->started)return;
 crossing91(r,lap,pos,m,speed);
 if(r==&cpu91&&r->rival==1){
  clock91+=dt;
  if(count91<8192&&(!count91||clock91-line91[count91-1].time>=.04f)){
   Sample51 *sample=line91+count91++;
   sample->time=clock91;memcpy(sample->m,m,64);
  }
 }
 chase91(r,dt,m,v);
}
#include "multi97.h"
// Use FR2's normalized rotated HUD quads. Never use an unloaded texture.
typedef void (__stdcall *Ray52)(float,float,float,float,float,float,float,DWORD,DWORD);
static int streaks52(float q,float clock,DWORD texture,Ray52 draw){
 if(!texture||!draw||!(q>.01f)||!isfinite(clock))return 0;
 int count=0;
 // Radiate from the vanishing point toward all four edges of the 4:3 HUD.
 for(int k=0;k<128;k++){
  float weight=clamp511(8*(.36f+.76f*q-fmodf(k*.41421356f,1)));
  if(weight<=0)continue;
  float edge=fmodf(k*.618034f+.013f,1)-.5f;
  float dx,dy;
  switch(k%4){
   case 0:dx=edge;dy=-.44f;break;
   case 1:dx=.5f;dy=edge+.06f;break;
   case 2:dx=edge;dy=.56f;break;
   default:dx=-.5f;dy=edge+.06f;break;
  }
  float phase=fmodf(clock+k*.35131f,1);
  float start=.56f-.23f*q;
  float radius=start+(1.08f-start)*phase;
  float x=.5f+dx*radius,y=.44f+dy*radius;
  float w=(.047f+.099f*q)*(.64f+.36f*phase),h=.0011f+.0024f*q;
  float hud=(y<.28f&&(x<.30f||x>.58f))||(y>.69f&&(x<.26f||x>.71f))?.36f:1;
  float car=y>.51f&&fabsf(x-.5f)<.16f?.42f:1;
  int opacity=(int)((152+88*q)*q*weight*hud*car*4*phase*(1-phase));
  if(opacity<2)continue;
  draw(x-w,y-h,x+w,y+h,x,y,atan2f(.75f*dy,dx),texture,((DWORD)opacity<<24)|0x00ffffff);
  count++;
 }
 return count;
}

// Copy the native brake lamp signal. The alternate actor has its own subobject arrays.
static int braking59(BYTE *props,BYTE *drive){
 DWORD lamps=U(props+0x1c4);
 if(props[0x1ac]&&lamps&&U(lamps))return U(U(lamps)+8)&1;
 return drive[0x11]!=255&&*(float*)(drive+0x34)>.01f;
}
static void lamps59(Relay91 *r,DWORD entity,DWORD draw,int on,int reverse){
 if(!entity)return;
 DWORD g=U(entity+4);
 if(!g||U(g+0xac)!=draw||(U(g+0x120)&~15u)!=0x524c5900)return;
 if(on)r->brakeParts=0;
 for(int k=0;k<4;k++){
  unsigned count=*(BYTE*)(g+0x15400+k);
  DWORD array=U(g+0x1540c+4*k);
  if(!array||count>32)continue;
  for(unsigned i=0;i<count;i++){
   DWORD lamp=U(array+4*i);
   if(lamp&&on&&!k)r->brakeParts++;
   if(lamp)U(lamp+8)=(U(lamp+8)&~1u)|((k<2?on:reverse)!=(k&1));
  }
 }
}
// FR2 2004: same camera-space dot products as 436d60 and frustum planes
// as 437430. Sample in the world pass, before the HUD changes the view.
static int project91(const float *view,const float *m,float sx,float sy,float *x,float *y){
 if(!view||!(sx>.1f&&sx<5&&sy>.1f&&sy<5))return 0;
 float d[]={m[12]-view[12],m[13]+2.25f-view[13],m[14]-view[14]},p[3];
 for(int i=0;i<3;i++)p[i]=view[4*i]*d[0]+view[4*i+1]*d[1]+view[4*i+2]*d[2];
 if(!(p[2]>1&&p[2]<350))return 0;
 *x=.5f+.5f*p[0]*sx/p[2];*y=.5f-.5f*p[1]*sy/p[2]-.018f;
 return *x>.02f&&*x<.98f&&*y>.032f&&*y<.94f;
}
static void chevron994(Relay91 *r,DWORD tex,Ray52 draw,float left,float top,float width,float height){
 if(!tex||!draw||!r->marker||!r->active)return;
 float x=clip994(left+r->markerX*width,left+.023f,left+width-.023f);
 float y=clip994(top+r->markerY*height,top+.018f,top+height-.018f);
 r->marker=0;
 // Yellow chevron with a contrasting outer stroke, pointing at the roof.
 for(int pass=0;pass<2;pass++)for(int s=-1;s<=1;s+=2){
  float cx=x+s*.0065f,w=pass?.0105f:.0124f,h=pass?.007f:.009f;
  draw(cx-w,y-h,cx+w,y+h,cx,y,-s*.78f,tex,pass?0xffffd347:0xed281b0c);
 }
}
// The forward camera can hide the player's actor and adds a rear pass.
// Sample the active world view independently of actor visibility. Only
// a forward-facing camera at the driver's car can replace this sample.
static int bonnet300(const float *view,const float *car,float *distance){
 float along=0,d2=0,align=0;
 for(unsigned k=0;k<3;k++){
  float d=view[12+k]-car[12+k];
  align+=view[8+k]*car[8+k];along+=d*car[8+k];d2+=d*d;
 }
 *distance=d2;
 return align>.45f&&along>-1.5f&&along<4.f&&d2<36.f;
}
static void sample300(const float *view,float sx,float sy,int split){
 if(!view||!(sx>.1f&&sx<5&&sy>.1f&&sy<5))return;
 Relay91 *r=NULL;
 float best=36;
 for(int k=0;k<=(split!=0);k++){
  Relay91 *q=runner97(k);float distance;
  if(q->player.valid&&bonnet300(view,q->player.m,&distance)&&distance<best){
   best=distance;r=q;
  }
 }
 if(!r||!r->active||!r->lead.valid)return;
 float x,y;
 r->marker=0;
 if(!project91(view,r->lead.m,sx,sy,&x,&y)){
  // Near the target the roof can leave the frame before the body.
  float lower[16];memcpy(lower,r->lead.m,sizeof lower);lower[13]-=1.35f;
  if(!project91(view,lower,sx,sy,&x,&y))return;
  y-=.06f;
 }
 // Keep both strokes below the mirror when approaching a crest.
 r->markerX=x;r->markerY=fmaxf(y,!split&&x>.28f&&x<.72f?.246f:.045f);
 r->marker=2;
}
static void forwardHUD300(Relay91 *r,const float *box,DWORD sprite,Ray52 draw){
 if(r->marker!=2||!box)return;
 float l=box[0],t=box[1],w=box[2]-l,h=box[3]-t;
 if(!(l>=0&&t>=0&&box[2]<=1&&box[3]<=1&&w>.25f&&h>.25f))return;
 chevron994(r,sprite,draw,l,t,w,h);
}


static void arrow91(DWORD tex,Ray52 draw){
 chevron994(&relay,tex,draw,0,0,1,1);
}
// Send one live car per native driver, plus its own target while chasing.
static DWORD render51(DWORD actor){
 if(!enabled||mode!=3||!actor)return actor;
 Relay91 *r=NULL;
 for(int k=0;k<8;k++){
  Relay91 *p=runner97(k);
  if(actor==p->models[0]||actor==p->models[1]||actor==p->models[2]){r=p;break;}
 }
 if(!r)return actor;
 DWORD original=r->models[0];
 int driver=actor==original;
 if(!original||!r->player.valid)return driver?original:0;
 DWORD live=r->models[r->applied];
 DWORD target=r->active&&r->lead.valid?r->models[reserve22(r->lap-1)]:0;
 if(!driver&&(actor!=target||actor==live))return 0;
 DWORD draw=driver?live:target;
 if(draw==original)return original;
 DWORD n=U(0x794108);
 if(!draw||n>128)return driver?original:0;
 int found=0;
 for(DWORD i=0;i<n;i++){
  DWORD slot=0x78ff60+i*0x164;
  if(U(slot)==draw){
   U(slot+0x15c)=U(slot+0x160)=driver?0x3f800000:0x3ee66666;
   lamps59(r,U(slot+12),draw,driver&&r->braking,driver&&r->reverse);
   reserveFire987(slot97(r),U(slot+12),draw,driver);
   found=1;
  }
 }
 if(!found)return driver?original:0;
 const void *pose=driver?r->player.m:r->lead.m;
 if(driver&&(finished||(r==&relay&&U(0x785290)!=r->owner)))pose=(void*)(actor+8);
 memcpy((void*)(draw+8),pose,64);
 WORD *flags=(WORD*)(draw+0x68);
 WORD view=*(WORD*)(actor+0x68);
 if(driver)r->view63=view;
 *flags=(*flags&0xc02e)|(driver?(view&0x3fd1):0x1651);
#if !defined(LAB) && !defined(LABX)
 if(!driver&&(r==&relay||(!net&&humans==2&&r==&cpu91))){
  if(r->marker==2)return draw;
  const float *view=(const float*)U(0x6649a4);
  if(!view||(view[8]*r->player.m[8]+view[9]*r->player.m[9]+view[10]*r->player.m[10])<-.45f)return draw;
  r->marker=0;
  if(!(fabsf(*(float*)0x676cf8)>.0001f&&fabsf(*(float*)0x676d18)>.0001f))return draw;
  float sx=fabsf(*(float*)0x676cf0 / *(float*)0x676cf8);
  float sy=fabsf(*(float*)0x676d14 / *(float*)0x676d18);
  r->marker=project91(view,r->lead.m,sx,sy,&r->markerX,&r->markerY);
 }
#endif
 return draw;
}
static Glyph38 *display49(void){
 if(!relay.active)return NULL;
 static wchar_t timer[32];
 int t=(int)ceilf(relay.left*100);
 swprintf(timer,32,L"%ls %02d:%02d.%02d",hud77()->change,t/6000,t/100%60,t%100);
 Glyph38 *g=glyph38[0];
 DWORD yellow=0xffffff00;
#ifndef LAB
 yellow=U(0x79b658);
#endif
 g[0]=(Glyph38){timer,.632f,.375f,yellow};g[1].text=NULL;
 return g;
}

// Same font path as Turbo, without depending on Pursuit textures.
static Glyph38 *fallback50(void){
 Glyph38 *g=display49();
 if(!g)return NULL;
 for(int k=0;k<20;k++)
  g[k+1]=(Glyph38){L"I",.578f+k*.0185f,.332f,k<20*relay.bar?0xffffb426u:0xff707582u};
 g[21].text=NULL;
 return g;
}
