// Render-only tyre alignment for the imported FR3 vehicles.
static const float support305[24][4]={
#include "rolling305.inc"
};
static const float standing308[24][2][4]={
#include "standing308.inc"
};
typedef struct { DWORD pad[2]; float m[16],camera[4]; } Display305;
typedef struct {
 DWORD car,actor;
 const Hub60 *hubs;
 int id,ready;
 float time,drop,last,pitch,roll,lastPitch,lastRoll;
 int have;
 DWORD visible,level;
 int logged;
 Display305 display;
} Ride305;
static Ride305 rides305[8];

static int model305(DWORD car){
 if(!car)return -1;
 int id=variantId((void*)car);
 if(id>=0)return id;
 for(unsigned i=0;i<used98;i++)if(car==(DWORD)skins98[i].visual.car)return skins98[i].index;
 DWORD body=U(car+0x174);
 if(!body)return -1;
 const char *s=(const char*)(body+0x58);
 if(s[0]!='X'||s[1]<'0'||s[1]>'2'||s[2]<'0'||s[2]>'9'||s[3])return -1;
 id=10*(s[1]-'0')+s[2]-'0';
 return id<24?id:-1;
}

// Fit a single rigid render transform to the four tyre contacts. Positive
// drop lowers the vehicle. Pitch raises the nose and roll raises the right.
// The source pose, wheel matrices, contacts and kinematic state are read-only.
typedef struct {float drop,pitch,roll;} Fit307;
// FR2 creates four 0x1c records at 49c090 (relay reserves at 49e2e0).
// 49a2d0 sets local Y on every HUB node, independently of the body.
// Read one complete set from the actor actually displayed. Never mix
// reserve and starter parts or keep node pointers beyond this sample.
static int hubs308(const BYTE *records,unsigned level,const Hub60 *base,Hub60 *out){
 *out=*base;
 int count=0;
 for(unsigned i=0;i<4;i++){
  const BYTE *record=records+i*0x1c;
  unsigned n=record[0];
  if(!n)continue;
  DWORD list=U(record+4);
  if(n>8||list<0x10000||(list&3))return -1;
  DWORD node=U(list+4*(level<n?level:0));
  if(node<0x10000||(node&3))return -1;
  float y=*(const float*)(node+0x10);
  if(!(y>.04f&&y<.85f&&fabsf(y-base->xyz[i][1])<.32f))return -1;
  out->xyz[i][1]=y;
  count++;
 }
 return count==4?1:count?-1:0;
}

static int fit307(const Hub60 *centres,const float *support,const float *m,Fit307 *fit){
 if(!centres||!(m[5]>.70f&&m[5]<1.01f))return 0;
 for(int k=0;k<16;k++)if(!(fabsf(m[k])<10000))return 0;
 float gap[4],arm[4],side[4],lo=1,hi=-1;
 for(int i=0;i<4;i++){
  const float *p=centres->xyz[i];
  float x=m[12]+p[0]*m[0]+p[1]*m[4]+p[2]*m[8];
  float y=m[13]+p[0]*m[1]+p[1]*m[5]+p[2]*m[9];
  float z=m[14]+p[0]*m[2]+p[1]*m[6]+p[2]*m[10];
  float road;Vec994 up;
  if(!road994(x,z,&road,&up))return 0;
  float u=up.x*m[4]+up.y*m[5]+up.z*m[6];
  if(!(u>.97f&&u<1.03f))return 0;
  float f=up.x*m[8]+up.y*m[9]+up.z*m[10];
  float w=up.x*m[0]+up.y*m[1]+up.z*m[2];
  // Distances measured along the local road normal, converted to vertical.
  gap[i]=y-road-support[i]/up.y;
  if(!(gap[i]>-.18f&&gap[i]<.24f))return 0;
  arm[i]=(p[2]*u-p[1]*f)/up.y;
  side[i]=(p[0]*u-p[1]*w)/up.y;
  lo=fminf(lo,gap[i]);hi=fmaxf(hi,gap[i]);
 }
 // Ignore curbs, discontinuities and badly twisted surfaces. A bump
 // under one tyre should not tip the whole car or train the filter.
 if(hi-lo>.19f||fabsf(gap[0]-gap[1]-gap[2]+gap[3])>.065f)return 0;
 float length=arm[0]+arm[1]-arm[2]-arm[3];
 float width=side[1]+side[3]-side[0]-side[2];
 if(!(length>3.f&&width>1.5f))return 0;
 float pitch=clip994((gap[2]+gap[3]-gap[0]-gap[1])/length,-.052f,.052f);
 float roll=clip994((gap[0]+gap[2]-gap[1]-gap[3])/width,-.018f,.018f);
 float sum=0;
 for(int i=0;i<4;i++)sum+=gap[i]+pitch*arm[i]+roll*side[i];
 fit->drop=clip994(sum*.25f,-.10f,.16f);
 fit->pitch=pitch;fit->roll=roll;
 return 1;
}

static void sample305(unsigned j,BYTE *props,BYTE *body,float dt){
 Ride305 *r=rides305+j;
 DWORD car=U(props+0x134),actor=U(props+0xcc);
 if(!car||!actor){*r=(Ride305){0};return;}
 DWORD visible=actor;
 const BYTE *records=props+0x138;
 if(enabled&&mode==3){
  Relay91 *runner=runner97(j);
  unsigned leg=runner->applied;
  if(leg&&leg<=2&&runner->models[leg]){
   visible=runner->models[leg];
   if(legs97(j)[leg]!=car){*r=(Ride305){0};return;}
   unsigned change=live296[2*j+leg-1];
   if(!change||change>8)change=leg;
   const Visual296 *reserve=&visual296[j][change];
   records=reserve->actor==visible?reserve->wheels:NULL;
  }
 }
 if(r->car!=car||r->actor!=actor||r->visible!=visible){
  int id=model305(car);
  *r=(Ride305){.car=car,.actor=actor,.visible=visible,.id=id};
  if(id>=0&&id<24){
   char key[4]={'X','0'+id/10,'0'+id%10,0};
   r->hubs=find60(key);
  }
 }
 if(!r->hubs||!(dt>0&&dt<=.15f))return;
 BYTE *contacts=*(BYTE**)(body+0x6d8);
 if(!contacts){r->have=0;r->time=0;return;}
 // Freeze the learned offset over jumps. The entire jump and all the
 // suspension motion remain present in the source matrix.
 for(int i=0;i<4;i++)if(!contacts[0x104*i+0x74]){r->have=0;r->time=0;return;}
 r->time+=dt;
 if(r->time<.04f)return;
 float elapsed=r->time;r->time=0;
 Fit307 t;
 Hub60 centres;
 int valid=records?hubs308(records,r->level,r->hubs,&centres):0;
 if(valid<0){r->have=0;return;}
 const float *matrix=(const float*)(props+0x14);
 const float *support=support305[r->id];
 float contact[4];
 if(valid){
  // Measure the actor before any LAN interpolation or display correction.
  matrix=(const float*)(visible+8);
  const float *v=(const float*)(body+0x638);
  float speed=sqrtf(v[0]*v[0]+v[1]*v[1]+v[2]*v[2]);
  float still=clip994(1.f-speed*.5f,0.f,1.f);
  for(unsigned i=0;i<4;i++)
   contact[i]=support[i]+still*(standing308[r->id][r->level][i]-support[i]);
  support=contact;
 }
 if(!fit307(valid?&centres:r->hubs,support,matrix,&t)){
  r->have=0;return;
 }
 if(!r->have||fabsf(r->last-t.drop)>.045f||fabsf(r->lastPitch-t.pitch)>.025f||
    fabsf(r->lastRoll-t.roll)>.016f){
  r->last=t.drop;r->lastPitch=t.pitch;r->lastRoll=t.roll;r->have=1;return;
 }
 float mean=(r->last+t.drop)*.5f,angle=(r->lastPitch+t.pitch)*.5f,bank=(r->lastRoll+t.roll)*.5f;
 r->last=t.drop;r->lastPitch=t.pitch;r->lastRoll=t.roll;
 // Smooth only the correction. The actual suspension pose is never delayed.
 float mix=r->ready?1.f-expf(-elapsed/.13f):1.f;
 r->drop+=(mean-r->drop)*mix;
 r->pitch+=(angle-r->pitch)*mix;
 r->roll+=(bank-r->roll)*mix;
 r->ready=1;
 if(diagnostics82&&!r->logged){
  char line[180];
  snprintf(line,sizeof line,"Ride 308 X%02d slot %u LOD %lu live %d hub delta mm %.1f %.1f %.1f %.1f lift mm %.1f",
    r->id,j,r->level,valid,
    valid?1000*(centres.xyz[0][1]-r->hubs->xyz[0][1]):0.,
    valid?1000*(centres.xyz[1][1]-r->hubs->xyz[1][1]):0.,
    valid?1000*(centres.xyz[2][1]-r->hubs->xyz[2][1]):0.,
    valid?1000*(centres.xyz[3][1]-r->hubs->xyz[3][1]):0.,-1000*r->drop);
  report(line);r->logged=1;
 }
}
static DWORD display305(unsigned j,DWORD car,DWORD actor,DWORD draw,DWORD pose){
 Ride305 *r=rides305+j;
 if(!r->ready||r->car!=car||r->actor!=actor||r->visible!=draw)return pose;
 // Apply after LAN smoothing. Rotate the basis, never shear or scale it.
 float *out=r->display.m;
 memcpy(out,(void*)((pose?pose:draw)+8),64);
 float sp=sinf(r->pitch),cp=cosf(r->pitch),sr=sinf(r->roll),cr=cosf(r->roll);
 for(int k=0;k<3;k++){
  float x=out[k],y=out[4+k],z=out[8+k];
  float up=cp*y-sp*z;
  out[8+k]=cp*z+sp*y;
  out[k]=cr*x+sr*up;
  out[4+k]=cr*up-sr*x;
 }
 out[13]-=r->drop;
 return (DWORD)&r->display;
}
