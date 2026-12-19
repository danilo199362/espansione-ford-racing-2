// Check texture and mesh selection without creating a game window.
#define LABX
#include <stdint.h>
static uint32_t context98[800],ctx98,player98,selected98;
static uintptr_t address98(uintptr_t a){
 if(a==0x52c5d0)return (uintptr_t)&ctx98;
 if(a==0x52c988)return (uintptr_t)&player98;
 if(a==0x52c98c)return (uintptr_t)&selected98;
 return a;
}
#define U(a) (*(DWORD*)address98((uintptr_t)(a)))
#include "events.c"
static BYTE world[0xa000];
#undef assert
#define assert(x) do{if(!(x)){fprintf(stderr,"failed at %d: %s\n",__LINE__,#x);return 1;}}while(0)
static Paint98 plan98[8];
static int __cdecl query98(int e,void *arg){
 if(e!=201)return 0;
 memcpy(arg,plan98,sizeof plan98);return 1;
}
static BYTE entrants98[8][80] __attribute__((aligned(16)));
int main(int argc,char **argv){
 raceBase=(DWORD)world;baseEvent=query98;
 int seen=0,files=0;
 for(unsigned i=0;i<24;i++){
  Extra *v=variants+i;
  sprintf((char*)v->body+0x58,"X%02u",i);
  U(v->car+0x174)=(DWORD)v->body;
  U(v->body+0x6c)=789;
  for(unsigned j=0;j<8;j++){
   BYTE *n=entrants98[j];
   U(n+12)=j<7?(DWORD)entrants98[j+1]:0;
   U(n+16)=(DWORD)v->car;U(n+32)=7-j;
  }
  for(int j=0;j<16;j++)load57[j].node[3]=j==15?(DWORD)entrants98:(DWORD)(load57+j+1);
  for(unsigned k=0;k<8;k++){
   U(world+0x1030)=k?2:1;
   colour24[i]=k%count24(i);
   for(unsigned j=0;j<8;j++)plan98[j]=(Paint98){100+i,(seat97(j,k)+k)%count24(i)};
   DWORD head=k%2?(DWORD)entrants98:(DWORD)load57;
   DWORD out=Event(199,(void*)head);
   assert(used98==count24(i)-1);
   for(unsigned a=0;a<used98;a++){
    DWORD holder=U(out+16),b=U(holder+0x174);
    const char *name=(const char*)(b+0x58);
    char path[80],file[120];sprintf(path,"3ddata\\cars\\%s",name);
    DWORD actual=Event(68,(void*)name);
    assert(actual&&!strcmp((char*)(actual+0x58),(char*)v->body+0x58));
    const char *format=(const char*)Event(80,path);
    assert(format);
    sprintf(file,format,path);
    if(argc>1){
     assert(GetFileAttributesA(file)!=INVALID_FILE_ATTRIBUTES);
     char path2[120];
     sprintf(path2,"%s\\3dobjs.xbx",path);
     assert(GetFileAttributesA(path2)!=INVALID_FILE_ATTRIBUTES);
     files++;
    }
    U(actual+0x6c)=format[8];out=U(out+12);
   }
   assert(out==head);
   for(unsigned j=0;j<8;j++){
    DWORD entry=(DWORD)entrants98[7-j]+16;
    DWORD car=Event(200,(void*)entry);
    assert(U(entry)==(DWORD)v->car&&U(v->body+0x6c)==789);
    if(plan98[j].paint==colour24[i])assert(!car);
    else{
     assert(car&&U(U(car+0x174)+0x6c)=="DABC"[plan98[j].paint]);
     assert(U(car+0x188)==U(v->car+0x188));
    }
    seen++;
   }
  }
  plan98[0].paint=0xffffffff;
  assert(Event(199,entrants98)&&!visual98((DWORD)entrants98[7]+16));
  U(world+0x1030)=0;
  assert((DWORD)Event(199,entrants98)==(DWORD)entrants98&&!used98);
 }
 ctx98=(DWORD)context98;U(ctx98+0xb80)=3;
 for(int a=0;a<4;a++)for(int b=0;b<4;b++){
  for(player98=0;player98<2;player98++){
   selected98=player98?b:a;
   assert(Event(81,variants[23].car)==selected98+1);
  }
  player98=0;assert(Event(82,variants[23].car)==a+1);
  player98=1;assert(Event(82,variants[23].car)==b+1);
  assert(Event(199,entrants98)&&used98==(a!=b));
  if(a!=b){
   assert(byDriver98[0]&&byDriver98[0]->paint==a);
   U(byDriver98[0]->visual.body+0x6c)=125;
   assert(Event(200,entrants98[7]+16));
  }
  assert(!Event(200,entrants98[6]+16)&&colour24[23]==b);
 }
 U(ctx98+0xb80)=0;assert((DWORD)Event(199,entrants98)==(DWORD)entrants98&&!used98);
 printf("OK 16 split-screen pairs, %d vehicle assignments, %d pairs of actual texture and mesh files\n",seen,files);
 return 0;
}
