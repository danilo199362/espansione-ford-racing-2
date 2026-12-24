// Event 219: the first three Glyph38 entries are a terminated score list.
// The native timer and elimination queue use the additional fields in 0x5340.
typedef struct {
 Glyph38 rows[3];
 float seconds;
 const wchar_t *message;
 float center,height;
 float timerBox[4];
} Hud381;
_Static_assert(sizeof(Glyph38)==16 && sizeof(Hud381)==80,"Drift HUD layout");
static Glyph38 *hud318(unsigned j,const float *box){
 static Hud381 views[2];
 static wchar_t value[2][40],status[2][40];
 if(j>1||!box)return NULL;
 int solo=mode==2,split=!net&&humans==2;
 Driver316 *mp=drivers316+j;
 Drift315 *d=solo?&drift315:&mp->slide;
 unsigned laps=laps316;
 if(!solo&&!laps)return NULL;
 int done=solo?finished:mp->completed>=laps;
 float left=solo?end19-elapsed:limit316-mp->lapTime;
 // 4dc0dd rearranges the inset viewport to left, right, top, bottom.
 int shortView=split&&box[3]-box[2]<.6f;
 // Same top row for the unmodified position and lap counters. Align
 // the score and clock on the second row in each local driving view.
 float x=box[0];
 float y=box[2]+(solo?.010f:shortView?.108f:.135f);
 Hud381 *h=views+j;
 memcpy(h->timerBox,box,sizeof h->timerBox);
 if(!solo)h->timerBox[2]=y;
 h->seconds=fmaxf(left,0.f);
 h->center=split&&!shortView?(box[0]>.25f?.75f:.25f):.5f;
 h->height=shortView?(box[2]>.25f?.66f:.16f):.32f;
 // FR2 owns the fade. Queue a crossed threshold only once per driver.
 h->message=!done&&left>=0&&d->flash>0?praise318(d->notice):NULL;
 if(!solo&&mp->finishNotice){
  h->message=hud77()->finish;mp->finishNotice=0;
 }
 d->notice=0;
 if(solo)swprintf(value[j],40,L"%d/%d  X%d",(int)d->pts,d->goal,d->mult);
 else swprintf(value[j],40,L"%lu PT  X%d",total316(mp),d->mult);
 unsigned count=net?room97.total:2+splitBots316;
 if(done&&!solo&&mp->rank&&mp->rank<=count)swprintf(status[j],40,L"%ls %lu/%u",hud77()->finish,mp->rank,count);
 else if(done)swprintf(status[j],40,L"%ls",!solo?hud77()->finish:!d->win?hud77()->loss:hud77()->finish);
 else if(!solo&&left<0)wcscpy(status[j],L"+0 PT");
 else status[j][0]=0;
 Glyph38 *g=h->rows;
 // Read the live FR2 digit colour, including the native alpha.
 DWORD yellow=0xfffff987u;
#ifndef LAB
 yellow=U(0x79b658);
#endif
 g[0]=(Glyph38){value[j],x,y,yellow};
 g[1]=(Glyph38){status[j][0]?status[j]:NULL,x,y+.036f,left<0?0xffff8855u:0xffffffffu};
 g[2]=(Glyph38){0};
 return g;
}

static void summary318(void){
 if(!diagnostics82||!enabled||!(mode==4||(mode==2&&drift315.active)))return;
 for(int j=0;j<(!net&&humans==2?2:1);j++){
  Driver316 *mp=drivers316+j;
  Drift315 *d=mode==4?&mp->slide:&drift315;
  char line[160];
  snprintf(line,sizeof line,"Drift P%d points=%lu combo=%d lap_peak_deg=%.1f lap_ground_s=%.1f axis=%d",
   j+1,mode==4?total316(mp):(DWORD)d->pts,d->mult,d->peakAngle,d->groundTime,d->axisSign);
  report(line);
 }
}
