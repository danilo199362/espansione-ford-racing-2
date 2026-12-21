typedef struct {
 DWORD change,shown,sampled,want,deadline,prior;
 int retried;
} Camera988;
static Camera988 camera988;
// Bind only after a local Relay swap. Use the same FR2 camera donor as
// the imported model, or the native car's own CAMERAS.DAT entry.
typedef struct {const char *name;DWORD chase,bonnet;} ViewPair996;
// CARDATA order. Each shape has one chase camera and shares one of the
// three forward groups. Resolve Xnn from the live garage donor table.
static const ViewPair996 cameras996[]={
 {"49COUPE",70110,71002},
 {"49MOVIE",70111,71002},
 {"G_TORINO",70119,71002},
 {"MACH1A",70120,71002},
 {"MACH1S",70121,71002},
 {"MUST68",70131,71002},
 {"MUST68B",70131,71002},
 {"TBIRD",70124,71002},
 {"COBRA",70109,71002},
 {"CROWNV",70113,71002},
 {"FOCUSSVT",70115,71002},
 {"FORTYNIN",70117,71002},
 {"LIGHTNIN",70107,71001},
 {"POWERST",70106,71001},
 {"TBIRD2",70125,71002},
 {"TBIRDM",70126,71002},
 {"EX",70100,71001},
 {"EXPLORER",70103,71001},
 {"F100_56",70138,71001},
 {"F100_65",70133,71001},
 {"F150",70104,71001},
 {"F150_04",70139,71001},
 {"F350",70105,71001},
 {"FOCUSWRC",70116,71002},
 {"FR200",70114,71002},
 {"FR500",70118,71002},
 {"FORDGT",70127,71003},
 {"GT90",70128,71003},
 {"INDIGO",70129,71003},
 {"MACH3",70122,71002},
 {"MUSTCON",70132,71002},
 {"TAURUSD",70137,71003},
 {"TAURUSC",70136,71003},
 {"TAURUSB",70135,71003},
 {"TAURUSA",70134,71003},
};
#define NATIVE_VIEWS997 (sizeof cameras996/sizeof *cameras996)
static const ViewPair996 *view996(void){
 if(!relay.applied||relay.applied>2)return NULL;
 DWORD car=legs57[relay.applied];
 if(!car||!U(car+0x174))return NULL;
 const char *name=(const char*)U(car+0x174)+0x58;
 if(name[0]=='X'){
  if(name[1]<'0'||name[1]>'9'||name[2]<'0'||name[2]>'9'||name[3])return NULL;
  unsigned i=(name[1]-'0')*10+name[2]-'0';
  if(i>=sizeof specs/sizeof *specs)return NULL;
  unsigned donor=specs[i].donor;
  if(donor>=NATIVE_VIEWS997||strcmp(cameras996[donor].name,specs[i].shape))return NULL;
  return cameras996+donor;
 }
 for(unsigned i=0;i<NATIVE_VIEWS997;i++)
  if(!strncmp(name,cameras996[i].name,strlen(cameras996[i].name)+1))return cameras996+i;
 return NULL;
}
static DWORD pair996(const ViewPair996 *view,DWORD group){
 if(!view)return 0;
 return group==CHASE65?view->chase:group==BONNET65?view->bonnet:0;
}
static void observe988(Camera988 *c,const float *m,const float *car,DWORD now){
 float align=0,along=0,d2=0;
 for(unsigned k=0;k<3;k++){
  float d=m[12+k]-car[12+k];
  align+=m[8+k]*car[8+k];along+=d*car[8+k];d2+=d*d;
 }
 // Reject the mirror, distant cameras and transitions.
 if(!(align>.45f&&d2<625))return;
 if(along<-3)c->shown=CHASE65;
 else if(along>-1.5f&&along<4)c->shown=BONNET65;
 else return;
 c->sampled=now;
}
static DWORD request988(Camera988 *c,DWORD group,int edge,DWORD now){
 if(group!=CHASE65&&group!=BONNET65){c->want=c->prior=0;return 0;}
 DWORD visible=now-c->sampled<=200?c->shown:0;
 if(edge){
  // Use the pre-key sample. The native handler can run first this tick.
  DWORD from=c->prior?c->prior:visible?visible:group;
  c->want=from==CHASE65?BONNET65:CHASE65;
  c->deadline=now+160;c->retried=0;
 }
 c->prior=visible?visible:group;
 if(!c->want||(LONG)(now-c->deadline)<0)return 0;
 if(now-c->deadline>240||c->prior==c->want){c->want=0;return 0;}
 DWORD target=c->want;
 if(c->retried||!visible)c->want=0;
 else {c->retried=1;c->deadline=now+320;}
 return target;
}
