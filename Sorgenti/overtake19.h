#ifdef LABX
static unsigned hits40;
#else
#define hits40 U((raceBase+0x95f0))
#endif
/* One traffic car can count once per encounter, including lapping traffic. */
typedef struct {float last,nearTime,nextPenalty,lastTouch;int armed,dirty,seen,lap;} Encounter;
static Encounter encounter[8];
#define TRAFFIC_SPACING_M 60.f
static float avg39=32,meters39=3000,gap39=TRAFFIC_SPACING_M;
static int difficulty39=2,remaining39,goal39=20;
static int logged48;
static float lanes39[8];
static int passed39[8];
static float path39[8],origin41;
static unsigned placed41;
static int seen39[8];

// score counts passes for the objective. Only the streak resets on impact.
static int clean19,cleanTotal95,bonus19,penalty19,notice19;
enum { PASS_POINTS95=100, CLEAN_EXTRA95=50, PENALTY_SECONDS95=5 };
static int points95(void){return PASS_POINTS95*score+CLEAN_EXTRA95*cleanTotal95;}
static float end19,until19;
// elapsed is the running time. Contact and clean streaks change the deadline only.
static float adjusted96(void){
 if(mode!=2||!finished||score!=goal39||!isfinite(elapsed))return 0.f;
 return fmaxf(0.f,elapsed+(float)(penalty19-bonus19));
}
static DWORD record96(void){
 float seconds=adjusted96();
 DWORD bits;
 memcpy(&bits,&seconds,sizeof bits);
 return bits;
}
// Expansion modes use native timing index 1. In Sorpasso's own buffers
// select unused index 4, preserving all legacy lap times at index 1.
static DWORD recordOffset96(int expansion){return expansion==2?3u*360u:0;}
// The ceiling follows the player's road speed. Hold a little momentum through
// brief braking and impacts. Never multiply a bot's current velocity every tick.
static float playerPace91;
static void reference91(float speed,float dt){
 if(speed>playerPace91)playerPace91=speed;
 else playerPace91=fmaxf(speed,playerPace91-9.f*dt);
}
enum { TRAFFIC_PACE_PERCENT = 80 };
static float ceiling91(void){
 return playerPace91>0?fmaxf(5.f,(TRAFFIC_PACE_PERCENT/100.f)*playerPace91):5.f;
}
static void reset19(void){
 playerPace91=0;
 logged48=0;placed41=0;hits40=0;memset(encounter,0,sizeof encounter);
 memset(passed39,0,sizeof passed39);memset(seen39,0,sizeof seen39);goal39=difficulty39==3?25:20;remaining39=goal39-7;
 clean19=cleanTotal95=bonus19=penalty19=notice19=0;until19=0;end19=90;
}
static void contact19(Encounter *e){
 if(finished)return;
 // One contact per physics step. Ignore momentary solver gaps within the same impact.
 int held=e->dirty&&elapsed-e->lastTouch<.08f;
 e->lastTouch=elapsed;
 if(held&&elapsed+.0001f<e->nextPenalty)return;
 e->nextPenalty=held?e->nextPenalty+3.f:elapsed+3.f;
 e->dirty=1;clean19=0;
 penalty19+=PENALTY_SECONDS95;end19-=PENALTY_SECONDS95;notice19=-PENALTY_SECONDS95;until19=elapsed+1.6f;
 report("Collisione -5 s");
}
static void pass19(int dirty){
 if(finished||score>=goal39)return;
 if(++score==goal39){finished=1;report("Obiettivo raggiunto");}
 if(dirty){report("Sorpasso con contatto");return;}
 clean19++;cleanTotal95++;report("Sorpasso pulito");
 if(clean19%5==0){
  const int reward=5;
  bonus19+=reward;end19+=reward;notice19=reward;until19=elapsed+2;
  char msg[72];sprintf(msg,"Serie %d bonus +%d s",clean19,reward);report(msg);
 }
}
// Native AI controls line and braking. Restrict only the horizontal speed of traffic.
static float pace46[8];
static float spawn46(unsigned slot){
 float a[7];int n=0;
 for(unsigned i=1;i<8;i++)if(i!=slot&&cars[i].init&&!passed39[i]&&pace46[i]>2&&pace46[i]<100){
  int k=n++;
  while(k&&a[k-1]>pace46[i]){a[k]=a[k-1];k--;}
  a[k]=pace46[i];
 }
 return fminf(ceiling91(),n?(a[(n-1)/2]+a[n/2])*.5f:avg39);
}
static float ahead47(float from,float to){
 float x=to-from;return (x-floorf(x))*meters39;
}
// Preserve native corner braking and difficulty under the shared pace ceiling.
// Only follow a slower traffic car when closing inside the requested spacing.
static void traffic47(int j,float speed,float dt,float *v){
 float cap=ceiling91();
 if(speed>cap){
  float out=fmaxf(cap,speed-12.f*dt);
  v[0]*=out/speed;v[2]*=out/speed;speed=out;
 }
 if(seen39[j]&&!passed39[j]){
  float gap=gap39;
  int front=0;
  for(int k=1;k<8;k++)if(k!=j&&seen39[k]&&!passed39[k]&&cars[k].init&&pace46[k]>2){
   float d=ahead47(path39[j],path39[k]);
   if(d<gap){gap=d;front=k;}
  }
  if(front){
   float limit=fmaxf(2,pace46[front]-.18f*(gap39-gap));
   if(speed>limit){
    float out=fmaxf(limit,speed-10.f*dt);
    v[0]*=out/speed;v[2]*=out/speed;speed=out;
   }
  }
 }
 pace46[j]=speed;
}
static void judge19(Car *c,float speed,float dt,float delta,float *v){
 if(elapsed>=end19){finished=1;report("Tempo scaduto");return;}
 unsigned hits=hits40;hits40=0;
 for(int j=1;j<8;j++)if(cars[j].init){
  if(passed39[j])continue;
  Car *bot=cars+j;Encounter *e=encounter+j;

  int touching=hits&(1u<<j);
  if(touching)contact19(e);

  if(elapsed>=end19){finished=1;report("Tempo scaduto");return;}
  float gap=c->pos-bot->pos;
  if(gap>.5f)gap-=1;if(gap<-.5f)gap+=1;
  float d=dist(c,bot);
  if(!isfinite(d)||fabsf(gap)>.12f||d>180){
   e->armed=e->seen=0;continue;
  }
  float lead=c->progress-bot->progress;
  if(gap<-.001f&&d<160&&(!e->lap||lead>e->last+.65f))e->armed=1;
  if(d<15)e->seen=1;
  if(!touching&&e->armed&&gap>.001f&&gap*meters39>=4.4f&&d>=4.4f){
   if(e->seen&&gap<.045f&&delta>=0&&speed>3&&elapsed>=e->nearTime){
    passed39[j]=1;pass19(e->dirty);e->nearTime=elapsed+4;e->last=lead;e->lap=1;if(finished)return;
   }
   e->armed=e->seen=0;
  }

 }
 if(elapsed>=end19){finished=1;report("Tempo scaduto");}
}
