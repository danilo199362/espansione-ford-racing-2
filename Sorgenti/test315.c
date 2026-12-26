#define main modelsMain315
#include "testModels91.c"
#undef main
static int __cdecl probe315(int a,void *arg){return a==221;}
static float expected391(float baseSeconds){
 double cs390=round(baseSeconds*56.0*1.10);
 return (float)(round(cs390*1.20)/100.0);
}
int main(void){
 raceBase=(DWORD)VirtualAlloc(NULL,0x97000,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE);
 assert(raceBase);baseEvent=probe315;
 DWORD old;
 assert(VirtualProtect((void*)raceBase,4096,PAGE_READONLY,&old));
 assert(VirtualProtect((void*)(raceBase+0x2000),0x7000,PAGE_READONLY,&old));
 assert(VirtualProtect((void*)(raceBase+0x71000),0x7000,PAGE_READONLY,&old));
 U(raceBase+0x9e00)=1;Event(0,NULL);assert(!U(raceBase+0x9e00));
 U(raceBase+0x9e00)=1;Event(30,NULL);assert(!U(raceBase+0x9e00));
 puts("OK Drift startup, race load and menu with read-only code pages");
 DWORD buttons[3][2]={0},links[3][128]={0};
 for(int i=0;i<3;i++)buttons[i][1]=(DWORD)links[i];
 U(raceBase+0x9e08)=(DWORD)buttons[0];U(raceBase+0x1fbc)=(DWORD)buttons[1];U(raceBase+0x1fc4)=(DWORD)buttons[2];
 assert(Event(318,0)&&links[2][0x198/4]==(DWORD)buttons[0]);
 U(raceBase+0x1fac)=1;assert(!Event(318,0)&&!Event(55,(void*)6));
 U(raceBase+0x1fac)=0;U(raceBase+0x1030)=1;assert(!Event(318,0)&&!Event(55,(void*)6));
 U(raceBase+0x1030)=0;
 for(unsigned lang=0;lang<9;lang++){
  U(raceBase+0x1ff0)=lang<6?lang:0;U(raceBase+0x1ff4)=lang<6?0:lang;
  assert((DWORD)Event(317,NULL)==(DWORD)rules316(0));
  U(raceBase+0x1fac)=1;
  assert((DWORD)Event(317,NULL)==(DWORD)rules316(1));
  U(raceBase+0x1fac)=0;
 }
 U(raceBase+0x1ff0)=3;U(raceBase+0x1ff4)=0;
 assert(wcsstr((const wchar_t*)Event(317,NULL),L"DERAPA")&&wcsstr(rules316(0),L"TRAGUARDO"));
 assert(Event(55,(void*)6)&&picked315&&selection==2);
 DWORD menu[90]={37,4,39};menu[22]=40;menu[62]=26;menu[41]=7;menu[81]=3;
 Event(180,menu);assert(menu[41]==0&&difficulty39==3);
 for(int level=1;level<=4;level++){
  for(int m=500;m<=7500;m+=125){
   init(2,200);begin315((float)m,level,180);
   assert(end19==expected391(ceilf(15.f+.85f*(m/37.f)*(1.85f-.13f*level))));
   init(4,200);begin316((float)m,3,6,level);
   assert(limit316==expected391(ceilf(15.f+.85f*(m/29.f)*(1.85f-.13f*level))));
  }
 }
 puts("OK Drift 391: 120 percent of 3.1.90 solo and per-lap multiplayer timers, 57 lengths x 4 levels");
 // All off-road layouts, including the actual file names of each import.
 const char *dirt[]={"DESA","DESB","DESC","JUNGA","JUNGB","JUNGC",
  "ALASAF","ALASAR","ALASBF","ALASBR","ALASCF","ALASCR","PACAF","PACAR","PACBF","PACBR","PACCF","PACCR"};
 const float lengths[]={3602.68f,3450.97f,3142.39f,3713.46f,3471.11f,4370.78f,
  2784.26f,2766.10f,2614.53f,2607.40f,2951.35f,2981.11f,2956.38f,2899.82f,3258.47f,3268.60f,2931.10f,2927.94f};
 for(unsigned k=0;k<sizeof dirt/sizeof dirt[0];k++){
  strcpy(track18,dirt[k]);assert(dirt398(track18));
  float m=lengths[k];int low=100*(int)roundf(60*m/3500.f);
  for(int lvl=1;lvl<=4;lvl++){
   init(2,200);begin315(m,lvl,143);
   assert(end19>=150.f&&(lvl<3||end19==150.f));
   assert(drift315.goal==(lvl==1?low:lvl==2?100*(int)roundf((low+9900)/200.f):9900));
   init(4,200);begin316(m,3,6,lvl);
   assert(limit316>=150.f&&(lvl<3||limit316==150.f));
  }
 }
 assert(!dirt398("DESERT")&&!dirt398("PACIFINW")&&!dirt398("")&&dirt398("ALASA")&&dirt398("PACA"));
 strcpy(track18,"PACAR");init(2,210);select315(1);net=0;humans=1;
 begin315(2899.815186f,2,143);
 assert(drift315.goal==7500&&end19==150.f);
 assert(Event(326,(void*)1)==5000&&Event(326,(void*)2)==7500&&Event(326,(void*)3)==9900&&end19==150.f);
 assert(!Event(326,(void*)5));
 started=1;assert(!Event(326,(void*)1));started=0;
 strcpy(track18,"JAPB");assert(!Event(326,(void*)3));
 puts("OK Drift 398: 12 off-road tracks, solo and MP timers, FC69 levels and isolation");
 // FC07, X21 on Lost Village. Restrict changes to the deadline.
 for(int i=1;i<=4;i++){
  init(2,200);begin315(4407.404785f,i,160);
  float seconds=ceilf(15.f+.85f*(4407.404785f/37.f)*(1.85f-.13f*i));
  assert(end19==expected391(seconds));
  assert(drift315.goal==100*(int)roundf(60*i*(4407.404785f/3500.f)));
  printf("FC07 level=%d: %.2f -> %.2f s target=%d\n",i,round(seconds*56.0*1.10)/100.0,end19,drift315.goal);
 }
 // Same vehicle and grade, short oval through the longest road course.
 for(int i=1;i<=4;i++){
  const float routes[]={1478.574829f,4407.404785f,5597.283691f};
  float solo=0,lap=0;
  for(int j=0;j<3;j++){
   init(2,200);begin315(routes[j],i,160);
   assert(end19>solo);solo=end19;
   init(4,200);begin316(routes[j],2,5,i);
   assert(limit316>lap);lap=limit316;
   printf("Drift 391 %.1fm grade %d solo %.2f multiplayer lap %.2f\n",routes[j],i,solo,lap);
  }
 }
 float straight[]={0,0,25},drifting[]={12,0,25},f[]={0,0,1};
 for(int hz=30;hz<=120;hz*=2){
  init(2,200);begin315(3500,3,140);assert(drift315.goal==18000);
  for(int i=0;i<hz;i++)step315(1.f/hz,.01f,1,straight,f,4,0,0);
  assert(!drift315.pts);
  for(int i=0;i<hz;i++)step315(1.f/hz,.02f,1,drifting,f,0,0,0);
  assert(!drift315.pts);
  for(int i=0;i<10*hz;i++)step315(1.f/hz,.02f+i*.001f-floorf(.02f+i*.001f),1,drifting,f,4,0,0);
  assert(drift315.mult==5&&drift315.pts>18000&&drift315.flash==0&&drift315.lastNotice==3);
  step315(.02f,.99f,1,drifting,f,4,0,1);assert(drift315.mult==1);
  step315(.02f,0,2,straight,f,4,0,0);assert(drift315.win&&finished&&Event(71,0)&&!Event(194,0));
  printf("Drift %d Hz: %d\n",hz,Event(315,0));
 }
 init(2,200);begin315(3500,1,140);assert(drift315.goal==6000);
 step315(.02f,.01f,1,straight,f,4,0,0);elapsed=end19;step315(.02f,.02f,1,straight,f,4,0,0);
 assert(finished&&!Event(71,(void*)1));
 init(2,200);begin315(3500,4,140);
 assert(drift315.goal==24000);
 for(int i=0;i<100;i++)step315(.02f,.1f,1,drifting,f,4,1,0);
 assert(!drift315.pts);
 for(int i=0;i<100;i++)step315(.02f,.1f,1,drifting,f,4,0,0);
 assert(drift315.pts>0&&drift315.mult==2);
 float spin[]={25,0,0};
 step315(.02f,.1f,1,spin,f,4,0,0);assert(drift315.mult==1);
 step315(.02f,0,2,straight,f,4,0,0);
 assert(!finished&&!Event(71,(void*)1));
 assert(Event(319,0)&&!picked315&&!selection&&!drift315.active);
 assert(Event(55,(void*)6));menu[21]=2;Event(180,menu);
 assert(menu[21]==2&&menu[41]==0);
 init(2,200);begin315(3500,2,140);assert(drift315.goal==12000);
 step315(.02f,.99f,1,straight,f,4,0,0);
 drift315.pts=11999;
 for(int lap=2;lap<=8;lap++){
  float t=elapsed;
  step315(.02f,0,lap,straight,f,4,0,0);
  assert(!finished&&elapsed>t&&drift315.lap==lap&&drift315.pts==11999);
 }
 drift315.pts=12000;
 step315(.02f,.9f,8,straight,f,4,0,0);assert(!finished);
 step315(.02f,0,9,straight,f,4,0,0);assert(finished&&drift315.win&&Event(71,0));
 for(int onLine=0;onLine<=1;onLine++){
  init(2,200);begin315(3500,2,140);
  step315(.02f,.9f,1,straight,f,4,0,0);
  drift315.pts=drift315.goal;elapsed=end19-.125f;
  step315(.125f,0,1+onLine,straight,f,4,0,0);
  assert(finished&&!drift315.win&&elapsed==end19&&!Event(71,(void*)1));
 }
 init(2,200);begin315(3500,2,140);
 step315(.02f,.99f,1,straight,f,4,0,0);drift315.pts=drift315.goal;
 step315(.02f,0,2,straight,f,4,1,0);assert(!finished);
 step315(.02f,0,3,straight,f,4,0,0);assert(finished&&drift315.win);
 puts("OK Drift solo continuous deadline, 8 laps, reverse, target and expiry");
 U(0x79b658)=0xfffff987;
 support316=1;U(raceBase+0x1fac)=1;
 assert(Event(318,0)&&Event(55,(void*)6)&&picked315==2&&selection==1);
 DWORD first[2]={0},front[128]={0};first[1]=(DWORD)front;
 U(raceBase+0x1fb8)=(DWORD)first;U(raceBase+0x9550)=123;
 assert(Event(320,0)&&links[0][0x198/4]==(DWORD)first&&front[0x194/4]==(DWORD)buttons[0]&&links[1][0x194/4]==123);
 U(raceBase+0x1fac)=0;
 assert(Event(318,0)&&Event(320,0)&&links[0][0x198/4]==(DWORD)buttons[1]&&links[1][0x194/4]==(DWORD)buttons[0]);
 menu[21]=5;menu[41]=6;Event(180,menu);assert(splitLaps316==5&&splitBots316==6);
 U(raceBase+0x1030)=2;assert(!Event(55,(void*)6));
 for(int level=1;level<=4;level++){
  init(4,200);begin316(3500,3,6,level);assert(laps316==3&&enabled);
  for(int j=0;j<8;j++){
   Driver316 *d=drivers316+j;
   for(int lap=1;lap<=3;lap++){
    DWORD bank=d->bank;
    for(int i=0;i<100;i++)drive316(d,.02f,.01f,lap,drifting,f,4,0);
    assert(total316(d)>bank);
    if(lap==2){d->lapTime=limit316;drive316(d,.02f,.02f,lap,straight,f,4,0);assert(total316(d)==bank);}
    drive316(d,.02f,0,lap+1,straight,f,4,0);
    assert(d->completed==lap&&(lap<3?d->lapTime==0:d->lapTime>0)&&(lap==2?d->bank==bank:d->bank>bank));
   }
   assert(drivers316[0].bank==d->bank);
  }
 }
 // The last crossing should hand off each local human once. A late lap
 // banks nothing, but still finishes and must not restart the timer.
 for(int online=0;online<=1;online++){
  init(4,200);net=online?5:0;humans=2;begin316(3500,2,6,2);
  assert(limit316==132.31f);
  BYTE p[3][0x180]={{0}};DWORD actor[3][2]={0};
  float view[4]={.05f,.95f,.075f,.925f};
  room97.total=8;
  for(unsigned j=0;j<3;j++){
   actor[j][1]=(DWORD)p[j];
   if(j<2)U(0x785290+4*j)=(DWORD)actor[j];
   Driver316 *mp=drivers316+j;
   mp->slide.pts=900;mp->lapTime=10;
   drive316(mp,.02f,0,2,straight,f,4,0);
   assert(mp->bank==900&&mp->lapTime==0&&!arrival383(j,p[j],(DWORD)actor[j]));
   mp->slide.pts=700;mp->lapTime=j?limit316:20;
   drive316(mp,.02f,0,3,straight,f,4,0);
   assert(mp->completed==2&&mp->bank==(j?900:1600));
   int local=j<(online?1u:2u);
   assert(!arrival383(j,p[j],(DWORD)actor[(j+1)%3]));
   assert(arrival383(j,p[j],(DWORD)actor[j])==local);
   assert(p[j][0x12c]==local&&!arrival383(j,p[j],(DWORD)actor[j]));
   float last=mp->lapTime;
   drive316(mp,.02f,.1f,4,drifting,f,4,0);
   assert(mp->lapTime==last&&total316(mp)==mp->bank);
   if(local){
    U(0x7997bc)=j;
    Hud381 *h=(Hud381*)Event(219,view);
    assert(h&&h->message&&!wcscmp(h->message,hud77()->finish));
    assert(h->seconds==fmaxf(limit316-last,0));
    assert(!((Hud381*)Event(219,view))->message);
   }
  }
  U(0x785290)=U(0x785294)=0;
 }
 puts("OK Drift 383 clock reset, late lap, local finish notice and handover");
 // Live frame layout: velocity on the body, heading in the vehicle pose.
 BYTE car318[0x180]={0},rigid318[0x700]={0};
 float *pose=(float*)(car318+0x14),*v=(float*)(rigid318+0x638);
 float boxes[5][4]={{.05f,.95f,.075f,.925f},{.05f,.5f,.075f,.925f},{.5f,.95f,.075f,.925f},
                    {.05f,.95f,.075f,.5f},{.05f,.95f,.5f,.925f}};
 for(int sign=-1;sign<=1;sign+=2){
  init(2,289);humans=1;net=0;begin315(4097,1,140);
  pose[8]=.6f*sign;pose[10]=-.8f*sign;
  v[0]=15;v[2]=-20;
  for(int n=0;n<150;n++)step315(.0086f,progress318(car318),1,v,nose318(car318),4,0,0);
  assert(!drift315.pts);
  for(int n=1;n<=10;n++){
   v[0]=15+.28f*n;v[2]=-20+.21f*n;
   step315(.0086f,.0f,1,v,nose318(car318),4,0,0);
  }
  for(int n=0;n<170;n++)step315(.0086f,progress318(car318),1,v,nose318(car318),4,0,0);
  assert(drift315.pts>100&&drift315.mult==2);
  assert(!Event(182,0)&&!Event(79,0));
  Glyph38 *g=(Glyph38*)Event(219,boxes[0]);
  assert(g&&g[0].x<.052f&&g[0].y<.09f&&wcsstr(g[0].text,L"X2")&&!g[2].text);
  assert(!g[1].text&&g[0].color==U(0x79b658)&&((Hud381*)g)->seconds==end19-elapsed);
  for(int rank=1;rank<=3;rank++){
   drift315.flash=.55f;drift315.notice=rank;
   Hud381 *h=(Hud381*)Event(219,boxes[0]);
   assert(h->message==praise318(rank)&&h->center==.5f&&h->height==.32f);
   assert(!((Hud381*)Event(219,boxes[0]))->message);
  }
  init(4,289);humans=2;begin316(4097,3,6,1);
  for(unsigned j=0;j<8;j++){
   Driver316 *mp=drivers316+j;
   for(int n=0;n<105;n++)drive316(mp,.0086f,.2f,1,v,nose318(car318),4,0);
   assert(total316(mp)>0&&mp->slide.flash>0);
  }
  for(int i=0;i<5;i++){
   net=i?0:5;U(0x7997bc)=i?(i-1)%2:0;
   g=(Glyph38*)Event(219,boxes[i]);
   assert(g&&!g[2].text&&g[0].x<boxes[i][0]+.02f&&g[0].x>=boxes[i][0]);
   assert(g[0].y>boxes[i][2]&&g[0].y<boxes[i][2]+.14f&&g[1].y<boxes[i][3]);
   Driver316 *mp=drivers316+U(0x7997bc);
   mp->slide.notice=1;
   Hud381 *h=(Hud381*)Event(219,boxes[i]);
   assert(h->message==praise318(1)&&h->seconds==limit316-mp->lapTime);
   assert(h->timerBox[1]==boxes[i][1]&&h->timerBox[2]==g[0].y&&g[0].x==boxes[i][0]);
   assert(h->timerBox[2]-boxes[i][2]>.10f);
   assert(h->center>boxes[i][0]&&h->center<boxes[i][1]&&h->height>boxes[i][2]&&h->height<boxes[i][3]);
   assert(!g[1].text&&g[0].color==U(0x79b658)&&!((Hud381*)Event(219,boxes[i]))->message);
   mp->lapTime=limit316+1;mp->slide.notice=2;
   h=(Hud381*)Event(219,boxes[i]);
   assert(!h->message&&!h->seconds&&wcsstr(h->rows[1].text,L"+0 PT"));
   mp->lapTime=.5f;
  }
 }
 // A final board is in logical seat order, including bots and guests.
 U(raceBase+0x1ff0)=3;U(raceBase+0x1ff4)=0;
 Board384 b={0};board384=&b;
 for(unsigned n=2;n<=8;n++){
  b.count=b.size=n;b.done=1;b.seat=n-1;b.boardSeed=b.seed=123;b.arrived=(1u<<n)-1;
  for(unsigned i=0;i<n;i++){
   b.rank[i]=n-i;b.marks[i].points=(i+1)*101;
   snprintf(b.tags[i],24,i?"BOT %u":"P%u PILOTA",i+1);
  }
  picked315=2;b.show=1;
  Page384 *page=(Page384*)Event(321,NULL);
  assert(page&&!b.show&&!wcscmp(page->title,L"CLASSIFICA")&&!page->pairs[n*2]);
  assert(!wcscmp(page->points[n-1],L"101 PT")&&wcsstr(page->names[n-1],L"P1 PILOTA"));
  assert(wcstoul(page->points[0],NULL,10)==101*n&&!Event(322,NULL));
  b.show=1;Event(17,NULL);assert(!b.show);
  b.arrived&=~1u;assert(Event(321,NULL)&&!wcscmp(page->points[n-1],L"DNF"));
  b.rank[0]=1;b.show=1;assert(!Event(321,NULL)&&b.show);
 }
 board384=NULL;
 init(2,200);net=0;humans=1;picked315=1;begin315(4097,1,190);
 step315(.02f,.01f,1,straight,f,4,0,0);
 drift315.pts=20364;elapsed=end19-.125f;
 float still[]={0,0,0};
 step315(.125f,.23f,1,still,f,4,0,0);
 assert(finished&&!drift315.win&&Event(315,NULL)==20364&&!Event(71,(void*)1));
 DWORD top[]={26550,20364,0,0,0};Event(316,top);ended42=1;
 assert(!Event(321,NULL)&&!results315()[2]);
 Cars386 cars={0};cars.highlight=1;cars.rows[1].points=20364;
 wcscpy(cars.rows[1].car,L"FOCUS");Event(323,&cars);
 Records386 *rec=(Records386*)Event(322,NULL);
 assert(rec&&!rec->retired&&rec->list.highlight==1);
 assert(rec->list.rows[0].points==26550&&rec->list.rows[1].points==20364);
 assert(!wcscmp(rec->list.rows[1].car,L"FOCUS")&&!rec->list.rows[4].points&&!Event(322,NULL));
 // Retirement after a partial run, or without ever moving. RCRES
 // should still allow Confirm, while the Collection receives zero.
 for(int moved=0;moved<2;moved++){
  init(2,289);begin315(4097,1,190);Event(316,top);
  if(moved){step315(.02f,.01f,1,straight,f,4,0,0);drift315.pts=99999;}
  assert(!finished&&!ended42&&!Event(315,NULL));
  enabled=0; // the race scene has been unloaded
  assert(!Event(321,NULL));
  rec=(Records386*)Event(322,NULL);
  assert(rec&&rec->retired&&rec->list.highlight==-1&&rec->list.rows[0].points==26550);
  assert(rec->list.rows[1].points==20364&&!memcmp(drift315.best,top,sizeof top));
  assert(!Event(315,NULL)&&!Event(322,NULL));
 }
 init(2,289);begin315(4097,1,190);Event(316,top);
 step315(.02f,.98f,1,straight,f,4,0,0);drift315.pts=20364;
 step315(.02f,0,2,straight,f,4,0,0);
 assert(finished&&drift315.win&&Event(315,NULL)==20364);
 assert(!Event(321,NULL));rec=(Records386*)Event(322,NULL);
 assert(rec&&!rec->retired&&!Event(322,NULL));
 humans=2;assert(!Event(321,NULL)&&!Event(322,NULL));humans=1;
 net=5;assert(!Event(321,NULL)&&!Event(322,NULL));net=0;
 puts("OK Drift 385: stationary and moving retirement, no partial record, win and multiplayer isolation");
 picked315=0;assert(!Event(321,NULL)&&!Event(322,NULL));
 assert(!Event(324,NULL));
 drift315.active=0;init(2,240);humans=1;net=0;
 Cars386 passes388={0};passes388.highlight=-1;passes388.rows[0].points=750;
 assert(!Event(321,NULL)&&!Event(322,NULL));
 Event(325,&passes388);pass19(0);assert(!Event(324,NULL));
 Event(321,NULL);rec=(Records386*)Event(322,NULL);
 assert(rec&&rec->retired&&rec->list.rows[0].points==750&&!Event(322,NULL));
 finished=1;assert(Event(324,NULL)==150);
 finished=0;for(int n=1;n<goal39;n++)pass19(0);
 assert(finished&&Event(324,NULL)==150*goal39);
 passes388.rows[0].points=Event(324,NULL);passes388.highlight=0;
 Event(325,&passes388);Event(321,NULL);rec=(Records386*)Event(322,NULL);
 assert(rec&&!rec->retired&&rec->list.highlight==0&&rec->list.rows[0].points==150*goal39);
 humans=2;assert(!Event(324,NULL)&&!Event(321,NULL)&&!Event(322,NULL));humans=1;
 net=5;assert(!Event(324,NULL)&&!Event(321,NULL)&&!Event(322,NULL));net=0;
 Event(319,NULL);assert(!Event(321,NULL)&&!Event(322,NULL));
 puts("OK Sorpasso total points and single HIGH.UI on solo Collection, win, timeout and retirement");
 // Simulate the campaign without Event 321 (Collection result page).
 init(2,240);net=0;humans=1;picked315=1;begin315(4407.404785f,3,160);
 drift315.pts=23856;finished=drift315.win=1;
 DWORD fcTop[5]={23856};Cars386 fc={0};fc.rows[0].points=23856;
 wcscpy(fc.rows[0].car,L"2003 FALCON XR8");
 Event(316,fcTop);Event(323,&fc);rec=(Records386*)Event(322,NULL);
 assert(rec&&rec->list.highlight==0&&!rec->retired&&rec->list.rows[0].points==23856);
 assert(!wcscmp(rec->list.rows[0].car,L"2003 FALCON XR8")&&!Event(322,NULL));
 Event(319,NULL);init(2,240);net=0;humans=1;finished=1;score=20;cleanTotal95=5;
 fc.rows[0].points=points95();wcscpy(fc.rows[0].car,L"GT90");
 Event(325,&fc);rec=(Records386*)Event(322,NULL);
 assert(rec&&rec->list.highlight==0&&!rec->retired&&rec->list.rows[0].points==points95());
 assert(!wcscmp(rec->list.rows[0].car,L"GT90")&&!Event(322,NULL));
 Event(319,NULL);assert(!Event(322,NULL));
 puts("OK Challenge Drift + Overtake: direct HIGH.UI, one page, reset");
 puts("OK Drift 384: RCRES ranks 2-8, DNF, invalid board fallback, timeout at rest and one solo records page");
 puts("OK Drift 3.1.92 native HUD data, one-shot praise, pose, shallow slides, both model signs, solo, LAN, eight slots and both split layouts");
 puts("OK Drift MP 4 levels x 8 drivers, valid-late-valid, solo clock");
 return 0;
}
