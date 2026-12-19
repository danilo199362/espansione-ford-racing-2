/* FR2 PC 2004. Keep separate storage for every variant including those
   which use the same donor or the same set of recordings. */
typedef struct {float rpm,ratio,volume,points[4];} Layer88;
typedef struct {DWORD bank;float pitch;Layer88 layer[8];float fade[4][4];} Profile88;
typedef struct {
 char name[64];
 DWORD bank,parent,sample[11];
 float rpm[11],ratio[11],volume[11],points[11][5],fade[5][5],pitch,scale;
} Native88;
_Static_assert(sizeof(Profile88)==296 && sizeof(Native88)==0x240,"engine layout");
static Profile88 profiles88[24];
static Native88 active88[24] __attribute__((aligned(16)));
static int engines88;
static int first88(DWORD bank){
 if(bank<8&&bank!=2)return 5*bank;
 if(bank>=26&&bank<=29)return 206+5*(bank-26);
 return -1;
}
static int read88(const char *file){
 FILE *f=fopen(file,"rb");if(!f)return 0;
 DWORD tag=0;
 int ok=fread(&tag,4,1,f)==1&&tag==0x38385246&&fread(profiles88,sizeof profiles88,1,f)==1&&fgetc(f)==EOF;
 fclose(f);
 if(!ok)return 0;
 for(int i=0;i<24;i++){
  Profile88 *p=profiles88+i;
  if(first88(p->bank)<0||!(p->pitch>0&&p->pitch<=3))return 0;
  for(int j=0;j<8;j++){
   Layer88 *s=p->layer+j;
   if(!(s->volume>=0&&s->volume<=2))return 0;
   if(j>=5&&!s->volume)continue;
   if(!(s->rpm>0&&s->rpm<=40000&&s->ratio>0&&s->ratio<=8))return 0;
   for(int k=0;k<4;k++)if(!(s->points[k]>=0&&s->points[k]<=1))return 0;
  }
  for(int j=0;j<4;j++)for(int k=0;k<4;k++)if(!(p->fade[j][k]>=0&&p->fade[j][k]<=1))return 0;
 }
 return 1;
}
static void attach88(int i,BYTE *car){
 if(!engines88||!U(car+0x180))return;
 const Native88 *src=(const Native88*)U(car+0x180);
 Native88 *a=active88+i;
 const Profile88 *p=profiles88+i;
 int base=first88(p->bank);
 if(base<0)return;
 // Keep wind and non-engine ambience from FR2. Engine order in the
 // sound bank is the reverse of the five native engine layer indices.
 memcpy(a,src,sizeof *a);
 sprintf(a->name,"FR3_X%02d",i);
 a->bank=p->bank;a->pitch=p->pitch;a->scale=1.0f;
 for(int j=0;j<8;j++){
  const Layer88 *s=p->layer+j;
  int k=j+2;
  if(j==5&&!s->volume)continue; // standard FR2 gearbox
  a->sample[k]=j<5?base+4-j:42+j-5;
  a->volume[k]=s->volume;
  a->rpm[k]=s->rpm?s->rpm:4000;
  a->ratio[k]=s->ratio?s->ratio:1;
  memcpy(&a->points[k][1],s->points,sizeof s->points);
 }
 for(int j=0;j<4;j++)memcpy(&a->fade[j+1][1],p->fade[j],sizeof p->fade[j]);
 U(car+0x180)=(DWORD)a;
}
