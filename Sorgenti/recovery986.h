// Remember a safe centre-line parameter, not a pointer to a previous car.
// A failed triangle contact can launch the chassis several metres in a
// single tick, then send all remaining coordinates out of floating range.
typedef struct {DWORD owner; float path; int valid;} Anchor986;
static Anchor986 anchor986[8];

static int unstable986(const float *p,const float *v){
 for(int i=0;i<3;i++){
  if(!isfinite(p[i])||!isfinite(v[i])||fabsf(p[i])>100000.f||fabsf(v[i])>175.f)return 1;
 }
 return fabsf(v[1])>60.f;
}
static int authority986(int imported,unsigned j,unsigned kind,int online,
                        unsigned seat,unsigned players,unsigned total){
 if(!imported||j>=8)return 0;
 if(!online||!j)return 1;
 return bot141(j,kind,1,1,seat,players,total);
}
static int anchorStep986(Anchor986 *a,DWORD owner,float path,const float *p,const float *v){
 if(a->owner!=owner)*a=(Anchor986){.owner=owner};
 if(unstable986(p,v))return a->valid;
 if(path>=0.f&&path<1.f&&fabsf(v[1])<18.f){
  a->valid=1;a->path=path;
 }
 return 0;
}
// The Railroad, same world coordinates in both directions. The 2.9.98
// wall offset still allowed the outer wheels to reach the grass seam
// on segments 90/91. Fit the boundary between surfaces 11 and 25 using
// (-762.15,83.63), (-755.12,87.08), (-744.81,92.71), (-741.43,94.70).
// Reserve 1.55 m along Z for the chassis and wheel contact patches.
static float edge998(float x,float *slope){
 float u=x+744.81f,lead=x<-760.f?x+760.f:0.f;
 float grass=92.71f-1.55f+u*(.583f+.00265f*u)+.013f*lead*lead;
 float dg=.583f+.00530f*u+.026f*lead;
 // Join the previous wall guard on the other approach. Both ends
 // ease out past the physical fence. Use a smooth minimum so neither
 // direction encounters a step in the surface normal at the corner.
 float tail=x>-739.f?x+739.f:0.f;
 float wall=95.153f-3.20f+.15f*(x+751.426f)+.023f*tail*tail;
 float dw=.15f+.046f*tail;
 float w=.5f+(wall-grass)/3.2f;
 if(w<0.f)w=0.f;
 if(w>1.f)w=1.f;
 *slope=dw+w*(dg-dw);
 return wall+w*(grass-wall)-1.6f*w*(1.f-w);
}

static int rail998(const char *track,float *p,float *v,float dt){
 if(!track||p[0]<-788.f||p[0]>-725.f||p[2]<74.f||p[2]>105.f||
    p[1]<28.f||p[1]>34.f||!(dt>0.f)||unstable986(p,v))return 0;
 if(strcmp(track,"ENGBF")&&strcmp(track,"ENGBR"))return 0;
 // Project only motion towards the outside. Look ahead one physics
 // step, accounting for the changing tangent at the join.
 float h=dt<.016f?.016f:dt>.06f?.06f:dt;
 float slope,limit=edge998(p[0],&slope);
 float futureSlope,next=edge998(p[0]+h*v[0],&futureSlope);
 float depth=p[2]-limit;
 float excess=p[2]+h*v[2]-next;
 if(depth<=0.f&&excess<=0.f)return 0;
 int changed=0;
 if(depth>0.f){
  // Bound depenetration after side contact or a long frame.
  float step=(depth>.25f?.25f:depth)/(1.f+slope*slope);
  p[0]+=step*slope;p[2]-=step;
  changed=1;
 }
 if(excess>0.f){
  float out=v[2]-futureSlope*v[0];
  if(out>0.f){
   float reduce=excess/h;
   if(reduce>out)reduce=out;
   float impulse=reduce/(1.f+futureSlope*futureSlope);
   v[0]+=futureSlope*impulse;v[2]-=impulse;
   changed=1;
  }
 }
 return changed;
}


static unsigned edgeLogged998;
#ifndef LABX
static int recover986(unsigned j,BYTE *props,BYTE *drive,BYTE *body){
 Anchor986 *a=anchor986+j;
 float *v=(float*)(body+0x638);
 if(!anchorStep986(a,(DWORD)body,*(float*)(props+0x68),(float*)(body+0x5e8),v))return 0;
 if(!U(0x7997a0)||!U(body+8)||U(U(body+8)+4)!=(DWORD)props||
    !U(props+0x134)||!U(body+0x6d8))return 0;
 // Same native placement path as the Overtake grid, at the last
 // valid distance. Do not extrapolate the failed velocity or advance a lap.
 if(!((int (__cdecl *)(BYTE*,float,float))(raceBase+0x75940))(drive,a->path,.01f))return 0;
 memset(v,0,12);
 bumps30[j]=(Bump30){0};slip35[j]=(Slip35){0};road32[j]=(Road32){0};
 if(diagnostics82){
  char msg[110];snprintf(msg,sizeof msg,"Track recovery slot=%u at %.6f after abnormal physics",j,a->path);report(msg);
 }
 return 1;
}
#endif
