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
 const wchar_t *timers[]={L"SWAP IN",L"WECHSEL IN",L"RELAIS DANS",L"CAMBIO IN",L"CAMBIO EN",L"TROCA EM",L"ZMĚNA ZA",L"ZMIANA ZA",L"СМЕНА ЧЕРЕЗ"};
 const wchar_t *units[]={L"SECONDS",L"SEKUNDEN",L"SECONDES",L"SECONDI",L"SEGUNDOS",L"SEGUNDOS",L"SEKUND",L"SEKUND",L"СЕКУНД"};
 for(testLocale77=0;testLocale77<=9;testLocale77++){
  unsigned k=testLocale77%9;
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
  init(3,240);relay.active=1;relay.left=relaySeconds54;
  swprintf(expected,40,L"%ls 00:30.00",timers[k]);
  assert(!wcscmp(display49()[0].text,expected));
 }
 testLocale77=3;init(0,240);
 puts("OK HUD EN GR FR IT SP PG CZ PO RU and fallback");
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
 for(testLocale77=0;testLocale77<=9;testLocale77++){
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
 puts("OK points, clean totals, held contact, both goals, timeout, restart, nine languages");
 return 0;
#undef CHECK95
}
static const float *box283;
static int count283,edges283,ray289;
static float clock289;
static void __stdcall sample283(float l,float t,float r,float b,float x,float y,float angle,DWORD tex,DWORD tint){
 float w=box283[2]-box283[0],h=box283[3]-box283[1];
 float u=(x-box283[0])/w,v=(y-box283[1])/h;
 float pad=1.34f*hypotf((r-l)*.5f,(b-t)*.5f);
 assert(fabsf((b-t)-.01560f*fminf(w,h))<1e-6f);
 Trail283 ray;
 do{
  assert(ray289<RAYS283);
  ray=trail283(ray289++,clock289);
 }while((ray.tint>>24)<2);
 assert(fabsf(ray.x-u)<1e-6f&&fabsf(ray.y-v)<1e-6f);
 float oldLength=2.f*fminf(w,h)*(.016f+.018f*ray.phase);
 assert(fabsf((r-l)-2.f*oldLength)<1e-6f);
 assert(tex==88 && (tint>>24)>=2 && (tint>>24)<140);
 assert(x-pad>box283[0]&&y-pad>box283[1]&&x+pad<box283[2]&&y+pad<box283[3]);
 assert(u+pad/w<.32f||u-pad/w>.68f||v+pad/h<.30f||v-pad/h>.63f);
 assert(fabsf(sinf(angle)*w*(u-.5f)-cosf(angle)*.75f*h*(v-.44f))<.00001f);
 edges283|=(u<.31f?1:0)|(u>.69f?2:0)|(v<.30f?4:0)|(v>.65f?8:0);
 count283++;
}
static void testStreaks283(void){
 _Static_assert(TOTAL38<=39,"must fit the native HUD draw limit");
 float boxes[][4]={{0,0,1,1},{0,0,1,.5},{0,.5,1,1},{0,0,.5,1},{.5,0,1,1},{0,0,1,1}};
 for(int v=0;v<6;v++){
  net=v==5?2:0;humans=v>0&&v<5?2:1;init(1,240);
  unsigned j=v==2||v==4;
  box283=boxes[v];
  for(int k=0;k<RAYS283;k++){
   for(int hz=30;hz<=120;hz*=2){
    int samples=0;
    for(int n=1;n<10*hz;n++){
     Trail283 prev=trail283(k,(float)(n-1)/hz),cur=trail283(k,(float)n/hz);
     if(cur.phase<prev.phase)continue;
     // Each trail exits through one edge. Normalize by its edge distance.
     float speed=(k<10?fabsf(cur.x-prev.x)/.50f:fabsf(cur.y-prev.y)/(k<14?.44f:.56f))*hz;
     assert(fabsf(speed-2.f*1.9f*.45f)<.001f);
     samples++;
    }
    assert(samples>8*hz);
   }
  }
  for(int n=0;n<1200;n++){
   cars[j].boosting=1;cars[j].turboLeft=TURBO_SECONDS-n/120.;
   cars[1-j].boosting=0;
   count283=edges283=ray289=0;clock289=TURBO_SECONDS-cars[j].turboLeft;
   if(humans==2)assert(!drawTurbo283(1-j,box283,88,sample283));
   int rays=drawTurbo283(j,box283,88,sample283);
   assert(rays==count283&&rays>=16&&rays<=18&&edges283==15);
   Glyph38 *g=meter38(j);
   assert(g&&g[METER38-1].text&&!g[METER38].text);
   assert(!drawTurbo283(j,box283,0,sample283));
   g=meter38(j);
   assert(g[TOTAL38-1].text&&!g[TOTAL38].text);
   for(int i=METER38;i<TOTAL38;i++){
    assert(g[i].x>0&&g[i].x<.93f&&g[i].y>0&&g[i].y<.94f);
    assert(!wcscmp(g[i].text,trail283(i-METER38,clock289).phase>.58f?L"----":L"--"));
   }
  }
  cars[j].boosting=0;assert(!drawTurbo283(j,box283,88,sample283)&&!meter38(j)[METER38].text);
 }
 net=0;humans=1;init(0,240);
 assert(!drawTurbo283(0,box283,88,sample283));
 puts("OK Turbo: 7200 views, 18 radial paths at 2x length and speed (30/60/120 Hz), road clearance, bounds, solo, LAN, split, fallback and expiry");
}
static void testReserve309(void){
 float p[3]={0};
 for(int hz=30;hz<=120;hz*=2){
  float dt=1.f/hz;
  net=2;humans=1;init(1,240);
  for(int j=0;j<8;j++){
   float v[3]={30,0,0};
   tick(j,.99f,dt,p,v,0);
   tick(j,0,dt,p,v,1);
   assert(cars[j].lap==0&&cars[j].boosting);
  }
  for(int lap=0;lap<9;lap++){
   for(int frame=1;frame<=hz*25;frame++)for(int j=0;j<8;j++){
    float v[3]={30,0,0};
    int line=frame==hz*25;
    float pos=line?0:frame/(float)(hz*25);
    int held=j==0||((frame/hz+j)%(j+2)==0);
    double previous=line?20:cars[j].turboLeft;
    double expected=fmax(0,previous-(held?dt:0));
    tick(j,pos,dt,p,v,held);
    assert(cars[j].lap==lap+line);
    assert(fabs(cars[j].turboLeft-expected)<.000003);
    assert(cars[j].boosting==(held&&expected>.000002));
    if(!held||previous<=0)assert(v[0]==30);
   }
  }
  assert(cars[0].boosting);
  float v[3]={30,0,0};
  double rem=cars[0].turboLeft;
  tick(0,.41f,dt,p,v,0);
  assert(!cars[0].boosting&&cars[0].turboLeft==rem);
 }
 net=0;humans=1;
 puts("OK Turbo hold/release, 8 independent LAN seat inputs, 9 laps at 30/60/120 Hz");
}
int main(void){
 testReserve309();
 testStreaks283();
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
 assert(cars[1].boosting&&bars38(1)==14&&cars[0].turboLeft==20);
 tick(0,.1,.02,p,v,1);
 assert(cars[0].boosting&&bars38(0)==16);
 for(int j=0;j<2;j++)for(int vert=0;vert<=1;vert++){
  Glyph38 *g=split76(j,!vert&&j?.5f:.05f,vert&&!j?.49f:.915f);
  assert(g&&g[TOTAL38-1].text&&!g[TOTAL38].text);
  for(int k=0;k<TOTAL38;k++){
   float z=vert?g[k].x:g[k].y;
   assert(z>=.5f*j&&z<.5f*(1+j));
  }
 }
 init(race76(ctx,1),240);assert(cars[1].turboLeft==20&&!cars[1].boosting);
 init(race76(ctx,0),240);assert(!meter38(0)&&!meter38(1));
 context[0xb80/4]=1;
 for(int k=0;k<4;k++)assert(race76(ctx,k)==k&&humans==1);
 net=2;assert(race76(ctx,0)==1&&humans==1);
 puts("OK split Turbo, keys, charge isolation, HUD, restart, standard, solo, net selection");
}