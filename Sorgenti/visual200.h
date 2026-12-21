// The expansion resolves the visible model and LOD. Patch 25.2 owns LAN poses.
#include "lan25_api.h"
#include "ride305.h"
static DrawLan25 patchDraw;
typedef struct { DWORD actor,level,count; } Request151;
typedef struct { DWORD actor,car; int imported; } View151;
static View151 views151[8];
static unsigned lodDraws151,filteredDraws151;
static void reset151(void){
 if(diagnostics82&&(lodDraws151||filteredDraws151)){
  char line[120];
  snprintf(line,sizeof line,"Visual 3.0.8 imported detail draws=%u remote filtered draws=%u",lodDraws151,filteredDraws151);
  report(line);
 }
 lodDraws151=filteredDraws151=0;memset(views151,0,sizeof views151);memset(rides305,0,sizeof rides305);
}
static void clear151(unsigned j){views151[j]=(View151){0};rides305[j]=(Ride305){0};}
static void track151(unsigned j,BYTE *props){
 View151 *v=views151+j;
 DWORD actor=U(props+0xcc),car=U(props+0x134);
 if(!actor||!car){clear151(j);return;}
 if(actor!=v->actor||car!=v->car){
  clear151(j);v->actor=actor;v->car=car;
  v->imported=model305(car)>=0;

 }

}
static DWORD draw151(Request151 *q){
 if(!q||!q->actor||q->count!=5||q->level>=4)return 0;
 // Only people need a second check. Keep AI on the original draw path.
 drawPass302(q->actor,q->actor,0);
 // Reapply at model submission after any native per-view visibility reset.
 if(enabled&&mode==3&&drawLiveExhaust299(q->actor)&&q->level>1)q->level=1;
 for(unsigned j=0;j<8;j++){
  View151 *v=views151+j;
  if(!v->actor)continue;
  DWORD live=v->actor,car=v->car;
  int imported=v->imported;
  if(enabled&&mode==3){
   Relay91 *r=runner97(j);
   if(r->applied&&r->applied<=2&&r->models[r->applied]){
    live=r->models[r->applied];
    car=legs97(j)[r->applied];
    imported=model305(car)>=0;
   }
  }
  if(live!=q->actor)continue;
  if(!imported&&!net&&humans!=2&&!(mode==3&&soloGrid291))return 0;
  if(fire987[j].human&&fire987[j].actor==v->actor&&fire987[j].lift.phase&&q->level>1)
   q->level=1;
  // Levels 0 and 1 retain the detailed FR3 shell. Never select the
  // flattened FR2 donor or revive the terminal invisible level.
  // These FR2 cars only contain exhaust frames at levels 0 and 1.
  if(enabled&&mode==3&&local988(j)&&playerFire988[j].draw==live&&
     playerFire988[j].active&&q->level>1)q->level=1;
  if(imported&&q->level>1){q->level=1;lodDraws151++;}
  if(imported&&rides305[j].visible==live)rides305[j].level=q->level;
  DWORD pose=net&&patchDraw?patchDraw(j,v->actor,live,q->level,q->count):0;
  if(pose)filteredDraws151++;
  return imported?display305(j,car,v->actor,live,pose):pose;
 }
 return 0;
}

