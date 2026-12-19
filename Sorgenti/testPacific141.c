#ifdef NDEBUG
#undef NDEBUG
#endif
#include <assert.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
#include "pacific141.h"
static Point141 line[MAX_LINE143];
static void check(const Zone141 *z,float dt){
 const float stride=z->route==JAP_CR147?17.f:16.f;
 for(int i=0;i<MAX_LINE143;i++)line[i].x=i*stride;
 if(z->route==ENG_A149){
  for(int i=160;i<220;i++)line[i].x=2544.f-(i-159)*(2624.f/61.f);
  for(int i=220;i<225;i++)line[i].x=(i-225)*16.f;
 }
 if(z->route==JAP_C144){
  // Synthetic last straight, with a continuous seam at x=0.
  for(int i=0;i<=194;i++)line[i].x=i*18.5f;
  for(int i=195;i<249;i++)line[i].x=3589.f-(i-194)*(3701.f/55.f);
  for(int i=249;i<256;i++)line[i].x=(i-256)*16.f;
 }
 pac141.route=0;
 for(unsigned i=0;i<sizeof courses143/sizeof *courses143;i++){
  const Route143 *c=courses143+i;
  if(c->route==z->route)prepare141(c->id,c->n,c->reverse,line);
 }
 assert(pac141.route==z->route);
 float v[]={z->kmh/3.6f+7,2,0};
 for(float x=z->enter;x<z->release;x+=v[0]*dt){
  float pos[]={x,0,0},slow[]={21,2,0},wrong[]={-52,2,0};
  int seg=(int)floorf(x/(x>=0&&z->route==JAP_C144?18.5f:stride));if(seg<0)seg+=pac141.n;
  assert(!brake141(seg,pos,wrong,dt,4)&&!brake141(seg,pos,slow,dt,4));
  assert(!brake141(seg,pos,v,dt,0)&&!brake141(seg,pos,v,dt,1));
  float dv=brake141(seg,pos,v,dt,4);
  assert(dv>=0&&dv<=14*dt+.0001f&&v[1]==2&&v[2]==0);
  if(x<=z->enter||x>=z->release)assert(!dv);
 }
 printf("route=%d m=%.0f target=%.0f result=%.1f\n",z->route,z->target,z->kmh,v[0]*3.6f);
 assert(v[0]*3.6f>=z->kmh-.01f&&v[0]*3.6f<z->kmh+6);
}
int main(int argc,char **argv){
 setvbuf(stdout,NULL,_IONBF,0);
 if(argc>1){
  int n,rev,count,seg,w;
  while(scanf("%d%d%d",&n,&rev,&count)==3){
   assert(n>0&&n<=MAX_LINE143);
   for(int i=0;i<n;i++)assert(scanf("%f%f",&line[i].x,&line[i].z)==2);
   prepare141(argc>2?argv[2]:n==301?"PACBF":n==253?"PACCF":n==207?"ALASBF":"PACAF",n,rev,line);
   while(count-->0){
    float p[3]={0},v[3],dt;
    assert(scanf("%d%d%f%f%f%f%f%f",&seg,&w,p,p+2,v,v+1,v+2,&dt)==8);
    float y=v[1],dv=brake141(seg,p,v,dt,w);
    assert(v[1]==y&&dv>=0&&dv<=14*dt+.0001f);
    printf("%.6f\n",dv);
   }
  }
  return 0;
 }
 assert(!bot141(0,1,1,0,0,0,0)&&!bot141(1,1,2,0,0,0,0));
 assert(!bot141(3,4,1,0,0,0,0)&&bot141(2,1,2,0,0,0,0));
 assert(!bot141(1,1,1,1,0,2,6)&&!bot141(3,1,1,1,1,2,6));
 assert(bot141(3,1,1,1,0,2,6)&&!bot141(6,1,1,1,0,2,6));
 for(int i=0;i<MAX_LINE143;i++)line[i].x=i*16.f;
 for(int hz=30;hz<=120;hz*=2)
  for(unsigned i=0;i<sizeof zones141/sizeof *zones141;i++)check(zones141+i,1.f/hz);
 for(int i=0;i<MAX_LINE143;i++)line[i].x=i*16.f;
 prepare141("PACAF",210,0,line);assert(!pac141.route);
 prepare141("PACCF",301,1,line);assert(!pac141.route);
 prepare141("PACBF",301,0,line);assert(pac141.route==B_FWD141);
 prepare141("PACBF",210,1,line);assert(!pac141.route);
 prepare141("ALASBF",207,0,line);assert(!pac141.route);
 prepare141("PACCF",253,0,line);assert(pac141.route==C_FWD142);
 float pos[]={1440,0,0},v[]={48,0,0};
 assert(!brake141(90,pos,v,.01f,4));
 prepare141("PACCF",253,1,line);assert(brake141(90,pos,v,.01f,4)>0);
 prepare141("OVAL2F",253,0,line);assert(pac141.route==OVAL_B144);
 prepare141("JAPCF",256,1,line);assert(pac141.route==JAP_CR147);
 float approach[]={750,0,0},fast[]={60,2,0};
 assert(brake141(46,approach,fast,.01f,4)>0);
 prepare141("JAPCF",256,0,line);
 assert(!brake141(46,approach,fast,.01f,4));
 prepare141("JAPCF",255,1,line);assert(!pac141.route);
 prepare141("OVAL2F",253,1,line);assert(pac141.route==OVAL_BR143);
 // Regression: the former wall-side intervention covered metres 0..161.
 for(int x=0;x<=161;x++)for(int offset=-12;offset<=12;offset++){
  float p[]={x,0,offset},speed[]={60,2,1};
  assert(!brake141(x/16,p,speed,1.f/60,4));
  assert(speed[0]==60&&speed[1]==2&&speed[2]==1);
 }
 prepare141("JAPAF",308,0,line);assert(pac141.route==JAP_A148);
 prepare141("ENGCF",228,0,line);assert(pac141.route==ENG_C148);
 prepare141("ENGCF",228,1,line);assert(!pac141.route);
 for(int i=160;i<220;i++)line[i].x=2544.f-(i-159)*(2624.f/61.f);
 for(int i=220;i<225;i++)line[i].x=(i-225)*16.f;
 prepare141("ENGAF",225,0,line);assert(pac141.route==ENG_A149);
 float bend[]={450,0,0},velocity[]={60,2,0};
 assert(!brake141(28,bend,velocity,.01f,4));
 prepare141("ENGAF",225,1,line);assert(pac141.route==ENG_AR149);
 assert(brake141(28,bend,velocity,.01f,4)>0);
 // Last F9 on reverse is scenery only.
 bend[0]=2260;assert(!brake141(141,bend,velocity,.01f,4));
 // This fixture turns back at x=2544, so 3078 m lies on the -X leg.
 bend[0]=2544-(3078-2544);
 velocity[0]=-60;
 assert(brake141(171,bend,velocity,.01f,4)>0);
 prepare141("ENGAF",225,0,line);
 assert(!brake141(171,bend,velocity,.01f,4));
 prepare141("ENGAF",224,1,line);assert(!pac141.route);
 prepare141("ENGCF",229,0,line);assert(!pac141.route);
 prepare141("JAPBF",328,1,line);assert(!pac141.route);
 puts("OK track approaches, authority, airborne and exit guards");
 return 0;
}
