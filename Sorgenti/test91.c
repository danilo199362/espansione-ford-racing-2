#ifdef NDEBUG
#undef NDEBUG
#endif
#define LABX
#define LAB
#define main oldmain
#include "events.c"
#undef main
int main(void){
 setvbuf(stdout,NULL,_IONBF,0);
 float view[16]={1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1};
 float m[16]={0},x,y;
 m[14]=20;
 assert(project91(view,m,1.3,1.7,&x,&y)&&x==.5f&&y<.5f);
 m[12]=4;
 assert(project91(view,m,1.3,1.7,&x,&y)&&x>.5f);
 m[14]=-5;
 assert(!project91(view,m,1.3,1.7,&x,&y));
 float pace22[]={0,0,30};
 for(int length=1;length<=10;length++){
  init(3,240);relayLaps22=length;
  for(int n=0;n<600;n++){m[14]=1.5f*n;run91(&cpu91,1,n/600.f,.05f,m,pace22);}
  for(int lap=2;lap<=length;lap++){
   m[14]=0;
   run91(&relay,lap,0,.05f,m,pace22);
   assert(cpu91.active&&relay.active);
   for(int n=0;n<1005;n++){
    run91(&cpu91,lap,.1f,.05f,m,pace22);
    run91(&relay,lap,.1f,.05f,m,pace22);
   }
   assert(cpu91.completed==lap-1&&relay.completed==lap-1);
   assert(reserve22(relay.completed)==1+(lap%2));
  }
  run91(&relay,length+1,0,.05f,m,pace22);
  assert(finished&&!relay.active&&!cpu91.active&&score==length-1);
 }
 puts("OK solo 1..10 laps and alternating reserves");
 for(int hz=30;hz<=120;hz*=2){
  float dt=1.f/hz;
  for(int s=45;s<=80;s+=5){
   init(3,240);
   float v[]={0,0,s};
   m[12]=0;
   for(int k=0;k<60*hz;k++){
    m[14]=s*k*dt;
    run91(&cpu91,1,k/(60.f*hz),dt,m,v);
   }
   m[14]=0;
   for(int k=0;k<20*hz;k++){
    v[2]=fminf(s,v[2]+3*dt);
    run91(&cpu91,2,.01f,dt,m,v);
    m[14]+=v[2]*dt;
    if(!cpu91.active)break;
   }
   printf("CPU at %d Hz from %.0f km/h, swap %.1f draft %.1f\n",hz,s*3.6,cpu91.elapsed,cpu91.drafting);
   assert(cpu91.completed==1&&cpu91.drafting>2&&cpu91.elapsed>=30.f/10.f-.01f&&cpu91.elapsed<30&&relay.active);
  }
 }
 return oldmain();
}
