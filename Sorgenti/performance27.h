/* Same string key and aligned list layout as the native component loaders. */
static DWORD component27(DWORD db,const char *id){
 if(!db)return 0;
 DWORD node=U(db+8);
 for(int j=0;node&&j<512;j++,node=U(node+12)){
  DWORD d=(node+31)&~15u;
  if(!memcmp((void*)d,id,4))return d;
 }
 return 0;
}
static int apply27(int i,Extra *e){
 static const float mph[24]={
#include "speed27.inc"
 };
 const DWORD tables[]={U(0x52f798),U(0x52f8b4),U(0x52fe5c),U(0x52fa18),U(0x52fa78),U(0x52fa94),U(0x52fa94)};
 static const unsigned offsets[]={0x174,0x178,0x17c,0x188,0x18c,0x198,0x19c};
 char key[4]={'X','0'+i/10,'0'+i%10,0};
 DWORD p[7];
 for(int j=0;j<7;j++){
  if(j==6)key[0]='Y';
  if(!(p[j]=component27(tables[j],key)))return 0;
 }
 /* The native loader fills body+0x6c AFTER selection. Use the same live record. */
 if(memcmp((void*)(p[0]+0x58),(void*)p[0],4))return 0;
 for(int j=0;j<7;j++)U(e->car+offsets[j])=p[j];
 memcpy(e->car+0x14c,mph+i,4);
 return 1;
}
