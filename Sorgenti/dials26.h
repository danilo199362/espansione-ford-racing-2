// Only imported X00..X23. Reserve the last 1000 rpm for the red sector,
// matching FR2's external dial. No change to measured rpm or shift logic.
static int dial26(float rpm){
 if(!(rpm>0 && rpm<=7000.f))return 0;
 return rpm<=4000.f?5:rpm<=5000.f?6:rpm<=6000.f?7:8;
}
static DWORD hud26[24][0xc8/4];
static int motorDial26(DWORD motor){
 if(!motor)return 0;
 const BYTE *key=(const BYTE*)motor;
 if(key[0]!='X'||key[1]<'0'||key[1]>'2'||key[2]<'0'||key[2]>'9'||key[3]||
    (key[1]=='2'&&key[2]>'3'))return 0;
 float rpm;
 memcpy(&rpm,key+0x2c,4);
 return dial26(rpm);
}
static void attachDial26(int i,BYTE *car,int category){
 DWORD source=U(car+0x190);
 int dial=motorDial26(U(car+0x188));
 if(i<0||i>=24||!source||!dial)return;
 // Keep the donor speedometer, geometry and needle calibration.
 // Older styles have only the external counter. Never modify a shared overlay.
 BYTE *copy=(BYTE*)hud26[i];
 if((DWORD)copy==source)return;
 memcpy(copy,(void*)source,0xc8);
 // Classic imports only. The mounting cap is independent of the speedometer.
 if(category==1)memcpy(copy+0x18,"_oldbzl",8);
 for(int view=0;view<2;view++){
  char *name=(char*)copy+0x68+16*view;
  const char *prefix=view?"_rvout":"_rvin";
  if(_strnicmp(name,prefix,strlen(prefix)))continue;
  snprintf(name,16,"%s%d",prefix,dial);
  float limit=dial*1000.f;
  memcpy(copy+0x90+view*4,&limit,4);
 }
 U(car+0x190)=(DWORD)copy;
}

// The three Classic imports built on modern donors use the complete native
// Old instrument set (speedometer, needle geometry, round gear indicator).
// Read the live overlay from the '49 Coupe or the Thunderbird. Only the
// imported car is redirected, and attachDial26 makes its own private copy.
static int round262(int i){return i==9||i==11||i==12;}
static void instruments262(int i,BYTE *car,const DWORD *orig){
 // X15 ('48 F1) takes its Old panel from F100_56. Share the source,
 // never the adjusted RPM scale or the car/engine record.
 int offroad=(i==13||i==14)&&specs[i].category==3;
 if((round262(i)&&specs[i].category==1)||offroad){
  DWORD node=orig[offroad?specs[15].donor:(i==9?0:7)];
  if(node){
   DWORD ref=U(((node+31)&~15u)+0x190);
   if(ref&&!_strnicmp((char*)ref+0x48,"_old160",8)&&
      !_strnicmp((char*)ref+0x58,"_old280",8)&&
      !_strnicmp((char*)ref+0x18,"_oldbzl",8))
    U(car+0x190)=ref;
  }
 }
 // X16 borrows its chassis from the 1965 F100. Take only the complete
 // MODERN_STYLE_240_10 from the Ford GT (slot 26). attachDial26
 // then fits the two 8k readouts to the FR100 7k engine.
 if(i==16&&specs[i].category==4&&orig[26]){
  DWORD ref=U(((orig[26]+31)&~15u)+0x190);
  if(ref&&!_strnicmp((char*)ref+0x18,"_bezel",7)&&
     !_strnicmp((char*)ref+0x48,"_spd240",8)&&
     !_strnicmp((char*)ref+0x58,"_spd400",8)&&
     !_strnicmp((char*)ref+0x68,"_rvin",5)&&
     !_strnicmp((char*)ref+0x78,"_rvout",6))
   U(car+0x190)=ref;
 }
 attachDial26(i,car,specs[i].category);
}
