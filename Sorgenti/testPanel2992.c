#define main models2992
#include "testModels91.c"
#undef main
static Extra entries[3],source;
static DWORD list[4];
static BYTE vintage[0xc8],modern[0xc8],frozen[0xc8];
static void startPanel(int modernStart,int mph){
 memset(slots91,0,sizeof slots91);
 memset(entries,0,sizeof entries);
 U(0x799a3c)=(DWORD)(modernStart?modern:vintage);
 U(0x7997b4)=(DWORD)list;
 U(0x7997b0)=mph?0xee:0xe9;
 list[2]=(DWORD)entries;
 U(entries[0].car)=0x4dd2f0;
 if(modernStart){
  U((DWORD)entries+12)=(DWORD)(entries+1);
  U((DWORD)(entries+1)+12)=(DWORD)(entries+2);
  U(entries[0].car)=0x4dcf40;U(entries[1].car)=0x4dd1f0;U(entries[2].car)=0x4dcb30;
  U(0x7998e0)=7;U(0x799818)=41;
 }else for(int i=0;i<8;i++)U(0x799908+20*i)=80+i;
 U(0x799804)=12;U(0x7997c8)=20;U(0x7998f4)=99;
}
int main(void){
 raceBase=(DWORD)world;
 DWORD orig[35]={0};
 orig[18]=(DWORD)&source;
 U(source.car+0x190)=(DWORD)vintage;
 U(vintage+0x14)=3;
 strcpy((char*)vintage+0x18,"_oldbzl");
 strcpy((char*)vintage+0x48,"_old160");
 strcpy((char*)vintage+0x58,"_old280");
 strcpy((char*)vintage+0x78,"_rvout7");
 *(float*)(vintage+0x94)=7000;
 U(vintage+0x98)=51;
 memcpy(frozen,vintage,sizeof frozen);
 U(modern+0x14)=2;
 strcpy((char*)modern+0x18,"_bezel");
 strcpy((char*)modern+0x48,"_spd180");
 strcpy((char*)modern+0x58,"_spd400");
 strcpy((char*)modern+0x68,"_rvin8");
 strcpy((char*)modern+0x78,"_rvout8");
 *(float*)(modern+0x90)=*(float*)(modern+0x94)=8000;
 U(modern+0x98)=68;
 for(int k=0;k<4;k++){
  for(int n=0x174;n<=0x19c;n+=4)U(model[k]+n)=(DWORD)component[k];
  U(model[k]+0x174)=(DWORD)body[k];component[k][0x14]=7;
  U(model[k]+0x190)=(DWORD)(k==2?vintage:modern);
  *(float*)(component[k]+0x2c)=k==0||k==3?7000:6000;
  if(k==3)continue;
  sprintf((char*)component[k],"X%02d",13+k);
  instruments262(k+13,model[k],orig);
  BYTE *p=(BYTE*)U(model[k]+0x190);
  assert(p==(BYTE*)hud26[13+k]&&!memcmp(p,vintage,0x78));
  assert(!strcmp((char*)p+0x78,k?"_rvout7":"_rvout8"));
  assert(*(float*)(p+0x94)==(k?7000:8000));
  assert(*(float*)(component[k]+0x2c)==(k?6000:7000));
 }
 assert(!memcmp(frozen,vintage,sizeof frozen));
 for(int start=0;start<2;start++)for(int mph=0;mph<2;mph++){
  startPanel(start,mph);
  fail2992=start?10:4;released262=0;
  assert(panel2992((DWORD)(start?vintage:modern)));
  assert(released262==fail2992&&U(0x799804)==12&&U(0x7997c8)==20&&U(0x7998f4)==99);
  assert(U(entries[0].car)==(start?0x4dcf40:0x4dd2f0));
  fail2992=-1;
  for(int mode=0;mode<3;mode++){
   init(3,240);started=1;net=mode?4:0;humans=mode?2:1;room97.seat=mode==2;
   startPanel(start,mph);
   for(int change=1;change<=8;change++){
    int next=start^(change&1),k=next?3:(change/2)%3;
    int leg=reserve22(change);
    legs57[leg]=(DWORD)model[k];relay.models[leg]=(DWORD)actor[leg];
    relay.completed=change;
    swap57(props91[0],drive91[0],&relay);
    DWORD dest=U(model[k]+0x190);
    assert(U(0x799a3c)==(DWORD)overlay58&&!memcmp(overlay58,(void*)dest,0xc8));
    assert(U(0x799a08)==(DWORD)overlay58+(mph?0x88:0x8c));
    assert(strstr(paths2992[0],next?(mph?"_spd180.":"_spd400."):(mph?"_old160.":"_old280.")));
    assert(!!U(0x7998e0)==next&&U(0x7998f4));
    if(start){
     assert(U(entries[0].car)==(next?0x4dcf40:(DWORD)idleBox2992));
     assert(U(entries[1].car)==(next?0x4dd1f0:0x4dd2f0));
     assert(U(entries[2].car)==(next?0x4dcb30:(DWORD)idleRpm2992));
    }else assert(U(entries[0].car)==(next?(DWORD)modern2992:0x4dd2f0));
    int n=loads2992;
    assert(panel2992(dest)&&loads2992==n);
   }
  }
 }
 startPanel(0,0);
 assert(panel2992(U(model[0]+0x190))&&strstr(paths2992[0],"_rvout8."));
 assert(panel2992(U(model[1]+0x190))&&strstr(paths2992[0],"_rvout7."));
 U(entries[0].car)=0x4dc290;
 assert(!panel2992((DWORD)modern));
 assert(!memcmp(frozen,vintage,sizeof frozen));
 puts("OK 2992: F1, Escort RS2000 6/7k, RS200 7/8k. 96 full Relay HUD swaps, both starts, solo/LAN host/client, km/h and mph, rollback and compact HUD guard");
 return 0;
}
