// Relay, local full-size HUD only. FR2 inserts callbacks at the head of
// the list. A modern cockpit renders modbox, speed, rpm in that order.
// A race started on the Old dial has only one entry. Keep the original
// list and pass the same EAX (driver) and EDX (view) to each native draw.
__attribute__((naked,noinline)) static void modern2992(void){
 __asm__("pushal\n\tmovl $0x4dcf40,%edi\n\tcall *%edi\n\tpopal\n\t"
         "pushal\n\tmovl $0x4dd1f0,%edi\n\tcall *%edi\n\tpopal\n\t"
         "pushal\n\tmovl $0x4dcb30,%edi\n\tcall *%edi\n\tpopal\n\tret");
}
__attribute__((naked,noinline)) static void idleRpm2992(void){__asm__("ret");}
__attribute__((naked,noinline)) static void idleBox2992(void){__asm__("nop\n\tret");}

typedef struct {DWORD slot,image[5];} Face2992;
#ifdef LABX
static int fail2992=-1,loads2992;
static char paths2992[12][64];
#endif
static int stage2992(Face2992 *batch,int *count,DWORD slot,const char *folder,const char *file){
 char path[64];
 snprintf(path,sizeof path,"graphics\\%s\\%.15s.psd",folder,file);
 Face2992 *entry=batch+*count;
 entry->slot=slot;
#ifndef LABX
 ((void (__cdecl *)(char*,DWORD*))(raceBase+0x73c50))(path,entry->image);
#else
 strcpy(paths2992[*count],path);
 entry->image[0]=*count==fail2992?0:1000+(++loads2992);
#endif
 if(!entry->image[0])return 0;
 (*count)++;
 return 1;
}

// Returns true also on a failed load so the partial legacy update cannot
// mix a new needle scale with the previous face. Split uses a compact HUD.
static int panel2992(DWORD target){
 DWORD hud=U(0x799a3c),list=U(0x7997b4),unit=U(0x7997b0);
 if(!target||!hud||!list||!U(0x799804)||(unit!=0xe9&&unit!=0xee))return 0;
 DWORD speed=0,rpm=0,box=0,node=U(list+8);
 for(int n=0;node&&n<32;n++,node=U(node+12)){
  DWORD entry=(node+31)&~15u,fn=U(entry);
  if(fn==0x4dd2f0||fn==0x4dd1f0||fn==(DWORD)modern2992)speed=entry;
  else if(fn==0x4dcb30||fn==(DWORD)idleRpm2992)rpm=entry;
  else if(fn==0x4dcf40||fn==(DWORD)idleBox2992)box=entry;
 }
 if(!speed||(!rpm!=!box))return 0;
 const char *to=(const char*)target,*from=(const char*)hud;
 int modern=U(target+0x14)==2&&!_strnicmp(to+0x58,"_spd",4)&&!_strnicmp(to+0x68,"_rvin",5);
 if(!modern&&(U(target+0x14)!=3||_strnicmp(to+0x58,"_old280",8)))return 0;
 if(_strnicmp(to+0x78,"_rvout",6)||(_strnicmp(to+0x18,"_bezel",7)&&_strnicmp(to+0x18,"_oldbzl",8)))return 0;
 int old=U(speed)==0x4dd2f0;
 unsigned off=unit==0xee?0x48:0x58;
 Face2992 batch[12]={0};
 int count=0;
 if(_strnicmp(to+off,from+off,16)||old==modern)
  if(!stage2992(batch,&count,0x799804,"speedo",to+off))goto fail;
 if(!U(0x7997c8)||_strnicmp(to+0x18,from+0x18,16))
  if(!stage2992(batch,&count,0x7997c8,"speedo",to+0x18))goto fail;
 if(!U(0x7998f4)||_strnicmp(to+0x78,from+0x78,16))
  if(!stage2992(batch,&count,0x7998f4,"speedo",to+0x78))goto fail;
 if(modern){
  if(!U(0x7998e0)||old||_strnicmp(to+0x68,from+0x68,16))
   if(!stage2992(batch,&count,0x7998e0,"speedo",to+0x68))goto fail;
  if(!U(0x799818)&&!stage2992(batch,&count,0x799818,"speedo","modbox"))goto fail;
 }else for(int k=0;k<8;k++){
  DWORD slot=0x799908+20*k;
  if(!U(slot)){
   char name[]="gear0";name[4]+=k;
   if(!stage2992(batch,&count,slot,"numbers",name))goto fail;
  }
 }
 // FR2 releases all image slots at race teardown, even if inactive.
 // Keep the unchanging gear sprites cached across alternating handovers.
 for(int k=0;k<count;k++){
  DWORD slot=batch[k].slot,prior=U(slot);
  memcpy(&U(slot),batch[k].image,sizeof batch[k].image);
  drop262(prior);
 }
 if(!modern&&U(0x7998e0)){
  drop262(U(0x7998e0));memset(&U(0x7998e0),0,20);
 }
 if(target!=(DWORD)overlay58)memcpy(overlay58,to,sizeof overlay58);
 U(0x799a3c)=(DWORD)overlay58;
 U(0x799a08)=(DWORD)overlay58+(unit==0xee?0x88:0x8c);
 U(speed)=modern?(rpm?0x4dd1f0:(DWORD)modern2992):0x4dd2f0;
 if(rpm){
  U(rpm)=modern?0x4dcb30:(DWORD)idleRpm2992;
  U(box)=modern?0x4dcf40:(DWORD)idleBox2992;
 }
 return 1;
fail:
 while(count)drop262(batch[--count].image[0]);
 report("Relay: instrument texture unavailable, kept previous layout");
 return 1;
}
