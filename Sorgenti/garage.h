/* The LAN catalog points to these same local nodes. Original database nodes and save indices stay unchanged. */
typedef struct __attribute__((aligned(16))) {
 BYTE node[16],car[0x1a0],body[0x70];
} Extra;
#include "engine88.h"
static unsigned ready27;
static Extra variants[24];
static const struct {int donor,category;const char *shape;const wchar_t *title;} specs[]={
#include "models.inc"
};
#include "performance27.h"
static unsigned char colour24[24],splitColours98[2][24];
static int splitPaint98(void){
 if(raceBase&&U(raceBase+0x1030))return 0;
 DWORD ctx=U(0x52c5d0);
 return ctx&&(U(ctx+0xb80)==3||U(ctx+0x58)==2);
}
// Both the initial grid (62) and focus (82) must consult the same player.
// Grid population may run before FR2 selects the first card.
static BYTE *menuColour982(int i){
 DWORD player=U(0x52c988);
 return player<2&&splitPaint98()?&splitColours98[player][i]:&colour24[i];
}
static int count24(int i){
 return (i==0||i==8||i==16||i==17||i==20||i==22)?1:4;
}
static const char *format98[]={"%s\\paintD.dxt","%s\\paintA.dxt","%s\\paintB.dxt","%s\\paintC.dxt"};
static const char *paint24(const char *folder){
 if(!folder)return NULL;
 const char *name=folder;
 for(const char *p=folder;*p;p++)if(*p==92||*p=='/')name=p+1;
 if((*name!='X'&&*name!='x')||name[1]<'0'||name[1]>'2'||name[2]<'0'||name[2]>'9'||name[3])return NULL;
 int i=(name[1]-48)*10+name[2]-48;
 if(i>=24||count24(i)==1)return NULL;
 return format98[colour24[i]];
}
static DWORD gallery[15],countGallery,groupGallery,pageGallery,vintageGallery;
static const wchar_t *vintageTitle(void){
 static const wchar_t *n[]={L"VINTAGE",L"HISTORISCH",L"HISTORIQUES",L"STORICHE",L"HISTORICOS",L"HISTORICOS",L"HISTORICKÉ",L"ZABYTKOWE",L"РЕТРО"};
 return n[locale77()];
}
static int variantId(void *p){
 for(int i=0;i<24;i++)if(p==variants[i].car)return i;
 return -1;
}
static DWORD garage(int action,void *arg){
 if(action==80)return (DWORD)paint24(arg);
 if(action==81||action==82){
  int i=variantId(arg);if(i<0)return 0;
  BYTE *choice=menuColour982(i);
  if(action==81&&U(0x52c98c)<(DWORD)count24(i))*choice=(BYTE)U(0x52c98c);
  colour24[i]=*choice;
  return *choice+1;
 }
 if(action==65)return (DWORD)vintageTitle();
 if(action==66){pageGallery=0;groupGallery=0;return 0;}
 if(action==67){
  if(vintageGallery||groupGallery==0||groupGallery>=5)return 0;
  pageGallery^=1;return 1;
 }
 if(action==61){
  for(int j=0;j<countGallery;j++)if(gallery[j]==(DWORD)arg)return j+1<countGallery?gallery[j+1]:0;
  return 0;
 }
 if(action==64){
  if(vintageGallery)return (DWORD)vintageTitle();
  if(pageGallery)return (DWORD)L"FORD RACING 3";
  return 0;
 }
 if(action==62||action==63){
  int i=variantId(arg);if(i<0)return 0;
  if(action==63)return (DWORD)specs[i].title;
  static char path[64];
  sprintf(path,"GRAPHICS\\GAME\\MATRIX\\X%02d%c.PSD",i,"DABC"[*menuColour982(i)]);
  return (DWORD)path;
 }
 DWORD g=(DWORD)arg&255;
 int history=((DWORD)arg&256)!=0;
 if(groupGallery!=g||vintageGallery!=history)pageGallery=0;
 vintageGallery=history;groupGallery=g;
 countGallery=0;
 DWORD db=U(0x52f8b8);
 if(!db||U(db+4)!=35||g<1||g>5)return 0;
 DWORD orig[35]={0},q=U(db+8);int n=0;
 for(;q&&n<35;n++,q=U(q+12)){
  DWORD d=(q+31)&~15u;
  if(U(q)!=n||*(BYTE*)d!=n)return 0;
  orig[n]=q;
  if(!history&&U(d+0x140)==g&&countGallery<15)gallery[countGallery++]=q;
 }
 if(n!=35||q)return 0;
 int base=countGallery;
 if(pageGallery)countGallery=0;
 for(int i=0;i<24&&countGallery<15;i++){
  if(specs[i].category!=(history?0:g))continue;
  DWORD source=orig[specs[i].donor],d=(source+31)&~15u;
  BYTE *body=(BYTE*)U(d+0x174);
  if(!body||_strnicmp((char*)body+0x58,specs[i].shape,20))continue;
  Extra *e=&variants[i];
  memcpy(e->node,(void*)source,16);memcpy(e->car,(void*)d,0x1a0);
  memcpy(e->body,body,0x70);
  sprintf((char*)e->body+0x58,"X%02d",i);
  U(e->car+0x174)=(DWORD)e->body;U(e->car+0x140)=g;
  if(!e->car[0x22]||e->car[0x22]>4)continue;
  e->car[0x22]=count24(i);
  for(int z=0;z<4;z++)U(e->car+0x4c+20*z)=U(e->car+0x4c);
  for(int z=0;z<4;z++)sprintf((char*)e->car+0x3c+20*z,"X%02d%c",i,"DABC"[z]);
  attach88(i,e->car);
  if(apply27(i,e)){ready27|=1u<<i;instruments262(i,e->car,orig);}else ready27&=~(1u<<i);
  gallery[countGallery++]=(DWORD)e;
 }
 if(!countGallery){pageGallery=0;vintageGallery=0;countGallery=base;}
 return countGallery?gallery[0]:0;
}
