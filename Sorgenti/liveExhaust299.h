// The fourth handover is the second use of reserve 2. Bind to the
// active player actor, not the original car or the reserve's first
// registration. These are per-seat, race-local rendering references.
typedef struct {
 const char *shape;
 float limit;
 unsigned firstPart,endPart; // half-open range, 0..3 left, 4..7 right
} ExhaustModel299;
static const ExhaustModel299 exhaustModels299[]={
 {"INDIGO",14000.f,0,8},{"FORDGT",9000.f,0,8},{"X17",7000.f,4,8},
 {"GT90",12000.f,0,8},{"FR200",7000.f,0,4},
 {"X22",7000.f,0,8} // 2004 Mustang GT-R, four frames on each side
};
static const ExhaustModel299 *exhaustModel299(DWORD car){
 DWORD body=car?U(car+0x174):0;
 if(!body)return NULL;
 const char *shape=(const char*)body+0x58;
 for(unsigned k=0;k<sizeof exhaustModels299/sizeof exhaustModels299[0];k++){
  if(!strncmp(shape,exhaustModels299[k].shape,8))return &exhaustModels299[k];
 }
 return NULL;
}
typedef struct {
 PlayerFire988 pulse;
 const ExhaustModel299 *spec;
 DWORD mesh;
 BYTE count[8];
 DWORD arrays[8],part[8][2];
 int bound;
} LiveExhaust299;
static LiveExhaust299 liveExhaust299[8];
static void resetLiveExhaust299(void){memset(liveExhaust299,0,sizeof liveExhaust299);}

static void sampleHuman302(unsigned j,BYTE *props,BYTE *body,BYTE *drive,float dt){
 Fire987 *f=fire987+j;
 DWORD car=U(props+0x134),actor=U(props+0xcc),motor=U(0x78e7c0+j*0x14c+0xc4);
 if(!f->human||f->actor!=actor||f->props!=(DWORD)props||f->car!=car||f->body!=(DWORD)body)
  *f=(Fire987){.human=1,.actor=actor,.props=(DWORD)props,.car=car,.body=(DWORD)body};
 int relayMode=enabled&&mode==3;
 unsigned change=relayMode?runner97(j)->appliedChange985:0;
 if(!car||!motor||(relayMode&&(!started||finished))){
  f->lift=(Lift302){0};return;
 }
 if(net&&j){
  receive304(&f->lift,change,remote304[j],dt);
  return;
 }
 const ExhaustModel299 *spec=change?exhaustModel299(car):NULL;
 float limit=spec?spec->limit:*(float*)(motor+0x2c);
 const float *velocity=(float*)(body+0x638);
 float speed=sqrtf(velocity[0]*velocity[0]+velocity[1]*velocity[1]+velocity[2]*velocity[2]);
 // The automatic clutch can cut power with the driver's pedal still down.
 float gas=*(float*)(drive+0x30);
 if((drive[4]&8)&&*(float*)(drive+0x14)>=.5f)gas=fmaxf(gas,.5f);
 advance304(&f->lift,change,drive[0x11],speed,*(float*)(drive+0x70),limit,gas,dt);
}

static void tickLiveExhaust299(unsigned j,BYTE *drive,float dt){
 if(!human302(j))return;
 LiveExhaust299 *i=liveExhaust299+j;
 Relay91 *r=runner97(j);
 DWORD leg=r->applied,slot=0x78e7c0+0x14c*j;
 DWORD car=leg&&leg<=2?legs97(j)[leg]:0;
 DWORD motor=U(slot+0xc4);
 const ExhaustModel299 *spec;
 if(!started||finished||!car||!motor||!r->models[leg]||!r->models[0]||
    !U(drive)||U(drive)!=U(slot)||U(car+0x188)!=motor||
    !(spec=exhaustModel299(car))){
  if(i->pulse.draw)*i=(LiveExhaust299){0};
  return;
 }
 if(i->spec!=spec||i->pulse.draw!=r->models[leg]||i->pulse.change!=r->appliedChange985||
    i->pulse.car!=car||i->pulse.origin!=r->models[0])*i=(LiveExhaust299){0};
 // Stock ENGDATA and calibrated X17/X22 motors. Keep the 75% rule
 // tied to the current engine, independent of dashboard scale.
 i->spec=spec;
 bind302(&i->pulse,j,r->models[0],r->models[leg],car,r->appliedChange985);
}

static int bindLiveExhaust299(LiveExhaust299 *i,unsigned j,DWORD draw){
 // The captured visual belongs to this absolute exchange, not just
 // its odd/even slot. Ignore incomplete or unrelated snapshots.
 unsigned change=i->pulse.change,first=i->spec->firstPart;
 Visual296 *v=change&&change<=8?&visual296[j][change]:NULL;
 if(v&&v->actor==draw&&rotation296.last>=change){
  unsigned k=first;
  for(;k<i->spec->endPart;k++){
   DWORD list=U(v->lights+0x1c+k*4);
   if(v->lights[4+k]!=2||!list||!U(list)||!U(list+4))break;
   i->part[k][0]=U(list);i->part[k][1]=U(list+4);
  }
  if(k==i->spec->endPart)return 1;
 }
#if !defined(LABX) && !defined(LAB)
 // Use FR2's own named-part lookup as in 49b4a0. Query the actor
 // directly for each detail level, without allocating or editing a mesh.
 DWORD mesh=U(draw+4);
 if(!mesh||mesh==0xffffffffu)return 0;
 DWORD model=lookup293(0x435a00,mesh,(DWORD)i->spec->shape);
 if(model==0xffffffffu||((model^mesh)&0xffffff))return 0;
 DWORD saved=U(0x6768dc);
 int ok=1;
 for(unsigned k=first;k<i->spec->endPart&&ok;k++){
  char key[24];
  snprintf(key,sizeof key,"%s_EXHAUST_%u",k<4?"LEFT":"RIGHT",1+(k&3));
  DWORD id=lookup293(0x435ac0,mesh,(DWORD)key);
  if(id==0xffffffffu){ok=0;break;}
  for(unsigned lod=0;lod<2;lod++){
   DWORD query[8]={draw,0,lod,id};
   if(lookup293(0x434ed0,(DWORD)query,0)!=1||!query[1]){ok=0;break;}
   i->part[k][lod]=query[1];
  }
 }
 U(0x6768dc)=saved;
 return ok?2:0;
#else
 return 0;
#endif
}
static int drawLiveExhaust299(DWORD draw){
 if(!draw||!started||finished)return 0;
 for(unsigned j=0;j<8;j++){
  LiveExhaust299 *i=liveExhaust299+j;
  PlayerFire988 *p=&i->pulse;
  if(!human302(j)||p->draw!=draw)continue;
  Relay91 *r=runner97(j);
  if(!r->applied||r->applied>2||r->models[r->applied]!=draw||
     r->models[0]!=p->origin||r->appliedChange985!=p->change||
     legs97(j)[r->applied]!=p->car)continue;
  if(!i->bound||(i->bound<0&&p->phase==1)||i->mesh!=U(draw+4)){
   i->mesh=U(draw+4);
   i->bound=bindLiveExhaust299(i,j,draw);
   if(!i->bound)i->bound=-1;
   for(unsigned k=i->spec->firstPart;k<i->spec->endPart;k++){i->count[k]=2;i->arrays[k]=(DWORD)i->part[k];}
  }
  if(!p->logged&&diagnostics82&&p->phase){
   char msg[128];
   snprintf(msg,sizeof msg,"Relay %.8s human slot=%u exchange=%lu exhaust source=%d frame=%u",
            i->spec->shape,j,p->change,i->bound,p->phase);
   report(msg);p->logged=1;
  }
  if(i->bound<0)return 0; // keep the existing reserve animation
  parts987(i->count,(DWORD)i->arrays,p->phase,p->phase);
  return p->active;
 }
 return 0;
}
