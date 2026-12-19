// Optional 32-bit integration test. Pass the installed Engines88.dat as argv[1].
#define main suite83
#include "test83.c"
#undef main
int main(int argc,char **argv){
 assert(argc==2&&read88(argv[1]));
 static Native88 sounds[35],before[35];
 for(int i=0;i<35;i++){
  Native88 *n=&sounds[i];
  n->bank=i%8;n->sample[10]=47;n->sample[7]=42;n->volume[10]=0.40f;
  U(list[i].car+0x180)=(DWORD)n;
 }
 memcpy(before,sounds,sizeof before);
 suite83();
 for(int i=0;i<24;i++)assert(U(variants[i].car+0x180)==(DWORD)&sounds[specs[i].donor]);
 engines88=1;
 matrix84();
 for(int i=0;i<24;i++){
  Native88 *a=active88+i;
  assert(U(variants[i].car+0x180)==(DWORD)a);
  assert(a->bank==profiles88[i].bank&&a->pitch==profiles88[i].pitch);
  assert(a->sample[10]==47&&a->volume[10]==0.40f);
  for(int j=0;j<5;j++){
   assert(a->sample[2+j]==first88(a->bank)+4-j);
   assert(a->volume[2+j]>0&&a->rpm[2+j]>0);
  }
  printf("X%02d bank %lu idle %lu pitch %.3f\n",i,a->bank,a->sample[6],a->pitch);
 }
 assert(active88[0].bank==26&&active88[1].bank==27&&active88[13].bank==7&&active88[19].bank==29);
 assert(!memcmp(before,sounds,sizeof before));
 assert(!first88(0)&&first88(2)<0&&first88(30)<0);
 puts("OK 24 sound profiles, native fallback, no donor mutations");
 return 0;
}
