#ifdef NDEBUG
#undef NDEBUG
#endif
/* Standalone test. No game process, game assets or profile required. */
#include <stdint.h>
static uint32_t dbGlobals85[16384];
static uintptr_t address85(uintptr_t a){
 if(a>=0x520000&&a<0x530000)return (uintptr_t)dbGlobals85+(a-0x520000);
 return a;
}
#define U(a) (*(DWORD*)address85((uintptr_t)(a)))
#include "events.c"
#include <assert.h>

static int __cdecl unused(int action,void *entity){
 assert(0);
 return 0;
}
static Extra list[35];
static void opponentsTest85(int group,DWORD player,DWORD db){
 DWORD ctx[800]={5},buf[80]={0};
 BYTE *frame=(BYTE*)(buf+80);
 U(frame-0x34)=player;U(frame-0x3c)=group;U(frame-0x48)=db;
 U(frame-0x9c)=U(frame-0x48+4)=0x80808080;
 ctx[0x58/4]=1;
 const int counts[]={0,15,13,11,14,0};
 int n=opponents85(frame,(DWORD)ctx,0);
 assert(n==counts[group]);
 if(n){
  DWORD *pool=(DWORD*)(frame-0x98);
  assert(U(frame-0x30)<n&&pool[U(frame-0x30)]==player);
  for(int j=0;j<n;j++){
   assert(U(pool[j]+0x140)==group);
   for(int k=0;k<j;k++)assert(pool[j]!=pool[k]);
   if(j<(group==4?7:8))assert(variantId((void*)pool[j])<0);
   else assert(variantId((void*)pool[j])>=2);
  }
  assert(!opponents85(frame,(DWORD)ctx,1));
  ctx[0xb80/4]=3;assert(!opponents85(frame,(DWORD)ctx,0));
  ctx[0xb80/4]=0;ctx[0x58/4]=2;assert(!opponents85(frame,(DWORD)ctx,0));
  ctx[0x58/4]=1;ctx[0]=1;assert(!opponents85(frame,(DWORD)ctx,0));
  ctx[0]=5;U(frame-0x34)=0xabcdef;assert(!opponents85(frame,(DWORD)ctx,0));
 }
 assert(U(frame-0x9c)==0x80808080&&U(frame-0x44)==0x80808080&&U(frame-0x48)==db);
}
static void matrix84(void){
 DWORD root[4]={0x1a0,35,(DWORD)list,0};
 U(0x52f8b8)=(DWORD)root;
 for(int i=0;i<35;i++){
  Extra *e=list+i;
  U(e)=i;e->car[0]=i;U(e->node+12)=i==34?0:(DWORD)(e+1);
  U(e->car+0x174)=(DWORD)e->body;U(e->car+0x140)=i==31?5:i>=31?5:1+i/8;
  e->car[0x22]=4;
  for(int j=0;j<24;j++)if(specs[j].donor==i)strcpy((char*)e->body+0x58,specs[j].shape);
 }
 static Extra parts[48];DWORD pp[4]={0,48,(DWORD)parts,0};
 for(int j=0;j<48;j++){
  sprintf((char*)parts[j].car,"%c%02d",j<24?'X':'Y',j%24);
  memcpy(parts[j].car+0x58,parts[j].car,4);
  U(parts[j].car+0x6c)=0xffffffff;
  if(j<47)U(parts[j].node+12)=(DWORD)&parts[j+1];
 }
 U(0x52f798)=U(0x52f8b4)=U(0x52fe5c)=U(0x52fa18)=U(0x52fa78)=U(0x52fa94)=(DWORD)pp;
 int seen=0;
 for(int i=0;i<6;i++)for(int page=0;page<2;page++){
  if(page&&!garage(67,NULL))continue;
  DWORD q=garage(60,(void*)(i?i:257));
  int n=0;for(;q;q=garage(61,(void*)q)){
   assert(++n<=15);
   BYTE *d=(BYTE*)((q+31)&~15u);
   opponentsTest85(i,(DWORD)d,(DWORD)root);
   int j=variantId(d);
   if(j>=0){
    assert(specs[j].category==i);
    assert(U(d+0x174)==(DWORD)parts[j].car);
    U(parts[j].car+0x6c)=0x20000+j;
    assert(U(U(d+0x174)+0x6c)==0x20000+j);
    assert(U(d+0x188)==(DWORD)parts[j].car&&U(d+0x19c)==(DWORD)parts[j+24].car);
    assert(*(float*)(d+0x14c)>=(j<2?80:120));
    assert(*d<35&&U(q)==*d);
    assert(garage(62,d)&&garage(63,d));
    assert(*(char*)(U(d+0x174)+0x58)=='X');
    for(int z=0;z<4;z++){
     char expected[20];sprintf(expected,"X%02d%c",j,"DABC"[z]);
     assert(!strcmp(expected,(char*)d+0x3c+20*z));
    }
    assert(d[0x22]==count24(j));
    for(unsigned z=0;z<d[0x22];z++){
     U(0x52c98c)=z;assert(garage(81,d)==z+1&&garage(82,d)==z+1);
     char path[80];sprintf(path,"3DDATA\\CARS\\X%02d",j);
     const char *fmt=paint24(path);if(count24(j)>1)assert(fmt&&fmt[8]=="DABC"[z]);else assert(!fmt);
     char end[20];sprintf(end,"X%02d%c.PSD",j,"DABC"[z]);assert(strstr((char*)garage(62,d),end));
    }
    seen|=1<<j;
   }
  }
  const int counts[6]={2,15,13,11,14,4};if(!page)assert(counts[i]==n);
  printf("group=%d page=%d cars=%d\n",i,page,n);assert(n>0);if(!i)assert(n==2&&seen==3);
 }
 assert(seen==0xffffff);

 for(int i=0;i<35;i++)assert(U(list[i].node+12)==(i==34?0:(DWORD)&list[i+1]));
}

int main(void){
 setvbuf(stdout,NULL,_IONBF,0);
 matrix84();
 baseEvent=unused;
 Extra donor={0};
 for(int i=0;i<24;i++){
  Extra *v=variants+i;
  assert((BYTE*)v+16==v->car);
  v->car[0]=donor.car[0]=specs[i].donor;
  assert((DWORD)Event(63,v->car)==(DWORD)specs[i].title);
  assert(!Event(63,donor.car));
  assert(!Event(63,v->node));
 }
 puts("OK 24 imported vehicle pointers, identical donor IDs kept separate");
 DWORD bmp[23]={0},other[23]={0};
 bmp[12]=(DWORD)"GRAPHICS\\GAME\\MATRIX\\X22D.dxg";
 bmp[13]=bmp[14]=1;
 other[20]=(DWORD)bmp;
 for(int k=0;k<2000;k++)assert(existing84((DWORD)other,"GRAPHICS\\GAME\\MATRIX\\X22D.PSD")==(DWORD)bmp);
 assert(!existing84((DWORD)other,"GRAPHICS\\GAME\\MATRIX\\X21D.PSD"));
 other[20]=0;
 assert(!existing84((DWORD)other,"GRAPHICS\\GAME\\MATRIX\\X22D.PSD"));
 puts("OK thumbnail reuse and release");
 return 0;
}
