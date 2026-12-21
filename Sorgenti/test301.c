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
  if(n<TURBO_MARKS){
   assert(!wcscmp(g[n].text,L"I")&&g[n].y==g[0].y);
   if(n)assert(g[n].x>g[n-1].x);
   assert(g[n].color==((n<lit)?0xffffb426u:0xff707582u));
  }
  if(n<METER38){
   assert(g[n].x>=view[0]-.001f&&g[n].x<view[0]+.26f);
   assert(g[n].y>=view[1]&&g[n].y<view[1]+.28f);
  }
 }
 assert(n==total&&!wcscmp(g[TURBO_MARKS].text,L"TURBO"));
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
   cars[0].boosting=0;cars[0].turboLeft=20;
   Glyph38 *g=check301(box,lan,16,17);
   assert(g[0].x==.051f&&g[0].y==.238f);
   cars[0].boosting=0;cars[0].turboLeft=0;
   check301(box,lan,0,17);
   cars[0].boosting=1;cars[0].turboLeft=14.2;painted283[0]=1;
   check301(box,lan,12,17);
   check301(box,lan,12,35);
   assert(cars[0].boosting&&cars[0].turboLeft==14.2);
  }
 }
 net=0;
 // Tick thresholds are spaced by 1.25 seconds. The numeric HUD still shows seconds.
 for(int tick=0;tick<=16;tick++){
  cars[0].turboLeft=1.25*tick;cars[0].boosting=0;
  Glyph38 *g=check301(box,0,tick,17);
  assert(fabsf(g[15].x-g[0].x-15*.0105f)<.000001f);
  wchar_t expected[32];
  swprintf(expected,32,L"TURBO %d S",(int)ceil(cars[0].turboLeft));
  assert(!wcscmp((wchar_t*)hud12(0),expected));
  if(tick<16){
   cars[0].turboLeft+=.001;
   check301(box,0,tick+1,17);
  }
 }
 humans=2;
 cars[0].boosting=0;cars[0].turboLeft=0;
 cars[1].boosting=0;cars[1].turboLeft=20;
 float split[4][4]={{.05f,.075f,.5f,.925f},{.5f,.075f,.95f,.925f},
                    {.05f,.075f,.95f,.5f},{.05f,.5f,.95f,.925f}};
 for(int j=0;j<4;j++)check301(split[j],j%2,(j%2)*16,17);
 U(0x7997bc)=2;assert(!Event(219,box));
 U(0x7997bc)=0;enabled=0;assert(!Event(219,box));
 enabled=1;
 for(int m=0;m<=3;m++)if(m!=1){mode=m;assert(!Event(219,box));}
 puts("OK 301: Turbo HUD, single and LAN, split horizontal and vertical, charge and streaks");
 return 0;
}

