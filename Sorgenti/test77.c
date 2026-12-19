#ifdef NDEBUG
#undef NDEBUG
#endif
#define LABX
#define LAB
#define main oldmain
#include "events.c"
#undef main
#include "pass39.h"
static void testLanguages77(void){
 const wchar_t *timers[]={L"SWAP IN",L"WECHSEL IN",L"RELAIS DANS",L"CAMBIO IN",L"CAMBIO EN",L"TROCA EM"};
 const wchar_t *units[]={L"SECONDS",L"SEKUNDEN",L"SECONDES",L"SECONDI",L"SEGUNDOS",L"SEGUNDOS"};
 for(testLocale77=0;testLocale77<=6;testLocale77++){
  unsigned k=testLocale77%6;
  assert(locale77()==k);
  init(2,240);enabled=1;goal39=20;score=5;clean19=5;elapsed=1;until19=2;finished=0;
  wchar_t expected[40];
  for(int n=-5;n<=5;n+=10){
   notice19=n;
   Panel43 *p=panel43();
   swprintf(expected,40,L"%+d %ls",n,units[k]);
   assert(!wcscmp(p->notice,expected)&&!wcscmp(p->total,L"5/20")&&!wcscmp(p->count,L"5"));
  }
  finished=1;assert(panel43()->loss&&results46()[2]);
  init(3,240);relay.active=1;relay.left=50;
  swprintf(expected,40,L"%ls 00:50.00",timers[k]);
  assert(!wcscmp(display49()[0].text,expected));
 }
 testLocale77=3;init(0,240);
 puts("OK HUD EN GR FR IT SP PG and fallback");
}
static void testTraffic85(void){
 for(int level=1;level<=3;level++){
  difficulty39=level;
  init(2,240);
  clock39("TEST85",186);
  assert(goal39==(level==3?25:20));
  assert(end19==(level==1?190.f:level==2?185.f:180.f));
  assert(gap39==60.f);
  float start=.97f;
  for(int j=7;j>=1;j--){
   assert(fabsf(lanes39[j]*meters39-(35.f+(7-j)*60.f))<.01f);
   float dest=start+lanes39[j];
   path39[j]=dest-floorf(dest);seen39[j]=1;
  }
  path39[0]=start+40.f/meters39;seen39[0]=1;
  assert(target39(7)<0);
  passed39[7]=1;
  float next=target39(7);
  assert(next>=0&&next<1&&fabsf(ahead47(path39[1],next)-60.f)<.01f);
  passed39[4]=1;
  assert(target39(7)<0); // Still physically occupying the gap.
  seen39[4]=0;
  next=target39(7);
  assert(next>=0&&next<1&&fabsf(ahead47(path39[5],next)-60.f)<.01f);
 }
 difficulty39=2;
 puts("OK Sorpasso 35 m first, 60 m spacing, wrap, recycle, gaps, goals and clocks");
}
static int scoring95(void){
#define CHECK95(x) do { if(!(x)){fprintf(stderr,"scoring95 line %d failed: %s\\n",__LINE__,#x);return 1;} } while(0)
 for(testLocale77=0;testLocale77<=6;testLocale77++){
  difficulty39=3;init(2,240);
  CHECK95(points95()==0&&goal39==25&&cleanTotal95==0);
  for(int n=0;n<5;n++)pass19(0);
  CHECK95(points95()==750&&clean19==5&&cleanTotal95==5&&bonus19==5);
  contact19(&encounter[1]);elapsed=.01f;contact19(&encounter[1]);
  CHECK95(clean19==0&&cleanTotal95==5&&penalty19==5);
  for(int n=2;n<=300;n++){elapsed=n*.01f;contact19(&encounter[1]);}
  pass19(1);
  CHECK95(penalty19==10&&points95()==850);
  elapsed=100.25f;CHECK95(!record96());
  for(int n=0;n<19;n++)pass19(0);
  CHECK95(finished&&score==25&&clean19==19&&cleanTotal95==24&&points95()==3700);
  pass19(0);contact19(&encounter[2]);
  Panel43 *p=panel43();
  CHECK95(!wcscmp(p->count,L"19")&&!p->loss);
  enabled=0;
  const wchar_t **r=results46();
  for(int i=0;i<12;i++)CHECK95(r[i]&&*r[i]);
  CHECK95(!wcscmp(r[1],L"3700")&&!wcscmp(r[3],L"25/25")&&!wcscmp(r[5],L"24 (96%)"));
  CHECK95(!wcscmp(r[7],L"+20 S")&&!wcscmp(r[9],L"2 / -10 S"));
  CHECK95(record96()==0x42b48000u&&!wcscmp(r[11],L"01:30.25"));
  CHECK95(recordOffset96(2)==1080&&!recordOffset96(0)&&!recordOffset96(1)&&!recordOffset96(3));
  if(testLocale77==3)CHECK95(!wcscmp(r[10],L"TEMPO TOTALE"));
  if(testLocale77==3)CHECK95(!wcscmp(r[0],L"PUNTI")&&!wcscmp(r[4],L"SORPASSI PULITI"));
  difficulty39=1;init(2,240);
  CHECK95(!points95()&&!cleanTotal95&&!penalty19&&!bonus19);
  pass19(0);elapsed=end19;
  judge19(cars,0,.01f,0,NULL);
  CHECK95(!record96()&&!wcscmp(results46()[11],L"--:--.--"));
  CHECK95(finished&&panel43()->loss&&!wcscmp(results46()[1],L"150")&&!wcscmp(results46()[3],L"1/20"));
  init(2,240);
  elapsed=75.5f;
  for(int k=0;k<20;k++)pass19(0);
  CHECK95(adjusted96()==55.5f&&!wcscmp(results46()[11],L"00:55.50"));
  CHECK95(points95()==3000&&bonus19==20&&cleanTotal95==20);
  init(3,240);CHECK95(!record96()&&!results46()&&!panel43());
 }
 testLocale77=3;difficulty39=2;
 puts("OK points, clean totals, held contact, both goals, timeout, restart, six languages");
 return 0;
#undef CHECK95
}
int main(void){
 if(scoring95())return 1;
 testTraffic85();
 testLanguages77();
 char temp[MAX_PATH];assert(GetTempPathA(MAX_PATH,temp)&&GetTempFileNameA(temp,"fr2",0,ini));
 assert(save("TurboScan",82));settings();assert(scan77(0)==82&&scan77(1)==65);
 wchar_t *first=(wchar_t*)bind77(0,50,0);
 wchar_t *second=(wchar_t*)bind77(1,52,157);
 assert(first!=second&&wcscmp(first,second));
 settings();assert(scan77(0)==82&&scan77(1)==157);
 bind77(0,52,157);bind77(1,52,1);assert(turbo==82&&turbo2==157);
 bind77(0,52,30);settings();assert(turbo==30&&turbo2==157);
 bind77(1,52,32);settings();assert(turbo==30&&turbo2==32);
 assert(DeleteFileA(ini));puts("OK independent bindings, captions, conflict, cancel and persistence");
 DWORD context[800]={5},ctx=(DWORD)context;
 context[0xb80/4]=3;
 assert(race76(ctx,0)==0&&race76(ctx,2)==0&&race76(ctx,3)==3);
 init(race76(ctx,1),240);
 assert(humans==2&&enabled&&mode==1);
 float p[3]={0},v[3]={20,0,0};
 for(int j=0;j<2;j++)tick(j,.1,.02,p,v,0);
 for(int i=0;i<180;i++)for(int j=0;j<2;j++)tick(j,.1,.02,p,v,j==1);
 assert(cars[1].boosts==1&&bars38(1,0)==7&&cars[0].boosts==2);
 tick(0,.1,.02,p,v,1);
 assert(cars[0].boosts==1&&bars38(0,0)==10);
 for(int j=0;j<2;j++)for(int vert=0;vert<=1;vert++){
  Glyph38 *g=split76(j,!vert&&j?.5f:.05f,vert&&!j?.49f:.915f);
  assert(g&&g[28].text&&!g[29].text);
  for(int k=0;k<29;k++){
   float z=vert?g[k].x:g[k].y;
   assert(z>=.5f*j&&z<.5f*(1+j));
  }
 }
 init(race76(ctx,1),240);assert(cars[1].boosts==2&&cars[1].charge==0);
 init(race76(ctx,0),240);assert(!meter38(0)&&!meter38(1));
 context[0xb80/4]=1;
 for(int k=0;k<4;k++)assert(race76(ctx,k)==k&&humans==1);
 net=2;assert(race76(ctx,0)==1&&humans==1);
 puts("OK split Turbo, keys, charge isolation, HUD, restart, standard, solo, net selection");
}