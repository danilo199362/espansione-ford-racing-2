// Relay only. Sample the live course after FR2 has selected the direction.
// No pointers into the track, physics or other players survive this call.
typedef struct {float x,z,dx,dz,len,limit;} Knot994;
typedef struct {float x,y,z;} Vec994;
typedef struct {int on,i;float s,sign,clearance,cruise;Vec994 up;} Guide994;
static Guide994 guides994[8];
static Knot994 lane994[4096];
static int size994;
static float clip994(float x,float lo,float hi){return fmaxf(lo,fminf(hi,x));}
static Vec994 cross994(Vec994 a,Vec994 b){
 return (Vec994){a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};
}
static Vec994 unit994(Vec994 a){
 float k=1.f/sqrtf(fmaxf(.000001f,a.x*a.x+a.y*a.y+a.z*a.z));
 return (Vec994){a.x*k,a.y*k,a.z*k};
}
static float cubic994(float a,float b,float c,float d,float t){
 return b+.5f*t*(c-a+t*(2*a-5*b+4*c-d+t*(3*(b-c)+d-a)));
}
static void course994(const void *points,int n){
 size994=0;
 if(!points||n<8||n>1023)return;
 int count=0;
 const float *p=points;
 for(int i=0;i<n;i++){
  const float *a=p+4*((i+n-1)%n),*b=p+4*i,*c=p+4*((i+1)%n),*d=p+4*((i+2)%n);
  float span=hypotf(c[0]-b[0],c[2]-b[2]);
  if(!(span>.2f&&span<90.f)||fabsf(b[0])>100000||fabsf(b[2])>100000)return;
  int steps=(int)ceilf(span/2.5f);
  if(count+steps>4096)return;
  for(int j=0;j<steps;j++){
   float t=(float)j/steps;
   lane994[count++]=(Knot994){cubic994(a[0],b[0],c[0],d[0],t),cubic994(a[2],b[2],c[2],d[2],t)};
  }
 }
 for(int i=0;i<count;i++){
  Knot994 *a=lane994+i,*b=lane994+(i+1)%count,*prev=lane994+(i+count-1)%count;
  a->len=hypotf(b->x-a->x,b->z-a->z);
  float len=hypotf(b->x-prev->x,b->z-prev->z);
  if(!(a->len>.04f&&a->len<5.f&&len>.1f))return;
  a->dx=(b->x-prev->x)/len;a->dz=(b->z-prev->z)/len;
 }
 // Limit lateral acceleration, then propagate a comfortable braking
 // distance backwards, including bends across the timing line.
 for(int i=0;i<count;i++){
  Knot994 *a=lane994+(i+count-3)%count,*b=lane994+(i+3)%count;
  float turn=hypotf(b->dx-a->dx,b->dz-a->dz);
  float radius=hypotf(b->x-a->x,b->z-a->z)/fmaxf(turn,.0001f);
  lane994[i].limit=clip994(sqrtf(8.f*radius),8.f,ghostLimit306);
 }
 for(int pass=0;pass<2;pass++)for(int i=count-1;i>=0;i--){
  float v=lane994[(i+1)%count].limit;
  lane994[i].limit=fminf(lane994[i].limit,sqrtf(v*v+12.f*lane994[i].len));
 }
 size994=count;
}
#ifdef LABX
static int (*probe994)(float,float,float*,float*,void*);
#endif
static int road994(float x,float z,float *y,Vec994 *up){
 // Same terrain intersection as the wheel placement at 4c1306.
 // Separate, zeroed contact cache. Never borrow or edit a tyre contact.
 DWORD cache[32]={0};
 float normal[4]={0},height=0;
#ifdef LABX
 if(!probe994||!probe994(x,z,&height,normal,cache))return 0;
#else
 if(!U(0x7997a0)||!U(0x746cb4))return 0;
 if(!((int (__stdcall *)(float,float,float*,float*,void*))0x44ffd0)(x,z,&height,normal,cache))return 0;
#endif
 Vec994 n=unit994((Vec994){normal[0],normal[1],normal[2]});
 if(n.y<0)n=(Vec994){-n.x,-n.y,-n.z};
 if(!(fabsf(height)<10000&&n.y>.57f&&isfinite(n.x)&&isfinite(n.z)))return 0;
 *y=height;*up=n;
 return 1;
}
static void move994(Guide994 *g,float meters){
 g->s+=meters;
 while(g->s>=lane994[g->i].len){
  g->s-=lane994[g->i].len;
  g->i=(g->i+1)%size994;
 }
}
static float limit994(const Guide994 *g){
 const Knot994 *a=lane994+g->i,*b=lane994+(g->i+1)%size994;
 return fminf(g->cruise,a->limit+(b->limit-a->limit)*g->s/a->len);
}
static void start994(Relay91 *r,float gap){
 Guide994 *g=guides994+slot97(r);
 *g=(Guide994){.up={0,1,0},.sign=1,.clearance=.04f};
 if(!size994||count91<3)return;
 const float *m=r->player.valid?r->player.m:line91[r->index].m;
 float best=1e20f;
 for(int i=0;i<size994;i++){
  Knot994 *a=lane994+i,*b=lane994+(i+1)%size994;
  float x=m[12]-a->x,z=m[14]-a->z;
  float u=b->x-a->x,v=b->z-a->z,t=clip994((x*u+z*v)/(a->len*a->len),0,1);
  float d=(x-t*u)*(x-t*u)+(z-t*v)*(z-t*v);
  if(d<best){best=d;g->i=i;g->s=t*a->len;}
 }
 if(best>60.f*60.f)return;
 // Infer the model axis convention and ride offset, not the driver's
 // steering. Reject spins, grid idle, airborne samples and bad contacts.
 float vote=0,ride[9];int samples=0;
 for(int k=1;k<count91;k++){
  const float *a=line91[k-1].m,*b=line91[k].m;
  float x=b[12]-a[12],z=b[14]-a[14],len=hypotf(x,z);
  if(!(len>.15f&&len<10.f))continue;
  float d=(b[8]*x+b[10]*z)/len;
  if(fabsf(d)<.85f)continue;
  vote+=d;
  if(samples<9&&k%5==0&&fabsf(b[5])>.94f){
   float h;Vec994 n;
   if(road994(b[12],b[14],&h,&n)){
    float q=(b[13]-h)*n.y;
    if(q>-.12f&&q<1.1f){
     int j=samples++;
     while(j&&ride[j-1]>q){ride[j]=ride[j-1];j--;}
     ride[j]=q;
    }
   }
  }
  if(samples==9&&fabsf(vote)>32)break;
 }
 if(samples>=3)g->clearance=clip994(ride[samples/2]+.018f,.012f,1.f);
 if(vote<0)g->sign=-1;
 g->cruise=clip994(fmaxf(pace91(0),r->speed),12.f,ghostLimit306);
 g->on=1;
 move994(g,gap);
 r->speed=limit994(g);
}
static float fallback994(float x,float z,Vec994 *up){
 // A missing collision cell may only supply height and tilt from the
 // recording. A spin or a return to the grid must never redirect the ghost.
 float best=1e30f,y=0;
 for(int k=0;k<count91;k++){
  const float *m=line91[k].m;
  float dx=m[12]-x,dz=m[14]-z,d=dx*dx+dz*dz;
  if(d>=best||!(m[5]>.6f&&fabsf(m[13])<10000))continue;
  best=d;*up=unit994((Vec994){m[4],m[5],m[6]});
  y=m[13]+clip994((dx*m[4]+dz*m[6])/m[5],-2.f,2.f);
 }
 return y;
}
static void advance994(Relay91 *r,Guide994 *g,float dt){
 float v=r->speed;
 move994(g,v*dt);
 r->speed+=clip994(limit994(g)-v,-8.f*dt,5.f*dt);
 const Knot994 *a=lane994+g->i,*b=lane994+(g->i+1)%size994;
 float t=g->s/a->len,x=a->x+t*(b->x-a->x),z=a->z+t*(b->z-a->z);
 float dx=a->dx+t*(b->dx-a->dx),dz=a->dz+t*(b->dz-a->dz);
 Vec994 up=g->up;
 float y;
 if(road994(x,z,&y,&up))y+=g->clearance/up.y;
 else y=fallback994(x,z,&up);
 float *m=r->lead.m;
 if(dt>0&&r->lead.valid){
  float k=1.f-expf(-dt*20.f);
  up=unit994((Vec994){g->up.x+k*(up.x-g->up.x),g->up.y+k*(up.y-g->up.y),g->up.z+k*(up.z-g->up.z)});
  // Bound discontinuities without introducing a lag on normal slopes.
  float step=.72f*v*dt+.045f;
  y=m[13]+clip994(y-m[13],-step,step);
 }
 g->up=up;
 Vec994 f={dx*g->sign,0,dz*g->sign};
 f.y=-(up.x*f.x+up.z*f.z)/up.y;
 Vec994 right=unit994(cross994(up,f));
 f=cross994(right,up);
 memcpy(m,&right,12);memcpy(m+4,&up,12);memcpy(m+8,&f,12);
 m[3]=m[7]=m[11]=0;m[12]=x;m[13]=y;m[14]=z;m[15]=1;
 r->lead.valid=1;
}
