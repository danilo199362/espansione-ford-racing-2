// The owner determines the animation once per physics sample. Only the
// four visible exhaust frames are shared, never another car's RPM estimate.
typedef struct {
 DWORD change;
 float last,peak,age,window,quiet,priorRpm,cooldown;
 unsigned phase,valid,armed,gear,pulses,shift;
} Lift302;
static int human302(unsigned j){
 if(!net)return j==0||(humans==2&&j==1);
 return j==0||(room97.players<=8&&j<room97.players);
}
static unsigned frame304(float age,unsigned pulses){
 // Four 30 Hz frames and two dark frames per pulse.
 unsigned tick=(unsigned)(age*30.f+.0001f);
 return tick<6*pulses&&tick%6<4?1+tick%6:0;
}
static void advance304(Lift302 *f,unsigned change,unsigned gear,float speed,float rpm,
                       float limit,float gas,float dt){
 if(!(dt>0&&dt<1&&speed>=0&&speed<400&&limit>0&&limit<40000&&
      rpm>=0&&rpm<40000&&gas>=0&&gas<=1.01f&&gear>=1&&gear<=10)){
  *f=(Lift302){0};return;
 }
 if(!f->valid||f->change!=change||speed<2){
  *f=(Lift302){.change=change,.last=speed,.peak=speed,.gear=gear,
              .priorRpm=rpm,.valid=1,.armed=gas>=.5f&&speed>=2};
  return;
 }
 float dv=speed-f->last,prior=f->priorRpm;
 unsigned old=f->gear;
 f->last=speed;f->gear=gear;f->priorRpm=rpm;
 f->cooldown=fmaxf(0,f->cooldown-dt);
 f->phase=0;
 // A loaded upshift is a single pulse even with the accelerator held.
 // Ignore reverse, starting in first, coasting downshifts and model resets.
 if(gear==old+1&&speed>=5&&f->cooldown<=0&&(gas>=.5f||f->armed)&&
    fmaxf(prior,rpm)>.75f*limit){
  f->shift=1;f->age=0;f->cooldown=.18f;f->pulses=f->armed=0;
  f->phase=1;return;
 }
 if(f->shift){
  f->age+=dt;f->phase=frame304(f->age,1);
  if(f->phase)return;
  f->shift=0;
 }
 if(gas>=.5f){
  f->armed=1;f->peak=speed;
  f->window=f->quiet=0;f->pulses=0;return;
 }
 if(f->pulses){
  f->age+=dt;
  f->quiet=dv<-.0001f?0:f->quiet+dt;
  if(f->age>=.2f*f->pulses||gas>.25f||dv>.003f||f->quiet>=.04f||rpm<.55f*limit){
   f->pulses=0;return;
  }
  f->phase=frame304(f->age,f->pulses);
  return;
 }
 if(!f->armed)return;
 f->window+=dt;
 if(f->window>.18f||gear!=old){f->armed=0;return;}
 if(gas>.20f||dv>=0||f->peak-speed<.04f)return;
 f->armed=0;
 if(rpm<=.75f*limit)return;
 f->pulses=rpm>=.94f*limit?3:rpm>=.85f*limit?2:1;
 f->age=f->quiet=0;f->phase=1;
}
