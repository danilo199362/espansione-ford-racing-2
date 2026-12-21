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
int main(void){
 raceBase=(DWORD)world;
 for(int game=0;game<3;game++){
  init(3,240);net=game==2;humans=game?2:1;
  U(0x794108)=8;
  for(unsigned j=0;j<8;j++){
   DWORD slot=0x78e7c0+j*0x14c;
   BYTE *g=shells[j],*p=drivers[j],*d=drives[j],*b=bodies[j];
   Relay91 *r=runner97(j);
   DWORD origin=(DWORD)p,live=(DWORD)g;
   owners[j][1]=(DWORD)p;spares[j][1]=(DWORD)g;
   U(slot)=(DWORD)b;U(b+8)=(DWORD)owners[j];U(slot+0xc4)=(DWORD)component[0];
   *(float*)(component[0]+0x2c)=8000;
   U(p+0xcc)=origin;U(p+0x134)=123+j;U(g+0xac)=live;
   r->owner=(DWORD)owners[j];r->player.valid=1;r->models[0]=origin;
   U(0x78ff60+0x164*j)=live;U(0x78ff60+0x164*j+12)=(DWORD)spares[j];
   for(int i=0;i<8;i++){
    p[0x1b0+i]=g[0x15404+i]=2;
    U(p+0x1d4+i*4)=U(g+0x1541c+i*4)=(DWORD)lists[j][i];
    for(int k=0;k<2;k++){
     lists[j][i][k]=(DWORD)nodes[j][i][k];
     nodes[j][i][k][2]=0xa40;
    }
   }
   for(int change=1;change<=8;change++){
    r->applied=reserve22(change);r->models[r->applied]=live;
    U(g+0x120)=0x524c5900+2*j+r->applied-1;
    U(p+0x134)++;
    U(slot+0xf8)=1;
    for(int frame=1;frame<=4;frame++){
     *(float*)(p+0x204)=*(float*)(p+0x208)=(frame+.1f)/30.f;
     sampleBot987(j,p,b,d,1.f/30);
     assert(render51(origin)==live);check987(j,frame);
     assert(render51(origin)==live);check987(j,frame);
    }
    reserveFire987(j,(DWORD)spares[j],live,0);check987(j,0);
    U(slot+0xf8)=0;*(float*)(d+0x70)=6000;*(float*)(d+0x30)=0;
    sampleBot987(j,p,b,d,.03f);assert(render51(origin)==live);check987(j,0);
    *(float*)(d+0x70)=6500;
    for(int t=0;t<2;t++)sampleBot987(j,p,b,d,.02f);
    assert(render51(origin)==live);check987(j,1);
    if(game){
     drawFire987(origin,origin);check987(j,1);
     *(float*)(d+0x30)=.5f;sampleBot987(j,p,b,d,.02f);
     drawFire987(origin,origin);check987(j,0);
    }
   }
  }
 }
 puts("OK 987: 192 AI Relay handovers, two LODs, both banks, inactive ghosts, LAN and split fallback, lift-off thresholds");
 return 0;
}
