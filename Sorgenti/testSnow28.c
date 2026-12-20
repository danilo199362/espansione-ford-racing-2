#ifdef NDEBUG
#undef NDEBUG
#endif
#include <assert.h>
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
static int humans=1,net;
typedef void (__stdcall *Ray52)(float,float,float,float,float,float,float,DWORD,DWORD);
static float clamp511(float x){return fmaxf(0,fminf(1,x));}
#include "snow28.h"
static int calls;
static const float *bounds;
static void __stdcall sample(float a,float b,float c,float d,float x,float y,float angle,DWORD tex,DWORD rgba){
 assert(tex==88 && (rgba>>24)>=6 && (rgba>>24)<180 && isfinite(angle));
 assert(a<x&&c>x&&b<y&&d>y);
 float pad=hypotf((c-a)*.5f,(d-b)*.5f);
 assert(x-pad>bounds[0]&&y-pad>bounds[1]&&x+pad<bounds[2]&&y+pad<bounds[3]);
 ++calls;
}
int main(void){
 float tiles[][4]={{0,0,1,1},{0,0,1,.5},{0,.5,1,1},{0,0,.5,1},{.5,0,1,1}};
 float vel[]={0,0,0},m[]={1,0,0,0,0,1,0,0,0,0,1,0,15,12,322,1};
 int frames=0,min=999,max=0;
 int total[2][5]={{0}};
 for(int dir=0;dir<2;dir++){
  m[0]=m[10]=dir?-1:1;
  startSnow28(dir?"ALASBR":"ALASBF");assert(snow28.on);
  for(int tick=0;tick<600;tick++){
   humans=2;
   float old=snow28.field[0].y;
   vel[2]=tick<100?0:60*m[10];m[14]+=vel[2]/60.f;
   stepSnow28(0,m,vel,1.f/60);
   float now=snow28.field[0].y;
   assert(now!=old && fabsf(wrap28(now-old)+snow28.field[0].fall/60)<.00001f);
   float other[16];memcpy(other,m,sizeof m);other[12]+=90;
   stepSnow28(1,other,vel,1.f/60);
   assert(now==snow28.field[0].y);
   if(tick>10){
    cameraSnow28(m,1,1.33f);cameraSnow28(other,1,1.33f);
    assert(snow28.view[0].got&&snow28.view[1].got);
   }
   for(int v=0;v<5;v++){
    calls=0;bounds=tiles[v];
    int n=drawSnow28(v==2||v==4,bounds,88,sample);
    assert(n==calls&&n>=12&&n<=(v?140:235));
    total[dir][v]+=n;
    if(n<min)min=n;if(n>max)max=n;frames++;
   }
  }
  for(int v=0;v<5;v++){
   printf("Snow direction %d view %d mean %.2f\n",dir,v,total[dir][v]/600.0);
   assert(total[dir][v]>120*600);
  }
  assert(!drawSnow28(0,bounds,0,sample)&&!drawSnow28(2,bounds,88,sample));
  float y=snow28.field[1].y;stepSnow28(0,m,vel,0);assert(y==snow28.field[1].y);
  for(int i=0;i<5;i++){
   const char *names[]={"ALASAF","ALASCR","JAPAF","ALASBFX",NULL};
   startSnow28(names[i]);assert(!snow28.on&&!drawSnow28(0,bounds,88,sample));
  }
 }
 printf("OK snow, %d views (%d..%d sprites), forward, reverse, stationary, speed, split bounds, pause and exit\n",frames,min,max);
 return 0;
}
