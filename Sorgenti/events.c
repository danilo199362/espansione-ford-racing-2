/* Expansion 3.1. The installed base patch owns the room, transport and driver seats. */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include <math.h>
#include <stdint.h>
#include <string.h>
#ifndef U
#define U(a) (*(DWORD*)(uintptr_t)(a))
#endif
typedef struct {int init,lap,armed,boosting;double turboLeft;float pos,prev,progress,elapsed;float xyz[3];} Car;
static DWORD raceBase;
static DWORD retiredActors100[8];
static int diagnostics82;
static Car cars[8];
static int mode,enabled,segments,started,score,down,holder,finished;
static float elapsed,baton,lockout;
static int relayLaps22=3,localLaps22;
static int soloGrid291;
// The free-race menu stores field (1 Mixed, 2 Same) under ID 41.
// Keep the committed option on Retry. Identical starters alone do not
// imply Same, especially in small classes and network races.
static int same292;
static int sameField292(const DWORD *t){
 return t && t[1]==4 && t[42]==41 && t[61]==2;
}
static DWORD soloLaps291(DWORD laps){return laps<2?2:laps>9?9:laps;}
static DWORD soloBots291(DWORD bots){return bots<1?1:bots>7?7:bots;}
static int laps22(unsigned laps){return laps>=1&&laps<=99?(int)laps:3;}
// Two reserve actors per seat. Keep absolute change counters on the wire
// and rotate the visual and driving components on the inactive slot.
static int reserve22(int changes){return changes>0?1+((changes-1)&1):0;}
static int behind[8],humans=1,net;
static int (__cdecl *baseEvent)(int,void*);
static void report(const char *msg){
#ifndef LAB
 if(!diagnostics82)return;
 FILE *f=fopen("FR2Mod\\Expansion-score.txt","a");
 if(f){fprintf(f,"%.1fs  %s  |  Turbo %.2fs  |  Sorpassi %d  |  Staffetta %.2f / %d  |  Testimone auto %d\n",
 elapsed,msg,cars[0].turboLeft,mode==2?score:0,baton,relayLaps22,holder+1);fclose(f);}
#endif
}
#include "race/shared97.h"
static Room97 room97;
static int race76(DWORD ctx,int selected){
 int split=!net&&ctx&&U(ctx+0xb80)==3;
 humans=split||(ctx&&U(ctx+0x58)==2)?2:1;
 if(!ctx||U(ctx)!=5)return 0;
 int id=net?net-1:selected;
 return humans>1&&id!=1&&id!=3?0:id;
}
static float dist(Car*,Car*);
#include "locale77.h"
#include "overtake19.h"
#include "turbo38.h"
#include "flames987.h"
#include "relay49.h"
#include "player988.h"
#ifndef LAB
#include "sync304.h"
#endif
// Event 215 supplies the real per-camera viewport before the gauges.
// Rotate in FR2's 4:3 HUD space, including horizontal and vertical splits.
static int drawTurbo283(unsigned view,const float *box,DWORD sprite,Ray52 draw){
 if(!enabled||mode!=1||!box||!sprite||!draw)return 0;
 unsigned j=humans==2&&!net?view:0;
 if(j>1||!cars[j].boosting)return 0;
 float l=box[0],t=box[1],w=box[2]-l,h=box[3]-t;
 if(!(l>=0&&t>=0&&box[2]<=1&&box[3]<=1&&w>.25f&&h>.25f))return 0;
 float scale=fminf(w,h);
 int drawn=0;
 for(int k=0;k<RAYS283;k++){
  Trail283 p=trail283(k,TURBO_SECONDS-cars[j].turboLeft);
  if((p.tint>>24)<2)continue;
  float x=l+w*p.x,y=t+h*p.y;
  float a=atan2f(.75f*h*(p.y-.44f),w*(p.x-.5f));
  float rx=scale*(.032f+.036f*p.phase),ry=scale*.00780f;
  draw(x-rx,y-ry,x+rx,y+ry,x,y,a,sprite,p.tint);
  drawn++;
 }
 painted283[j]=drawn>0;
 return drawn;
}
static int ended42,mask45,check42;
#ifndef LAB
static void resetLiveExhaust299(void);
#endif
static void init(int id,int n){
#ifndef LAB
 resetLiveExhaust299();
 memset(remote304,0,sizeof remote304);
#endif
 memset(painted283,0,sizeof painted283);
 ended42=mask45=check42=0;
 memset(drive38,0,sizeof drive38);
 memset(pace46,0,sizeof pace46);reset19();
 memset(cars,0,sizeof cars);memset(behind,0,sizeof behind);
 memset(fire987,0,sizeof fire987);memset(playerFire988,0,sizeof playerFire988);
 reset49();relayLaps22=3;mode=id;segments=n;enabled=id>=1&&id<=4&&n>8&&n<1024;
 elapsed=baton=lockout=0;score=down=started=holder=finished=0;
 if(mode==1)for(int i=0;i<8;i++)cars[i].turboLeft=TURBO_SECONDS;
}
static float dist(Car *a,Car *b){
 float d=0;for(int i=0;i<3;i++){float x=a->xyz[i]-b->xyz[i];d+=x*x;}return sqrtf(d);
}
static void tick(int i,float pos,float dt,float *p,float *vel,int key){
 if(!enabled||finished||i<0||i>7||!isfinite(pos)||pos<0||pos>=1||!isfinite(dt)||dt<=0||dt>.15f)return;
 Car *c=cars+i;
 float speed=hypotf(vel[0],vel[2]);
 if(!isfinite(speed))return;
 if(mode==2&&!i)reference91(speed,dt);
 memcpy(c->xyz,p,12);
 if(!started&&(i==0||mode==2||(mode==1&&!net&&i<humans))&&speed>2){started=1;report("Partenza");}
 if(!started||!c->init){
  c->pos=pos;c->progress=pos>.75f?pos-1:pos;c->init=1;
  if(mode==1)drive38[i].circuit=pos>.75f?-1:0;
  return;
 }
 if(i==0){elapsed+=dt;lockout=fmaxf(0,lockout-dt);}
 float delta=pos-c->pos;c->pos=pos;
 int crossing=delta<-.5f?1:delta>.5f?-1:0;
 delta+=crossing;
 if(fabsf(delta)>.045f){if(i)memset(encounter+i,0,sizeof(Encounter));else memset(encounter,0,sizeof encounter);
  if(mode==1)turbo38(i,speed,dt,vel,key);
  return;}
 c->progress+=delta;
 if(mode==1){
  // Count actual crossings. A reversing car must regain its previous lap
  // before it can earn a refill, and the starting grid can straddle the line.
  drive38[i].circuit+=crossing;
  if(drive38[i].circuit>c->lap){
   c->lap=drive38[i].circuit;c->turboLeft=TURBO_SECONDS;
   if(!i)report("Giro");
  }
  turbo38(i,speed,dt,vel,key);
 }else{
  if(c->progress>=c->lap+1){c->lap++;if(!i)report("Giro");}
  if(mode==2){
   if(i)traffic47(i,speed,dt,vel);
   else judge19(c,speed,dt,delta,vel);
  }
 }
}
#ifndef LAB
#include "controls.h"
#include "garage.h"
static Catalog97 local97;
// Event 198 exposes the group only. Read the host's one-based CAR index
// from that same snapshot while the LAN room owns the critical section.
// Check the Event export, its exact references AND our registered catalog.
// No writes to the patch, the network frame, or the database.
static DWORD stockPick300(const DWORD *plan){
 if(!plan||plan[0]<1||plan[0]>4||plan[3]<32||plan[3]>35)return 0;
 return plan[3];
}
static DWORD hostPick300(void){
#if !defined(LABX) && !defined(LAB)
 static const struct {DWORD event,read,lock,car,catalog;} abi[]={
  {0x4ba0,0x512b,0x28594,0x285bc,0x28ab8}, // 25.87 private
  {0x4ba0,0x512b,0x2758c,0x275b4,0x27ab0}, // 25.87 public
  {0x4300,0x4815,0x27584,0x275b0,0x27580}, // 25.86 private
  {0x4300,0x4826,0x2657c,0x265a8,0x26578}  // 25.86 public
 };
 HMODULE mod=GetModuleHandleW(L"FR2Race21.dll");
 if(!mod)return 0;
 DWORD base=(DWORD)mod,event=(DWORD)GetProcAddress(mod,"Event");
 for(unsigned i=0;i<sizeof abi/sizeof abi[0];i++){
  if(event!=base+abi[i].event)continue;
  const BYTE *p=(const BYTE*)(base+abi[i].read);
  if(p[-11]!=0x68||U(p-10)!=base+abi[i].lock||p[0]!=0xa1||U(p+1)!=base+abi[i].car||
     memcmp(p+5,"\x8d\x50\x9c\x83\xfa\x18\x0f\x92\xc3\x8b\x0d",11)||
     U(p+16)!=base+abi[i].catalog||U(base+abi[i].catalog)!=(DWORD)&local97)continue;
  CRITICAL_SECTION *guard=(CRITICAL_SECTION*)(base+abi[i].lock);
  EnterCriticalSection(guard);
  DWORD pick=stockPick300((const DWORD*)(base+abi[i].car-12));
  LeaveCriticalSection(guard);
  return pick;
 }
#endif
 return 0;
}
// Keep the native card itself, including all its individual paint options.
static DWORD restrict300(DWORD first,DWORD pick){
 if(groupGallery!=5||vintageGallery||pick<32||pick>35)return first;
 for(unsigned i=0;i<countGallery;i++){
  DWORD node=gallery[i];
  if(node&&U(node)==pick-1&&U(((node+31)&~15u)+0x140)==5){
   gallery[0]=node;countGallery=1;return node;
  }
 }
 return first;
}

#include "opponents85.h"
#include "screen84.h"
// Race difficulty belongs to the engine. Menu values can lag behind on a restart.
static DWORD menu61;
static void pace61(const BYTE *w){
 if(!started||finished||!U(0x52cf9c))return;
 DWORD scene=U(U(0x52cf9c)+4);
 if(!scene)return;
 DWORD level=U(scene+0x6c);
 int expert=U((raceBase+0x1f28))==5;
 unsigned bit=1u<<(6+cpu91.rival);
 if(elapsed>=2&&!(relay.logged&bit)){
  char buf[164];
  snprintf(buf,sizeof buf,"Relay AI lap=%d menu=%lu engine=%lu expert=%d power=%.3f gas=%.3f ghost<=120km/h",cpu91.rival,menu61,level,expert,*(float*)(w+0xf4),*(const float*)(w+0x30));
  report(buf);relay.logged|=bit;
 }
}
#include "solo303.h"
#include "swap57.h"
#include "paint98.h"
#include "exchange296.h"
#include "liveExhaust299.h"
#include "lights63.h"
#include "extra12.h"
#include "records20.h"
#include "vintage25.h"
#include "grid29.h"
#include "bump30.h"
#include "terrain32.h"
#include "pacific141.h"
#include "recovery986.h"
#include "telemetry18.h"
#include "visual200.h"
#include "pass39.h"
#include "Drift315.h"
#include "Results384.h"
#include "snow28.h"
// Native 471c10 / 4c9524: the scan code is field 0. Field 3 is the axis.
static int keyboard45(const DWORD *binding,int focused,SHORT state){
 return focused&&binding[0]>0&&binding[0]<256&&!binding[1]&&!binding[2]&&(state&0x8000);
}
#ifndef LABX
static void drive45(BYTE *w,DWORD ctx,Keys303 *input){
 static const int cmd[]={1,2,10,11};
 static const BYTE bits[]={8,16,2,4};
 static const DWORD press[]={0x4c9b90,0x4c9c30,0x4c9640,0x4c9670};
 static const DWORD release[]={0x4c9c10,0x4c9cb0,0x4c9650,0x4c9680};
 DWORD profile=U(0x77c960),phase=U(ctx+0xc14),pid=0;
 if(profile>=12||(phase!=3&&phase!=6))return;
 GetWindowThreadProcessId(GetForegroundWindow(),&pid);
 int held=playing303()&&input?input->held:0;
 if(!playing303())for(int k=0;k<4;k++){
  DWORD *binding=(DWORD*)(0x77c9a8+profile*3380+16*cmd[k]);
  DWORD scan=binding[0];
  if(scan==0||scan>=256||binding[1]||binding[2])continue;
  UINT vk=MapVirtualKeyA((scan&127)|((scan&128)?0xe000:0),3);
  if(vk&&keyboard45(binding,pid==GetCurrentProcessId(),GetAsyncKeyState(vk)))held|=bits[k];
 }
 if((held&6)==6)held&=~6;
 if(input&&!playing303())input->held=(BYTE)held;
 void (__cdecl *send)(BYTE*,DWORD)=(void*)(raceBase+0x72d40);
 for(int k=0;k<4;k++)if((mask45&bits[k])&&!(held&bits[k]))send(w,release[k]);
 for(int k=0;k<4;k++)if(held&bits[k]){
  if(!(w[4]&bits[k])||(k<2&&*(float*)(w+0x14+4*k)<=0)||(k>=2&&*(float*)(w+0x40)==0))send(w,press[k]);
 }
 mask45=held;
 if(started&&elapsed>=check42&&check42<12){
  char msg[160];snprintf(msg,sizeof msg,"Drive phase=%lu held=%d bits=%u clutch=%u gas=%.2f steer=%.2f",phase,held,w[4],w[0x12],*(float*)(w+0x30),*(float*)(w+0x40));
  report(msg);check42=(int)elapsed+1;
 }
}
#endif
#ifndef LABX
#include "register251.h"
__declspec(dllexport) int __cdecl RegisterExpansion251(const Host251 *api){
 if(!api||api->version!=API251||api->size!=sizeof *api||!api->dispatch||!api->queue||!api->addon)return 0;
 const wchar_t *assets[]={L"Expansion.ini",L"DATA\\ASCII\\CARS\\CARSET80.DAT",L"FR2Mod\\Engines88.dat",
   L"SOUNDS\\x88_0.spc",L"SOUNDS\\x88_1.spc",L"SOUNDS\\x88_2.spc",L"SOUNDS\\x88_3.spc"};
 for(unsigned i=0;i<N251(assets);i++)
  if(GetFileAttributesW(assets[i])==INVALID_FILE_ATTRIBUTES)return 0;
 if(!read212("DATA\\ASCII\\CARS\\FR3INFO.DAT"))return 0;
 if(!registerLayout(api))return 0;
 raceBase=(DWORD)api->addon;
 baseEvent=api->dispatch;
 patchDraw=api->draw;
 strcpy(ini,".\\Expansion.ini");
 settings();
 diagnostics82=GetPrivateProfileIntA("Expansion","Telemetry",0,ini)!=0;
 if(GetPrivateProfileIntA("Expansion","EngineSounds",1,ini)){
  engines88=read88("FR2Mod\\Engines88.dat");
  if(!engines88)return 0;
  report("Engine audio FR3: 24 profiles ready");
 }
 report(patchDraw?"LAN Patch 25.2 ON":"LAN Patch 25.2 OFF");
 local97.paint=colour24;
 for(int k=0;k<24;k++){
  local97.category[k]=specs[k].category?specs[k].category:6;
  local97.colors[k]=count24(k);
 }
 U(raceBase+0x9e0c)=(DWORD)rules316(1);
 support316=baseEvent(220,(void*)0x31796)==0x31796;
 if(support316)board384=bindBoard384();
 return baseEvent(195,&local97);
}
#endif
__declspec(dllexport) int __cdecl Event(int action,void *entity){
 if(!baseEvent)return 0;
 // Career confirms the selected difficulty after course loading, including retries.
 // Do not carry overrides to Collection, network games, or another event.
 if(action==326){
  DWORD level=(DWORD)entity;
  if(!drift315.active||picked315!=1||started||finished||net||humans!=1||
     level<1||level>4||!dirt398(track18))return 0;
  drift315.goal=driftTarget398(soloMeters398,(int)level);
  if(level>=3)end19=150.f;
  return drift315.goal;
 }
 if(action==321)return (int)open384();
 if(action==322)return (int)records384();
 if(action==324)return passSolo388()&&finished?points95():0;
 if(action==325){
  if(entity&&passSolo388()){
   memcpy(&records386.list,entity,sizeof(Cars386));passBook388=1;
   // A Challenge can go directly to HIGH.UI without Collection RCRES.
   if(!recordStep384)recordStep384=1;
  }
  return 0;
 }
 if(action==323){
  if(entity&&drift315.active&&picked315==1&&!net&&humans==1&&!playing303()){
   memcpy(&records386.list,entity,sizeof(Cars386));
   if(!recordStep384)recordStep384=1;
  }
  return 0;
 }
 if(action==30||action==319){
  passBook388=0;memset(&records386,0,sizeof records386);records386.list.highlight=-1;
 }
 if(action==0||action==30||action==319||action==54)recordStep384=nativeBoard384=0;
 if(action==317)return (int)brief315();
 if(action==0||action==31||action==30)U(raceBase+0x9e00)=0;
 if(action==320)return place316();
 if(action==318)return layout315();
 if(action==319){
  if(picked315){select315(0);selection=0;U(raceBase+0x9034)=0;}
  drift315.active=0;return layout315();
 }
 if(action==315)return drift315.active&&finished?(int)drift315.pts:0;
 if(action==316){if(entity&&drift315.active)memcpy(drift315.best,entity,sizeof drift315.best);return 0;}
 if(action==0||action==54||(action==55&&(int)entity!=6)){
  if(picked315){select315(0);U(raceBase+0x9e0c)=(DWORD)rules316(1);}
  drift315.active=0;
 }
 if(action==55&&(int)entity==6){
  if(U(raceBase+0x1030)||U(raceBase+0x1fac)){
   if(!support316||U(raceBase+0x1030)==2)return 0;
   splitLaps316=0;select315(2);selection=1;U(raceBase+0x9034)=1;
   baseEvent(56,(void*)4);return (int)L"DRIFT";
  }
  select315(1);selection=2;U(raceBase+0x9034)=2;
  baseEvent(56,0);
  return (int)L"DRIFT";
 }
#ifndef LAB
 if(action==216)return resolve284(surfaces33(),(const char*)entity);
#endif
 if(action==215){
#ifndef LABX
  if(entity){
   DWORD view=U(0x7997bc),sprite=U(raceBase+0x95b0);
   int n=0;
   if(enabled&&mode==3&&!finished){
    unsigned local=humans==2&&!net?view:0;
    if(local<2)forwardHUD300(runner97(local),(const float*)entity,sprite,(Ray52)0x4226b0);
   }
   if(snow28.on){
    n=drawSnow28(view,(const float*)entity,sprite,(Ray52)0x4226b0);
    if(!snow28.logged && (n||!sprite)){
     report(n?"Logging Company snowfall active":"Snow sprite unavailable");
     snow28.logged=1;
    }
   }
   return n+drawTurbo283(view,(const float*)entity,sprite,(Ray52)0x4226b0);
  }
#endif
  return 0;
 }
 if(action==203)return (int)draw151(entity);
 if(action==199){
  rotation296.last=0;
  resetLiveExhaust299();
  memset(visual296,0,sizeof visual296);memset(entity296,0,sizeof entity296);
  memset(live296,0,sizeof live296);
  if(entity==load57&&head57&&rotation296.n){
   unsigned laps=playing303()?relayLaps22:U(raceBase+0x1030)?baseEvent(214,NULL):(localLaps22?localLaps22:U(0x77f8f4));
   if(plan296(laps))report("Relay full schedule ready");
  }
  return (int)prepare98((DWORD)entity);
 }
 if(action==200){if(U(raceBase+0x1030))baseEvent(202,entity);return (int)visual98((DWORD)entity);}
 if(action==194)return (drift315.active||picked315==2)?0:(int)record96();
 if(action==192)return opponents85((BYTE*)entity,U(0x52c5d0),U(raceBase+0x1030));
 if(action==191)return (int)existing84(U(0x5297dc),(const char*)entity);
 if(action==30||action==31||action==60||(action>=72&&action<=78))resources84(action);
 if(action==190)return (int)lights63((DWORD)entity);
 if(action==189)return head57==(DWORD)entity?(int)load57:(int)entity;
 if(action==186)return prepare57((DWORD)entity);
 if(action==187||action==193)return (int)initial294((DWORD)entity,action==187?1:2,0);
 if(action==218)buildSeat296((DWORD)entity);
 if(action==217||action==218)return (int)initial294((DWORD)entity,action-216,1);
 if(action==188){
  if(mode!=3||!enabled||!relay.soundPending||!entity||U(0x785290)!=(DWORD)entity)return 0;
  relay.soundPending=0;report("Relay engine audio rebind");return 1;
 }
 if(action==30||action==31||action==0){
  camera988=(Camera988){0};
  snow28.on=0;
  memset(fire987,0,sizeof fire987);memset(playerFire988,0,sizeof playerFire988);
  resetLiveExhaust299();
  reset151();
  pac141.route=0;
  U(raceBase+0x96e0)=0;memset(retiredActors100,0,sizeof retiredActors100);
 }
 if(action==185){
#if !defined(LABX) && !defined(LAB)
  if(enabled&&mode==3&&started&&!finished&&watch986(0,net,humans)&&entity&&
     relay.player.valid&&camera988.change&&view996()&&U(0x6649a4)&&
     camera988.change==relay.appliedChange985)
   observe988(&camera988,(const float*)U(0x6649a4),relay.player.m,GetTickCount());
  if(enabled&&mode==3&&!finished&&entity&&(relay.active||(!net&&humans==2&&cpu91.active))&&
     fabsf(*(float*)0x676cf8)>.0001f&&fabsf(*(float*)0x676d18)>.0001f)
   sample300((const float*)U(0x6649a4),fabsf(*(float*)0x676cf0 / *(float*)0x676cf8),
             fabsf(*(float*)0x676d14 / *(float*)0x676d18),!net&&humans==2);
  if(snow28.on && entity && U(0x6649a4) && fabsf(*(float*)0x676cf8)>.0001f && fabsf(*(float*)0x676d18)>.0001f)
   cameraSnow28((const float*)U(0x6649a4),fabsf(*(float*)0x676cf0 / *(float*)0x676cf8),fabsf(*(float*)0x676d14 / *(float*)0x676d18));
#endif
  DWORD mask=U(raceBase+0x96e0);
  for(unsigned j=1;mask&&j<8;j++)if(mask&(1u<<j)){
   if(retiredActors100[j]==(DWORD)entity)return 0;
   if(enabled&&mode==3){
    Relay91 *r=runner97(j);
    for(int k=0;k<3;k++)if(r->models[k]==(DWORD)entity)return 0;
   }
  }
  DWORD draw=render51((DWORD)entity);
  drawFire987((DWORD)entity,draw);
  if(draw&&enabled&&mode==3)for(unsigned t=0;t<16;t++){
   if(applied293[t]&&actor293[t]==draw&&runner97(t/2)->models[1+(t&1)]==draw){
    restore294(t,draw);break;
   }
  }
  if(draw&&enabled&&mode==3){
   playerDraw988((DWORD)entity,draw);
   drawLiveExhaust299(draw);
  }
  return (int)draw;
 }
 if(action==184){
  BYTE *ghost=entity,*g=*(BYTE**)(ghost+4),*actor=*(BYTE**)(g+0xac);
  if(!actor)return 0;
  DWORD tag=U(g+0x120)-0x524c5900;
  if(tag>=16)return 0;
  Relay91 *runner=runner97(tag/2);
  int leg=1+(tag&1);
  // Register both holders before the visibility gate, not just the
  // one currently leading the chase.
  if(rotation296.last&&!entity296[tag])activate296(tag,g,0);
  runner->models[leg]=(DWORD)actor;
  int driving=runner->applied==leg;
  int leading=runner->active&&reserve22(runner->lap-1)==leg;
  if(!enabled||mode!=3||(!driving&&!leading)||!runner->player.valid){
   actor[0x68]&=~1;return 0;
  }
  int exchange=leading?runner->lap-1:runner->completed;
  actor=(BYTE*)activate296(tag,g,exchange);
  change293(tag,(DWORD)actor,exchange);
  Pose49 *pose=driving?&runner->player:&runner->lead;
  if(!pose->valid){actor[0x68]&=~1;return 0;}
  float *previous=(float*)(g+0x14);
  float distance=hypotf(previous[12]-pose->m[12],previous[14]-pose->m[14]);
  memcpy(g+0x200,pose->m,64);memcpy(g+0x240,previous,64);
  memcpy(g+0x14,pose->m,64);
#ifndef LABX
  if(distance>.001f&&distance<9)((void (__cdecl *)(BYTE*))(raceBase+0x73360))(ghost);
#endif
  memcpy(actor+8,pose->m,64);
  actor[0x68]|=1;

  return driving?0x3f800000:0x3ee66666;
 }
 if(action>=72&&action<=78){
  if(action==78)event18("engine_error");
  static const char *label[]={"Selected","Loading","Scene","Geometry OK","Scene setup OK","Line OK","Engine error"};
  char msg[512];
  const char *track=(const char*)U(action==72?(raceBase+0x9008):(raceBase+0x900c));
  if(action==78||action==72||track){
   snprintf(msg,sizeof msg,"%lu %s track=%.8s selection=%d %.380s",GetTickCount(),label[action-72],track?track:"FR2",selection,action==78&&entity?(char*)entity:"");
   report(msg);
  }
  return 0;
 }
 if(action>=80&&action<=82){
  if(action!=80)loading293=0;
  int value=action==80?(int)texture98(entity):0;
  if(!value)value=garage(action,entity);
  if(action==80&&value){
   char msg[100];snprintf(msg,sizeof msg,"Vernice %.60s %s",(char*)entity,((char*)value)+3);report(msg);
  }
  return value;
 }
 if(action==68){
  DWORD skin=body98(entity);if(skin)return (int)skin;
  if(entity&&*(char*)entity=='X')for(int i=0;i<24;i++)
   if(!strcmp(entity,(char*)variants[i].body+0x58))return U(variants[i].car+0x174)?(int)U(variants[i].car+0x174):(int)variants[i].body;
  return 0;
 }
 if(action==71){
  if(drift315.active&&finished)return drift315.win;
  if(enabled&&mode==2)return score==goal39;
  return (int)entity;
 }
 if(action==69){if(picked315==2||mode==4||drift315.active||playing303())return 0;if(U((raceBase+0x9520)))save25();else if(U((raceBase+0x9444)))save20();else save12();return 0;}
 if(action==180){
  DWORD *table=entity;
  if(picked315==2&&selection==1&&table&&table[0]==37&&table[1]==4&&table[2]==39&&table[22]==40&&table[62]==26){
   if(table[41]>6)table[41]=6;
   splitLaps316=table[21];splitBots316=table[41];splitLevel316=table[81];
  }
  if((selection==2||selection==3)&&table&&table[0]==37&&table[1]==4&&table[2]==39&&table[22]==40&&table[62]==26){
   if(selection==3){
    same292=sameField292(table);
    menu61=table[81];
    if(splitPaint98())table[41]=0;
    else if(!U(raceBase+0x1030)){
     table[21]=soloLaps291(table[21]);
     table[41]=soloBots291(table[41]);
    }
    localLaps22=laps22(table[21]);
    return 0;
   }
   difficulty39=table[81]>=1&&table[81]<=3?(int)table[81]:2;
   if(picked315==1){
    // Standard Overtake backing options. The Drift clock owns race end.
    table[21]=2;table[41]=0;
   }else{table[21]=2;table[41]=7;}
  }
  return 0;
 }
 if(action==181)return (int)lanes39;
 if(action==183)return drift315.active?(int)results315():(int)results46();
 if(action==182)return drift315.active?0:(int)panel43();
 if(action==179){
  DWORD player=U(0x7997bc);
  if(mode==3){
   if(!enabled||net||humans!=2||player>1||!entity)return 0;
   float b[2];memcpy(b,entity,sizeof b);
#ifndef LABX
   int vertical=b[1]<.65f||(player==1&&b[0]<.25f);
   chevron994(runner97(player),U(raceBase+0x95b0),(Ray52)0x4226b0,
               vertical&&player?.5f:0,b[0],vertical?.5f:1,vertical?1:.5f);
#endif
   return (int)hud97(player,b[0],b[1]);
  }
  // The lap widget is optional. Only Relay still uses this callback.
  return 0;
 }
 if(action==219){
  if(enabled&&entity&&(mode==4||(mode==2&&drift315.active)))
   return (int)hud318(net||humans!=2?0:U(0x7997bc),entity);
  if(!enabled||mode!=1||!entity)return 0;
  if(net||humans!=2)return (int)meter38(0);
  // Adjusted L,T,R,B of the active view. Match the lap widget's top inset.
  DWORD player=U(0x7997bc);
  const float *bounds=(const float*)entity;
  return (int)split76(player,bounds[1]-.01f,bounds[2]);
 }
 if((action==70||action==79)&&(mode==4||drift315.active))return 0;
 if(action==79){
  if(mode==3){
   if(!enabled||!relay.active||(!net&&humans==2))return 0;
#ifndef LABX
   arrow91(U(raceBase+0x95b0),(Ray52)0x4226b0);
   streaks52(relay.quality,relay.phase,U((raceBase+0x95b0)),(Ray52)0x4226b0);
   if(U(0x7998cc)&&U(0x7998b8)&&*(float*)0x7998d0>0&&*(float*)0x7998c0>0&&*(float*)0x7998bc>0){
    if(!(relay.logged&8)){report("Relay HUD native");relay.logged|=8;}
    float anchor[]={0,.95f,.200f};
   ((void (__stdcall *)(float,float*))0x4dd930)(relay.bar,anchor);
    return (int)display49();
   }
   if(!(relay.logged&16)){report("Relay HUD fallback");relay.logged|=16;}
#endif
   return (int)fallback50();
  }
  if(!enabled)return 0;
  if(!U((raceBase+0x9030))){U((raceBase+0x9030))=1;report("HUD19 lap panel");}
  return hud12((DWORD)entity);
 }
 if(action==70){
  
  return hud12((DWORD)entity);
 }
 if(action==31){summary318();tape303.active=0;localLaps22=0;U((raceBase+0x95f8))=0;U((raceBase+0x95fc))=0;U((raceBase+0x95f4))=0;U((raceBase+0x95e8))=0;open25();U((raceBase+0x9534))=(DWORD)vintageTitle();U((raceBase+0x9524))=U((raceBase+0x9520));U((raceBase+0x9520))=0;event18("unload");open12();open20();U((raceBase+0x944c))=U((raceBase+0x9444));U((raceBase+0x9444))=0;U((raceBase+0x9024))=0;enabled=0;}
 if(action==60){
  if(U(raceBase+0x1030)==2){
   int g=baseEvent(198,NULL);
   if(g)entity=(void*)(g==6?257:g);
  }
  DWORD first=garage(action,entity);
  if(first&&groupGallery==5){
   if(U(raceBase+0x1030)==2)first=restrict300(first,hostPick300());
   else if(splitPaint98()&&U(0x52c988)==1){
    DWORD node=U(0x77f410);
    for(unsigned i=0;i<countGallery;i++)if(node&&gallery[i]==node){
     first=restrict300(first,U(node)+1);break;
    }
   }
  }
  for(unsigned k=0;k<countGallery;k++)for(int x=0;x<24;x++)
   if(gallery[k]==(DWORD)&variants[x])local97.node[x]=gallery[k];
  if(vintageGallery&&countGallery==2&&first==(DWORD)&variants[0]&&gallery[1]==(DWORD)&variants[1]){
   U((raceBase+0x9540))=(DWORD)variants[0].car;U((raceBase+0x9544))=(DWORD)variants[1].car;
  }
  return first;
 }
 // Page resets (66) also occur during retries. Keep these static nodes until the next session.
 if(action==0){same292=0;memset(local97.node,0,sizeof local97.node);}
 if(action==65)U((raceBase+0x9534))=(DWORD)vintageTitle();
 if(action>=60&&action<=67)return garage(action,entity);
 if(action>=50&&action<=55){
  int value=configure(action,(int)entity);
  if(action==55){U((raceBase+0x9034))=selection;char msg[100];snprintf(msg,sizeof msg,"%lu Confirm button=%d mode=%d",GetTickCount(),(int)entity,selection);report(msg);}
  if(action==55||action==54)baseEvent(56,(void*)selection);
  return value;
 }
 Pace397 pace={0};
 if(action==9&&entity&&trace18)pace=before397(entity);
 int r=action==9&&entity&&net?dispatch304(entity):baseEvent(action,entity);
 // Event 17 re-enables the old window every frame on the LAN results menu.
 if(action==17&&nativeBoard384&&board384)board384->show=0;
 // In LAN, action 180 is bypassed. The base patch writes the host's
 // validated options into the client table during step 17. Read it
 // only after the commit, never from the client's local menu.
 if(action==17 && r==2 && entity && U(raceBase+0x1030)){
  const DWORD *args=entity;
  if(args[0]==37) same292=sameField292((const DWORD*)args[2]);
 }
 if(action==30&&entity){
  DWORD ctx=U(0x52c5d0);
  net=baseEvent(57,NULL);
  memset(&room97,0,sizeof room97);
  if(net)baseEvent(196,&room97);
  int id=race76(ctx,selection);
  drift315=(Drift315){0};
  if(support316&&(net==5||(!net&&humans==2&&picked315==2))){
   id=4;select315(2);
  }else if(id!=2||net||humans!=1)select315(0);
  U((raceBase+0x9500))=0;*(WORD*)0x530058=0;
  init(id,U((BYTE*)entity+0x94));
  if(enabled&&mode==3){
   course994((const void*)U(entity),segments);
   if(!size994)report("Relay: unavailable course, using recorded line");
   relayLaps22=laps22(net?baseEvent(214,NULL):(localLaps22?localLaps22:U(0x77f8f4)));
   if(!net&&humans==1)relayLaps22=soloLaps291(relayLaps22);
   char line[80];snprintf(line,sizeof line,"Relay laps=%d LAN=%d humans=%d field=%s",relayLaps22,net,humans,same292?"Same":"Mixed");report(line);
  }
  // baseEvent(30) already reversed the coordinates and returned their count.
  if(imported33() && segments>0&&segments<=MAX_LINE143 && (!r||r==segments)){
   const char *course=(const char*)U(raceBase+0x900c);
   if(!r||GetPrivateProfileIntA("Patch","ReverseAIBraking",1,".\\FR2Mod\\Config.ini"))
    prepare141(course,segments,r!=0,(const Point141*)U(entity));
   if(pac141.route)report(r?"Track AI 3.1 reverse":"Track AI 3.1 forward");
  }
  memset(anchor986,0,sizeof anchor986);
  edgeLogged998=0;
  memset(bumps30,0,sizeof bumps30);
  memset(grid29,0,sizeof grid29);
  memset(slip35,0,sizeof slip35);start32();begin18(ctx);U((raceBase+0x95f8))=enabled&&mode==3;U((raceBase+0x95fc))=0;

  if(enabled&&mode==4){
   DWORD laps=net?baseEvent(214,NULL):splitLaps316?splitLaps316:U(0x77f8f4);
   DWORD bots=net?0:splitLaps316?splitBots316:U(0x77f8fc);
   DWORD level=net?baseEvent(224,NULL):U(raceBase+0x1f28)==5?4:splitLevel316;
   begin316(length39(track18),laps,bots,level);
   U(raceBase+0x9e00)=laps316!=0;
   if(!laps316){report("Invalid Drift grid");enabled=mode=id=0;select315(0);}
  }
  begin303(track18,!!U(raceBase+0x1e00));
  startSnow28(imported33()?track18:NULL);
  if(enabled&&mode==2){
   DWORD n=U(ctx+0xc28);
   float mph=n?*(float*)(((n+31)&~15u)+0x14c):130;
   // Keep the 0.86 overtake time budget independent of drivetrain tuning.
   static const float originalClockMph[24]={
#include "clock87.inc"
   };
   if(vehicle18>=100&&vehicle18<124&&(ready27&(1u<<(vehicle18-100))))mph=originalClockMph[vehicle18-100];
   if(picked315)begin315(length39(track18),U(raceBase+0x1f28)==5?4:difficulty39,mph);
   else clock39(track18,mph);
  }
  if(vehicle18>=100&&vehicle18<124){
   int i=vehicle18-100;
   char msg[100];
   if(engines88&&U(variants[i].car+0x180)==(DWORD)&active88[i]){
    snprintf(msg,sizeof msg,"X%02d engine audio bank=%lu pitch=%.3f",i,active88[i].bank,active88[i].pitch);report(msg);
   }
   snprintf(msg,sizeof msg,"X%02d profile=%s ref_mph=%.1f",i,(ready27&(1u<<i))?"FR3":"fallback FR2",*(float*)(variants[i].car+0x14c));
   report(msg);
  }
  U((raceBase+0x9520))=ctx&&U(ctx)==5&&humans==1&&!net&&(vehicle18==100||vehicle18==101);
  if(U((raceBase+0x9520)))open25();
  if(id)open12();
  U((raceBase+0x9038))=U((raceBase+0x9024))=enabled?(id==4?1:id):0;
  race20();U((raceBase+0x95f4))=0;U((raceBase+0x902c))=0;U((raceBase+0x9030))=0;
  char log[120];sprintf(log,"Mode %d selected %d net %d scan %d segments %d enabled %d humans %d scan2 %d",id,selection,net,turbo,segments,enabled,humans,turbo2);report(log);
 }
 if(action==9&&entity){
  BYTE *props=((BYTE**)entity)[1];if(!props)return r;
  BYTE *w=*(BYTE**)(props+0xc8);if(!w)return r;
  BYTE *body=*(BYTE**)w;if(!body)return r;
  DWORD j=*body,ctx=U(0x52c5d0);
  if(!ctx||j>=8||U(0x78e7c0+j*0x14c)!=(DWORD)body)return r;
  if(r==100&&j){
   fire987[j]=(Fire987){0};
   clear151(j);
   retiredActors100[j]=U(props+0xcc);
   U(raceBase+0x96e0)|=1u<<j;
   return 0;
  }
  if(pace.drive==w){
   pace.basePower=*(float*)(w+0xf4);
   pace.baseSpeed=speed397(body);
  }
  if(U(ctx)!=5){
   // Observe native races without running any expansion physics or input logic.
   if(U(ctx)==1||U(ctx)==3||U(ctx)==8)sample18(j,props,body,0,entity,&pace);
   return r;
  }
  Keys303 *input=step303(j,body,props);
  if(human302(j)){
   if(!(enabled&&mode==3))sampleHuman302(j,props,body,w,*(float*)0x52e810);
  }else if(net||humans==2||(enabled&&mode==3))sampleBot987(j,props,body,w,*(float*)0x52e810);
  if(snow28.on && j<2)stepSnow28(j,(float*)(props+0x14),(float*)(body+0x638),*(float*)0x52e810);
  int imported32=imported33();
#ifndef LABX
  if(authority986(imported32,j,U(props+0x114),net,room97.seat,room97.players,room97.total)){
   if(recover986(j,props,w,body))return r;
   if(rail998((const char*)U(raceBase+0x900c),(float*)(body+0x5e8),(float*)(body+0x638),*(float*)0x52e810)
      &&diagnostics82&&!(edgeLogged998&(1u<<j))){
    edgeLogged998|=1u<<j;
    char msg[100];snprintf(msg,sizeof msg,"The Railroad edge guard slot=%u segment=%u",(unsigned)j,(unsigned)(U(props+0x10)>>16));report(msg);
   }
  }
#endif
  bump30(j,U(0x78e7c0+j*0x14c+0xb4),(float*)(body+0x638),*(float*)0x52e810,imported32);

  if(imported32||drift315.active||mode==4)terrain32(j,*(BYTE**)(body+0x6d8),(float*)(body+0x638),*(float*)0x52e810);
  if(imported32&&*(BYTE**)(body+0x6d8))stabilize35(j,(float*)(body+0x638),(float*)(body+0x34),*(float*)0x52e810);
  if(imported32&&pac141.route&&*(BYTE**)(body+0x6d8)&&
     bot141(j,U(props+0x114),humans,net,room97.seat,room97.players,room97.total))
   brake141(U(props+0x10)>>16,(float*)(body+0x5e8),(float*)(body+0x638),
            *(float*)0x52e810,road32[j].ground);
  onGrid29(j,body,w,U(0x78e7c0+j*0x14c+0xb4),GetTickCount());
  if(enabled&&mode==4){
   track151(j,props);sample18(j,props,body,0,entity,&pace);
   step316(j,props,body,w);return r;
  }
  if(!enabled){track151(j,props);sample305(j,props,body,*(float*)0x52e810);sample18(j,props,body,0,entity,&pace);return r;}
  int key=0;
  if(playing303())key=input?input->turbo:0;
  else if(!j||(!net&&j<humans)){
   DWORD pid=0;GetWindowThreadProcessId(GetForegroundWindow(),&pid);
   if(pid==GetCurrentProcessId()){int scan=scan77(j);DWORD state=U(0x541070+4*scan);key=state==1||state==3;
    if(!key){UINT vk=MapVirtualKeyA((scan&127)|((scan&128)?0xe000:0),3);int other=scan77(1-j);
     if(vk&&(humans==1||net||vk!=MapVirtualKeyA((other&127)|((other&128)?0xe000:0),3))&&(GetAsyncKeyState(vk)&0x8000))key=1;}}
  }
  if(input&&!playing303())input->turbo=(BYTE)key;
  if(net)key=baseEvent(58,(void*)(j|(key<<8)));
  float pos41=(float)U(props+0x10)/(65536.f*segments);
  if(mode==2){
#ifndef LABX
   if(!j&&!finished&&!net&&humans==1&&U(props+0x114)==4&&U(0x52cf9c)&&U(0x785290)==(DWORD)entity)drive45(w,ctx,input);
#endif
   if(!drift315.active)grid41(j,w,props,body);
#ifndef LABX
   if(j==1&&started&&elapsed>=5&&!logged48&&U(0x52cf9c)&&U(U(0x52cf9c)+4)){
    DWORD scene=U(U(0x52cf9c)+4);
    char dbg[144];snprintf(dbg,sizeof dbg,"Traffic %d%% menu=%d engine=%lu expert=%d power=%.3f",TRAFFIC_PACE_PERCENT,difficulty39,U(scene+0x6c),U((raceBase+0x1f28))==5,*(float*)(w+0xf4));
    report(dbg);logged48=1;
   }
#endif
   float path=*(float*)(props+0x68);
   if(path>=0&&path<1)pos41=path;
  }
  if(drift315.active){
   if(!j){
    step315(*(float*)0x52e810,progress318(props),props[0x12e],(const float*)(body+0x638),nose318(props),
            *(BYTE**)(body+0x6d8)?road32[j].ground:0,w[0x11]==255,!!hits40);
    hits40=0;
   }
  }else tick(j,pos41,*(float*)0x52e810,(float*)(body+0x5e8),(float*)(body+0x638),key);
  if(mode==3&&(net||humans==2||soloGrid291)){
   // Each solo entrant records a separate line and triggers their own swap.
   Relay91 *runner=runner97(j);
   runner->owner=(DWORD)entity;runner->reverse=w[0x11]==255;
   runner->braking=!runner->reverse&&braking59(props,w);
   if(!runner->models[0])runner->models[0]=U(props+0xcc);
   float path=*(float*)(props+0x68);
   race97(j,props[0x12e],path>=0&&path<1?path:pos41,*(float*)0x52e810,(float*)(props+0x14),(float*)(body+0x638));
   DWORD lastLeg=runner->applied;
   handover303(input,runner);
   swap57(props,w,runner);
   if(!j&&(net||soloGrid291)&&lastLeg!=runner->applied)audit65(props);
#ifndef LABX
   if(!playing303()&&watch986(j,net,humans))camera65(props);
#endif
  }
  if(mode==3&&!soloGrid291&&j==1&&!net&&humans==1){

   float path=*(float*)(props+0x68);
   pace61(w);
   cpu91.owner=(DWORD)entity;
   cpu91.reverse=w[0x11]==255;
   cpu91.braking=!cpu91.reverse&&braking59(props,w);
   if(!cpu91.models[0])cpu91.models[0]=U(props+0xcc);
   run91(&cpu91,props[0x12e],path>=0&&path<1?path:pos41,*(float*)0x52e810,(float*)(props+0x14),(float*)(body+0x638));
   handover303(input,&cpu91);
   swap57(props,w,&cpu91);
  }
  if(mode==3&&!soloGrid291&&!net&&humans==1&&!j&&
     ((U(props+0x114)==4&&U(0x785290)==(DWORD)entity)||relay.owner==(DWORD)entity)){
   relay.owner=(DWORD)entity;
   relay.reverse=w[0x11]==255;
   relay.braking=!relay.reverse&&braking59(props,w);
   if(!relay.models[0])relay.models[0]=U(props+0xcc);
   if(!finished&&props[0x12e]>relayLaps22)report("Relay finish - retain current car");

   float path=*(float*)(props+0x68);
   run91(&relay,props[0x12e]>relayLaps22?relayLaps22+1:props[0x12e],path>=0&&path<1?path:pos41,*(float*)0x52e810,(float*)(props+0x14),(float*)(body+0x638));
   DWORD old65=relay.applied;
   handover303(input,&relay);
   swap57(props,w,&relay);
#ifndef LABX
   if(!playing303())camera65(props);
#endif
   if(old65!=relay.applied)audit65(props);
  }
  if(mode==3){
   if(human302(j))sampleHuman302(j,props,body,w,*(float*)0x52e810);
   playerTick988(j,props,w,*(float*)0x52e810);
   tickLiveExhaust299(j,w,*(float*)0x52e810);
  }
  if(mode==2&&!drift315.active&&started&&!finished)recycle39(j,w,props,body);
  track151(j,props);
  sample305(j,props,body,*(float*)0x52e810);
  sample18(j,props,body,key,entity,&pace);
  if(mode==2&&started&&!ended42){
   U((raceBase+0x902c))=1;
#ifndef LABX
   if(!playing303()&&!j&&finished&&U(0x52cf9c)&&U(0x785288)==1&&U(0x785290)&&U(U(0x785290)+4)==(DWORD)props){
    ended42=1;
    U(raceBase+0x95f4)=(drift315.active?drift315.win:score==goal39)?1:2;
    char summary95[144];
    if(drift315.active)snprintf(summary95,sizeof summary95,"Drift %s %d/%d %.2fs",drift315.win?"win":"loss",(int)drift315.pts,drift315.goal,elapsed);
    else snprintf(summary95,sizeof summary95,"Finish %s points=%d passes=%d/%d clean=%d bonus=+%ds penalties=%d lost=%ds total=%.2fs",
     score==goal39?"win":"loss",points95(),score,goal39,cleanTotal95,bonus19,penalty19/PENALTY_SECONDS95,penalty19,adjusted96());
    report(summary95);
    ((void (__cdecl *)(void))(raceBase+0x71ed0))();
   }
#endif
  }
 }
 return r;
}
#else
#include <assert.h>
#include "controls.h"
int main(void){
 assert(GetTempPathA(MAX_PATH,ini)>0);
 char tmp[MAX_PATH];assert(GetTempFileNameA(ini,"fr2",0,tmp));
 strcpy(ini,tmp);
 settings();assert(turbo==64);
 configure(51,0);configure(52,30);assert(turbo==30);
 configure(52,1);configure(52,14);assert(turbo==30);
 configure(54,3);assert(selection==1);
 turbo=0;selection=0;settings();assert(turbo==30&&selection==1);
 assert(DeleteFileA(tmp));
 puts("OK Turbo remap, cancellation, mode and persistence");
 float p[3]={0},v[3]={12,0,0};
 init(1,240);tick(0,.1,.02,p,v,0);tick(0,.11,.02,p,v,1);
 assert(v[0]>12&&cars[0].boosting&&bars38(0)==16);
 assert(meter38(0)[TOTAL38].text==NULL);
 for(int i=0;i<249;i++)tick(0,.11,.02,p,v,1);
 assert(fabs(cars[0].turboLeft-15)<.00001&&v[0]>69&&v[0]<92);
 float coast=v[0];double saved=cars[0].turboLeft;
 for(int i=0;i<500;i++)tick(0,.11,.02,p,v,0);
 assert(v[0]==coast&&!cars[0].boosting&&cars[0].turboLeft==saved&&!meter38(0)[METER38].text);
 for(int i=0;i<750;i++)tick(0,.11,.02,p,v,1);
 assert(!cars[0].boosting&&cars[0].turboLeft==0&&!bars38(0));
 tick(0,.11,.02,p,v,1);assert(!cars[0].boosting);
 for(int i=12;i<=100;i++)tick(0,(i%100)*.01f,.02,p,v,1);
 assert(cars[0].lap==1&&cars[0].boosting&&fabs(cars[0].turboLeft-19.98)<.00001);
 tick(0,.99,.02,p,v,0);tick(0,.01,.02,p,v,0);
 assert(cars[0].lap==1&&fabs(cars[0].turboLeft-19.98)<.00001);
 for(int i=2;i<=101;i++)tick(0,(i%100)*.01f,.02,p,v,0);
 assert(cars[0].lap==2&&cars[0].turboLeft==20&&!cars[0].boosting);
 for(int j=1;j<8;j++){
  float bot[3]={25,0,0};
  tick(j,.32,.02,p,bot,0);
  for(int n=0;n<100;n++){bot[0]=25*cosf(n*.03f);bot[2]=25*sinf(n*.03f);tick(j,.32,.02,p,bot,0);}
  assert(cars[j].turboLeft==20);
  for(int n=0;n<50;n++)tick(j,.32,.02,p,bot,0);
  assert(cars[j].boosting&&cars[j].turboLeft<20);
  bot[0]=0;bot[2]=24;tick(j,.32,.02,p,bot,0);assert(!cars[j].boosting);
 }
 puts("OK seven AI, bends, pause, depletion, held at lap refill, no reverse refill");
 humans=2;init(1,240);tick(0,.1,.02,p,v,0);tick(1,.1,.02,p,v,0);
 tick(1,.11,.02,p,v,1);assert(cars[1].boosting&&cars[0].turboLeft==20);
 net=2;init(1,240);tick(0,.1,.02,p,v,0);tick(3,.1,.02,p,v,0);
 tick(3,.11,.02,p,v,1);assert(cars[3].boosting&&cars[0].turboLeft==20);
 tick(3,.11,.02,p,v,0);assert(!cars[3].boosting);net=0;humans=1;
 init(2,240);tick(0,.1,.02,p,v,0);float other[3]={0,0,6};tick(1,.13,.02,other,v,0);
 tick(0,.11,.02,p,v,0);tick(0,.14,.02,p,v,0);assert(score==1);
 elapsed=90;tick(0,.15,.02,p,v,0);assert(finished);
 init(2,240);for(int k=0;k<10;k++)pass19(0);
 assert(clean19==10&&score==10&&end19==100&&bonus19==10&&notice19==5);
 contact19(encounter+1);contact19(encounter+1);assert(clean19==0&&end19==95&&penalty19==5);
 pass19(1);assert(clean19==0&&score==11);
 contact19(encounter+2);assert(penalty19==10&&end19==90);
 init(2,240);for(int k=0;k<19;k++)pass19(0);
 assert(!finished&&bonus19==15);
 pass19(0);pass19(0);assert(finished&&score==goal39&&bonus19==20);
 init(2,240);elapsed=86;hits40=2;cars[1].init=1;cars[1].pos=.13f;cars[0].pos=.13f;
 judge19(cars,10,.01f,.001f,v);assert(finished&&!score&&penalty19==5);
 init(2,240);for(int m=0;m<2;m++){
  cars[1].init=1;cars[1].pos=.13f;cars[1].xyz[2]=6;
  cars[0].pos=.12f;judge19(cars,10,.01f,.001f,v);
  cars[0].pos=.14f;judge19(cars,10,.01f,.001f,v);
  elapsed+=6;
 }
 assert(score==1);
 passed39[1]=0;cars[0].progress=1;cars[0].pos=.12f;judge19(cars,10,.01f,.001f,v);
 cars[0].pos=.14f;judge19(cars,10,.01f,.001f,v);assert(score==2);
 for(int hz=30;hz<=120;hz*=2){
  init(2,240);cars[1].init=1;cars[1].pos=.15f;cars[0].pos=.14f;
  clean19=4;
  judge19(cars,10,.01f,0,v);assert(!penalty19&&clean19==4);
  for(int n=0;n<=6*hz;n++){
   hits40=2;
   elapsed=(float)n/hz;judge19(cars,10,1.f/hz,0,v);assert(penalty19==5*(1+n/(3*hz)));
  }
  assert(penalty19==15&&clean19==0&&score==0);
  cars[1].xyz[2]=6;elapsed+=.1f;judge19(cars,10,.01f,0,v);
  cars[1].xyz[2]=0;hits40=2;elapsed+=.02f;judge19(cars,10,.02f,0,v);
  assert(penalty19==20);
  cars[1].xyz[2]=6;cars[0].pos=.16f;judge19(cars,10,.02f,.01f,v);
  assert(score==1&&passed39[1]&&!clean19);
  cars[1].xyz[2]=0;hits40=2;elapsed+=2;judge19(cars,10,.02f,0,v);
  assert(penalty19==20);
 }
 puts("OK 30/60/120 Hz held, new impact and post-pass immunity");
 puts("OK 20 passes, streak bonuses, penalty per car, expiry, no repeat");
 float m49[16]={1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1},v49[]={0,0,30};
 for(int hz=30;hz<=120;hz*=2){
  float dt=1.f/hz;
  for(int level=1;level<=4;level++){
   difficulty39=level;
   init(2,240);
   float bot[]={42,3,56};
   reference91(50,dt);
   for(int k=0;k<4*hz;k++)traffic47(2,hypotf(bot[0],bot[2]),dt,bot);
   assert(fabsf(hypotf(bot[0],bot[2])-40.f)<.01f&&bot[1]==3);
   assert(fabsf(ceiling91()-40.f)<.01f);
   float savedAvg=avg39;
   avg39=43.f;
   init(2,240);
   reference91(30,dt);
   assert(fabsf(spawn46(3)-24.f)<.01f);
   avg39=savedAvg;
   bot[0]=10;bot[2]=0;traffic47(2,10,dt,bot);assert(bot[0]==10);
   init(2,240);assert(!playerPace91);
   assert(ceiling91()==5.f);
   reference91(150.f/3.6f,dt);
   assert(fabsf(ceiling91()*3.6f-120.f)<.01f);
   for(int j=1;j<8;j++){
    float v[]={0,2,150.f/3.6f};
    for(int k=0;k<2*hz;k++)traffic47(j,v[2],dt,v);
    assert(fabsf(v[2]*3.6f-120.f)<.01f&&v[1]==2);
    assert(spawn46(j)<=ceiling91());
   }
   init(2,240);
  }
  init(3,240);
  for(int n=0;n<60*hz;n++){
   m49[14]=50.f*n/hz;v49[2]=50;
   run91(&cpu91,1,n/(60.f*hz),dt,m49,v49);
   run91(&relay,1,n/(60.f*hz),dt,m49,v49);
  }
  assert(!display49()&&!score&&!cpu91.active);
  for(int lap=2;lap<=3;lap++){
   Relay91 *fast=lap==2?&relay:&cpu91,*slow=lap==2?&cpu91:&relay;
   m49[12]=m49[14]=0;v49[2]=50;
   run91(fast,lap,0,dt,m49,v49);
   assert(relay.active&&cpu91.active&&display49());
   assert(cpu91.lead.m[14]-relay.lead.m[14]>6);
   int steps=0;
   while((fast->active||slow->active)&&steps<31*hz){
    m49[12]=fast->lead.m[12];m49[14]=fast->lead.m[14]-5;v49[2]=39;
    run91(fast,lap,.1f,dt,m49,v49);
    m49[12]=slow->lead.m[12];m49[14]=slow->lead.m[14]-125;v49[2]=39;
    run91(slow,lap,.1f,dt,m49,v49);
    if(++steps==hz){
     printf("lap %d %.3f %.3f q %.2f speed %.1f\n",lap,fast->left,slow->left,fast->quality,fast->speed);
     assert(fabsf(fast->left-20)<.1f&&fabsf(slow->left-29)<.05f);
     assert(fabsf(fast->speed*3.6f-120)<.1f);
    }
    if(steps==2*hz)assert(fast->active&&fast->completed==lap-2);
    if(steps==3*hz+2){
     assert(fabsf(fast->elapsed-30.f/10.f)<2.f*dt);
     assert(!fast->active&&!fast->lead.valid&&fast->completed==lap-1);
     assert(slow->active&&slow->lead.valid&&slow->completed==lap-2);
     assert((display49()!=NULL)==(slow==&relay));
    }
   }
   assert(abs(steps-30*hz)<=2&&score==lap-1&&cpu91.completed==lap-1);
   assert(!display49()&&!cpu91.lead.valid&&!relay.lead.valid);
  }
  run91(&relay,4,0,dt,m49,v49);assert(finished);
  init(3,240);assert(!cpu91.active&&!cpu91.applied&&!relay.active&&!count91);
 }
 assert(quality511(6,0,1,0)==1&&quality511(-1,0,1,0)==0&&quality511(6,0,-1,0)==0);
 for(int i=0;i<24;i++)assert(quality511(8+i,0,1,0)>quality511(9+i,0,1,0));
 for(int i=5;i<38;i++)assert(quality511(6,i*.1f,1,0)>quality511(6,(i+1)*.1f,1,0));
 puts("OK 306: relay 120 km/h, 10x, 30s, both orders at 30/60/120 Hz");
 puts("OK traffic 80%, paired relay both orders, 10x draft / 30s offset at 30/60/120 Hz");
 return 0;
}
#endif
