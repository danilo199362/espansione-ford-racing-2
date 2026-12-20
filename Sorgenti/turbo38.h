typedef struct {float dx,dz,speed,clear,wait;int refill,known;} Drive38;
static Drive38 drive38[8];
static int bot38(int i,float speed,float dt,const float *v,float pos){
 Drive38 *d=drive38+i;
 Car *c=cars+i;
 float bend=10,loss=0;
 if(speed>10){
  float x=v[0]/speed,z=v[2]/speed;
  if(d->known){
   bend=hypotf(x-d->dx,z-d->dz)/dt;
   loss=(d->speed-speed)/dt;
  }
  d->dx=x;d->dz=z;d->speed=speed;d->known=1;
 }else d->known=0;
 d->wait=fmaxf(0,d->wait-dt);
 float goal=(c->boosts==2?.048f:.44f)+.013f*((i*5+c->lap)%7);
 int late=pos>goal+.22f;
 if(d->wait<=0&&c->charge<=0&&speed>11&&loss<3&&bend<(late?.34f:.16f)&&fabsf(v[1])<3.0f)
  d->clear+=dt;
 else d->clear=0;
 return c->boosts>0&&pos>=goal&&pos<.976f&&d->clear>(late?.21f:.48f)+.04f*(i%4);
}
static void turbo38(int i,float speed,float dt,float *v,int key,int press){
 Car *c=cars+i;Drive38 *d=drive38+i;
 int ai=net?key==2:i>=humans;
 int fire=ai?bot38(i,speed,dt,v,c->pos):press;
 if(fire&&c->boosts&&c->charge<=0)request19[i]=ai?dt:.6f;
 if(request19[i]>0&&speed>2&&c->boosts&&c->charge<=0){
  request19[i]=0;c->boosts--;c->charge=10;d->wait=12+.3f*i;d->clear=0;
  if(!i)report("Turbo");
 }
 if(c->charge>0){
  float step=fminf(c->charge,dt);
  if(speed>2&&speed<92){
   float accel=13.f*fminf(1,(92-speed)/29.f);
   float scale=1+fminf(92-speed,accel*step)/speed;
   v[0]*=scale;v[2]*=scale;
  }
  c->charge-=step;
  if(c->charge<.0002f){c->charge=0;if(d->refill){c->boosts=2;d->refill=0;}}
 }
 request19[i]=fmaxf(0,request19[i]-dt);
}
typedef struct {const wchar_t *text;float x,y;DWORD color;} Glyph38;
enum { METER38=21, RAYS283=18, TOTAL38=METER38+RAYS283 };
static Glyph38 glyph38[2][TOTAL38+1];
// The same paths drive native rotated sprites and the no-texture HUD.
static unsigned char painted283[2];
typedef struct {float x,y,phase; DWORD tint;} Trail283;
static Trail283 trail283(int k,float seconds){
 // Five exits on each side and four each at the top and bottom.
 static const float edge[RAYS283][2]={
  {0,.09f},{0,.29f},{0,.47f},{0,.67f},{0,.90f},
  {1,.11f},{1,.31f},{1,.49f},{1,.70f},{1,.88f},
  {.17f,0},{.40f,0},{.61f,0},{.85f,0},
  {.13f,1},{.36f,1},{.64f,1},{.84f,1}
 };
 // Leave space for the longer tips at the road and at the viewport edge.
 // Compensate for the shorter centre path so motion is twice as fast.
 const float span=.33f, radialSpeed=2.f*.45f*1.9f;
 float f=fmodf(seconds*(radialSpeed/span)+((k*7)%RAYS283)/(float)RAYS283,1);
 float r=.46f+span*f;
 float x=.5f+(edge[k][0]-.5f)*r,y=.44f+(edge[k][1]-.44f)*r;
 // Fade in away from the road, then fade out before recycling at the edge.
 float envelope=4*f*(1-f);
 float edgeFade=fmaxf(.30f-y,y-.67f);
 float meterFade=fminf(.24f-x,.43f-y);
 float hud=1.f-.42f*fminf(1.f,12.f*fmaxf(0,fmaxf(edgeFade,meterFade)));
 DWORD alpha=(DWORD)((68.f+88.f*f)*hud*envelope);
 return (Trail283){x,y,f,(alpha<<24)|0x00e8f5ff};
}
static int bars38(int j,int row){
 Car *c=cars+j;
 if(c->boosts>1-row)return 10;
 if(c->boosts==1-row)return (int)ceilf(c->charge);
 return 0;
}
static Glyph38 *meter38(DWORD player){
 if(!enabled||mode!=1)return NULL;
 int j=player<2&&player<humans?player:0;
 Glyph38 *start=glyph38[j],*g=start;
 float y=humans>1&&!net?.288f:.238f;
 int on=cars[j].charge>0;
 for(int row=0;row<2;row++){
  int count=bars38(j,row);
  for(int n=0;n<10;n++)
   *g++=(Glyph38){L"I",.051f+n*.0105f,y+row*.031f,n>=count?0xff707582u:0xffffb426u};
 }
 *g++=(Glyph38){L"TURBO",.05f,y+.063f,on?0xffffda44u:0xffffffffu};
 if(on&&!painted283[j]){
  for(int k=0;k<RAYS283;k++){
   Trail283 p=trail283(k,10-cars[j].charge);
   *g++=(Glyph38){p.phase>.58f?L"----":L"--",p.x-(p.phase>.58f?.046f:.023f),p.y-.016f,p.tint};
  }
 }
 painted283[j]=0;
 g->text=NULL;return start;
}

// Native lap widget supplies its top and right anchors in full-screen units.
static Glyph38 *split76(DWORD j,float top,float right){
 if(j>1)return NULL;
 Glyph38 *g=meter38(j);
 if(!g)return NULL;
 int vertical=right<.65f||(j==1&&top<.25f);
 float left=vertical&&right>.65f?.5f:0;
 float y=top+(vertical?.188f:.121f);
 for(int i=0;g[i].text;i++){
  if(i<METER38){
   g[i].x+=left;
   g[i].y=y+(g[i].y-.288f);
  }else{
   if(vertical)g[i].x=left+.5f*g[i].x;
   else g[i].y=(j?.5f:0.f)+.5f*g[i].y;
  }
 }
 return g;
}
