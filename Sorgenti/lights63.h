// Temporary input for FR2's light submitter. No changes to the car or scene lists.
typedef struct {
 char name[20];int nf,nr,nw;float front[10][3],rear[8][3],white[2][3];
} Lens63;
static const Lens63 lens63[]={
#include "positions64.h"
};
typedef struct {float point[4],direction[4],unused[4],color[4];} Light63;
typedef struct Node63 {Light63 *data;DWORD state;struct Node63 *next;} Node63;
static struct {
 DWORD entity[2],props[128];
 Node63 node[20];
 Light63 light[20];
 int count;
} fx63;
static void list63(int offset,const float (*points)[3],int count,int white,int forward){
 Node63 *head=NULL;
 for(int k=0;k<count&&fx63.count<20;k++){
  int n=fx63.count++;
  Light63 *l=fx63.light+n;
  memcpy(l->point,points[k],12);
  l->direction[2]=forward?1.f:-1.f;
  l->color[0]=l->color[3]=1.f;
  l->color[1]=l->color[2]=white?1.f:0.f;
  fx63.node[n]=(Node63){l,0,head};head=fx63.node+n;
 }
 fx63.props[offset/4]=(DWORD)head;
}
static DWORD lights295(DWORD entity,float strength){
 if(!entity||U(entity)!=4)return entity;
 DWORD props=U(entity+4);
 if(!props)return entity;
 DWORD w=U(props+0xc8),car=U(props+0x134);
 if(!w||!car||!U(car+0x174))return entity;
 const char *name=(const char*)U(car+0x174)+0x58;
 const Lens63 *l=NULL;
 for(int i=0;i<sizeof lens63/sizeof *lens63;i++)
  if(!_strnicmp(name,lens63[i].name,20)){l=lens63+i;break;}
 if(!l)return entity;
 int reverse=*(BYTE*)(w+0x11)==255;
 int swapped=enabled&&mode==3&&((relay.applied&&entity==relay.owner)||(cpu91.applied&&entity==cpu91.owner));
 if(enabled&&mode==3&&soloGrid291&&!swapped)
  for(int j=2;j<8;j++)if(runner97(j)->applied&&runner97(j)->owner==entity){swapped=1;break;}
 int imported=l->name[0]=='X'&&l->name[1]>='0'&&l->name[1]<='9';
 if(!swapped&&!imported)return entity;
 fx63.entity[0]=4;fx63.entity[1]=(DWORD)fx63.props;
 fx63.count=0;
 // Imports use their own front lamps also before a Relay handover.
 // A donor list can contain duplicate points or omit entire lens pairs.
 // FR2 still controls track strength, the light transform and projection.
 list63(0x1b8,l->front,l->nf,1,1);
 // Only the four recessed GT-R projectors. The native renderer raises
 // the view/direction dot product to the 16th power for its main flare.
 // Narrow that flare, especially under the upper lip. Retain the track
 // intensity, colour and direction axis, and leave all rear lights alone.
 if(!strcmp(l->name,"X22"))
  for(int j=0;j<fx63.count;j++)
   fx63.light[j].direction[2]=fx63.light[j].point[1]>.61f?.96f:.97f;
 // Sources have BRAKELIGHTS but no separate REARLIGHTS effect.
 fx63.props[0x1bc/4]=0;
 if(reverse)list63(0x1c0,l->white,l->nw,1,0);
 else list63(0x1c0,l->rear,l->nr,0,0);
 float intensity=*(float*)(props+0x1fc);
 int brake=*(float*)(w+0x34)>.01f||*(float*)(w+0x38)>.01f;
 // The native signal includes the brake state of AI and remote cars.
 // Leave the FR2 branch (including native Relay cars) unchanged.
 if(imported){
  brake=brake||*(BYTE*)(props+0x1f5)||braking59((BYTE*)props,(BYTE*)w);
  if(!brake&&!(intensity>0.f&&intensity<=1.f))intensity=0.f;
 }
 *(float*)(fx63.props+0x1fc/4)=reverse?(l->nw?1.f:0.f):(l->nr?(brake?1.f:intensity):0.f);
 // FR2 multiplies rear intensity by max(.20, track strength).
 // Compensate on this copy only. Peak stays at or below 1.0 after projection.
 if(imported&&strength<.65f){
  float scale=strength>.2f?strength:.2f;
  *(float*)(fx63.props+0x1fc/4)*=.65f/scale;
 }
 return (DWORD)fx63.entity;
}
static DWORD lights63(DWORD entity){
#if defined(LABX) || defined(LAB)
 return lights295(entity,1.f);
#else
 return lights295(entity,*(const float*)0x746db4);
#endif
}
