#include "host251.h"
#include "layer.h"
#define N251(a) (sizeof(a)/sizeof((a)[0]))
static const char *banks88[32];
static DWORD roles88[226];
static int registerLayout(const Host251 *api){
 BYTE *addon=api->addon;
 DWORD delta=(DWORD)addon-0x7b0000;
 for(unsigned i=0;i<N251(blocks);i++)memcpy(addon+blocks[i].pos,blocks[i].p,blocks[i].n);
 for(unsigned i=0;i<N251(adjust);i++){
  BYTE *p=addon+adjust[i].pos;
  DWORD v,kind=adjust[i].target;
  memcpy(&v,p,4);
  v+=kind==1?delta:kind==2?0u-delta:delta/4u;
  memcpy(p,&v,4);
 }
 Queue251 add=api->queue;
 for(unsigned i=0;i<N251(gameEdits251);i++)
  if(!add(gameEdits251[i].pos,gameEdits251[i].p,gameEdits251[i].n))return 0;
 for(unsigned i=0;i<N251(routes);i++){
  DWORD off=routes[i].pos,v=(DWORD)addon+routes[i].target-0x400004-off;
  if(!add(off,&v,4))return 0;
 }
 for(unsigned i=0;i<N251(pointers);i++){
  DWORD v=(DWORD)addon+pointers[i].target;
  if(!add(pointers[i].pos,&v,4))return 0;
 }
 memcpy(banks88,(void*)0x52f3d4,sizeof banks88);
 banks88[26]="sounds\\x88_0:26:206:5";
 banks88[27]="sounds\\x88_1:27:211:5";
 banks88[28]="sounds\\x88_2:28:216:5";
 banks88[29]="sounds\\x88_3:29:221:5";
 memcpy(roles88,(void*)0x52f454,206*sizeof(DWORD));
 for(unsigned i=206;i<226;i++)roles88[i]=2;
 DWORD banks=(DWORD)banks88,roles=(DWORD)roles88;
 return add(0x6f9ea,&banks,4)&&add(0xd0083,&roles,4)&&add(0xd0873,&roles,4);
}

