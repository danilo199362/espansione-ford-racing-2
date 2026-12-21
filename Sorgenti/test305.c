#define main legacy305
#include "testModels91.c"
#undef main
static BYTE rigid305[0x800],touch305[4*0x104];
static Display305 remote;
static int missing305;
static float slope305;
static int plane305(float x,float z,float *h,float *n,void *cache){
 assert(cache&&U(cache)==0);
 *h=2+x*slope305; n[0]=-slope305;n[1]=1;n[2]=0;
 return !missing305;
}
static DWORD __cdecl filter305(unsigned j,DWORD origin,DWORD live,DWORD level,DWORD cnt){
 if(j!=1)return 0;
 memcpy(remote.m,(void*)(live+8),64);remote.m[12]+=.09f;remote.m[13]+=.01f;
 return (DWORD)&remote;
}
static void step305(int j,BYTE *p,int ticks){
 track151(j,p);
 for(int n=0;n<ticks;n++)sample305(j,p,rigid305,1.f/60.f);
}
int main(void){
 raceBase=(DWORD)world;baseEvent=empty91;probe994=plane305;patchDraw=filter305;
 U(rigid305+0x6d8)=(DWORD)touch305;
 for(int i=0;i<4;i++)touch305[0x104*i+0x74]=1;
 BYTE *p=props91[0];U(p+0xcc)=(DWORD)actor[0];
 float *m=(float*)(p+0x14);
 int count=0;
 for(int kind=0;kind<4;kind++)for(unsigned j=0;j<8;j++){
  init(3,240);reset151();net=kind>=2;humans=kind==1?2:1;
  mode=kind==0?0:3;enabled=mode==3;room97=(Room97){1,kind==3,2,8};
  Relay91 *r=runner97(j);
  for(int id=0;id<24;id++){
   char key[5];snprintf(key,sizeof key,"X%02d",id);
   const Hub60 *h=find60(key);assert(h);
   for(int sign=-1;sign<=1;sign++){
    unsigned leg=mode?(id%2+1):0;
    DWORD car=(DWORD)variants[id].car,live=(DWORD)actor[leg];
    r->applied=leg;r->models[leg]=live;legs97(j)[leg]=car;U(p+0x134)=car;
    slope305=.22f*sign;float c=1.f/sqrtf(1+slope305*slope305);
    memset(m,0,64);m[0]=m[5]=c;m[1]=slope305*c;m[4]=-m[1];m[10]=m[15]=1;
    m[13]=2.f+.12f;
    memcpy((void*)(live+8),m,64);
    BYTE before[0x300],raw[sizeof rigid305],tyres[sizeof touch305];
    memcpy(raw,rigid305,sizeof raw);memcpy(tyres,touch305,sizeof tyres);memcpy(before,p,sizeof before);
    step305(j,p,90);
    Request151 q={live,3,5};
    Display305 *d=(void*)draw151(&q);
    assert(d&&q.level==1&&rides305[j].id==id);
    float offset=net&&j==1?.01f:0;
    assert(fabsf(d->m[12]-(net&&j==1?.09f:0))<.0001f);
    for(int k=0;k<4;k++){
     float gap=(d->m[13]-offset-2)*c+h->xyz[k][1]-support305[id][k];
     assert(fabsf(gap)<.006f);
    }
    float y=d->m[13];
    assert(draw151(&q)==(DWORD)d&&d->m[13]==y&&!memcmp(m,(void*)(live+8),64));
    assert(!memcmp(raw,rigid305,sizeof raw)&&!memcmp(tyres,touch305,sizeof tyres)&&!memcmp(before,p,sizeof before));
    // Preserve a jump without learning a new offset.
    touch305[0x74]=0;m[13]+=2;memcpy((void*)(live+8),m,64);step305(j,p,60);
    assert(draw151(&q)==(DWORD)d&&fabsf(d->m[13]-y-2)<.0001f);touch305[0x74]=1;
    // Changing back to an original car clears the old offset.
    U(p+0x134)=legs97(j)[leg]=(DWORD)model[0];
    step305(j,p,1);q.level=3;
    assert(draw151(&q)==(offset?(DWORD)&remote:0)&&q.level==3);
    assert(!rides305[j].drop);
    count++;
   }
  }
 }
 reset151();net=enabled=0;slope305=0;missing305=1;
 U(p+0x134)=(DWORD)variants[11].car;m[13]=2.115f;
 step305(0,p,80);assert(!rides305[0].drop);
 missing305=0;m[0]=m[5]=1;m[1]=m[4]=0;m[13]=2;
 step305(0,p,80);assert(fabsf(rides305[0].drop)<.001f);
 m[13]=2.115f;step305(0,p,80);assert(fabsf(rides305[0].drop-.115f)<.001f);
 m[13]=2.8f;step305(0,p,80);assert(fabsf(rides305[0].drop-.115f)<.001f);
 clear151(0);assert(!rides305[0].drop);
 used98=1;skins98[0].index=14;
 assert(model305((DWORD)skins98[0].visual.car)==14);
 printf("OK 305: ride %d poses, 24 imports, four wheels, banks, LOD, repeated draw, air, swaps, LAN smoothing, stock reset\n",count);
}
