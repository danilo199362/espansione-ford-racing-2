
// Additional descriptors are traversed only by the two asset loaders.
static struct __attribute__((aligned(16))) Load57 { DWORD node[4],car,pad[3]; } load57[16];
static DWORD legs57[3],other91[3],head57;
static DWORD next57(void){
 static DWORD state;
 if(!state)state=GetTickCount()|1;
 state^=state<<13;state^=state>>17;state^=state<<5;return state;
}
static DWORD choose57(DWORD *pool,int count,DWORD previous,DWORD rival,DWORD first){
 DWORD best[59];int n=0,priority=-1;
 for(int i=0;i<count;i++){
  DWORD d=pool[i];
  if(!d||d==previous)continue;
  int rank=2*(d!=first)+(d!=rival);
  if(rank>priority){priority=rank;n=0;}
  if(rank==priority)best[n++]=d;
 }
 return n?best[next57()%n]:0;
}
static DWORD moreLegs97[6][3];
static DWORD *legs97(int j){return j==0?legs57:j==1?other91:moreLegs97[j-2];}
static int driver97(DWORD props){
 DWORD w=U(props+0xc8),body=w?U(w):0;
 if(body&&*(BYTE*)body<8)return *(BYTE*)body;
 return U(props+0x114)==4?0:1;
}
// Use the canonical seat rather than local display order. Limit models in
// memory to three extra meshes even when there are sixteen reserve actors.
static DWORD prepareRoom97(DWORD head,Room97 *room){
 DWORD seen=0,total=0,group=0,db=U(0x52f8b8),pool[59],n=0;
 memset(moreLegs97,0,sizeof moreLegs97);
 for(DWORD q=head;q;q=U(q+12)){
  DWORD d=(q+31)&~15u,car=U(d),j=U(d+16);
  if(!car||j>=8||(seen&(1u<<j)))return head;
  int i=variantId((void*)car);
  DWORD g=i>=0&&!specs[i].category?6:U(car+0x140);
  if(!g||g>6||(total&&group!=g))return head;
  group=g;seen|=1u<<j;total++;legs97(j)[0]=car;
 }
 if(total<2||seen!=(1u<<total)-1||(room->total&&total!=room->total)||!db||U(db+4)!=35)return head;
 DWORD q=U(db+8);
 for(int i=0;i<35&&q;i++,q=U(q+12)){
  DWORD d=(q+31)&~15u;
  if(U(d+0x140)==group&&U(d+0x174)&&U(d+0x180)&&U(d+0x188)&&U(d+0x17c)&&U(d+0x18c))pool[n++]=d;
 }
 for(int i=0;i<24;i++)if(specs[i].category==(group==6?0:group)&&(ready27&(1u<<i))&&
   (!room->total||local97.node[i]))pool[n++]=(DWORD)variants[i].car;
 if(n<2)return head;
 DWORD state=room->seed?room->seed:next57();
 for(DWORD k=0;k<n;k++){
  state=state*1664525u+1013904223u;
  DWORD pick=k+(state>>8)%(n-k),a=pool[k];pool[k]=pool[pick];pool[pick]=a;
 }
 if(n>3)n=3;
 for(DWORD j=0;j<total;j++){
  DWORD *leg=legs97(j),seat=seat97(j,room->seat);
  for(unsigned b=1;b<=2;b++){
   DWORD pick=(seat+b)%n;
   for(unsigned k=0;k<n;k++){
    DWORD candidate=pool[(pick+k)%n];
    if(candidate!=leg[b-1]&&(n<3||candidate!=leg[0])){leg[b]=candidate;break;}
   }
   if(!leg[b])return head;
   unsigned index=2*j+b-1;load57[index].car=leg[b];
   load57[index].node[3]=(index+1==2*total)?head:(DWORD)&load57[index+1];
  }
 }
 head57=head;
 char log[100];snprintf(log,sizeof log,"Relay grid %lu entrants, %lu reserves, local seat %lu",total,2*total,room->seat);
 report(log);return (DWORD)load57;
}
static DWORD prepare57(DWORD head){
 head57=0;memset(other91,0,sizeof other91);memset(legs57,0,sizeof legs57);
 DWORD ctx=U(0x52c5d0);
 if(U(raceBase+0x1030)||(ctx&&(U(ctx+0xb80)==3||U(ctx+0x58)==2))){
  Room97 room={0};
  if(U(raceBase+0x1030)&&!baseEvent(196,&room))return head;
  return prepareRoom97(head,&room);
 }
 DWORD first=0,bot=0,q=head;
 for(int i=0;q&&i<2;i++,q=U(q+12)){
  DWORD d=(q+31)&~15u;
  if(U(d+4)==4)first=U(d);else bot=U(d);
 }
 if(q||!first||!bot){report("Relay invalid roster");return head;}
 int id=variantId((void*)first);
 int group=(id==0||id==1)?0:U(first+0x140);
 DWORD db=U(0x52f8b8),pool[59];int count=0;
 if(!db||U(db+4)!=35||group>5||group<0)return head;
 q=U(db+8);
 for(int i=0;i<35&&q;i++,q=U(q+12)){
  DWORD d=(q+31)&~15u;
  if(group&&U(d+0x140)==group&&U(d+0x174)&&U(d+0x180)&&U(d+0x188)&&U(d+0x17c)&&U(d+0x18c))pool[count++]=d;
 }
 for(int i=0;i<24;i++)if(specs[i].category==group&&(ready27&(1u<<i)))pool[count++]=(DWORD)variants[i].car;
 legs57[0]=first;other91[0]=bot;
 for(int i=1;i<=2;i++){
  DWORD car=choose57(pool,count,legs57[i-1],bot,first);
  DWORD rival=choose57(pool,count,other91[i-1],car,bot);
  // Two-model classes can require the same body, but always use distinct actors.
  if(!car||!rival){memset(legs57,0,sizeof legs57);memset(other91,0,sizeof other91);return head;}
  legs57[i]=car;other91[i]=rival;
  load57[i-1].car=car;load57[i+1].car=rival;
 }
 for(int i=0;i<4;i++)load57[i].node[3]=i==3?head:(DWORD)&load57[i+1];
 head57=head;
 char msg[168];snprintf(msg,sizeof msg,"Relay class %d pool %d: %.19s -> %.19s -> %.19s CPU %.19s -> %.19s -> %.19s",group,count,
 (char*)U(first+0x174)+0x58,(char*)U(legs57[1]+0x174)+0x58,(char*)U(legs57[2]+0x174)+0x58,
 (char*)U(bot+0x174)+0x58,(char*)U(other91[1]+0x174)+0x58,(char*)U(other91[2]+0x174)+0x58);
 report(msg);return (DWORD)load57;
}
static DWORD body57(DWORD props,int leg){
 DWORD car=legs97(driver97(props))[leg];
 return car?U(car+0x174):0;
}

// Retain the original speedometer and all the dimensions of the native HUD.
// Replace only the RPM texture and its scale, leaving the database read-only.
static DWORD overlay58[0xc8/4];
static int dial58(float rpm){
 if(!(rpm>=3000&&rpm<=16000))return 0;
 return rpm<=5000?6:rpm<=6000?7:rpm<=7000?8:rpm<=9000?10:rpm<=12000?14:16;
}
static void gauge58(float rpm){
 DWORD hud=U(0x799a3c);
 int scale=dial58(rpm);
 if(!hud||!scale)return;
 for(int view=0;view<2;view++){
  DWORD texture=0x7998e0+20*view,off=0x90+4*view;
  if(!U(texture)||*(float*)(hud+off)==scale*1000.f)continue;
  char path[64];snprintf(path,sizeof path,"graphics\\speedo\\_rv%s%d.psd",view?"out":"in",scale);
  DWORD fresh[5]={0};
#ifndef LABX
  ((void (__cdecl *)(char*,DWORD*))(raceBase+0x73c50))(path,fresh);
#else
  fresh[0]=scale;
#endif
  if(!fresh[0]){report("Relay RPM texture unavailable");continue;}
  if(hud!=(DWORD)overlay58){
   memcpy(overlay58,(void*)hud,sizeof overlay58);
   U(0x799a3c)=hud=(DWORD)overlay58;
  }
  DWORD old=U(texture);
  memcpy((void*)texture,fresh,sizeof fresh);
  *(float*)(hud+off)=scale*1000.f;
#ifndef LABX
  ((void (__cdecl *)(DWORD))(raceBase+0x73c70))(old);
#endif
  report(path);
 }
}
static DWORD bodyField57(DWORD body,int offset){
 for(int i=0;body&&i<32;i++,body=U(body+0x14))
  if(U(body+offset))return U(body+offset);
 return 0;
}

typedef struct {char name[20]; float xyz[4][3];} Hub60;
static const Hub60 hubs60[]={
#include "hubs60.h"
};
static const Hub60 *find60(const char *name){
 for(int i=0;i<sizeof hubs60/sizeof *hubs60;i++)
  if(!_strnicmp(name,hubs60[i].name,20))return hubs60+i;
 return NULL;
}
#ifndef LABX
// FR2 4c1ad5. Only refresh mass, centre and inertia, without resetting inputs.
__attribute__((naked,noinline)) static void mass60(DWORD rigid,DWORD parts){
 __asm__("pushal\n\tmovl 36(%esp),%eax\n\tmovl 40(%esp),%edx\n\tmovl 8(%eax),%ebx\n\tmovl $0x4b97d0,%ecx\n\tcall *%ecx\n\tpopal\n\tret");
}
#endif
static int align60(DWORD cp,const Hub60 *old,const Hub60 *fresh,DWORD traction){
 if(!cp||!old||!fresh||traction<1||traction>3)return 0;
 int indices[4],seen=0;
 for(int k=0;k<4;k++){
  DWORD wheel=U(cp+0x104*k+0x100);
  if(!wheel)return 0;
  float *hub=(float*)(wheel+0x44);
  int idx=(hub[2]<0?2:0)+(hub[0]>0);
  if((seen&(1<<idx))||!(fabsf(hub[0]-old->xyz[idx][0])<.15f&&fabsf(hub[2]-old->xyz[idx][2])<.15f))return 0;
  indices[k]=idx;seen|=1<<idx;
 }
 for(int k=0;k<4;k++){
  DWORD contact=cp+k*0x104,wheel=U(contact+0x100);
  int idx=indices[k];
  *(BYTE*)wheel=!!(traction&(idx<2?1:2));
  // Preserve suspension travel and the native vertical offset across all five samples.
  for(int axis=0;axis<3;axis++){
   float delta=fresh->xyz[idx][axis]-old->xyz[idx][axis];
   *(float*)(wheel+0x44+4*axis)+=delta;
   for(int t=0;t<5;t++)*(float*)(contact+12+16*t+4*axis)+=delta;
  }
 }
 return 1;
}
static void swap57(BYTE *props,BYTE *w,Relay91 *r){
 int bot=slot97(r),leg=r->completed;
 if(leg<1||leg>2||r->applied==leg||!r->models[leg])return;
 DWORD car=legs97(bot)[leg];
 if(!car)return;
 DWORD gear=U(car+0x17c),motor=U(car+0x188),drive=U(car+0x18c);
 if(!gear||!motor||!drive||!U(car+0x180)||*(BYTE*)(gear+0x14)<3)return;
 // Same component ordering as 4b7390. Preserve controller, transform and velocity.
 DWORD slot=0x78e7c0+bot*0x14c;
 DWORD previous=U(slot+0xc0);
 U(props+0x134)=U(slot+0xb0)=car;
 U(slot+0xb4)=gear;U(slot+0xb8)=U(car+0x184);U(slot+0xbc)=U(car+0x178);
 U(slot+0xc0)=U(car+0x174);U(slot+0xc4)=motor;U(slot+0xc8)=drive;
 for(int k=0;k<4;k++)U(slot+0xcc+4*k)=U(car+(k<2?0x198:0x19c));
 DWORD body=U(car+0x174);
 DWORD front=bodyField57(body,0x1c),rear=bodyField57(body,0x24);
 if(front&&rear){U(slot+0xdc)=front;U(slot+0xe0)=rear;}

 DWORD rigid=U(w);
 if(rigid&&rigid==U(slot)&&*(BYTE*)rigid==bot&&U(rigid+8)&&previous&&front&&rear){
  int aligned=align60(U(rigid+0x6d8),find60((char*)previous+0x58),find60((char*)body+0x58),U(drive+0x28));
#ifndef LABX
  mass60(rigid,front);
#endif
  report(aligned?"Relay hubs aligned, inertia updated":"Relay hubs unmatched, inertia updated");
 }
 if(!bot)U((raceBase+0x95fc))=motor;
 int maxGear=*(BYTE*)(gear+0x14)-2;
 if((signed char)w[0x11]>maxGear)w[0x11]=maxGear;
 U(w+0x98)=U(drive+0x14);
 if(!bot)gauge58(*(float*)(motor+0x2c));
 r->brakeParts=0;r->applied=leg;r->soundPending=!bot;
 r->lead.valid=r->active;
 char msg[120];snprintf(msg,sizeof msg,"Relay %s applied leg %d %.19s motor %.12s gears %d",bot?"CPU":"player",leg+1,(char*)U(car+0x174)+0x58,(char*)motor,maxGear);report(msg);
}

// Camera groups used by the native view selector (4a5bdf).
enum {CHASE65=30003,BONNET65=30014};
static DWORD request65(DWORD group,int key,DWORD now){
 int edge=key&&!relay.held65&&relay.ready65;
 relay.held65=key;
 if(group!=CHASE65&&group!=BONNET65){
  relay.ready65=relay.pending65=relay.camera65=0;return 0;
 }
 if(group!=relay.camera65){
  relay.changed65=now;relay.camera65=group;relay.pending65=0;
 }
 if(edge&&now-relay.changed65>150){
  relay.pending65=group;relay.deadline65=now+150;
 }
 relay.ready65=1;
 if(!relay.pending65||(LONG)(now-relay.deadline65)<0)return 0;
 relay.pending65=0;
 return group==CHASE65?BONNET65:CHASE65;
}
#ifndef LABX
// Race director, active camera and loaded group list (4a2e90, 4a5660, 4a5670).
// Only inspect the live single-player director. Never retain nodes between frames.
__attribute__((naked,noinline)) static DWORD director65(DWORD scene,DWORD target){
 __asm__("pushal\n\tmovl 36(%esp),%eax\n\timull $92,(%eax),%ebx\n\tmovl $4,%edx\n\t"
 "call *0x781560(%ebx)\n\ttestl %eax,%eax\n\tjz 2f\n\tmovl %eax,%esi\n\t"
 "cmpl $0,40(%esp)\n\tje 1f\n\t"
 "imull $92,(%eax),%ecx\n\tmovl $7,%edx\n\tcall *0x78156c(%ecx)\n\t"
 "movl $128,%edi\n\t"
 "3: testl %eax,%eax\n\tjz 2f\n\tmovl 4(%eax),%ecx\n\ttestl %ecx,%ecx\n\tjz 4f\n\t"
 "movl 40(%esp),%ebx\n\tcmpl %ebx,0xa8(%ecx)\n\tjne 4f\n\t"
 "cmpl $1,0xb4(%ecx)\n\tje 5f\n\t"
 "4: imull $92,(%eax),%ecx\n\tmovl $7,%edx\n\tcall *0x78225c(%ecx)\n\t"
 "decl %edi\n\tjnz 3b\n\txorl %eax,%eax\n\tjmp 2f\n\t"
 "5: movl %eax,%edx\n\tmovl %esi,%eax\n\tpushl $1\n\tmovl $1,%ecx\n\tmovl %ecx,%ebx\n\t"
 "movl $0x4a5a90,%edi\n\tcall *%edi\n\t"
 "1: movl %esi,%eax\n\tmovl $0x4a5690,%ecx\n\tcall *%ecx\n\t"
 "2: movl %eax,28(%esp)\n\tpopal\n\tret");
}
static DWORD group65(DWORD scene,DWORD target){
 DWORD node=director65(scene,target);
 return node&&U(node+4)?U(U(node+4)+0xa8):0;
}
static void camera65(BYTE *props){
 DWORD scene=U(0x52cf9c),pid=0;
 if(!scene||!U(scene+4)||finished||!started||U(props+0x114)!=4||
    (U(U(scene+4)+0x54)&1)){request65(0,0,0);return;}
 GetWindowThreadProcessId(GetForegroundWindow(),&pid);
 DWORD now=GetTickCount();
 int key=(GetAsyncKeyState(VK_RETURN)&0x8000)!=0;
 if(pid!=GetCurrentProcessId()||(relay.last65&&now-relay.last65>350))request65(0,0,0);
 relay.last65=now;
 if(pid!=GetCurrentProcessId())return;
 DWORD group=group65(scene,0),prev=relay.camera65;
 int edge=key&&!relay.held65;
 DWORD target=request65(group,key,now);
 if(!relay.applied)relay.pending65=target=0;
 if(target){
   group=group65(scene,target);
   if(!group)report("Relay camera: requested group unavailable");
   else if(group==target)relay.changed65=now;
 }
 if(edge||(prev!=group&&relay.camera65)||target){
  char msg[100];snprintf(msg,sizeof msg,"Relay leg=%lu Enter=%d camera=%lu request=%lu result=%lu",relay.applied+1,edge,relay.camera65,target,group);report(msg);
 }
}
#endif
static unsigned mismatch65(BYTE *props,DWORD car){
 DWORD slot=0x78e7c0;
 unsigned bad=U(props+0x134)!=car||U(slot+0xb0)!=car;
 static const unsigned offsets[]={0x17c,0x184,0x178,0x174,0x188,0x18c,0x198,0x198,0x19c,0x19c};
 for(int i=0;i<10;i++)if(U(slot+0xb4+4*i)!=U(car+offsets[i]))bad|=2u<<i;
 if(relay.applied&&U((raceBase+0x95fc))!=U(car+0x188))bad|=0x800;
 return bad;
}
static void audit65(BYTE *props){
 DWORD car=legs57[relay.applied];
 if(!car)return;
 char msg[175];
 snprintf(msg,sizeof msg,"Relay audit leg=%lu mismatch=%03x motor=%.14s gear=%08lx drive=%08lx tyres=%08lx/%08lx camera=%lu",
 relay.applied+1,mismatch65(props,car),U(0x78e884)?(char*)U(0x78e884):"-",U(0x78e874),U(0x78e888),U(0x78e88c),U(0x78e894),relay.camera65);
 report(msg);
}
