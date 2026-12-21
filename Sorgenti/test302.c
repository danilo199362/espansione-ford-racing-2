#define main models987
#include "testModels91.c"
#undef main
static BYTE shells[8][0x15440],drivers[8][0x240],bodies[8][32],drives[8][0x100];
static DWORD owners[8][2],spares[8][2],lists[8][8][2],nodes[8][8][2][3];
static void check987(unsigned j,unsigned frame){
 for(int i=0;i<8;i++)for(int k=0;k<2;k++){
  assert(nodes[j][i][k][2]==(0xa50u|((i%4+1)==frame)));
 }
}
static BYTE shells302[8][0x700];
static void read302(int j,float speed,float gas,float rpm,float dt){
 BYTE *w=drives[j],*b=shells302[j];
 *(float*)(b+0x638)=speed;
 *(float*)(w+0x30)=gas;
 *(float*)(w+0x70)=rpm;
 sampleHuman302(j,drivers[j],b,w,dt);
 assert(*(float*)(w+0x30)==gas&&*(float*)(w+0x70)==rpm&&*(float*)(b+0x638)==speed);
}
static void verify302(int j,int expected){
 DWORD origin=(DWORD)drivers[j];
 for(int view=0;view<2;view++){
  for(int i=0;i<8;i++)for(int k=0;k<2;k++)nodes[j][i][k][2]=0xa51;
  if(view){
   Request151 q={origin,0,5};draw151(&q);
  }else drawFire987(origin,origin);
  check987(j,expected);
  reserveFire987(j,(DWORD)spares[j],(DWORD)shells[j],0);check987(j,0);
  reserveFire987(j,(DWORD)spares[j],(DWORD)shells[j],1);check987(j,expected);
 }
}
int main(void){
 raceBase=(DWORD)world;
 for(int n=1;n<=8;n++)for(int seat=0;seat<n;seat++){
  net=4;room97=(Room97){1,seat,n,8};
  for(unsigned j=0;j<8;j++)assert(human302(j)==(j<n));
 }
 int count=0;
 for(int hz=30;hz<=120;hz*=2)for(int game=0;game<4;game++){
  init(3,240);started=1;net=game>=2?4:0;humans=game?2:1;
  room97=(Room97){1,game==3?3:0,8,8};
  float dt=1.f/hz;
  for(unsigned j=0;j<8;j++){
   if(!human302(j))continue;
   int remote=net&&j;drives[j][0x11]=3;
   DWORD slot=0x78e7c0+j*0x14c;
   BYTE *g=shells[j],*p=drivers[j],*b=shells302[j];
   U(slot)=U(drives[j])=(DWORD)b;U(b+8)=(DWORD)owners[j];owners[j][1]=(DWORD)p;
   U(p+0xcc)=(DWORD)p;U(p+0x134)=(DWORD)model[0];
   U(slot+0xc4)=(DWORD)component[0];*(float*)(component[0]+0x2c)=8000;
   // Stale high signal and native flame timers during full throttle.
   U(slot+0xf8)=1;*(float*)(p+0x204)=*(float*)(p+0x208)=.05f;
   spares[j][1]=(DWORD)g;U(g+0xac)=(DWORD)g;U(g+0x120)=0x524c5900+2*j;
   for(int i=0;i<8;i++){
    p[0x1b0+i]=g[0x15404+i]=2;
    U(p+0x1d4+i*4)=U(g+0x1541c+i*4)=(DWORD)lists[j][i];
    for(int k=0;k<2;k++)lists[j][i][k]=(DWORD)nodes[j][i][k];
   }
   for(int k=0;k<hz*5;k++){
    read302(j,40+.01f*k,remote?0:1,7600,dt);verify302(j,0);
   }
   for(int k=0;k<hz;k++){read302(j,50,0,7600,dt);verify302(j,0);}
   if(remote){
    read302(j,51,0,7600,dt);
    for(int k=0;k<8;k++){read302(j,50-k*.1f,0,7600,dt);verify302(j,0);}
    for(int phase=1;phase<=4;phase++){
     remote304[j]=pack304(0,phase);read302(j,50,0,0,dt);verify302(j,phase);
    }
    for(int k=0;k<hz;k++)read302(j,50,0,7600,dt);
    verify302(j,0);
    remote304[j]=0;count++;continue;
   }
   read302(j,51,1,7600,dt);
   for(int k=0;k<hz;k++){
    read302(j,50.75f-k*.1f,0,7600,dt);
    if(!k||k>hz*.55f)verify302(j,!k);
   }
   read302(j,52,remote?0:1,7600,dt);
   read302(j,51.7f,0,7600,dt);verify302(j,1);
   read302(j,52,remote?0:1,7600,dt);verify302(j,0);
   read302(j,51.7f,0,6000,dt);verify302(j,0);
   read302(j,53,remote?0:1,7600,dt);
   read302(j,52.7f,0,7600,dt);verify302(j,1);
   runner97(j)->appliedChange985++;
   read302(j,52.4f,0,7600,dt);verify302(j,0);
   drives[j][0x11]=255;read302(j,30,0,7600,dt);verify302(j,0);drives[j][0x11]=0;
   count++;
  }
 }
 printf("OK 302: human exhaust %d seat runs, LAN, split, solo, stale throttle, two views, ghosts, power return and exchange reset\n",count);
 return 0;
}

