// No game or profile access. Build in an isolated temporary working directory.
#define main modelsMain397
#include "testModels91.c"
#undef main
static BYTE ctx397[0x1000],motor397[256],race397[256],rigid397[2][0x800];
static DWORD entities397[2][2];
static int __cdecl base397(int action,void *entity){
 assert(action==9);
 if(entity==entities397[1]&&U(raceBase+0x1f28)==8)*(float*)(drive91[1]+0xf4)*=1.5f;
 return 0;
}
static void emit397(int j){
 BYTE *p=props91[j],*b=rigid397[j];void *obj=entities397[j];
 if(native397!=5){assert(!Event(9,obj));return;}
 // Standard / Relay include native camera, controls and terrain outside this fixture.
 Pace397 a=before397(obj);
 base397(9,obj);a.baseSpeed=speed397(b);a.basePower=*(float*)(drive91[j]+0xf4);
 sample18(j,p,b,0,obj,&a);
}
int main(void){
 assert(CreateDirectoryA("Test397",NULL)&&SetCurrentDirectoryA("Test397"));
 assert(CreateDirectoryA("FR2Mod",NULL));
 raceBase=(DWORD)world;baseEvent=base397;
 U(0x52c5d0)=(DWORD)ctx397;
 U(0x52cf9c)=(DWORD)motor397;U(motor397+4)=(DWORD)race397;U(race397+0x6c)=3;
 U(raceBase+0x1e00)=1;
 U(0x52e810)=0x3d4ccccd; // 0.05 seconds
 strcpy((char*)ctx397+8,"OVAL2");
 for(int j=0;j<2;j++){
  BYTE *p=props91[j],*w=drive91[j],*b=rigid397[j];
  entities397[j][1]=(DWORD)p;U(p+0xc8)=(DWORD)w;U(w)=(DWORD)b;
  U(p+0x114)=j?1:4;U(p+0x134)=(DWORD)variants[12+j].car;
  U(0x78e7c0+j*0x14c)=(DWORD)b;*b=j;
  *(float*)(p+0x68)=.6f;*(float*)(w+0x30)=1.f;
 }
 U(0x7853f0)=(DWORD)entities397[1];U(0x7853f4)=(DWORD)entities397[0];
 U(ctx397)=8;begin18((DWORD)ctx397);emit397(1);assert(!trace18);
 diagnostics82=1;
 const int modes[]={8,1,3,5,5};
 for(int i=0;i<5;i++){
  U(ctx397)=modes[i];init(i==4?3:0,100);begin18((DWORD)ctx397);assert(trace18);
  for(int j=0;j<2;j++){
   *(float*)(rigid397[j]+0x638)=j?50:40;
   *(float*)(drive91[j]+0xf4)=j?1.04f:1.f;
   emit397(j);
   assert(*(float*)(drive91[j]+0xf4)==(j?1.04f:1.f));
  }
  Sleep(56);
  *(float*)(rigid397[1]+0x638)=51;
  emit397(1);
  if(!i){
   U(0x7853a8)++;U(raceBase+0x1f28)=8;emit397(1);U(raceBase+0x1f28)=0;
  }
  event18("unload");
 }
 fclose(trace18);trace18=NULL;
 FILE *f=fopen(traceName18,"r");assert(f);
 char line[2048],*col[66];int rows=0,player=0,bot=0,acc=0,expertCount=0,mask=0;
 while(fgets(line,sizeof line,f)){
  int n=1;col[0]=line;
  for(char *p=line;*p;p++)if(*p==','){*p=0;assert(n<66);col[n++]=p+1;}
  assert(n==66);rows++;
  if(strcmp(col[5],"sample"))continue;
  int m=atoi(col[48]);mask|=1<<(m+4*atoi(col[3]));
  assert(atoi(col[49])==3&&atoi(col[51])==1);
  if(!atoi(col[7])){player++;assert(atoi(col[53])==112&&atof(col[19])==144);continue;}
  bot++;assert(atoi(col[53])==113&&atoi(col[57])==(m==8));
  assert(atof(col[58])==1.04&&atof(col[61])==atof(col[19]));
  if(atoi(col[50])){expertCount++;assert(!*col[64]&&atof(col[59])==1.56&&atof(col[60])==1.56);}
  else if(*col[64]){acc++;assert(atof(col[19])==183.6&&fabs(atof(col[64])-20)<.01);}
  else assert(atof(col[19])==180);
 }
 fclose(f);
 assert(rows==27&&player==5&&bot==11&&acc==5&&expertCount==1);
 assert(mask==((1<<1)|(1<<3)|(1<<5)|(1<<8)|(1<<17)));
 puts("OK 3.1.97: five telemetry modes, player, AI, speed, acceleration, power stages, rival switch, off");
 return 0;
}
