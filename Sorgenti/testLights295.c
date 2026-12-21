#define main previous98
#include "testPaint98.c"
#undef main
int main(void){
 DWORD e[2],p[128]={0},w[64]={0};Extra sample={0};
 e[0]=4;e[1]=(DWORD)p;p[0x134/4]=(DWORD)sample.car;
 U(sample.car+0x174)=(DWORD)sample.body;p[0xc8/4]=(DWORD)w;
 char *name=(char*)sample.body+0x58;
 p[0x1b8/4]=0x1234;
 unsigned stock=0,imports=0,reverse=0,tests=0;
 for(unsigned j=0;j<sizeof lens63/sizeof *lens63;j++){
  const Lens63 *l=lens63+j;
  strcpy(name,l->name);
  if(name[0]!='X'||name[1]<'0'||name[1]>'9'){
   enabled=0;assert(lights295((DWORD)e,0)==(DWORD)e);
   stock++;continue;
  }
  imports++;reverse+=l->nw>0;
  assert(l->nr>0&&l->nr<=8&&l->nw<=2);
  for(int m=0;m<3;m++)for(int night=0;night<2;night++)for(int state=0;state<5;state++){
   enabled=1;mode=m?3:0;relay.owner=(DWORD)e;relay.applied=m==2;
   ((BYTE*)w)[0x11]=(state==3)?255:1;
   *(float*)((BYTE*)w+0x34)=(state==1||state==3);
   *(float*)((BYTE*)w+0x38)=state==4;
   ((BYTE*)p)[0x1f5]=state==2;
   DWORD f=lights295((DWORD)e,night?1.f:0.f);
   assert(f==(DWORD)fx63.entity);
   int n=state==3?l->nw:l->nr;

   assert(fabsf(*(float*)(fx63.props+0x1fc/4)-(state&&n?(night?1.f:3.25f):0.f))<.00001f);
   assert(p[0x1b8/4]==0x1234 && l->nf>=2 && l->nf<=10);
   int front=l->nf;
   for(Node63 *a=(Node63*)fx63.props[0x1b8/4];a;a=a->next){
    assert(front>0);
    Light63 *light=a->data;
    assert(!memcmp(light->point,l->front[--front],12));
    float forward=1.f;
    if(!strcmp(name,"X22")){
     assert(l->nf==4);
     forward=front<2?.97f:.96f;
     assert(fabsf(light->point[2]-(front<2?2.10244f:2.10619f))<.0002f);
    }
    assert(light->point[2]>0 && light->direction[2]==forward);
    assert(light->direction[0]==0&&light->direction[1]==0);
    if(!strcmp(name,"X01")){
     assert(l->nf==2 && fabsf(light->point[2]-1.629814f)<1.e-6f);
     assert(fabsf(light->point[0]-(front?.392307f:-.392307f))<1.e-6f);
     assert(fabsf(light->point[1]-1.017508f)<1.e-6f);
    }
    for(int c=0;c<4;c++)assert(light->color[c]==1.f);
    for(int k=0;k<front;k++)assert(memcmp(l->front[front],l->front[k],12));
   }
   assert(!front && fx63.count==l->nf+n);
   for(Node63 *a=(Node63*)fx63.props[0x1c0/4];a;a=a->next){
    assert(n>0);n--;
    Light63 *light=a->data;
    assert(!memcmp(light->point,state==3?l->white[n]:l->rear[n],12));
    assert(light->point[2]<0&&light->direction[2]==-1.f);
    assert(light->color[0]==1.f&&light->color[1]==(state==3)&&light->color[2]==(state==3));
   }
   assert(!n);tests++;
  }
 }
 assert(imports==24&&reverse==17&&stock==35);
 printf("OK 2984: %u front and rear lamp cases, 24 imports, 17 reverse, 35 originals unchanged\n",tests);
 return 0;
}
