/* Limit only the excess upward impulse of a sharp bump. No change in free fall. */
typedef struct { DWORD setup;int id,valid;float x,y,z,peak,removed; } Bump30;
static Bump30 bumps30[8];
static void bump30(unsigned slot,DWORD setup,float *v,float dt,int importedTrack){
 Bump30 *b=&bumps30[slot];
 if(b->setup!=setup){
  *b=(Bump30){.setup=setup,.id=-1};
  if(setup)for(int i=0;i<24;i++)if(ready27&(1u<<i)){
   for(int off=0x174;off<=0x17c;off+=4)
    if(U(variants[i].car+off)==setup)b->id=i;
  }
 }
 if(b->valid&&dt>.001f&&dt<=.05f){
  float dv=v[1]-b->y,dx=v[0]-b->x,dz=v[2]-b->z;
  if(dv>b->peak)b->peak=dv;

 }
 b->valid=1;b->x=v[0];b->y=v[1];b->z=v[2];
}
