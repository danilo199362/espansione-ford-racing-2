// Only change the in-car display on a relay transition involving X09/X11/X12.
// In the Classic pool, the other possible native layout is the flat strip.
// FR2 builds one renderer entry and 8 gear sprites per layout at race load.
// Stage every replacement first, leaving the old display valid on failure.
static int roundMotor262(DWORD m){
 return m&&(!memcmp((void*)m,"X09",4)||!memcmp((void*)m,"X11",4)||!memcmp((void*)m,"X12",4));
}
#ifdef LABX
static int fail262=-1;
static int released262,readout262;
#endif
static void drop262(DWORD image){
 if(!image)return;
#ifndef LABX
 ((void (__cdecl *)(DWORD))(raceBase+0x73c70))(image);
#else
 released262++;
#endif
}
static void relayPanel262(DWORD target){
 DWORD hud=U(0x799a3c),list=U(0x7997b4);
 if(!target||!hud||!list||!U(0x799804)||U(0x7998e0))return;
 int round=!_strnicmp((char*)target+0x58,"_old280",8);
 if(!round&&_strnicmp((char*)target+0x58,"_flat280",9))return;
 DWORD want=round?0x4dd2f0:0x4dd490,from=round?0x4dd490:0x4dd2f0;
 DWORD render=0,node=U(list+8);
 for(int n=0;node&&n<32;n++,node=U(node+12)){
  DWORD entry=(node+31)&~15u;
  if(U(entry)==want)return;
  if(U(entry)==from)render=entry;
 }
 if(!render)return;
 DWORD unit=U(0x7997b0);
 if(unit!=0xee&&unit!=0xe9)return;
 DWORD fresh[10][5]={{0}};
 const DWORD dest[10]={0x799804,0x799908,0x79991c,0x799930,0x799944,0x799958,0x79996c,0x799980,0x799994,0x7998a4};
 int count=round||U(0x7998a4)?9:10;
 for(int k=0;k<count;k++){
  char path[64];
  if(!k)snprintf(path,sizeof path,"graphics\\speedo\\_%s%d.psd",round?"old":"flat",unit==0xe9?280:160);
  else if(k<9)snprintf(path,sizeof path,"graphics\\numbers\\%sgear%d.psd",round?"":"70",k-1);
  else strcpy(path,"graphics\\speedo\\flatndle.psd");
#ifndef LABX
  ((void (__cdecl *)(char*,DWORD*))(raceBase+0x73c50))(path,fresh[k]);
#else
  if(!k)readout262=strstr(path,"280.psd")?280:160;
  fresh[k][0]=k==fail262?0:(round?100:200)+k;
#endif
  if(!fresh[k][0]){
   for(int j=0;j<k;j++)drop262(fresh[j][0]);
   report("Relay: unavailable Classic instrument texture");
   return;
  }
 }
 for(int k=0;k<count;k++){
  DWORD old=U(dest[k]);
  memcpy(&U(dest[k]),fresh[k],sizeof fresh[k]);
  drop262(old);
 }
 // The external RPM panel remains under gauge58's control.
 if(hud!=(DWORD)overlay58){
  memcpy(overlay58,(void*)hud,sizeof overlay58);
  U(0x799a3c)=hud=(DWORD)overlay58;
 }
 memcpy((void*)(hud+0x38),(void*)(target+0x38),0x30);
 memcpy((void*)(hud+0x88),(void*)(target+0x88),8);
 memcpy((void*)(hud+0x98),(void*)(target+0x98),16);
 U(hud+0x14)=U(target+0x14);
 U(0x799a08)=hud+(unit==0xee?0x88:0x8c);
 U(render)=want;
}
