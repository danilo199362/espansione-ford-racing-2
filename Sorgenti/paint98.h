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
static Skin98 *byDriver98[8];
static unsigned used98;
static DWORD prepare98(DWORD head){
 used98=0;memset(byDriver98,0,sizeof byDriver98);
 int network=U(raceBase+0x1030)!=0;
 if(!head||(!network&&!splitPaint98()))return head;
 Paint98 seats[8]={0};
 if(network&&!baseEvent(201,seats))return head;
 DWORD out=head;
 // The asset list may start with up to 16 relay reserves. Those have no
 // driving slot. The real entries and their pointers are left untouched.
 int left=24;
 for(DWORD q=head;q&&left--;q=U(q+12)){
  if(q>=(DWORD)load57&&q<(DWORD)(load57+16))continue;
  DWORD d=(q+31)&~15u,car=U(d),slot=U(d+16);
  if(slot>=8||!car||byDriver98[slot])continue;
  int i=variantId((void*)car),p=seats[slot].paint;
  if(i<0)continue;
  if(network){
   if(seats[slot].model!=100u+i)continue;
  }else{
   if(slot>=2)continue;
   p=splitColours98[slot][i];
  }
  if((unsigned)p>=count24(i)||p==colour24[i])continue;
  DWORD body=U(car+0x174);
  if(!body)continue;
  Skin98 *s=NULL;
  for(unsigned k=0;k<used98;k++)
   if(skins98[k].index==i&&skins98[k].paint==p){s=skins98+k;break;}
  if(!s){
   if(used98==8)continue;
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
   s->link.node[3]=out;out=(DWORD)&s->link;
  }
  byDriver98[slot]=s;
  char log[110];snprintf(log,sizeof log,"Multiplayer paint slot=%lu X%02d %c path=%s",slot,i,"DABC"[p],s->path);report(log);
 }
 return out;
}
static DWORD visual98(DWORD entry){
 if(!entry||!used98||(!U(raceBase+0x1030)&&!splitPaint98()))return 0;
 DWORD slot=U(entry+16);
 Skin98 *s=slot<8?byDriver98[slot]:NULL;
 if(!s||U(entry)!=s->original||U(s->visual.body+0x6c)==0xffffffff)return 0;
 return (DWORD)s->visual.car;
}
static DWORD body98(const char *name){
 if(name&&name[0]=='.')for(unsigned i=0;i<used98;i++)
  if(!_stricmp(name,(char*)skins98[i].alias.body+0x58))return (DWORD)skins98[i].visual.body;
 return 0;
}
static const char *texture98(const char *path){
 if(path)for(unsigned i=0;i<used98;i++)
  if(!_stricmp(path,skins98[i].path))return format98[skins98[i].paint];
 return NULL;
}
