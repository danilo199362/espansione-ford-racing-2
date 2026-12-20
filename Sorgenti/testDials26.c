#define main legacy26
#include "testModels91.c"
#undef main
int main(void){
 static const int rpm[]={4,4,6,6,5,6,6,7,7,5,6,6,6,7,6,6,7,7,7,7,7,7,7,7};
 static BYTE donor[0xc8],car[0x1a0],motor[0x100],saved[0xc8],original[0x100];
 assert(dial26(0)==0&&dial26(4001)==6&&dial26(6001)==8&&dial26(9000)==0);
 for(int j=0;j<2;j++){
  memset(donor,0,sizeof donor);
  if(j)strcpy((char*)donor+0x68,"_rvin14");
  strcpy((char*)donor+0x78,"_rvout14");
  *(float*)(donor+0x90)=j?14000.f:0.f;
  *(float*)(donor+0x94)=14000.f;
  strcpy((char*)donor+0x18,"_bezel");
  U(0x7997c8)=23;
  memcpy(saved,donor,sizeof donor);
  U(0x799a3c)=(DWORD)donor;
  U(0x7998e0)=j?14:0;U(0x7998f4)=14;
  for(int k=0;k<24;k++){
   int i=(k*7)%24;
   int target=rpm[i]+1;
   sprintf((char*)motor,"X%02d",i);
   *(float*)(motor+0x2c)=rpm[i]*1000.f;
   memcpy(original,motor,sizeof motor);
   U(car+0x188)=(DWORD)motor;
   U(car+0x190)=(DWORD)donor;
   attachDial26(i,car,specs[i].category);
   BYTE *d=(BYTE*)U(car+0x190);
   assert(d==(BYTE*)hud26[i]&&!memcmp(d,donor,0x18)&&!memcmp(d+0x28,donor+0x28,0x40)&&!memcmp(d+0x98,donor+0x98,0x30));
   assert(atoi((char*)d+0x78+6)==target&&*(float*)(d+0x94)==1000.f*target);
   assert(atoi((char*)d+0x68+5)==j*target&&*(float*)(d+0x90)==1000.f*target*j);
   int classic=specs[i].category==1;
   assert(!strcmp((char*)d+0x18,classic?"_oldbzl":"_bezel"));
   gauge58((DWORD)motor,(DWORD)car,1);
   assert(U(0x7997c8)==(classic?31:23));
   assert(U(0x7998e0)==j*target&&U(0x7998f4)==target);
   assert(*(float*)(U(0x799a3c)+0x94)==target*1000.f);
   // Back to native: even at identical rpm the original gets its own cap.
   BYTE nativeMotor[0x100]={0};
   *(float*)(nativeMotor+0x2c)=6000.f;
   U(car+0x190)=(DWORD)donor;
   gauge58((DWORD)nativeMotor,(DWORD)car,1);
   assert(U(0x7997c8)==23&&U(0x7998f4)==14);
   assert(!memcmp(donor,saved,sizeof donor)&&!memcmp(motor,original,sizeof motor));
  }
 }
 strcpy((char*)motor,"V8");
 assert(!motorDial26((DWORD)motor));
 puts("OK 24 imports, old and modern RPM gauges, relay transitions, shared originals and engine unchanged");
 return 0;
}
