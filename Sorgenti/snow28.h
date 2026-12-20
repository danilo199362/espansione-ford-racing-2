/* Logging Company. A small periodic volume of world-space particles.
   Project through the live camera into its own viewport before native gauges.
   No changes to the road surface, tyres, vehicle state or network packets. */
// Keep the original particle sequence and motion. Increase the field and
// both view budgets together so split-screen gets the same density gain.
#define FLAKES28 4340
typedef struct {float x,y,z,fall,size,wind;} Flake28;
typedef struct {float m[16],camera[16],sx,sy,speed,best; int valid,got;} SnowView28;
static struct {int on,logged; SnowView28 view[2]; Flake28 field[FLAKES28];} snow28;

static float noise28(unsigned *state){
 *state=1664525u * (*state)+1013904223u;
 return (float)(*state>>8)*(1.f/16777216.f);
}
static float wrap28(float x){return x-42.f*floorf((x+21.f)/42.f);}
static void startSnow28(const char *tag){
 snow28.on=tag&&(!strcmp(tag,"ALASBF")||!strcmp(tag,"ALASBR"));
 if(!snow28.on)return;
 snow28.logged=0;
 memset(snow28.view,0,sizeof snow28.view);
 unsigned seed=0x28414c41;
 for(int i=0;i<FLAKES28;i++){
  Flake28 *p=snow28.field+i;
  p->x=42*noise28(&seed);p->y=42*noise28(&seed);p->z=42*noise28(&seed);
  p->fall=1.35f+1.55f*noise28(&seed);
  p->size=.55f+.7f*noise28(&seed);
  p->wind=.30f+.52f*noise28(&seed);
 }
}
static int pose28(const float *m){
 if(!m)return 0;
 for(int k=0;k<16;k++)if(!isfinite(m[k])||fabsf(m[k])>50000)return 0;
 for(int k=0;k<12;k+=4){
  float n=m[k]*m[k]+m[k+1]*m[k+1]+m[k+2]*m[k+2];
  if(n<.85f||n>1.15f)return 0;
 }
 return 1;
}
static void stepSnow28(unsigned slot,const float *m,const float *velocity,float dt){
 if(!snow28.on||slot>=2||!(dt>0&&dt<=.15f))return;
 SnowView28 *w=snow28.view+slot;
 if(pose28(m)){
  memcpy(w->m,m,sizeof w->m);
  w->valid=1;w->best=-1000;
  w->speed=fminf(95,hypotf(velocity[0],velocity[2]));
 }
 // One simulation per tick, independent of the number of views or opponents.
 if(slot)return;
 for(int i=0;i<FLAKES28;i++){
  Flake28 *p=snow28.field+i;
  p->y-=dt*p->fall;
  p->x+=dt*p->wind;
  p->z+=dt*(p->size-.7f);
  if(p->y<0)p->y+=42;
  if(p->x>=42)p->x-=42;
  if(p->z>=42)p->z-=42;
  if(p->z<0)p->z+=42;
 }
}
// Capture by value while the world camera is bound. Reject rear mirror and
// remote views. The local car pose provides a fallback during camera cuts.
static void cameraSnow28(const float *m,float sx,float sy){
 if(!snow28.on||!(sx>.1f&&sx<5&&sy>.1f&&sy<5))return;
 if(!pose28(m))return;
 int closest=-1;
 float best=-1000;
 for(int j=0;j<(humans==2&&!net?2:1);j++){
  SnowView28 *w=snow28.view+j;
  if(!w->valid)continue;
  float alignment=0,d2=0;
  for(int k=0;k<3;k++){
   alignment+=m[8+k]*w->m[8+k];
   float d=m[12+k]-w->m[12+k];d2+=d*d;
  }
  if(alignment<.1f||d2>625)continue;
  float score=50*alignment-d2;
  if(score>best){best=score;closest=j;}
 }
 if(closest<0)return;
 SnowView28 *w=snow28.view+closest;
 if(w->got&&best<=w->best)return;
 w->got=1;w->best=best;w->sx=sx;w->sy=sy;
 memcpy(w->camera,m,sizeof w->camera);
}
static int drawSnow28(unsigned id,const float *bounds,DWORD sprite,Ray52 draw){
 if(!snow28.on||!sprite||!bounds||!draw||id>=2)return 0;
 SnowView28 *w=snow28.view+id;
 if(!w->valid)return 0;
 float l=bounds[0],t=bounds[1],r=bounds[2],b=bounds[3];
 if(!(l>=0&&t>=0&&r<=1&&b<=1&&r-l>.25f&&b-t>.25f))return 0;
 float *m=w->got?w->camera:w->m;
 float sx=w->got?w->sx:1.04f,sy=w->got?w->sy:1.39f;
 float cx=m[12],cy=m[13]+(w->got?0:1.55f),cz=m[14];
 float scale=fminf(r-l,b-t);
 int count=0,limit=scale<.76f?140:235;
 for(int i=0;i<FLAKES28&&count<limit;i++){
  const Flake28 *p=snow28.field+i;
  float a=wrap28(p->x-cx),h=wrap28(p->y-cy),d=wrap28(p->z-cz);
  float z=a*m[8]+h*m[9]+d*m[10];
  if(z<1.2f||z>20||h+cy<w->m[13]-.6f)continue;
  float x=.5f+.5f*sx*(a*m[0]+h*m[1]+d*m[2])/z;
  float y=.5f-.5f*sy*(a*m[4]+h*m[5]+d*m[6])/z;
  if(!(x>.005f&&x<.995f&&y>.005f&&y<.995f))continue;
  float range2=a*a+h*h+d*d;
  float fade=clamp511((400-range2)/190)*clamp511((z-1.2f)*.48f);
  // Keep the dashboard and foreground car legible, with a soft transition.
  fade*=1-.76f*clamp511((y-.50f)*6)*clamp511((.25f-fabsf(x-.5f))*12);
  fade*=1-.55f*clamp511((.28f-y)*8);
  int alpha=(int)(fade*(72+73*p->size));
  if(alpha<6)continue;
  float radius=1.12f*scale*p->size*fminf(.0048f,.020f/z+.00060f);
  float dx=(x-.5f)*(r-l),dy=.75f*(y-.5f)*(b-t);
  float stretch=fminf(1.70f,w->speed*hypotf(dx,dy)*.040f);
  float rx=radius*(1+stretch),ry=radius*2.35f;
  float px=l+x*(r-l),py=t+y*(b-t);
  float pad=1.8f*(rx+ry);
  if(px-l<pad||r-px<pad||py-t<pad||b-py<pad)continue;
  float angle=atan2f(dy*w->speed+p->fall*.55f,dx*w->speed+p->wind);
  draw(px-rx,py-ry,px+rx,py+ry,px,py,angle,sprite,((DWORD)alpha<<24)|0x00f2f8ff);
  count++;
 }
 return count;
}
