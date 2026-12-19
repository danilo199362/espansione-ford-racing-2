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
static Glyph38 glyph38[2][32];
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
 if(on){
  float t=10-cars[j].charge;
  for(int k=0;k<4;k++){
   float f=fmodf(t*1.9f+k*.327f,1);
   float x=.145f-.135f*f,h=.40f+.08f*k+(.05f*k-.07f)*f;
   DWORD col=((DWORD)(45+125*(1-f))<<24)|0xe8f5ff;
   const wchar_t *line=f>.58f?L"---":L"--";
   *g++=(Glyph38){line,x,h,col};
   *g++=(Glyph38){line,.935f-x,h,col};
  }
 }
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
  if(i<21){
   g[i].x+=left;
   g[i].y=y+(g[i].y-.288f);
  }else{
   if(vertical)g[i].x=left+.5f*g[i].x;
   else g[i].y=top+.5f*g[i].y;
  }
 }
 return g;
}
