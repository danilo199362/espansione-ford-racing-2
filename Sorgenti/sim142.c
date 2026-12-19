#ifdef NDEBUG
#undef NDEBUG
#endif
#include <stdio.h>
#include <math.h>
#include <string.h>
#include <assert.h>
#include "pacific141.h"
/* Longitudinal integration on the loaded centreline. Each row specifies a
   fresh traversal with a wheel contact count sampled once per metre. */
int main(void){
 int n,rev,cases;
 char track[16];Point141 line[MAX_LINE143]={0};
 while(scanf("%15s%d%d%d",track,&n,&rev,&cases)==4){
  assert(n>0&&n<=MAX_LINE143);
  for(int j=0;j<n;j++)assert(scanf("%f%f",&line[j].x,&line[j].z)==2);
  prepare141(track,n,rev,line);
  while(cases-->0){
   int start,end,hz;
   float entry,accel,side;
   char contacts[512];
   assert(scanf("%d%d%f%d%f%f%511s",&start,&end,&entry,&hz,&accel,&side,contacts)==7);
   assert(start<end&&hz>=30&&strlen(contacts)==(unsigned)(end-start)&&entry>0);
   float speed=entry/3.6f,dt=1.f/hz;
   int seg=0;
   for(float m=start;m<end;){
    int wheels=contacts[(int)floorf(m-start)]-'0';
    if(wheels>=2)speed+=accel*dt;
    if(pac141.route){
     float pos=m;
     if(m<0){assert(pac141.route==JAP_C144||pac141.route==ENG_A149);pos+=pac141.at[n];}
     if(pos<pac141.at[seg])seg=0;
     while(seg+1<n&&pac141.at[seg+1]<=pos)seg++;
     assert(seg+1<n||pac141.route==JAP_C144||pac141.route==ENG_A149);
     float len=pac141.at[seg+1]-pac141.at[seg];
     Point141 *a=pac141.line+seg;
     float dx=(a[1].x-a->x)/len,dz=(a[1].z-a->z)/len;
     float p[]={a->x+(pos-pac141.at[seg])*dx,0,a->z+(pos-pac141.at[seg])*dz};
     p[0]-=side*dz;p[2]+=side*dx;
     float v[]={dx*speed,2,dz*speed};
     float dv=brake141(seg,p,v,dt,wheels);
     assert(dv>=0&&dv<=14.001f*dt&&v[1]==2&&(wheels>=2||dv==0));
     speed-=dv;
    }
    assert(speed>0);
    m+=dt*speed;
   }
   printf("%.3f\n",speed*3.6f);
  }
 }
 return 0;
}
