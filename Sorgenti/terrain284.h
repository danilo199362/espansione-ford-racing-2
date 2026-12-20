/* Each imported route has its own set of FR2 contact records.
   Native lookup consumes 44 bytes per ID. The global FR2 table stays intact. */
typedef struct {
 BYTE id,scale,valid,pad;
 float drag,friction,amplitude,frequency,roughness,roughHz,ai,sink,reserved,wet;
} Ground284;
typedef struct {char prefix[32];Ground284 ground;} Material284;
typedef struct {char tag[8];Material284 material[19];} Route284;
typedef struct {char magic[8];Route284 routes[26];} Pack284;
_Static_assert(sizeof(Ground284)==44 && sizeof(Pack284)==37760,"surface layout");
static Pack284 stock284;
static Ground284 contacts284[19];
static int loaded284;
static const Route284 *selected284;

static int load284(const char *file){
 FILE *fp=fopen(file,"rb");
 if(!fp)return 0;
 int ok=fread(&stock284,1,sizeof stock284,fp)==sizeof stock284&&fgetc(fp)==EOF;
 fclose(fp);
 if(!ok||memcmp(stock284.magic,"FR2T284",8))return 0;
 unsigned h=2166136261u;
 for(unsigned i=0;i<sizeof stock284;i++)h=(h^((BYTE*)&stock284)[i])*16777619u;
 return h==0xd1787816u;
}
// FR2 emits wheel spray for *any* positive wetness, even the 0.01
// visual sheen in FR3. Clear that flag in the private contact copy
// for the affected road courses only. Explicit streams stay at 1.
static int dryRoad288(const char *tag){
 return !strcmp(tag,"ENGAF")||!strcmp(tag,"ENGAR")||
        !strcmp(tag,"ENGCF")||!strcmp(tag,"ENGCR")||
        !strcmp(tag,"JAPAF")||!strcmp(tag,"JAPAR")||
        !strcmp(tag,"JAPBF")||!strcmp(tag,"JAPBR")||
        !strcmp(tag,"JAPCF")||!strcmp(tag,"JAPCR");
}
static const Route284 *select284(const char *tag,const Ground284 *native){
 if(!tag)return NULL;
 for(int k=0;k<26;k++){
  const Route284 *r=&stock284.routes[k];
  if(strcmp(r->tag,tag))continue;
  if(r!=selected284){
   const int dry=dryRoad288(tag);
   for(int i=0;i<19;i++){
    const Material284 *m=&r->material[i];
    contacts284[i]=m->prefix[0]?m->ground:native[i];
    if(dry && m->prefix[0] && contacts284[i].wet>0.f && contacts284[i].wet<=.05f)
     contacts284[i].wet=0.f;
   }
   selected284=r;
  }
  return r;
 }
 return NULL;
}
// FR3 evaluates all matching prefixes, with the longest match taking priority.
// 19 is FR2's "unknown" sentinel. Such faces take the route default (17).
static int resolve284(const Route284 *r,const char *label){
 int best=19;
 size_t longest=0;
 if(r&&label)for(int i=1;i<=18;i++){
  const char *name=r->material[i].prefix;
  size_t n=strlen(name);
  if(n>longest&&!_strnicmp(name,label,n)){longest=n;best=i;}
 }
 return best;
}
