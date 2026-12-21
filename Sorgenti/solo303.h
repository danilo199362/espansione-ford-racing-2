/* Companion to the PC 2004 input replay. The native time accelerator
   replays the physics step order, not the wall time or the draw count.
   Keep the last race in RAM. No game pointers are kept across loads. */
enum { N303=256, PAGES303=1024, STRIDE303=4 };
typedef struct {
 float xyz[3],velocity[3],rotation[3][3],spin[3],matrix[16],path;
 DWORD sector;
 BYTE lap;
} Pose303;
typedef struct { Ghost97 ghost; BYTE turbo,held,exchange,lap; } Keys303;
typedef struct { Keys303 key[N303];Pose303 pose[N303/STRIDE303]; } Page303;
typedef struct { Page303 *page[PAGES303];unsigned count,read; } Lane303;
typedef struct {
 Lane303 lane[8];
 char track[16];
 int event,n,back,same,laps;
 DWORD rotation,paint;
 int active,play,full;
} Tape303;
static Tape303 tape303;
static void discard303(void){
 for(int i=0;i<8;i++){
  Lane303 *l=tape303.lane+i;
  for(unsigned k=0;k<PAGES303&&l->page[k];k++)HeapFree(GetProcessHeap(),0,l->page[k]);
 }
 memset(&tape303,0,sizeof tape303);
}
static DWORD native303(void){
 // 4D68B0 reads the request at +8 (1 even before the grid loads).
 // 4D6890 reads the transport at +12 (2 record, 3 playback).
#if defined(LABX) && !defined(TEST303)
 return 0;
#else
 return U(0x52febc);
#endif
}
static void begin303(const char *track,int back){
 DWORD p=native303();
 tape303.active=0;
 if(!p||net||humans!=1||!enabled||mode<1||mode>3){discard303();return;}
 if(U(p+8)==1||U(p+12)==3){
  if(tape303.event!=mode||tape303.back!=back||tape303.n!=segments||
     strcmp(tape303.track,track)||!tape303.lane[0].count)return;
  for(int j=0;j<8;j++)tape303.lane[j].read=0;
  tape303.active=tape303.play=1;
  if(mode==3){
   same292=tape303.same;
   relayLaps22=tape303.laps;
  }
  report("Solo replay: restoring race inputs and checkpoints");
  return;
 }
 discard303();
 tape303.event=mode;tape303.n=segments;tape303.back=back;
 tape303.same=same292;tape303.laps=relayLaps22;
 snprintf(tape303.track,sizeof tape303.track,"%.15s",track);
 tape303.active=1;
}
static int playing303(void){return tape303.active&&tape303.play;}
static DWORD seed303(DWORD *saved,DWORD fresh){
 if(!tape303.active)return fresh;
 if(tape303.play)return *saved;
 return *saved=fresh;
}
// Same transforms and velocities as FR2's physical slot, plus the
// display matrix used to record the first-lap line for the Relay ghost.
static void pose303(Pose303 *s,BYTE *b,BYTE *p,int restore){
#define FIELD303(a,x) do{if(restore)memcpy(x,&(a),sizeof(a));else memcpy(&(a),x,sizeof(a));}while(0)
 FIELD303(s->xyz,b+0x5e8);
 FIELD303(s->velocity,b+0x638);
 FIELD303(s->spin,b+0x588);
 for(int i=0;i<3;i++)FIELD303(s->rotation[i],b+0x24+16*i);
 FIELD303(s->matrix,p+0x14);
 FIELD303(s->path,p+0x68);
 FIELD303(s->sector,p+0x10);
 if(restore)p[0x12e]=s->lap;else s->lap=p[0x12e];
#undef FIELD303
}
static Keys303 *step303(unsigned j,BYTE *body,BYTE *props){
 if(!tape303.active||j>=8||!enabled||net||humans!=1||mode!=tape303.event)return NULL;
 DWORD p=native303();
 int play=tape303.play;
 if(!p||U(p+12)!=(play?3u:2u))return NULL;
 Lane303 *l=tape303.lane+j;
 unsigned t=play?l->read:l->count,k=t/N303,i=t%N303;
 if(play){
  if(t>=l->count)return NULL;
  l->read++;
 }else{
  if(tape303.full)return NULL;
  if(k>=PAGES303||(!i&&!(l->page[k]=HeapAlloc(GetProcessHeap(),HEAP_ZERO_MEMORY,sizeof(Page303))))){
   tape303.full=1;report("Solo replay: checkpoint limit, native input fallback");return NULL;
  }
  l->count++;
 }
 Page303 *page=l->page[k];
 if(!(i%STRIDE303))pose303(&page->pose[i/STRIDE303],body,props,play);
 return &page->key[i];
}


// Sample just before swap57. The replay still simulates drafting, but a
// rounding difference must never commit a different reserve or change tick.
// Use only the value fields of the existing compact ghost representation.
static void handover303(Keys303 *frame,Relay91 *r){
 if(!frame)return;
 if(!playing303()){
  frame->ghost=encode97(r);
  frame->exchange=r->active?2:1;
  frame->lap=(BYTE)r->lap;
  return;
 }
 if(!frame->exchange||frame->lap<1||frame->lap>relayLaps22||
    frame->ghost.leg>=relayLaps22)return;
 int active=frame->exchange==2;
 int prior=r->completed;
 r->completed=frame->ghost.leg;
 if(active&&frame->ghost.active){
  // Decode into a clean value so a rounded axis cannot disturb the
  // locally generated pose if the native frame has no valid basis.
  Relay91 sample={0};
  if(accept97(&sample,&frame->ghost))r->lead=sample.lead;
 }else r->lead.valid=0;
 r->active=active;r->lap=frame->lap;
 if(!active){r->marker=0;r->left=r->bar=0;}
 if(r==&relay&&prior!=r->completed){
  score=r->completed;holder=score%2;baton=score;
 }
}
