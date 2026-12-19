/* One-shot hold per car. Never acquire again after launch or on a rolling start. */
typedef struct {int state;float x,z;DWORD start;} Grid29;
static Grid29 grid29[8];
static int onGrid29(unsigned j,BYTE *body,BYTE *drive,DWORD setup,DWORD now){
 Grid29 *g=grid29+j;
 if(g->state<0||!setup)return 0;
 int vintage=0;
 for(unsigned i=0;i<2;i++)if(ready27&(1u<<i)){
  for(int off=0x174;off<=0x17c;off+=4)
   if(U(variants[i].car+off)==setup&&U(setup)==(i?0x313058:0x303058))vintage=1;
 }
 if(!vintage){g->state=-1;return 0;}
 float *p=(float*)(body+0x5e8),*v=(float*)(body+0x638);
 if(drive[0x11]||!(v[0]*v[0]+v[2]*v[2]<.25f)){g->state=-1;return 0;}
 if(!g->state){g->state=1;g->x=p[0];g->z=p[2];g->start=now;}
 float dx=p[0]-g->x,dz=p[2]-g->z;
 if(now-g->start>8000||!(dx*dx+dz*dz<.0025f)){g->state=-1;return 0;}
 p[0]=g->x;p[2]=g->z;v[0]=v[2]=0;
 return 1;
}

