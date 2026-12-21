#define main legacy2994
#include "testModels91.c"
#undef main
static int marks994,missing994;
static void __stdcall mark994(float a,float b,float c,float d,float x,float y,float angle,DWORD tex,DWORD color){
 assert(tex==88&&fabsf(fabsf(angle)-.78f)<.001f);
 if(color==0xffffd347){assert(fabsf(d-b-.014f)<1e-5f);marks994++;}
 else assert(color==0xed281b0c);
}
static int slope994(float x,float z,float *y,float *n,void *cache){
 assert(cache&&U(cache)==0);
 if(missing994)return 0;
 *y=3+.10f*x-.16f*z;
 n[0]=-.1f;n[1]=1;n[2]=.16f;return 1;
}
static float dot994(const float *a,const float *b){
 return a[0]*b[0]+a[1]*b[1]+a[2]*b[2];
}
int main(void){
 static float points[80][4];
 raceBase=(DWORD)world;probe994=slope994;
 for(int dir=-1;dir<=1;dir+=2)for(int hz=30;hz<=120;hz*=2){
  init(3,80);started=1;humans=1;net=0;
  for(int k=0;k<80;k++){
   float t=dir*6.2831853f*k/80;
   points[k][0]=200*cosf(t);points[k][2]=66*sinf(t);
  }
  course994(points,80);assert(size994>300);
  count91=700;clock91=35;
  for(int k=0;k<count91;k++){
   float *a=line91[k].m,t=dir*6.2831853f*k/count91;
   a[12]=200*cosf(t);a[14]=66*sinf(t);
   a[13]=3+.1f*a[12]-.16f*a[14]+.03f;
   a[5]=a[15]=1;a[8]=-dir*sinf(t);a[10]=dir*cosf(t);
   line91[k].time=k*.05f;
   if(k>210&&k<330){a[12]+=24;a[13]-=5;a[8]*=-1;a[10]*=-1;}
  }
  start91(&relay,2,0,45);
  assert(guides994[0].on);
  float low=100,high=0;int braking=0;
  for(int j=0;j<hz*55;j++){
   float last[16],before=relay.speed;
   memcpy(last,relay.lead.m,64);
   advance91(&relay,1.f/hz);
   float *m=relay.lead.m;
   assert(fabsf(m[13]-(3+.1f*m[12]-.16f*m[14]))<.10f&&m[13]>3+.1f*m[12]-.16f*m[14]);
   assert(fabsf(m[12]*m[12]/40000.f+m[14]*m[14]/4356.f-1)<.008f);
   assert(dot994(m+8,last+8)>.99f&&dot994(m+4,last+4)>.99f);
   assert(fabsf(dot994(m,m+4))<.001f&&fabsf(dot994(m+8,m+8)-1)<.001f);
   assert((m[12]-last[12])*m[8]+(m[14]-last[14])*m[10]>0);
   assert(relay.speed<=120.f/3.6f+.001f&&relay.speed>=before-8.01f/hz);
   if(before>relay.speed&&fabsf(m[12])<185)braking++;
   if(relay.speed<low)low=relay.speed;
   if(relay.speed>high)high=relay.speed;
   Relay91 other={0};Ghost97 data=encode97(&relay);
   assert(accept97(&other,&data)&&other.lead.valid&&other.lead.m[12]==m[12]);
  }
  assert(low<17&&high>27&&braking>0);
  missing994=1;advance91(&relay,.03f);missing994=0;
  assert(isfinite(relay.lead.m[13]));
  relay.marker=1;relay.markerX=.5f;relay.markerY=.4f;
  arrow91(88,mark994);assert(!relay.marker);
  relay.marker=1;chevron994(&relay,88,mark994,0,.5f,1,.5f);assert(!relay.marker);
 }
 assert(marks994==24);
 init(3,80);assert(!size994&&!guides994[0].on);
 points[0][0]=NAN;course994(points,80);assert(!size994);
 puts("OK 2994: 30/60/120 Hz, reverse, bank and grade, recorded spin, approach braking, missing contact, LAN pose, doubled marker, reset");
 return 0;
}
