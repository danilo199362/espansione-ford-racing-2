#define main legacy262
#include "testModels91.c"
#undef main
int main(void){
 static Extra refs[8],copies[8],entry;
 static BYTE old[2][0xc8],frozen[2][0xc8],modern[0xc8],flat[0xc8],car[0x1a0],motor[0x100];
 DWORD orig[35]={0},list[4]={0};
 strcpy((char*)modern+0x48,"_spd180");
 strcpy((char*)modern+0x58,"_spd400");
 strcpy((char*)modern+0x68,"_rvin7");
 strcpy((char*)modern+0x78,"_rvout7");
 strcpy((char*)flat+0x48,"_flat160");
 strcpy((char*)flat+0x58,"_flat280");
 U(flat+0x98)=12;
 for(int k=0;k<2;k++){
  int j=k?7:0;
  orig[j]=(DWORD)(refs+j);
  U(refs[j].car+0x190)=(DWORD)old[k];
  strcpy((char*)old[k]+0x18,"_oldbzl");
  strcpy((char*)old[k]+0x48,"_old160");
  strcpy((char*)old[k]+0x58,"_old280");
  sprintf((char*)old[k]+0x78,"_rvout%d",k+6);
  U(old[k]+0x98)=19;
  *(float*)(old[k]+0x94)=(6+k)*1000.f;
 }
 memcpy(frozen,old,sizeof frozen);
 memcpy(copies,refs,sizeof copies);
 int changed=0;
 for(int i=0;i<24;i++){
  int selected=i==9||i==11||i==12;
  sprintf((char*)motor,"X%02d",i);
  *(float*)(motor+0x2c)=i==9?5000.f:6000.f;
  U(car+0x188)=(DWORD)motor;
  U(car+0x190)=(DWORD)modern;
  assert(roundMotor262((DWORD)motor)==selected);
  instruments262(i,car,orig);
  BYTE *panel=(BYTE*)U(car+0x190);
  if(!selected){
   assert(!strcmp((char*)panel+0x58,"_spd400"));
   continue;
  }
  changed++;
  assert(panel==(BYTE*)hud26[i]&&!memcmp(panel,old[i!=9],0xc8));
  for(int mph=0;mph<2;mph++){
   U(0x799a3c)=(DWORD)flat;
   U(0x7997b4)=(DWORD)list;
   list[2]=(DWORD)&entry;
   U(entry.car)=0x4dd490;
   U(0x799804)=18;U(0x7998a4)=0;
   U(0x7997b0)=mph?0xee:0xe9;
   fail262=4;released262=0;
   relayPanel262((DWORD)panel);
   assert(U(entry.car)==0x4dd490&&U(0x799804)==18&&released262==4);
   fail262=-1;
   relayPanel262((DWORD)panel);
   assert(U(entry.car)==0x4dd2f0&&U(0x799804)==100&&U(0x799994)==108);
   assert(U(0x799a08)==(DWORD)overlay58+(mph?0x88:0x8c)&&U(U(0x799a3c)+0x98)==19);
   assert(readout262==(mph?160:280));
   int n=released262;
   relayPanel262((DWORD)panel);
   assert(released262==n);
   relayPanel262((DWORD)flat);
   assert(U(entry.car)==0x4dd490&&U(0x799804)==200&&U(0x799994)==208&&U(0x7998a4)==209);
   assert(U(U(0x799a3c)+0x98)==12);
  }
 }
 assert(changed==3&&!memcmp(frozen,old,sizeof frozen)&&!memcmp(copies,refs,sizeof copies));
 puts("OK 3 Classic speedometers, km/h and mph, relay and rollback, 21 other imports and native records preserved");
 return 0;
}
