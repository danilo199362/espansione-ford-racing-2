#ifdef NDEBUG
#undef NDEBUG
#endif
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include <math.h>
#include "terrain284.h"

static Ground284 original[19];
static void verify(const Route284 *r){
 for(int i=1;i<=18;i++){
  const Material284 *m=&r->material[i];
  if(!m->prefix[0]){assert(!memcmp(&contacts284[i],&original[i],44));continue;}
  int k=resolve284(r,m->prefix);
  assert(k>0&&k<=18);
  assert(!strcmp(r->material[k].prefix,m->prefix));
  assert(contacts284[k].id==k&&contacts284[k].drag==m->ground.drag);
  assert(contacts284[k].friction==m->ground.friction);
  Ground284 expected=m->ground;
  if((!strncmp(r->tag,"ENG",3)||!strncmp(r->tag,"JAP",3)) &&
     expected.wet>0.f && expected.wet<=.05f)expected.wet=0.f;
  assert(!memcmp(&contacts284[i],&expected,44));
 }
 assert(resolve284(r,"NO_SURFACE")==19);
}
int main(int argc,char **argv){
 memset(original,0,sizeof original);
 if(argc==2){
  assert(load284(argv[1]));
  for(int j=25;j>=0;j--){
   const Route284 *r=select284(stock284.routes[j].tag,original);
   assert(r==&stock284.routes[j]); verify(r);
   if(!strncmp(r->tag,"PACA",4)){
    assert(contacts284[resolve284(r,"SAND_WET_PACIFIC")].drag==4.f);
    assert(contacts284[resolve284(r,"SEA_BED_PACIFIC")].drag==50.f);
    assert(contacts284[resolve284(r,"SEA_SHORE_PACIFIC")].friction==.4f);
    assert(contacts284[resolve284(r,"SAND_PACIFIC_EDGE")].friction==.95f);
   }
  }
  assert(select284("JAPCF",original)&&contacts284[17].wet==0.f&&contacts284[11].wet==1.f);
  assert(select284("ALASCF",original)&&contacts284[17].wet==.01f);
  assert(select284("JAPCR",original)&&contacts284[17].wet==0.f&&contacts284[11].wet==1.f);
  puts("OK all 26 installed surface tables");
 }else{
  Route284 *a=stock284.routes,*b=a+1;
  strcpy(a->tag,"JAPCF");strcpy(b->tag,"ALASCF");
  strcpy(a->material[17].prefix,"TARMAC_JAPAN");
  strcpy(a->material[11].prefix,"STREAM");
  a->material[17].ground.wet=.05f;a->material[11].ground.wet=1.f;
  a->material[17].ground.friction=.91f;
  b->material[17]=a->material[17];
  assert(select284("JAPCF",original)==a && contacts284[17].wet==0 && contacts284[11].wet==1);
  assert(contacts284[17].friction==.91f && a->material[17].ground.wet==.05f);
  assert(select284("ALASCF",original)==b && contacts284[17].wet==.05f);
  memset(&stock284,0,sizeof stock284);selected284=NULL;
  strcpy(a->tag,"TESTF");strcpy(b->tag,"TESTR");
  strcpy(a->material[4].prefix,"GRASS");
  strcpy(a->material[2].prefix,"GRASS_SHORT");
  a->material[4].ground.id=4;a->material[2].ground.id=2;
  a->material[4].ground.drag=1.f;a->material[2].ground.drag=2.f;
  verify(select284("TESTF",original));
  assert(resolve284(a,"grass_short_blend")==2&&resolve284(a,"GRASS_LONG")==4);
  verify(select284("TESTR",original));assert(!contacts284[4].drag);
 }
 assert(!select284("BAYA",original)&&!select284(NULL,original));
 assert(!load284("NOT_A_ROUTE_284"));
 puts("OK material prefixes, separate wheel records and route changes");
}
