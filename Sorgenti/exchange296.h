// An actor owns model-specific wheel and lamp pointers. Keep these with
// its mesh. Never point an actor at a different model's part hierarchy.
typedef struct {
 DWORD actor;
 BYTE wheels[0x70],lights[0x3c];
} Visual296;
static Visual296 visual296[8][9];
static DWORD live296[16],entity296[16];
static void capture296(Visual296 *v,BYTE *g){
 v->actor=U(g+0xac);
 memcpy(v->wheels,g+0xb0,sizeof v->wheels);
 memcpy(v->lights,g+0x15400,sizeof v->lights);
}
#if !defined(LABX) && !defined(LAB)
// Prepare additional visuals in the race allocation phase only. Follow
// 49e1e0's mesh, material, hierarchy, wheel and lamp initialization.
// No extra entity, renderer slot, race entry or physics object is created.
static void buildVisual296(int j,int b){
 static BYTE scratch[0x15440] __attribute__((aligned(16)));
 Visual296 *v=&visual296[j][b];
 Palette293 *p=&palette296[j][b];
 DWORD body=U(p->car+0x174);
 if(!body||v->actor)return;
 DWORD paint=pick293(p,0);
 if(p->imported>=0){
  Skin98 *s=skin293(p->imported,paint);
  if(s&&U(s->visual.body+0x6c)!=0xffffffffu)body=(DWORD)s->visual.body;
 }
 DWORD bank=U(body+0x6c);
 if(bank==0xffffffffu)return;
 DWORD mesh=lookup293(0x435a00,bank,body+0x58);
 if(mesh==0xffffffffu)return;
 DWORD a=lookup293(0x42f3e0,mesh,0);
 if(!a)return;
 DWORD mat=lookup293(0x435dc0,bank,U(0x52c0fc+4*(p->imported>=0?0:paint)));
 if(mat&&mat!=0xffffffffu&&(lookup293(0x435e50,mesh,mat)&255))
  lookup293(0x42f7c0,a,mat);
 lookup293(0x436550,a,0);
 *(WORD*)(a+0x68)=(*(WORD*)(a+0x68)|0x1cd0)&0xdcfe;
 DWORD temp[2]={8,(DWORD)scratch};
 memset(scratch+0xac,0,0x74);memset(scratch+0x15400,0,0x3c);
 U(scratch+0xac)=a;
 lookup293(0x49e2e0,(DWORD)temp,bank);
 lookup293(0x43c410,a,0);
 capture296(v,scratch);
}
#endif
static void buildSeat296(DWORD props){
 if(!props||!rotation296.last)return;
 int j=driver97(props);
 if(j>=rotation296.count)return;
#if !defined(LABX) && !defined(LAB)
 for(int b=3;b<=rotation296.last;b++)buildVisual296(j,b);
#endif
}
static DWORD activate296(unsigned tag,BYTE *g,int change){
 Rotation296 *r=&rotation296;
 int j=tag/2,leg=1+(tag&1);
 DWORD old=U(g+0xac);
 if(!r->last||j>=r->count||!old)return old;
 if(!entity296[tag]){
  entity296[tag]=(DWORD)g;
  capture296(&visual296[j][leg],g);
  live296[tag]=leg;
 }
 if(entity296[tag]!=(DWORD)g||change<1||change>r->last||
    reserve22(change)!=leg||live296[tag]==change)return old;
 Visual296 *next=&visual296[j][change];
 if(!next->actor){report("Relay reserve unavailable, keeping current spare");return old;}
 DWORD slot=0,n=U(0x794108);
 if(n>128)return old;
 for(unsigned i=0;i<n;i++){
  DWORD entry=0x78ff60+0x164*i;
  if(U(entry)==old&&U(entry+12)&&U(U(entry+12)+4)==(DWORD)g){slot=entry;break;}
 }
 if(!slot){report("Relay reserve waiting for render slot");return old;}
 // The two native registrations carry transforms, viewport opacity and
 // entity identity. Reuse only the inactive one for the next chase.
 *(BYTE*)(old+0x68)&=~1;
 memcpy(g+0xb0,next->wheels,sizeof next->wheels);
 memcpy(g+0x15400,next->lights,sizeof next->lights);
 U(g+0xac)=U(slot)=next->actor;
#if !defined(LABX) && !defined(LAB)
 U(slot+8)=lookup293(0x437290,U(next->actor+4),0);
#endif
 legs97(j)[leg]=r->deck[j][change];
 reserve293[tag]=palette296[j][change];
 applied293[tag]=actor293[tag]=0;
 live296[tag]=change;
 runner97(j)->models[leg]=next->actor;
 return next->actor;
}

// Update from the race tick as well as the ghost callback. A hidden
// reserve can miss its visual update. Resolve the current registration
// before dereferencing any entity, including after a retry.
static void sync985(int j,int change){
 Rotation296 *r=&rotation296;
 if(change<1||change>r->last||j<0||j>=r->count)return;
 int leg=reserve22(change),tag=2*j+leg-1;
 Relay91 *runner=runner97(j);
 DWORD actor=runner->models[leg];
 if(actor&&live296[tag]==change&&applied293[tag]==change&&actor293[tag]==actor)return;
 DWORD n=U(0x794108);
 if(n>128)return;
 for(unsigned i=0;i<n;i++){
  DWORD entry=0x78ff60+0x164*i;
  if(!U(entry)||U(entry)!=actor||!U(entry+12))continue;
  BYTE *g=(BYTE*)U(U(entry+12)+4);
  if(!g||U(g+0xac)!=actor)continue;
  if((DWORD)g!=entity296[tag]&&U(g+0x120)!=0x524c5900u+tag)continue;
  if(entity296[tag]!=(DWORD)g)entity296[tag]=0;
  actor=activate296(tag,g,change);
  if(live296[tag]==change)change293(tag,actor,change);
  return;
 }
}
