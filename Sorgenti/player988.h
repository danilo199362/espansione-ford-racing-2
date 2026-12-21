// Local human exhaust in Relay. Read the live car *after* swap57.
// Cars that have no matching exhaust bank never acquire one.
typedef struct {
 DWORD origin,draw,car,change;
 unsigned active,phase,logged;
} PlayerFire988;
static PlayerFire988 playerFire988[2];
static int local988(unsigned j){
 return j==0||(!net&&humans==2&&j==1);
}
static int hasFire988(const char *body){
 return body&&(!strncmp(body,"FORDGT",7)||!strncmp(body,"INDIGO",7)||
               !strncmp(body,"GT90",5)||!strncmp(body,"FR200",6));
}
// The local reserve and the original actor consume the same phase.
static void bind302(PlayerFire988 *p,unsigned j,DWORD origin,DWORD draw,DWORD car,DWORD change){
 if(p->draw!=draw||p->origin!=origin||p->car!=car||p->change!=change)
  *p=(PlayerFire988){.origin=origin,.draw=draw,.car=car,.change=change};
 Fire987 *f=fire987+j;
 p->phase=f->human&&f->car==car&&f->actor==origin&&f->lift.change==change?f->lift.phase:0;
 p->active=p->phase!=0;
}
static void playerTick988(unsigned j,BYTE *props,BYTE *drive,float dt){
 if(!local988(j))return;
 Relay91 *r=runner97(j);
 PlayerFire988 *p=playerFire988+j;
 DWORD origin=U(props+0xcc),slot=0x78e7c0+j*0x14c;
 DWORD car=U(props+0x134),motor=U(slot+0xc4);
 if(!started||finished||!car||!motor||!origin||r->applied>2||
    U(props+0xc8)!=(DWORD)drive||!U(drive)||U(drive)!=U(slot)||U(slot+0xb0)!=car||
    origin!=r->models[0]||!r->models[r->applied]||!U(car+0x174)||
    !hasFire988((char*)U(car+0x174)+0x58)){
  *p=(PlayerFire988){0};return;
 }
 bind302(p,j,origin,r->models[r->applied],car,r->appliedChange985);
}
// Match both the caller and the actual model being submitted. No ghost,
// AI or remote seat may receive the local player's burst.
static void playerDraw988(DWORD origin,DWORD draw){
 if(!draw||finished||!started)return;
 for(unsigned j=0;j<2;j++){
  PlayerFire988 *p=playerFire988+j;
  if(!local988(j)||!p->draw||p->origin!=origin||p->draw!=draw)continue;
  Relay91 *r=runner97(j);
  DWORD owner=r->owner,props=owner?U(owner+4):0;
  if(!props||U(props+0xcc)!=origin||U(props+0x134)!=p->car||
     p->change!=r->appliedChange985||r->applied>2||r->models[r->applied]!=draw)return;
  DWORD counts=props+0x1b0,arrays=props+0x1d4;
  if(r->applied){
   DWORD n=U(0x794108);
   if(n>128)return;
   DWORD holder=0;
   for(unsigned i=0;i<n;i++){
    DWORD slot=0x78ff60+i*0x164;
    if(U(slot)!=draw||!U(slot+12))continue;
    DWORD g=U(U(slot+12)+4);
    if(g&&U(g+0xac)==draw&&U(g+0x120)==0x524c5900u+2*j+r->applied-1){
     holder=g;break;
    }
   }
   if(!holder)return;
   counts=holder+0x15404;arrays=holder+0x1541c;
  }
  { // Also clear stale native frames on every dark pass.
   parts987((BYTE*)counts,arrays,p->phase,p->phase);
   if(diagnostics82&&!p->logged&&p->phase){
    char msg[128];
    snprintf(msg,sizeof msg,"Relay local exhaust slot=%u change=%lu %.12s frame=%u nodes=%u/%u",
      j,p->change,(char*)U(p->car+0x174)+0x58,p->phase,
      *(BYTE*)(counts+p->phase-1),*(BYTE*)(counts+p->phase+3));
    report(msg);p->logged=1;
   }
  }
  return;
 }
}
