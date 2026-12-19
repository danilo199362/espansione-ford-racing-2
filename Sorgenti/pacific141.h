/* Each distance follows the loaded XZ centreline, in metres from the finish.
   Only brake with wheel contact. No change to wheel grip or vertical speed. */
typedef struct {float x,y,z,pad;} Point141;
enum { B_BACK141=1,B_FWD141,A_BACK141,C_FWD142,C_BACK142,ALASKA_B_BACK142,
 ENG_B143,ENG_BR143,JAP_AR143,JAP_B143,JAP_BR143,OVAL_BR143,OVAL_B144,JAP_C144,JAP_CR147,JAP_A148,ENG_C148,ENG_A149,ENG_AR149 };
enum { MAX_LINE143=327 };
typedef struct {const char *id; int n,reverse,route;} Route143;
static const Route143 courses143[]={
 {"PACBF",301,1,B_BACK141},{"PACBF",301,0,B_FWD141},{"PACAF",210,1,A_BACK141},
 {"PACCF",253,0,C_FWD142},{"PACCF",253,1,C_BACK142},{"ALASBF",207,1,ALASKA_B_BACK142},
 {"ENGBF",261,0,ENG_B143},{"ENGBF",261,1,ENG_BR143},{"JAPAF",308,1,JAP_AR143},
 {"JAPBF",327,0,JAP_B143},{"JAPBF",327,1,JAP_BR143},{"OVAL2F",253,1,OVAL_BR143},
 {"OVAL2F",253,0,OVAL_B144},{"JAPCF",256,0,JAP_C144},{"JAPCF",256,1,JAP_CR147},
 {"JAPAF",308,0,JAP_A148},{"ENGCF",228,0,ENG_C148},
 {"ENGAF",225,0,ENG_A149},{"ENGAF",225,1,ENG_AR149}
};
typedef struct {int route;float enter,target,release,kmh,plan,maxBrake;} Zone141;
static const Zone141 zones141[]={
 // route, entry, target, release, km/h, planned deceleration, max correction
 {B_BACK141,1115,1218,1285,91,4,13},
 {B_BACK141,1302,1358,1408,91,4,13},
 {B_BACK141,1550,1670,1748,124,4,13},
 {B_BACK141,2105,2178,2237,91,4,13},
 {B_FWD141,2320,2402,2507,83,4,13},
 {B_FWD141,2670,2785,2866,83,4,13},
 {A_BACK141,153,232,258,114,5,10},
 {A_BACK141,395,459,478,100,5,10},
 {C_FWD142,835,980,1084,99,3,14},
 {C_BACK142,1288,1383,1468,108,4,13},
 {ALASKA_B_BACK142,1450,1550,1647,102,3,14},
 {ALASKA_B_BACK142,2050,2190,2294,109,3.5f,14},
 {ALASKA_B_BACK142,2294,2338,2380,88,4,14},
 {ENG_B143,155,294,363,143,4,14},
 {ENG_B143,493,659,764,127,4,14},
 {ENG_B143,3100,3260,3351,107,4,14},
 {ENG_BR143,1148,1350,1441,120,4,14},
 {ENG_BR143,2965,3050,3155,132,4,12},
 {JAP_AR143,2213,2402,2480,149,4,14},
 {JAP_AR143,3165,3316,3390,115,4,14},
 {JAP_AR143,3390,3446,3516,127,4,14},
 {JAP_AR143,3700,3847,3918,146,4,14},
 {JAP_B143,1950,2113,2215,139,4,14},
 {JAP_B143,3590,3730,3862,125,4,14},
 {JAP_BR143,235,507,633,94,4,14},
 {JAP_BR143,750,887,976,148,4,14},
 {JAP_BR143,1838,2020,2142,161,4,14},
 {JAP_BR143,2142,2245,2335,130,4,14},
 {JAP_BR143,2715,2861,2941,151,4,14},
 {JAP_BR143,3366,3513,3606,112,4,14},
 // The reverse start straight uses only the native AI.
 {OVAL_BR143,699,833,869,154,4,14},
 {OVAL_BR143,869,1065,1149,92,4,14},
 {OVAL_BR143,1310,1481,1547,133,4,14},
 {OVAL_BR143,1547,1629,1693,111,3,14},
 {OVAL_BR143,1790,1987,2086,84,4,14},
 {OVAL_BR143,2540,2705,2905,159,4,14},
 // Forward layouts, 1.45. Slow before the bend and hold through the apex.
 {OVAL_B144,669,862,975,120,4,14},
 {OVAL_B144,975,1121,1206,81,3,14},
 {OVAL_B144,2565,2742,2926,139,4,14},
 {JAP_C144,1310,1512,1622,158,4,14},
 {OVAL_B144,1755,1938,2115,107,4,14},
 {JAP_C144,3256,3433,3536,108,4,14},
 {JAP_C144,-95,115,304,139,4,14},
 // Japan C reverse. Approach the crests under control while wheels still grip.
 {JAP_CR147,570,724,830,114,4,14},
 {JAP_CR147,1240,1425,1526,142,4,14},
 {JAP_CR147,2350,2645,2796,164,4,14},
 {JAP_CR147,3430,3548,3640,98,4,14},
 {JAP_CR147,3850,4000,4168,133,4,14},
 // 1.48: City Highway, Mountain Drive, The Railroad (forward and reverse).
 {JAP_A148,2820,2930,3030,151,4,14},
 {ENG_C148,1310,1440,1527,161,4,14},
 {ENG_B143,1310,1488,1595,148,4,14},
 {ENG_BR143,128,386,471,105,5,14},
 {ENG_BR143,548,694,817,109,4,14},
 {ENG_BR143,1950,2162,2268,155,4,14},
 // Harbour Side. The two reverse markers near 1.2 km share one approach.
 {ENG_A149,-60,114,208,141,4,14},
 {ENG_A149,1030,1242,1425,114,4,14},
 {ENG_A149,1920,2140,2286,173,4,14},
 {ENG_AR149,200,408,515,155,4,14},
 {ENG_AR149,880,1090,1280,181,4,14},
 {ENG_AR149,1510,1890,2029,114,5,14},
 // 1.50: outside wall at 3075 m, reverse only.
 {ENG_AR149,2875,3010,3158,158,4,14}
};
static struct { int route,n; Point141 line[MAX_LINE143+1]; float at[MAX_LINE143+1]; } pac141;
static int bot141(unsigned j,unsigned kind,int local,int online,unsigned seat,unsigned players,unsigned total){
 if(!j||j>=8||kind!=1)return 0;
 if(online)return !seat&&players>=2&&j>=players&&j<total&&total<=8;
 return local>=1&&local<=2&&j>=(unsigned)local;
}
static void prepare141(const char *id,int n,int reverse,const Point141 *p){
 pac141.route=0;
 if(!p||!id||n<2||n>MAX_LINE143)return;
 int route=0;
 for(unsigned i=0;i<sizeof courses143/sizeof *courses143;i++){
  const Route143 *c=courses143+i;
  if(n==c->n&&reverse==c->reverse&&!strcmp(id,c->id)){route=c->route;break;}
 }
 if(!route)return;
 // No pointers into the course survive the load event.
 pac141.at[0]=0;
 for(int i=1;i<n;i++){
  float dx=p[i].x-p[i-1].x,dz=p[i].z-p[i-1].z;
  float length=sqrtf(dx*dx+dz*dz);
  if(!(length>.01f&&length<100.f))return;
  pac141.at[i]=pac141.at[i-1]+length;
 }
 memcpy(pac141.line,p,n*sizeof *p);
 // Forward Japan C and Harbour Side need braking before the timing line.
 if(route==JAP_C144||route==ENG_A149){
  float dx=p[0].x-p[n-1].x,dz=p[0].z-p[n-1].z;
  float closing=sqrtf(dx*dx+dz*dz);
  if(!(closing>.01f&&closing<100.f))return;
  pac141.line[n]=p[0];
  pac141.at[n]=pac141.at[n-1]+closing;
 }
 pac141.n=n;
 pac141.route=route;
}
static float distance144(float m){
 // Use negative distances for the last 200 m on these two layouts only.
 if((pac141.route==JAP_C144||pac141.route==ENG_A149)&&m>pac141.at[pac141.n]-200.f)m-=pac141.at[pac141.n];
 return m;
}
static float brake141(int seg,const float *p,float *v,float dt,int wheels){
 if(!pac141.route||seg<0||seg>=pac141.n||wheels<2||!(dt>0&&dt<=.1f))return 0;
 float speed2=v[0]*v[0]+v[2]*v[2];
 if(!(speed2>20.f*20.f&&speed2<110.f*110.f))return 0;
 int nearby=0;
 float approx=distance144(pac141.at[seg]);
 for(unsigned k=0;k<sizeof zones141/sizeof *zones141;k++){
  const Zone141 *z=zones141+k;
  if(z->route==pac141.route && approx>=z->enter-50 && approx<z->release+50){
   nearby=1;break;
  }
 }
 if(!nearby)return 0;
 // Project onto the nearest local section, ignoring traffic crossing the road.
 float m=-1,forward=0,best=14.f*14.f;
 for(int j=seg-2;j<=seg+2;j++){
  int i=j;
  if(pac141.route==JAP_C144||pac141.route==ENG_A149){
   if(i<0)i+=pac141.n;
   if(i>=pac141.n)i-=pac141.n;
  }else if(i<0||i+1>=pac141.n)continue;
  const Point141 *a=pac141.line+i;
  float len=pac141.at[i+1]-pac141.at[i];
  float dx=(a[1].x-a->x)/len,dz=(a[1].z-a->z)/len;
  float x=p[0]-a->x,z=p[2]-a->z;
  float u=fminf(len,fmaxf(0,x*dx+z*dz));
  x-=dx*u;z-=dz*u;
  float gap=x*x+z*z;
  if(gap<best){best=gap;m=pac141.at[i]+u;forward=v[0]*dx+v[2]*dz;}
 }
 if(m<0||forward<=0||forward*forward<.6f*speed2)return 0;
 // Adjacent bends can share a segment. Decide using projected distance,
 // not the first zone inside the broad search margin.
 m=distance144(m);
 const Zone141 *zone=NULL;
 for(unsigned k=0;k<sizeof zones141/sizeof *zones141;k++){
  const Zone141 *z=zones141+k;
  if(z->route==pac141.route&&m>z->enter&&m<z->release){zone=z;break;}
 }
 if(!zone)return 0;
 float speed=sqrtf(speed2),limit=zone->kmh/3.6f;
 float excess=speed-sqrtf(limit*limit+2.f*zone->plan*fmaxf(0,zone->target-m));
 if(excess<=0)return 0;
 float fade=fminf(1.f,fminf((m-zone->enter)/9.f,(zone->release-m)/7.f));
 float dv=fminf(excess,dt*fade*fminf(zone->maxBrake,excess*(zone->route==A_BACK141?4.f:6.f)));
 float scale=1.f-dv/speed;
 v[0]*=scale;v[2]*=scale;
 return dv;
}
