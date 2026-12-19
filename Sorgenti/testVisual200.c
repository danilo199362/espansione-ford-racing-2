#define main runModels151
#include "testModels91.c"
#undef main
static BYTE full151[0x800];
typedef struct { DWORD pad[2]; float m[16],camera[4]; } TestDisplay;
static unsigned calls;
static int __cdecl remoteEvent(int action,void *entity){
 if(action==57)return 1;
 if(action==196){*(Room97*)entity=room97;return 1;}
 if(action==9){calls++;*(float*)(full151+0x5ec)+=.3f;}
 return 42;
}
static void cfg25(int on){
 FILE *f=fopen("FR2Mod\\Config.ini","w");assert(f);
 fprintf(f,"[Patch]\nLAN=1\nLanSmoothing=%d\n",on);fclose(f);
}
int main(void){
 // Run only in the build's new temporary working directory.
 assert(CreateDirectoryA("FR2Mod",NULL));
 HMODULE lan=LoadLibraryA(".\\lan.dll");assert(lan);
 BindLan25Fn bind=(void*)GetProcAddress(lan,"BindLan25");assert(bind);
 cfg25(0);
 assert(bind((DWORD)world,remoteEvent,&patchDraw)==remoteEvent&&!patchDraw);
 cfg25(1);
 Dispatch25 shared=bind((DWORD)world,remoteEvent,&patchDraw);
 assert(shared&&shared!=remoteEvent&&patchDraw);
 // Use a simulated registry for the physics ticks. The same source
 // and API run without requiring any fixed game addresses in this test.
 lan=LoadLibraryA(".\\testlan.dll");assert(lan);
 bind=(void*)GetProcAddress(lan,"BindLan25");assert(bind);
 DWORD *slots=(void*)GetProcAddress(lan,"slots25");assert(slots);
 shared=bind((DWORD)world,remoteEvent,&patchDraw);
 assert(shared&&shared!=remoteEvent&&patchDraw);
 raceBase=(DWORD)world;baseEvent=empty91;
 reset151();net=1;mode=enabled=0;
 BYTE *p=props91[0],*w=drive91[0],*driver[]={NULL,p};
 U(p+0xc8)=(DWORD)w;U(w)=(DWORD)full151;
 U(p+0xcc)=(DWORD)actor[0];
 float *pos=(float*)(full151+0x5e8);
 float *m=(float*)(actor[0]+8);
 for(int i=0;i<16;i++)m[i]=i%5==0;
 for(unsigned seat=0;seat<8;seat++)for(unsigned people=2;people<=8;people++)if(seat<people){
  room97=(Room97){1,seat,people,8};
  for(unsigned j=0;j<8;j++){
   reset151();full151[0]=j;
   slots[j]=(DWORD)full151;
   int remote=j&&j<people;
   for(int i=-1;i<24;i++){
    U(p+0x134)=i<0?(DWORD)model[0]:(DWORD)variants[i].car;
    pos[1]=0;
    assert(shared(30,driver)==42);
    calls=0;
    assert(shared(9,driver)==42&&calls==1);
    m[13]=pos[1];
    track151(j,p);
    for(unsigned level=0;level<5;level++){
     Request151 q={(DWORD)actor[0],level,5};
     TestDisplay *d=(void*)Event(203,&q);
     assert(q.level==((i>=0&&(level==2||level==3))?1:level));
     if(remote&&level<4){
      assert(d&&d->m[13]>0&&d->m[13]<.05f);
      assert(!memcmp(m,d->m,52)&&m[14]==d->m[14]);
      assert((DWORD)d==(DWORD)Event(203,&q));
     }else assert(!d);
     assert(m[13]==.3f&&pos[1]==.3f);
    }
    Request151 untracked={(DWORD)actor[1],3,5};
    assert(!Event(203,&untracked)&&untracked.level==3);
   }
  }
 }
 room97=(Room97){1,0,2,2};net=0;humans=2;reset151();

 track151(1,p);
 Request151 q={(DWORD)actor[0],3,5};
 assert(!Event(203,&q)&&q.level==1);
 mode=3;enabled=1;cpu91.applied=1;cpu91.models[1]=(DWORD)actor[1];
 other91[1]=(DWORD)model[3];q=(Request151){(DWORD)actor[1],3,5};
 assert(!Event(203,&q)&&q.level==3);
 other91[1]=(DWORD)variants[1].car;
 assert(!Event(203,&q)&&q.level==1);
 clear151(1);q.level=3;
 assert(!Event(203,&q)&&q.level==3);
 // Check active model substitution, retirement and repeated draws.
 room97=(Room97){1,0,2,2};*full151=1;
 slots[1]=(DWORD)full151;
 pos[1]=0;shared(30,driver);shared(9,driver);
 ((float*)(actor[1]+8))[13]=.3f;
 TestDisplay *d=(void*)patchDraw(1,(DWORD)actor[0],(DWORD)actor[1],1,5);
 assert(d&&d->m[13]>0&&d->m[13]<.05f);
 assert(patchDraw(1,(DWORD)actor[0],(DWORD)actor[0],1,5));
 U(world+0x96e0)=2;
 assert(!patchDraw(1,(DWORD)actor[0],(DWORD)actor[1],1,5));
 U(world+0x96e0)=0;
 shared(31,NULL);assert(!patchDraw(1,(DWORD)actor[0],(DWORD)actor[0],1,5));
 net=1;mode=enabled=0;
 cfg25(0);
 assert(bind((DWORD)world,remoteEvent,&patchDraw)==remoteEvent&&!patchDraw);
 track151(1,p);q=(Request151){(DWORD)actor[0],3,5};
 assert(!Event(203,&q)&&q.level==1);
 puts("OK shared Patch 25, single dispatch, 24 imports, native LOD, local/remote, 2-8 humans, AI, split, relay, resets, INI off");
}
