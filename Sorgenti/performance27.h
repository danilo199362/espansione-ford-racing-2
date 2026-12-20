#include "dials26.h"
/* Same string key and aligned list layout as the native component loaders. */
static DWORD component27(DWORD db,const char *id){
 if(!db)return 0;
 DWORD node=U(db+8);
 for(int j=0;node&&j<512;j++,node=U(node+12)){
  DWORD d=(node+31)&~15u;
  if(!memcmp((void*)d,id,4))return d;
 }
 return 0;
}
#include "handling212.h"
// Capri RS2600. FR2 forces an upshift at 95% redline. Its computed
// full-throttle downshift limit is peak power (redline on this curve).
// Keep 500 rpm of hysteresis without touching torque, gears or redline.
static void capri213(int i,DWORD motor){
 if(i!=4||!motor||memcmp((void*)motor,"X04",4))return;
 float limit,redline;
 memcpy(&limit,(void*)(motor+0x28),4);
 memcpy(&redline,(void*)(motor+0x2c),4);
 if(redline==5000.f&&limit>4250.f&&limit<=redline){
  const float down=4250.f;
  memcpy((void*)(motor+0x28),&down,4);
 }
}
static int apply27(int i,Extra *e){
 static const float mph[24]={
#include "speed27.inc"
 };
 const DWORD tables[]={U(0x52f798),U(0x52f8b4),U(0x52fe5c),U(0x52fa18),U(0x52fa78),U(0x52fa94),U(0x52fa94)};
 static const unsigned offsets[]={0x174,0x178,0x17c,0x188,0x18c,0x198,0x19c};
 char key[4]={'X','0'+i/10,'0'+i%10,0};
 DWORD p[7];
 for(int j=0;j<7;j++){
  if(j==6)key[0]='Y';
  if(!(p[j]=component27(tables[j],key)))return 0;
 }
 /* The native loader fills body+0x6c AFTER selection. Use the same live record. */
 if(memcmp((void*)(p[0]+0x58),(void*)p[0],4))return 0;
 capri213(i,p[3]);
 for(int j=0;j<7;j++)U(e->car+offsets[j])=p[j];
 memcpy(e->car+0x14c,mph+i,4);
 apply212(i,e->car);

 return 1;
}
