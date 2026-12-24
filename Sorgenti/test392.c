// Run only inside the empty, temporary build folder.
#define main modelsMain392
#include "testModels91.c"
#undef main
static int __cdecl probe392(int a,void *arg){return 0;}
int main(void){
 assert(CreateDirectoryA("LapTest392",NULL)&&SetCurrentDirectoryA("LapTest392"));
 assert(CreateDirectoryA("SAVEDATA",NULL));
 raceBase=(DWORD)VirtualAlloc(NULL,0x97000,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE);
 assert(raceBase);baseEvent=probe392;
 open12();open20();open25();
 for(int m=1;m<=3;m+=2)for(int r=0;r<2;r++){
  mode=m;U(raceBase+0x9024)=m;U(raceBase+0x1e00)=r;
  for(int type=0;type<3;type++){
   U(raceBase+0x900c)=type==1?raceBase+0x8900:0;
   U(raceBase+0x9520)=type==2;
   race20();
   int t=type==1?1+r:7;
   int slot=type==2?0x9600+24*m+12*r:type==1?0x9400+12*m:0x9100+24*(m-1)+12*r;
   assert(U(raceBase+0x9448)==m);
   DWORD row=U(raceBase+slot+4)+t*2160+360+60;
   U(row)=0x01434552;U(row+4)=0x42900000+m*100+r;U(row+8)=0xf3210012;
   Event(69,NULL);
  }
 }
 memset(tables,0,sizeof tables);memset(fr3records,0,sizeof fr3records);memset(historic,0,sizeof historic);
 opened=loaded20=loaded25=0;open12();open20();open25();
 assert(!locked&&!locked20&&!locked25);
 for(int m=1;m<=3;m+=2)for(int r=0;r<2;r++){
  DWORD key=0x42900000+m*100+r;
  assert(U(tables[m-1][r][1]+7*2160+424)==key);
  assert(U(fr3records[m][1]+(1+r)*2160+424)==key);
  assert(U(historic[m][r][1]+7*2160+424)==key);
  assert(U(fr3records[m][1]+(1+r)*2160+428)==0xf3210012);
  assert(!U(tables[m-1][r][2]+7*2160+424)&&!U(fr3records[0][1]+(1+r)*2160+424));
 }
 puts("OK 392: save event and disk reload of Turbo/Relay laps, three banks, both directions, pilot and vehicle");
 return 0;
}
