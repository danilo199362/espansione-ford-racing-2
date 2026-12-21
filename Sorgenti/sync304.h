// Patch 25.91 exchanges seven one-byte flags in dispatch 9. Flag 2 is
// the enabled flag (native 4B773F checks for zero). Tag only a true flag
// for the duration of that copy. Restore the exact flag on both ends
// before returning to FR2. Never change packet size, input axes or boost.
static BYTE remote304[8];
static unsigned leg304(unsigned j){
 return enabled&&mode==3?runner97(j)->appliedChange985:0;
}
static BYTE pack304(unsigned leg,unsigned phase){
 return leg<=8&&phase>=1&&phase<=4?(BYTE)(0xa0+8*leg+phase):1;
}
static int tagged304(BYTE b){
 return b>=0xa1&&b<=0xe4&&(b&7)>=1&&(b&7)<=4;
}
static int dispatch304(void *entity){
 BYTE *p=((BYTE**)entity)[1],*w=p?*(BYTE**)(p+0xc8):NULL,*b=w?*(BYTE**)w:NULL;
 unsigned j=b?*b:8;
 if(j>=8||j>=room97.players||room97.players>8||U(0x78e7c0+j*0x14c)!=(DWORD)b)
  return baseEvent(9,entity);
 BYTE *flag=(BYTE*)(&U(0x78e7c0+j*0x14c+0x12c))+2;
 BYTE saved=*flag;
 if(!j&&saved==1){
  Fire987 *f=fire987;
  if(f->human&&f->props==(DWORD)p&&f->body==(DWORD)b&&f->car==U(p+0x134)&&
     f->lift.change==leg304(0))*flag=pack304(f->lift.change,f->lift.phase);
 }
 int result=baseEvent(9,entity);
 if(!j)*flag=saved;
 else{
  remote304[j]=tagged304(*flag)?*flag:0;
  if(remote304[j])*flag=1;
 }
 return result;
}
static void receive304(Lift302 *f,unsigned change,BYTE value,float dt){
 if(!tagged304(value)||((value-0xa0)>>3)!=change||!(dt>0&&dt<1)){
  *f=(Lift302){0};return;
 }
 unsigned phase=value&7;
 if(f->valid!=phase||f->change!=change)
  *f=(Lift302){.change=change,.valid=phase,.phase=phase};
 else{
  // A repeated or stalled LAN packet must not hold the exhaust on.
  f->age+=dt;
  if(f->age>=.08f)f->phase=0;
 }
}
