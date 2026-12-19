// Compare the thumbnail the menu requests before focus, the profile on focus,
// the subsequent button updates and the paint file used to start a race.
#define main previousPaint
#include "testPaint98.c"
#undef main

static int check982(int i,int p,int step,int before){
 BYTE *car=variants[i].car;
 char want[80];
 sprintf(want,"GRAPHICS\\GAME\\MATRIX\\X%02d%c.PSD",i,"DABC"[p]);
 const char *path=(const char*)Event(62,car);
 if(!path||strcmp(path,want)){
  fprintf(stderr,"X%02d player %lu step %d before focus %d expected %s got %s\n",i,U(0x52c988),step,before,want,path?path:"(null)");
  return 0;
 }
 if(before)return 1;
 char folder[50];sprintf(folder,"3ddata\\cars\\X%02d",i);
 const char *fmt=(const char*)Event(80,folder);
 return !strncmp(want+21,(const char*)car+0x3c+20*p,4)&&fmt&&fmt[8]=="DABC"[p];
}
int main(void){
 baseEvent=query98;raceBase=(DWORD)world;ctx98=(DWORD)context98;
 for(int i=0;i<24;i++)for(int p=0;p<count24(i);p++)
  sprintf((char*)variants[i].car+0x3c+20*p,"X%02d%c",i,"DABC"[p]);
 for(int split=0;split<=1;split++){
  U(ctx98+0xb80)=split?3:0;
  memset(colour24,0,sizeof colour24);
  int checks=0,errors=0;
  for(int i=0;i<24;i++){
   if(count24(i)!=4)continue;
   int selected[2]={0};
   BYTE *car=variants[i].car;
   for(int turn=0;turn<8;turn++){
    unsigned who=split?(turn&1):0;U(0x52c988)=who;
    int p=selected[who];
    U(0x52c98c)=0;
    if(!check982(i,p,turn,1))errors++;
    if(!(Event(82,car)==p+1))return 2;
    U(0x52c98c)=p;
    if(!check982(i,p,turn,0))return 2;
    for(int k=0;k<33;k++){
     p=(p+1)%4;U(0x52c98c)=p;
     if(!(Event(81,car)==p+1))return 2;
     if(!(check982(i,p,k,0)))return 2;
     checks++;
    }
    selected[who]=p;
   }
  }
  printf("split=%d updates=%d grid mismatches=%d\n",split,checks,errors);
  if(errors)return 1;
 }
 return 0;
}
