// Run the actual runtime predicates on the last good and first broken
// samples. No game memory, window, or DirectInput device is needed.
#define main models986
#include "testModels91.c"
#undef main
#undef assert
#define assert(x) do{if(!(x)){fprintf(stderr,"986 line %d: %s\n",__LINE__,#x);return 1;}}while(0)
int main(void){
 // Last usable off-road positions from the failing passes, both variants.
 static const float strikes[][4]={
  {-749.243f,94.404f,-30.05f,-5.875f},{-742.359f,94.976f,34.8f,18.3f},
  {-746.632f,94.932f,-7.305f,-1.081f},{-744.917f,94.941f,-35.f,-5.73f},
  {-750.967f,93.601f,-38.079f,-7.89f}
 };
 for(int side=0;side<2;side++){
  const char *tag=side?"ENGBR":"ENGBF";
  for(int i=0;i<5;i++){
   const float *s=strikes[i];
   float a[]={s[0],30.f,s[1]},b[]={s[2],.2f,s[3]};
   assert(!rail998("ENGAF",a,b,.02f)&&!rail998(NULL,a,b,.02f));
   assert(rail998(tag,a,b,.02f)&&a[2]<s[1]&&a[2]>=s[1]-.251f);
   assert(a[1]==30.f&&b[1]==.2f);
  }
  for(int rate=30;rate<=240;rate*=2){
   float dt=1.f/rate;
   float a[]={side?-726.569f:-781.f,29.947f,side?96.922f:75.f};
   float b[]={side?-44.028f:40.f,0.f,side?-3.857f:26.f};
   int contacts=0,passed=0;
   for(int frame=0;frame<rate*2;frame++){
    float speed=b[0]*b[0]+b[2]*b[2];
    contacts+=rail998(tag,a,b,dt);
    assert(b[0]*b[0]+b[2]*b[2]<=speed+.005f);
    assert(side?b[0]<-24.f:b[0]>24.f);
    a[0]+=dt*b[0];a[2]+=dt*b[2];
    if(a[0]>=-755.f&&a[0]<=-741.f){
     float m;
     assert(a[2]<=edge998(a[0],&m)+.04f);
     passed++;
    }
   }
   assert(passed&&contacts);
  }
  for(int x=-788;x<=-725;x++){
   float a[]={x,30.f,81.242f+.318f*(x+746.92f)},b[]={55.f,0.f,17.49f};
   assert(!rail998(tag,a,b,.04f));
   a[1]=40.f;a[2]=95.f;
   assert(!rail998(tag,a,b,.04f));
  }
  float a[]={-746.f,30.f,90.f},b[]={0.f,0.f,-30.f};
  assert(!rail998(tag,a,b,.02f));
  b[2]=90.f;assert(rail998(tag,a,b,.04f)&&b[2]<32.f);
 }
 puts("OK 998: 5 edge samples, ENGBF/ENGBR passes at 30/60/120/240 Hz, centre line, inward motion, airborne and other tracks");


 // Regression for the grass corner. The two passes ended on the old
 // guard itself, at 176 and 11 km/h. Measure the new clearance against
 // the converted track vertices rather than just testing edge998 itself.
 static const float verge[][2]={
  {-762.15f,83.63f},{-758.62f,85.32f},{-755.12f,87.08f},
  {-751.66f,88.90f},{-748.22f,90.77f},{-744.81f,92.71f},{-741.43f,94.70f}
 };
 for(int i=0;i<7;i++){
  float m;
  assert(edge998(verge[i][0],&m)<verge[i][1]-1.25f);
 }
 for(int side=0;side<2;side++){
  const char *tag=side?"ENGBR":"ENGBF";
  for(int dir=0;dir<2;dir++){
   float x=dir?-745.768f:-754.018f,z=dir?93.547f:90.930f,m;
   assert(edge998(x,&m)<z-2.9f);
   for(int rate=20;rate<=320;rate*=2){
    float h=1.f/rate;
    float a[]={dir?-726.248f:-784.091f,30.f,dir?97.606f:74.617f};
    float b[]={dir?-18.991f:48.083f,0.f,dir?-2.053f:22.127f};
    int passed=0,hits=0;
    for(int f=0;f<rate*5;f++){
     b[2]+=h*1.5f;
     hits+=rail998(tag,a,b,h);
     a[0]+=h*b[0];a[2]+=h*b[2];
     if(a[0]>=-760.f&&a[0]<=-742.f){
      float u=a[0]+744.81f;
      assert(a[2]<92.71f+u*(.583f+.00265f*u)-1.40f);
     }
     if(dir?a[0]<-760.f:a[0]>-742.f){passed=1;break;}
    }
    assert(passed&&hits);
   }
  }
 }
 puts("OK 999: grass seam clearance, both approaches and tags, 20-320 Hz");


 static const float cases[][6]={
  {-750.771f,49.639f,90.367f,-34.468f,-161.446f,25.94f},
  {-743.361f,38.101f,95.329f,-59.148f,-255.620f,42.687f},
  {-746.788f,37.591f,94.377f,-4.912f,-104.978f,38.352f},
  {-746.669f,37.724f,94.370f,-20.272f,-136.380f,-51.079f}
 };
 float p[]={-744.917f,30.119f,94.941f},v[]={-35.054f,.814f,-5.731f};
 Anchor986 a={0};
 assert(!anchorStep986(&a,11,.65f,p,v));
 for(int i=0;i<4;i++){
  assert(anchorStep986(&a,11,.1f,cases[i],cases[i]+3));
  assert(a.path==.65f);
 }
 v[1]=NAN;assert(anchorStep986(&a,11,.1f,p,v));
 assert(!anchorStep986(&a,12,.1f,p,v)&&!a.valid);
 v[1]=13.f;v[0]=110;assert(!unstable986(p,v));
 v[1]=-32.f;assert(!unstable986(p,v));
 for(int k=0;k<8;k++){
  assert(!authority986(0,k,1,0,0,0,0));
  assert(authority986(1,k,1,0,0,0,0));
  assert(authority986(1,k,1,4,0,4,8)==(!k||k>=4));
  assert(authority986(1,k,1,4,2,4,8)==!k);
  assert(watch986(k,4,2)==!k&&watch986(k,0,1)==!k);
  assert(!watch986(k,0,2));
 }
 int cuts=0;
 for(int role=0;role<3;role++){
  reset49();
  DWORD now=0xfffffe00u,group=CHASE65;
  assert(!request65(group,0,now));
  assert(!request65(group,1,now+200)&&!request65(group,0,now+380));
  for(int b=1;b<=8;b++){
   now+=1200;relay.completed=b;relay.applied=reserve22(b);
   DWORD dest=group==CHASE65?BONNET65:CHASE65;
   assert(!request65(group,0,now));
   assert(!request65(group,1,now+200));
   assert(!request65(group,1,now+280));
   if((b+role)%2){
    assert(!request65(dest,1,now+320)); // native switch
    assert(!request65(dest,0,now+400));
   }else{
    assert(request65(group,1,now+360)==dest);cuts++;
    assert(!request65(dest,1,now+440)); // held key
    assert(!request65(dest,0,now+480));
   }
   group=dest;
   assert(!request65(group,1,now+720));
   assert(!request65(60001,1,now+750)); // cutscene or results
   assert(!request65(group,0,now+970));
  }
 }
 assert(cuts==12);
 puts("OK 986: 4 recorded impacts, valid jumps, race ownership, 24 camera transitions including native responses, held Enter and timer wrap");
 return 0;
}
