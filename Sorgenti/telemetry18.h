/* Local, bounded per process. No pointers retained between physics callbacks. */
static FILE *trace18;
static char traceBuf18[65536],traceName18[MAX_PATH],track18[16];
static unsigned race18,part18,bytes18,mark18,held18;
static DWORD flush18,started18;
static LARGE_INTEGER freq18;
static int stop18,vehicle18;
typedef struct { double last,prev,maxgap; float x,y,z,vx,vy,vz; int key,boost; } Sample18;
static Sample18 samples18[8];
// Snapshots live for one physics callback only. Never change the car or its AI.
typedef struct { BYTE *drive; float power,speed,basePower,baseSpeed; } Pace397;
typedef struct { double elapsed; int model,role; DWORD round; } Window397;
static Window397 windows397[8];
static DWORD native397;
static float speed397(const BYTE *body){
 const float *v=(const float*)(body+0x638);
 return sqrtf(v[0]*v[0]+v[1]*v[1]+v[2]*v[2]);
}
static Pace397 before397(void *entity){
 BYTE *p=((BYTE**)entity)[1],*w=p?*(BYTE**)(p+0xc8):NULL;
 BYTE *b=w?*(BYTE**)w:NULL;
 if(!b||*b>=8||U(0x78e7c0+*b*0x14c)!=(DWORD)b)return (Pace397){0};
 return (Pace397){w,*(float*)(w+0xf4),speed397(b),0,0};
}
static int model397(DWORD car){
 if(!car)return -1;
 int id=variantId((void*)car);
 if(id>=0)return 100+id;
 DWORD db=U(0x52f8b8);
 if(db&&U(db+4)==35){
  DWORD q=U(db+8);
  for(int i=0;q&&i<35;i++,q=U(q+12))if(((q+31)&~15u)==car)return i;
 }
 return -1;
}
static float step397(void){
 DWORD bits=U(0x52e810);float dt;memcpy(&dt,&bits,sizeof(dt));return dt;
}
static double now18(void){
 LARGE_INTEGER n;QueryPerformanceCounter(&n);
 return (double)n.QuadPart*1000.0/freq18.QuadPart;
}
static void open18(void){
 if(!diagnostics82||stop18||trace18)return;
 if(!started18){
  if(!QueryPerformanceFrequency(&freq18)){stop18=1;return;}
  started18=GetTickCount()|1;
  CreateDirectoryA("FR2Mod\\Telemetry",NULL);
 }
 snprintf(traceName18,sizeof traceName18,"FR2Mod\\Telemetry\\FR2-%lu-%lu-%u.csv",started18,GetCurrentProcessId(),part18%2);
 trace18=fopen(traceName18,"wb");
 if(!trace18){stop18=1;report("Telemetry open failed");return;}
 setvbuf(trace18,traceBuf18,_IOFBF,sizeof traceBuf18);
 bytes18=0;
 fputs("tick_ms,race,track,mode,player_model,event,marker,slot,dt_ms,max_callback_gap_ms,physics_s,segment,progress,x,y,z,vx,vy,vz,kmh,delta_v_mps,step_m,boost_command,turbo_active,turbo_remaining_s,static_uv_draws,flags,passes,clean_run,bonus_s,penalty_s,time_left,gear,rpm,clutch_rpm,ratio,shift_timer,accelerator,grid_hold,import_id,peak_up_dv,trim_mps,wheels_down,surface_mask,air_s,wet_s,extra_down_mps,side_trim_total_mps,native_mode,engine_level,super_hard,reverse,control_type,model_id,lap_raw,path_fraction,duel_round_raw,active_rival,power_in,power_base,power_out,kmh_in,kmh_base,sim_interval_s,accel_mps2,sample_ms\n",trace18);
}
static void flushTrace18(void){
 if(!trace18)return;
 flush18=GetTickCount();
 if(fflush(trace18)||ferror(trace18)){fclose(trace18);trace18=NULL;stop18=1;return;}
 if(bytes18>=16*1024*1024){fclose(trace18);trace18=NULL;part18++;open18();}
}
static void event18(const char *event){
 if(!trace18)return;
 int n=fprintf(trace18,"%lu,%u,%s,%d,%d,%s,%u,,,,,,,,,,,,,,,,,,,%lu,0,,,,,,,,,,,,,,,,,,,,,,%lu,,,,,,,,,,,,,,,,,\n",
 GetTickCount(),race18,track18,mode,vehicle18,event,mark18,U((raceBase+0x903c)),native397);
 if(n>0)bytes18+=n;
 flushTrace18();
}
static void begin18(DWORD ctx){
 memset(windows397,0,sizeof windows397);native397=ctx?U(ctx):0;
 memset(samples18,0,sizeof samples18);race18++;mark18=held18=0;U((raceBase+0x903c))=0;
 DWORD node=ctx?U(ctx+0xc28):0;
 int id=node?variantId((void*)((node+31)&~15u)):-1;
 vehicle18=id<0?-1:100+id;
 if(id<0&&node){
  DWORD db=U(0x52f8b8);
  if(db&&U(db+4)==35){
   DWORD q=U(db+8);
   for(int i=0;q&&i<35;i++,q=U(q+12))if(q==node){vehicle18=i;break;}
  }
 }
 const char *name=(const char*)U((raceBase+0x900c));
 if(!name&&ctx)name=(const char*)(ctx+8);
 strcpy(track18,"FR2");
 if(name&&*name){
  int i=0;
  while(i<8&&((name[i]>='A'&&name[i]<='Z')||(name[i]>='0'&&name[i]<='9')||name[i]=='_'))i++;
  if(i){memcpy(track18,name,i);track18[i]=0;}
 }
 open18();event18("begin");
}
static void sample18(unsigned j,BYTE *props,BYTE *body,int cmd,void *entity,const Pace397 *pace){
 if(!trace18||j>=8)return;
 double now=now18();
 Sample18 *s=samples18+j;
 Window397 *win=windows397+j;
 DWORD round=native397==8?U(0x7853a8):0;
 int rival=native397==8&&U(0x7853f0)==(DWORD)entity;
 int model=model397(U(props+0x134));
 float stepSec=step397();
 if(win->round!=round||win->model!=model||win->role!=rival||now-s->prev>250||!(stepSec>0&&stepSec<=.25f)){
  memset(s,0,sizeof *s);win->elapsed=0;
 }
 win->round=round;win->model=model;win->role=rival;
 if(s->last)win->elapsed+=stepSec;
 double gap=s->prev?now-s->prev:0;
 s->prev=now;if(gap>s->maxgap)s->maxgap=gap;
 int first=!s->last;
 double dt=first?0:now-s->last;
 int boost=enabled&&mode==1?cars[j].boosting:-1;
 int pressed=0;
 if(!j){
  int k=(GetAsyncKeyState(VK_F9)&0x8000)!=0;
  if(k&&!held18){
   DWORD pid=0;GetWindowThreadProcessId(GetForegroundWindow(),&pid);
   if(pid==GetCurrentProcessId()){mark18++;pressed=1;event18("mark");
    if(enabled&&mode==3&&relay.owner==U(0x785290)){
     audit65(props);
     char line[230];
     snprintf(line,sizeof line,"F9 #%u relay lap %d player/CPU legs %lu/%lu left %.2f/%.2f quality %.2f/%.2f ghosts kmh %.1f/%.1f marker %.3f %.3f",
      mark18,relay.lap,relay.applied+1,cpu91.applied+1,relay.left,cpu91.left,relay.quality,cpu91.quality,
      relay.active?3.6f*relay.speed:0,cpu91.active?3.6f*cpu91.speed:0,relay.markerX,relay.markerY);
     report(line);
    }
    if(enabled&&mode==3&&relay.applied){
     DWORD front=U(0x78e88c),rear=U(0x78e894);
     char line[180];
     snprintf(line,sizeof line,"F9 #%d leg=%lu mass=%.1f radius_m=%.3f/%.3f brake=%d reverse=%d last_lit_parts=%d view=%04x vy=%.3f",
      (int)mark18,relay.applied+1,*(float*)(body+12),front?*(float*)(front+0x28):0,rear?*(float*)(rear+0x28):0,
      relay.braking,relay.reverse,relay.brakeParts,relay.view63,*(float*)(body+0x63c));
     report(line);
    }}
  }
  held18=k;
 }
 if(!first&&dt<49.5&&!pressed&&s->boost==boost&&s->key==cmd)return;
 if(!trace18)return;
 float *p=(float*)(body+0x5e8),*v=(float*)(body+0x638);
 float x=p[0],y=p[1],z=p[2],vx=v[0],vy=v[1],vz=v[2];
 float speed=sqrtf(vx*vx+vy*vy+vz*vz);
 float dx=x-s->x,dy=y-s->y,dz=z-s->z,ax=vx-s->vx,ay=vy-s->vy,az=vz-s->vz;
 float step=first?0:sqrtf(dx*dx+dy*dy+dz*dz),dv=first?0:sqrtf(ax*ax+ay*ay+az*az);
 unsigned flags=(s->maxgap>80?1:0)|(dv>6?2:0)|(fabsf(vy)>6?4:0)|(step>5+speed*dt*.002?8:0)|(!isfinite(speed+x+y+z)?16:0);
 BYTE *drive=*(BYTE**)(props+0xc8);
 DWORD q=U(props+0x10);
 // Keep the location of deliberate F9 marks when the two sample files roll over.
 if(pressed){
  char msg[224];
  snprintf(msg,sizeof msg,"F9 session=%lu-%lu race=%u mark=%u track=%.8s reverse=%d segment=%lu xyz=%.3f,%.3f,%.3f kmh=%.1f",
   started18,GetCurrentProcessId(),race18,mark18,track18,!!U(raceBase+0x1e00),q>>16,x,y,z,speed*3.6);
  report(msg);
 }
 DWORD engine=U(0x52cf9c),scene=engine?U(engine+4):0;
 int level=scene?(int)U(scene+0x6c):0;
 int hard=native397!=0&&U(raceBase+0x1f28)==native397;
 char accel[48]="",before[128]=",";
 if(!first&&win->elapsed>0){
  double prev=sqrt(s->vx*s->vx+s->vy*s->vy+s->vz*s->vz);
  snprintf(accel,sizeof accel,"%.4f",(speed-prev)/win->elapsed);
 }
 if(pace->drive==drive)snprintf(before,sizeof before,"%.5f,%.5f",pace->power,pace->basePower);
 char incoming[96]=",";
 if(pace->drive==drive)snprintf(incoming,sizeof incoming,"%.2f,%.2f",pace->speed*3.6,pace->baseSpeed*3.6);
 int n=fprintf(trace18,"%lu,%u,%s,%d,%d,sample,%u,%u,%.2f,%.2f,%.5f,%lu,%.6f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.2f,%.2f,%.2f,%d,%d,%.3f,%lu,%u,%d,%d,%d,%d,%.2f,%d,%.1f,%.1f,%.4f,%.3f,%.3f,%d,%d,%.4f,%.4f,%d,%u,%.4f,%.4f,%.4f,%.4f,%lu,%d,%d,%d,%lu,%d,%u,%.8f,%lu,%d,%s,%.5f,%s,%.6f,%s,%.3f\n",
 GetTickCount(),race18,track18,mode,vehicle18,mark18,j,dt,s->maxgap,stepSec,q>>16,segments>0?q/(65536.0*segments):0,
 x,y,z,vx,vy,vz,speed*3.6,dv,step,cmd,boost,mode==1?cars[j].turboLeft:0,U((raceBase+0x903c)),flags,score,clean19,bonus19,penalty19,mode==2?fmaxf(0,end19-elapsed):0,
 (int)(signed char)drive[0x11],*(float*)(drive+0x70),*(float*)(drive+0x84),*(float*)(drive+0x94),*(float*)(drive+0x98),*(float*)(drive+0x30),grid29[j].state==1,bumps30[j].id,bumps30[j].peak,bumps30[j].removed,road32[j].ground,road32[j].surfaces,road32[j].air,road32[j].wet,road32[j].extra,slip35[j].total,
 native397,level,hard,!!U(raceBase+0x1e00),U(props+0x114),model,(unsigned)props[0x12e],
 *(float*)(props+0x68),round,rival,before,*(float*)(drive+0xf4),incoming,win->elapsed,accel,now);
 win->elapsed=0;
 if(native397==5){road32[j].extra=0;bumps30[j].peak=bumps30[j].removed=0;}
 if(n>0)bytes18+=n;
 *s=(Sample18){now,now,0,x,y,z,vx,vy,vz,cmd,boost};
 if(pressed||GetTickCount()-flush18>=250)flushTrace18();
}
