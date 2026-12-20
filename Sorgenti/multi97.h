// Authoritative local human or host AI. Other machines display the published
// target and completed leg. They never steer a second copy of this driver.
static Ghost97 encode97(Relay91 *r){
 Ghost97 s={0};
 s.leg=r->completed;
 if(r->active&&r->lead.valid){
  s.active=1;
  memcpy(s.xyz,r->lead.m+12,12);
  for(int k=0;k<6;k++)s.axes[k]=(signed char)roundf(127.f*fmaxf(-1,fminf(1,r->lead.m[k+k/3])));
 }
 return s;
}
static int accept97(Relay91 *r,const Ghost97 *s){
 if(s->leg<r->completed||s->active>1||s->leg+s->active>=relayLaps22)return 0;
 float m[16]={0};
 if(s->active){
  for(int k=0;k<3;k++){
   if(!isfinite(s->xyz[k])||fabsf(s->xyz[k])>100000.f)return 0;
   m[k]=s->axes[k]/127.f;m[k+4]=s->axes[3+k]/127.f;m[k+12]=s->xyz[k];
  }
  float a=0,b=0,c=0;
  for(int k=0;k<3;k++){
   a+=m[k]*m[k];b+=m[k+4]*m[k+4];c+=m[k]*m[k+4];
   int i=(k+1)%3,j=(k+2)%3;m[k+8]=m[i]*m[4+j]-m[j]*m[4+i];
  }
  if(fabsf(a-1)>.09f||fabsf(b-1)>.09f||fabsf(c)>.09f)return 0;
  m[15]=1;memcpy(r->lead.m,m,sizeof m);
 }
 r->completed=s->leg;r->lap=1+s->leg+s->active;
 r->active=r->lead.valid=s->active;return 1;
}
static void localRace97(Relay91 *r,int lap,float pos,float dt,float *m,float *v){
 if(lap>relayLaps22){r->active=r->lead.valid=r->marker=0;return;}
 float speed=hypotf(v[0],v[2]);
 if(!isfinite(speed))return;
 if(speed>2)r->started=1;
 if(!r->started)return;
 if(pos>.65f&&pos<.9f)r->armed=1;
 if(lap>r->rival){r->rival=lap;r->armed=0;}
 else if(r->armed&&pos>=0&&pos<.04f&&r->rival<relayLaps22){r->rival++;r->armed=0;}
 if(r->rival==1){
  clock91+=dt;
  if(count91<8192&&(!count91||clock91-line91[count91-1].time>=.04f)){
   Sample51 *sample=line91+count91++;sample->time=clock91;memcpy(sample->m,m,64);
  }
  return;
 }
 if(r->rival>r->lap&&count91>2){
  int index=0;float best=1e30f;
  for(int i=0;i<count91-1&&line91[i].time<10;i++){
   float *a=line91[i].m,x=a[12]-m[12],z=a[14]-m[14],y=a[13]-m[13];
   float d=x*x+y*y+z*z;if(d<best){best=d;index=i;}
  }
  float closing=fmaxf(0,speed-pace91(index));
  start91(r,r->rival,index,fminf(100.f,23.f+closing*closing/26.f));
 }
 chase91(r,dt,m,v);
}
static void race97(unsigned j,int lap,float pos,float dt,float *m,float *v){
 if(j>=8||!valid51(lap,dt,m))return;
 Relay91 *r=runner97(j);
 memcpy(r->player.m,m,64);r->player.valid=1;
 int local=!net||!j||(!room97.seat&&j>=room97.players);
 Update97 u={.slot=j};
 if(local){
  line91=lineStorage97[j];count91=counts97[j];clock91=clocks97[j];
  localRace97(r,lap,pos,dt,m,v);
  counts97[j]=count91;clocks97[j]=clock91;line91=lineStorage97[0];
  u.state=encode97(r);
 }
 if(net&&baseEvent(197,&u)&&!local)accept97(r,&u.state);
}
static Glyph38 *hud97(int j,float top,float right){
 Relay91 *r=runner97(j);
 if(!r->active)return NULL;
 static wchar_t timers[2][48];
 int t=(int)ceilf(r->left*100);
 swprintf(timers[j],48,L"%ls %02d:%02d.%02d",hud77()->change,t/6000,t/100%60,t%100);
 int vertical=right<.65f||(j==1&&top<.25f);
 float x=(vertical&&right>.65f?.5f:0)+.05f,y=top+(vertical?.191f:.118f);
 Glyph38 *g=glyph38[j];
 g[0]=(Glyph38){timers[j],x,y+.026f,0xffffff00};
 for(int k=0;k<20;k++)g[1+k]=(Glyph38){L"I",x+k*.011f,y,k<20*r->bar?0xffffb426u:0xff707582u};
 g[21].text=NULL;
 if(r->marker){
  g[21]=(Glyph38){L"V",(vertical?x-.05f+.5f*r->markerX:r->markerX),
    (vertical?r->markerY:top+.5f*r->markerY),0xffffda44};
  g[22].text=NULL;r->marker=0;
 }
 return g;
}
