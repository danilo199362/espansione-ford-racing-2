#include <stddef.h>
// Results use RCRES.UI's title button and two native list boxes.
// The Patch 25.96 board is authoritative even on a LAN client (seat order
// is different from the order of local scene actors). Never re-rank locally.
typedef struct {DWORD seed,points,millis,laps,state;} Mark384;
typedef struct {
 DWORD on,count,laps,seat,humans,network,finished,show;
 DWORD seed,round,humansDone,stamp;
 Mark384 marks[8]; DWORD props[8];
 DWORD boardRound,boardSeed;
 BYTE rank[8],size,arrived,done,pad;
 char tags[8][24];
} Board384;
_Static_assert(offsetof(Board384,show)==28 && offsetof(Board384,rank)==248 &&
 offsetof(Board384,done)==258 && offsetof(Board384,tags)==260,"25.96 standings ABI");
typedef struct {
 const wchar_t *title;
 const wchar_t *pairs[17];
 wchar_t names[8][36],points[8][24];
} Page384;
static Page384 page384;
static Board384 *board384;
static int nativeBoard384,recordStep384;
#ifndef LABX
static Board384 *bindBoard384(void){
 // Both released 25.96 builds use the same renderer but different data
 // locations. Require all four relocated references before using its flag.
 BYTE *p=(BYTE*)GetModuleHandleA("FR2Race21.dll");
 if(!p)return NULL;
 Board384 *(__cdecl *board)(unsigned)=(void*)GetProcAddress((HMODULE)p,"DriftBoard2597");
 if(board)return board(sizeof(Board384));
 if(GetProcAddress((HMODULE)p,"Event")!=(FARPROC)(p+0x7d90))return NULL;
 IMAGE_NT_HEADERS *nt=(IMAGE_NT_HEADERS*)(p+((IMAGE_DOS_HEADER*)p)->e_lfanew);
 if(nt->OptionalHeader.SizeOfImage<0x30000||p[0x2953]!=0xa1||p[0x24fd]!=0x83||
    p[0x24fe]!=0x3d||p[0x250a]!=0x80||p[0x250b]!=0x3d)return NULL;
 DWORD ref[4];int off[]={0x2954,0x24ff,0x250c,0x2971};
 for(int i=0;i<4;i++)memcpy(ref+i,p+off[i],4);
 DWORD addr=ref[0]-4,rva=addr-(DWORD)p;
 if((rva!=0x2f5a8&&rva!=0x2f5a0)||ref[1]!=addr+28||ref[2]!=addr+258||ref[3]!=addr+248)return NULL;
 return (Board384*)addr;
}
#endif
static void row384(Page384 *p,unsigned k){
 p->pairs[2*k]=p->names[k];p->pairs[2*k+1]=p->points[k];
}
static int standings384(const Board384 *b,Page384 *p){
 if(!b||!b->done||b->size!=b->count||b->count<2||b->count>8||
    b->boardRound!=b->round||b->boardSeed!=b->seed||b->seat>=b->count)return 0;
 static const wchar_t *const titles[]={L"STANDINGS",L"ERGEBNIS",L"CLASSEMENT",L"CLASSIFICA",L"CLASIFICACION",L"CLASSIFICACAO",L"POŘADÍ",L"KLASYFIKACJA",L"РЕЗУЛЬТАТЫ"};
 memset(p,0,sizeof *p);p->title=titles[locale77()];
 for(unsigned i=0;i<b->count;i++){
  unsigned k=b->rank[i]-1;
  if(k>=b->count||p->pairs[k*2])return 0;
  wchar_t name[25]={0};
  for(unsigned n=0;n<24&&b->tags[i][n];n++){
   unsigned char c=b->tags[i][n];name[n]=c>=32?c:' ';
  }
  swprintf(p->names[k],36,L"%u.  %ls",k+1,name);
  if(b->arrived&(1u<<i))swprintf(p->points[k],24,L"%lu PT",b->marks[i].points);
  else wcscpy(p->points[k],L"DNF");
  row384(p,k);
 }
 return 1;
}
static int passBook388;
static int passSolo388(void){
 return mode==2&&!picked315&&!drift315.active&&!net&&humans==1&&!playing303();
}
static Page384 *open384(void){
 recordStep384=0;nativeBoard384=0;
 if(picked315==2&&standings384(board384,&page384)){
  nativeBoard384=1;board384->show=0;
  return &page384;
 }
 // Retiring skips the timed finish and still opens RCRES. Showing
 // the saved list must never make this attempt eligible for Event 315.
 if(passBook388&&passSolo388()){
  recordStep384=1;return NULL;
 }
 if(picked315==1&&drift315.active&&!net&&humans==1&&!playing303()){
  recordStep384=1;
  report(finished?"Drift solo results: completed":"Drift solo results: retired");
 }
 return NULL;
}
#include "Records386.h"
static Records386 records386;
static Records386 *records384(void){
 if(recordStep384!=1||net||humans!=1||playing303())return NULL;
 if(passBook388&&passSolo388()){
  recordStep384=2;records386.retired=!finished;
  if(!finished)records386.list.highlight=-1;
  return &records386;
 }
 if(!drift315.active||picked315!=1)return NULL;
 recordStep384=2;
 records386.retired=!finished;
 for(int k=0;k<5;k++){
  Entry386 *r=&records386.list.rows[k];
  if(!drift315.best[k]||r->points!=drift315.best[k])r->car[0]=0;
  r->points=drift315.best[k];
 }
 if(!finished)records386.list.highlight=-1;
 report("Drift solo records: HIGH.UI");
 return &records386;
}
