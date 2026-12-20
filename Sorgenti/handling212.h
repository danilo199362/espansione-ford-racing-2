/* Private FR2 PC 2004 steering records. Do not edit the donor's controls or its ratings. */
typedef struct {
 float input[10],wheelInput[10],wheelAngle[10],angle[10],angleMax,speed[10],speedMax,returnSpeed;
} Steering212;
typedef struct { Steering212 steering; float agility,weight,camera; } Data212;
typedef struct { char name[20]; DWORD parent; Steering212 steering; } Control212;
typedef struct __attribute__((aligned(16))) { Control212 record; } Aligned212;
_Static_assert(sizeof(Data212)==224 && sizeof(Control212)==0xec,"FR2 controller layout");
static Aligned212 controls212[24];
static Data212 info212[24];
static int loaded212;
static int read212(const char *path){
 FILE *f=fopen(path,"rb");
 if(!f)return 0;
 char header[4];
 Data212 profiles[24];
 int ok=fread(header,4,1,f)==1 && !memcmp(header,"F212",4) &&
        fread(profiles,sizeof profiles,1,f)==1 && fgetc(f)==EOF && !ferror(f);
 fclose(f);
 if(!ok)return 0;
 for(int i=0;i<24;i++){
  const Data212 *p=profiles+i;
  const Steering212 *s=&p->steering;
  if(!(p->camera>=1 && p->camera<=5 && p->agility>=0 && p->agility<=1 && p->weight>=0 && p->weight<=1 &&
       s->angleMax>0 && s->angleMax<=300 && s->speedMax>0 && s->speedMax<=300 && s->returnSpeed>0 && s->returnSpeed<=100))return 0;
  for(int j=0;j<10;j++)
   if(!(s->input[j]>=0 && s->input[j]<=1 && s->wheelInput[j]>=0 && s->wheelInput[j]<=1 &&
        s->wheelAngle[j]>0 && s->wheelAngle[j]<90 && s->angle[j]>0 && s->angle[j]<90 &&
        s->speed[j]>0 && s->speed[j]<300))return 0;
 }
 memcpy(info212,profiles,sizeof profiles);
 for(int i=0;i<24;i++){
  Control212 *control=&controls212[i].record;
  snprintf(control->name,sizeof control->name,"X%02d",i);
  control->parent=0;
  control->steering=profiles[i].steering;
 }
 loaded212=1;
 return 1;
}
static void apply212(int i,BYTE *car){
 if(!loaded212)return;
 U(car+0x184)=(DWORD)&controls212[i].record;
 memcpy(car+0x150,&info212[i].camera,4);
 memcpy(car+0x160,&info212[i].agility,4);
 memcpy(car+0x168,&info212[i].weight,4);
}
