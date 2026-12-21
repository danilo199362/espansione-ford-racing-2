// Separate visual assets only for additional paints on the same FR3 body.
// A path with one or more ".\" components is a separate FR2 cache key.
// Windows still opens the existing car directory. No files are generated.
typedef struct __attribute__((aligned(16))) {
 struct Load57 link;
 Extra alias,visual;
 DWORD original;
 int index,paint;
 char path[48];
} Skin98;
static Skin98 skins98[8];
static Skin98 *byDriver98[10];
static unsigned used98;
// Paint is separate from the model scheduler and the player's menu choice.
// The LAN plan is indexed by host seat. Never seed from client slot order,
// local addresses, frame times or the order in which cars reach the line.
typedef struct {
 DWORD car,colour[13],seed;
 unsigned n,rank;
 int imported;
} Palette293;
static Palette293 palette296[8][9];
static Palette293 grid293[10],reserve293[16];
static DWORD applied293[16],actor293[16];
static BYTE primary293[24],loading293;
static DWORD random293(DWORD x){
 x^=x>>16;x*=0x7feb352du;x^=x>>15;x*=0x846ca68bu;return x^(x>>16);
}
static unsigned pick293(const Palette293 *p,unsigned pass){
 DWORD order[13],seed=random293(p->seed+0x9e3779b9u*pass);
 if(!p->n)return 0;
 memcpy(order,p->colour,p->n*sizeof(DWORD));
 shuffle213(order,p->n,&seed);
 return order[p->rank%p->n];
}
static Skin98 *skin293(int i,int p){
 for(unsigned k=0;k<used98;k++)if(skins98[k].index==i&&skins98[k].paint==p)return skins98+k;
 return NULL;
}
static Skin98 *alias293(DWORD car,int i,int p,DWORD *out,unsigned limit){
 if(i<0||(unsigned)p>=count24(i)||p==primary293[i])return NULL;
 Skin98 *s=skin293(i,p);
 if(s)return s;
 DWORD body=U(car+0x174);
 if(!body||used98>=limit||used98>=sizeof skins98/sizeof *skins98)return NULL;
 s=skins98+used98++;memset(s,0,sizeof *s);
 s->original=car;s->index=i;s->paint=p;
 memcpy(s->visual.car,(void*)car,sizeof s->visual.car);
 memcpy(s->visual.body,(void*)body,sizeof s->visual.body);
 U(s->visual.car+0x174)=(DWORD)s->visual.body;
 U(s->visual.body+0x6c)=0xffffffff;
 char *name=(char*)s->alias.body+0x58;
 for(int a=0;a<=p;a++)strcat(name,".\\");
 snprintf(name+strlen(name),12,"X%02d",i);
 snprintf(s->path,sizeof s->path,"3ddata\\cars\\%s",name);
 U(s->alias.car+0x174)=(DWORD)s->alias.body;
 s->link.car=(DWORD)s->alias.car;
 s->link.node[3]=*out;*out=(DWORD)&s->link;
 return s;
}
static void palette293(Palette293 *p,DWORD car,DWORD seed,unsigned rank){
 p->car=car;p->seed=seed;p->rank=rank;p->n=0;
 int i=p->imported=variantId((void*)car);
 if(i>=0){
  for(int a=0;a<count24(i);a++)if(a==primary293[i]||skin293(i,a))p->colour[p->n++]=a;
 }else{
  unsigned n=*(BYTE*)(car+0x22);
  if(n>13)return;
  for(unsigned a=0;a<n;a++){
   DWORD id=U(car+0x4c+20*a);
   if(!id||id>12)continue;
   unsigned b=0;while(b<p->n&&p->colour[b]!=id)b++;
   if(b==p->n)p->colour[p->n++]=id;
  }
 }
}
static DWORD prepare98(DWORD head){
 used98=loading293=0;memset(byDriver98,0,sizeof byDriver98);
 memset(grid293,0,sizeof grid293);memset(reserve293,0,sizeof reserve293);
 memset(applied293,0,sizeof applied293);
 if(!head)return head;
 int network=U(raceBase+0x1030)!=0,split=splitPaint98();
 Paint98 seats[8]={0};Room97 room={0};
 if(network){
  if(!baseEvent(201,seats))return head;
  if(!baseEvent(196,&room))room=(Room97){1,0,8,8};
  if(room.total>8||room.players>room.total||room.seat>=room.players)return head;
 }
 static DWORD offline;
 DWORD seed=network?room.seed:playing303()?tape303.paint:
   seed303(&tape303.paint,random293(GetTickCount()+(++offline)*0x9e3779b9u));
 DWORD entry[10]={0},human[10]={0},cars[3][10]={{0}},unique[26];
 unsigned slots[10]={0},bots[10]={0},ai[24]={0},copies[24]={0},back[24]={0},locked[24]={0};
 unsigned count=0,left=37;
 for(DWORD q=head;q&&left--;q=U(q+12)){
  if(q>=(DWORD)rotation296.extra&&q<(DWORD)(rotation296.extra+11))continue;
  if(q>=(DWORD)load57&&q<(DWORD)(load57+16)){
   unsigned tag=(q-(DWORD)load57)/sizeof(*load57);
   unsigned k=seat97(tag/2,room.seat);
   slots[k]=tag/2;cars[1+(tag&1)][k]=load57[tag].car;
   continue;
  }
  DWORD d=(q+31)&~15u,car=U(d),slot=U(d+16);
  if(!car||slot>=(network?room.total:10))continue;
  unsigned k=seat97(slot,room.seat);
  if(entry[k])continue;
  slots[k]=slot;entry[k]=d;cars[0][k]=car;
  bots[k]=network?k>=room.players:U(d+4)==1;
  int i=variantId((void*)car);
  if(i>=0)copies[i]++;
  if(bots[k]){if(i>=0)ai[i]++;continue;}
  if(i<0){human[k]=network?seats[slot].paint:U(d+0x24);continue;}
  locked[i]=1;
  human[k]=colour24[i];
  if(network&&seats[slot].model==100u+i&&seats[slot].paint<count24(i))human[k]=seats[slot].paint;
  if(split&&slot<2)human[k]=splitColours98[slot][i];
 }
 for(unsigned b=0;b<3;b++)for(unsigned k=0;k<10;k++){
  DWORD car=cars[b][k];if(!car)continue;
  unsigned a=0;while(a<count&&unique[a]!=car)a++;
  if(a==count)unique[count++]=car;
  int i=variantId((void*)car);
  if(b&&i>=0)back[i]++;
 }
 Rotation296 *r=&rotation296;
 for(int b=3;b<=r->last;b++)for(int j=0;j<r->count;j++){
  DWORD car=r->deck[j][b];
  if(index296(unique,count,car)==count)unique[count++]=car;
  int i=variantId((void*)car);
  if(i>=0)back[i]++;
 }
 // The game has a finite number of model banks. Preserve the 11-body
 // Relay budget, giving actual human choices first priority. A model
 // used only by AI or reserves gets a random primary even at capacity.
 DWORD out=head;
 unsigned limit=count<11?11-count:0;
 for(unsigned i=0;i<24;i++){
  primary293[i]=colour24[i];
  if(r->last&&network&&locked[i]){
   for(unsigned k=0;k<room.players;k++)if(cars[0][k]==(DWORD)variants[i].car&&human[k]<count24(i)){
    primary293[i]=human[k];break;
   }
  }
  if(!locked[i]&&(copies[i]||back[i]))primary293[i]=random293(seed+i)%count24(i);
 }
 loading293=1;
 for(unsigned k=0;k<10;k++)if(entry[k]&&!bots[k]){
  DWORD car=cars[0][k];int i=variantId((void*)car);
  byDriver98[slots[k]]=alias293(car,i,human[k],&out,limit);
 }
 // Distribute the remaining banks across duplicates before singletons.
 for(int pass=0;pass<2;pass++)for(int a=1;a<4;a++)for(unsigned j=0;j<24;j++){
  int i=(j+seed%24)%24;
  if(count24(i)==1||(!ai[i]&&!back[i]))continue;
  unsigned want=copies[i]>back[i]?copies[i]:back[i];
  if(pass==0?a>=want:(!back[i]||a<want))continue;
  int step=(random293(seed^i)&1)?1:3;
  alias293((DWORD)variants[i].car,i,(primary293[i]+a*step)%4,&out,limit);
 }
 for(unsigned b=0;b<3;b++)for(unsigned k=0;k<10;k++){
  DWORD car=cars[b][k];if(!car||(!b&&!bots[k]))continue;
  unsigned rank=0,first=k;
  for(unsigned j=0;j<k;j++)if(cars[b][j]==car&&(b||bots[j])){
   if(!rank)first=j;
   rank++;
  }
  unsigned slot=slots[k];
  Palette293 *p=b?reserve293+slot*2+b-1:grid293+slot;
  palette293(p,car,random293(seed+first+31*b),rank);
  if(b||!p->n)continue;
  // Shuffle each model once, put already chosen human colours last.
  // Walk the resulting deck in host order, wrapping only when necessary.
  DWORD deck[13],s=p->seed;
  shuffle213(p->colour,p->n,&s);
  unsigned n=0;
  for(int used=0;used<=1;used++)for(unsigned a=0;a<p->n;a++){
   int match=0;
   for(unsigned j=0;j<10;j++)if(!bots[j]&&cars[0][j]==car&&human[j]==p->colour[a])match=1;
   if(match==used)deck[n++]=p->colour[a];
  }
  if(r->last){
   unsigned best=~0u;
   DWORD choice=deck[0];
   for(unsigned a=0;a<p->n;a++){
    unsigned uses=0;
    for(unsigned z=0;z<10;z++)if(cars[0][z]==car){
     if(!bots[z])uses+=human[z]==deck[a];
     else if(z<k)uses+=grid293[slots[z]].colour[0]==deck[a];
    }
    if(uses<best){best=uses;choice=deck[a];}
   }
   p->colour[0]=choice;
  }else p->colour[0]=deck[rank%p->n];
  p->n=1;
  if(p->imported>=0)byDriver98[slot]=skin293(p->imported,p->colour[0]);
 }
 // Work in host order regardless of local driver numbering. Balance
 // each model's actual available paints first. Use previous choices and
 // the rest of the field only to break ties, then shuffle equal costs.
 DWORD chosen[8][9]={{0}};
 for(int k=0;k<r->count;k++){
  int j=slots[k];
  chosen[k][0]=bots[k]?pick293(&grid293[j],0):human[k];
 }
 for(int b=1;b<=r->last;b++){
  DWORD order[8];
  for(int k=0;k<r->count;k++)order[k]=k;
  DWORD state=random293(seed+31u*b);
  shuffle213(order,r->count,&state);
  for(int z=0;z<r->count;z++){
   int k=order[z],j=slots[k];
   DWORD car=r->deck[j][b];
   Palette293 *p=&palette296[j][b];
   palette293(p,car,random293(state+37u*k),0);
   unsigned best=~0u,rank=0;
   for(unsigned a=0;a<p->n;a++){
    p->rank=a;
    DWORD paint=pick293(p,0);
    unsigned cost=0;
    for(int q=0;q<z;q++){
     int other=order[q];
     if(chosen[other][b]==paint)
      cost+=r->deck[slots[other]][b]==car?10000:8;
    }
    for(int t=b-1;t>=0;t--)if(chosen[k][t]==paint){
     if(r->deck[j][t]==car)cost+=100*(10-b+t);
     else if(t==b-1)cost+=5;
    }
    if(cost<best){best=cost;rank=a;}
   }
   p->rank=rank;
   chosen[k][b]=pick293(p,0);
   if(b<=2)reserve293[2*j+b-1]=*p;
  }
 }
 return out;
}
static DWORD visual98(DWORD entry){
 loading293=0;
 if(!entry)return 0;
 DWORD slot=U(entry+16);
 if(slot>=10)return 0;
 Palette293 *p=grid293+slot;
 if(p->n&&p->imported<0&&U(entry)==p->car)U(entry+0x24)=p->colour[0];
 Skin98 *s=byDriver98[slot];
 if(!s||U(entry)!=s->original||U(s->visual.body+0x6c)==0xffffffff)return 0;
 return (DWORD)s->visual.car;
}

// FR2 2004 uses EAX and EDX, including for the palette compatibility
// check used by the normal vehicle constructor. Only called on exchange.
#if !defined(LABX) && !defined(LAB)
__attribute__((naked,noinline,used)) static DWORD lookup293(DWORD fn,DWORD a,DWORD b){
 __asm__("pushal\n\tmovl 40(%esp),%eax\n\tmovl 44(%esp),%edx\n\tcall *36(%esp)\n\tmovl %eax,28(%esp)\n\tpopal\n\tret");
}
#endif
// Resolve both parts of the constructor from the same immutable plan.
// Native cars use a material ID. Imports use a separately loaded body bank.
static DWORD initial294(DWORD props,int leg,int material){
 if(!props)return 0;
 int j=driver97(props);
 DWORD body=body57(props,leg);
 Palette293 *p=reserve293+2*j+leg-1;
 if(!body||!p->n||p->car!=legs97(j)[leg])return material?0:body;
 unsigned paint=pick293(p,0);
 if(material)return p->imported<0?paint:0;
 if(p->imported>=0){
  Skin98 *s=skin293(p->imported,paint);
  if(s&&U(s->visual.body+0x6c)!=0xffffffffu)return (DWORD)s->visual.body;
 }
 return body;
}
// The same reserve plays both ghost and live roles. Recheck only its
// material and bank on handover, preserving mesh indices and transforms.
static DWORD mesh294[16],material294[16];
static void restore294(unsigned tag,DWORD actor){
 DWORD mesh=U(actor+4);
 if((mesh^mesh294[tag])&0xfffff)return;
 if(reserve293[tag].imported>=0)U(actor+4)=mesh294[tag];
 else if(mesh!=mesh294[tag])return;
 U(actor+0x6c)=material294[tag];
}
static void change293(unsigned tag,DWORD actor,int change){
 if(change<=0||tag>=16||reserve22(change)!=1+(tag&1))return;
 Palette293 *p=reserve293+tag;
 if(!p->n||p->car!=legs97(tag/2)[1+(tag&1)])return;
 if(applied293[tag]==change&&actor293[tag]==actor){
  restore294(tag,actor);return;
 }
 DWORD paint=pick293(p,rotation296.last?0:(change-1)/2);
 DWORD body=U(p->car+0x174);
 if(!body)return;
 if(p->imported>=0){
  Skin98 *s=skin293(p->imported,paint);
  if(s)body=(DWORD)s->visual.body;
  DWORD bank=U(body+0x6c);
  if(bank==0xffffffffu)return;
  // Each alias loads the identical archive with a different paint DXT.
  // Change only the bank of this actor, never the shared body or physics.
  DWORD mesh=U(actor+4);
#if !defined(LABX) && !defined(LAB)
  DWORD next=lookup293(0x435a00,bank,body+0x58);
  if(next==0xffffffffu||((next^mesh)&0xfffff))return;
#else
  DWORD next=(bank&0xfff00000u)|(mesh&0xfffff);
#endif
  DWORD material=U(actor+0x6c);
  if(material&&material!=0xffffffffu&&!((material^mesh)&0xfff00000u))
   U(actor+0x6c)=(next&0xfff00000u)|(material&0xfffff);
  U(actor+4)=next;
 }else{
#if !defined(LABX) && !defined(LAB)
  DWORD bank=U(body+0x6c);
  if(bank==0xffffffffu||((bank^U(actor+4))&0xfff00000u))return;
  DWORD material=lookup293(0x435dc0,bank,U(0x52c0fc+4*paint));
  if(material==0xffffffffu||!(lookup293(0x435e50,U(actor+4),material)&255))return;
  U(actor+0x6c)=material;
#else
  U(actor+0x6c)=paint;
#endif
 }
 mesh294[tag]=U(actor+4);material294[tag]=U(actor+0x6c);
 applied293[tag]=change;actor293[tag]=actor;
 if(diagnostics82){
  char msg[152];snprintf(msg,sizeof msg,"Relay paint driver=%u exchange=%d %.19s colour=%lu choices=%u mesh=%08lx material=%08lx",
   tag/2,change,(char*)body+0x58,paint,p->n,mesh294[tag],material294[tag]);report(msg);
 }
}

static DWORD body98(const char *name){
 if(name&&name[0]=='.')for(unsigned i=0;i<used98;i++)
  if(!_stricmp(name,(char*)skins98[i].alias.body+0x58))return (DWORD)skins98[i].visual.body;
 return 0;
}
static const char *texture98(const char *path){
 if(path)for(unsigned i=0;i<used98;i++)
  if(!_stricmp(path,skins98[i].path))return format98[skins98[i].paint];
 if(path&&loading293){
  const char *name=strrchr(path,92);
  name=name?name+1:path;
  if((name[0]=='X'||name[0]=='x')&&name[1]>='0'&&name[1]<='2'&&name[2]>='0'&&name[2]<='9'&&!name[3]){
   int i=(name[1]-48)*10+name[2]-48;
   if(i<24&&count24(i)>1)return format98[primary293[i]];
  }
 }
 return NULL;
}
