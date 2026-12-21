#define main previous301
#include "testModels91.c"
#undef main
static Glyph38 *check301(float *view,unsigned j,int lit,int total){
 U(0x7997bc)=j;
 assert(!Event(179,view));
 Glyph38 *g=(Glyph38*)Event(219,view);
 assert(g);
 int n=0;
 for(;n<=TOTAL38&&g[n].text;n++){
  if(n<20){
   assert(!wcscmp(g[n].text,L"I"));
   assert(g[n].color==((lit==20||(lit==15&&(n>=10||n<5)))?0xffffb426u:0xff707582u));
  }
  if(n<METER38){
   assert(g[n].x>=view[0]-.001f&&g[n].x<view[0]+.15f);
   assert(g[n].y>=view[1]&&g[n].y<view[1]+.28f);
  }
 }
 assert(n==total&&!wcscmp(g[20].text,L"TURBO"));
 return g;
}
int main(void){
 raceBase=(DWORD)world;baseEvent=empty91;
 init(1,240);enabled=1;humans=1;net=0;
 float box[4]={.05f,.075f,.95f,.925f};
 assert(!Event(219,NULL));
 for(unsigned lan=0;lan<2;lan++){
  net=lan;
  for(unsigned i=0;i<12;i++){
   cars[0].boosts=2;cars[0].charge=0;
   Glyph38 *g=check301(box,lan,20,21);
   assert(g[0].x==.051f&&g[0].y==.238f);
   cars[0].boosts=0;
   check301(box,lan,0,21);
   cars[0].boosts=1;cars[0].charge=4.2f;painted283[0]=1;
   check301(box,lan,15,21);
   check301(box,lan,15,39);
   assert(cars[0].boosts==1&&cars[0].charge==4.2f);
  }
 }
 net=0;humans=2;
 cars[0].boosts=0;cars[0].charge=0;
 cars[1].boosts=2;cars[1].charge=0;
 float split[4][4]={{.05f,.075f,.5f,.925f},{.5f,.075f,.95f,.925f},
                    {.05f,.075f,.95f,.5f},{.05f,.5f,.95f,.925f}};
 for(int j=0;j<4;j++)check301(split[j],j%2,(j%2)*20,21);
 U(0x7997bc)=2;assert(!Event(219,box));
 U(0x7997bc)=0;enabled=0;assert(!Event(219,box));
 enabled=1;
 for(int m=0;m<=3;m++)if(m!=1){mode=m;assert(!Event(219,box));}
 puts("OK 301: Turbo HUD, single and LAN, split horizontal and vertical, charge and streaks");
 return 0;
}

