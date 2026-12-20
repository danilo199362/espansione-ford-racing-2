// The expansion resolves the visible model and LOD. Patch 25.2 owns LAN poses.
#include "lan25_api.h"
static DrawLan25 patchDraw;
typedef struct { DWORD actor,level,count; } Request151;
typedef struct { DWORD actor,car; int imported; } View151;
static View151 views151[8];
static unsigned lodDraws151,filteredDraws151;
static void reset151(void){
 if(diagnostics82&&(lodDraws151||filteredDraws151)){
  char line[120];
  snprintf(line,sizeof line,"Visual 2.8.9 imported detail draws=%u remote filtered draws=%u",lodDraws151,filteredDraws151);
  report(line);
 }
 lodDraws151=filteredDraws151=0;memset(views151,0,sizeof views151);
}
static void clear151(unsigned j){views151[j]=(View151){0};}
static void track151(unsigned j,BYTE *props){
 View151 *v=views151+j;
 DWORD actor=U(props+0xcc),car=U(props+0x134);
 if(!actor||!car){clear151(j);return;}
 if(actor!=v->actor||car!=v->car){
  clear151(j);v->actor=actor;v->car=car;
  v->imported=variantId((void*)car)>=0;
  DWORD shape=U(car+0x174);
  if(!v->imported&&shape){
   const char *name=(const char*)(shape+0x58);
   v->imported=name[0]=='X'&&name[1]>='0'&&name[1]<='2'&&name[2]>='0'&&
    name[2]<=(name[1]=='2'?'3':'9')&&!name[3];
  }
  // Additional paints can use a separate visual descriptor.
  for(unsigned k=0;k<used98;k++)if(car==(DWORD)skins98[k].visual.car)v->imported=1;
 }

}
static DWORD draw151(Request151 *q){
 if(!q||!q->actor||q->count!=5||q->level>=4)return 0;
 for(unsigned j=0;j<8;j++){
  View151 *v=views151+j;
  if(!v->actor)continue;
  DWORD live=v->actor;
  int imported=v->imported;
  if(enabled&&mode==3){
   Relay91 *r=runner97(j);
   if(r->applied&&r->applied<=2&&r->models[r->applied]){
    live=r->models[r->applied];
    imported=variantId((void*)legs97(j)[r->applied])>=0;
   }
  }
  if(live!=q->actor)continue;
  // Levels 0 and 1 retain the detailed FR3 shell. Never select the
  // flattened FR2 donor or revive the terminal invisible level.
  if(imported&&q->level>1){q->level=1;lodDraws151++;}
  if(!net||!patchDraw)return 0;
  DWORD pose=patchDraw(j,v->actor,live,q->level,q->count);
  if(pose)filteredDraws151++;
  return pose;
 }
 return 0;
}
