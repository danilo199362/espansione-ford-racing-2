/* 26 FR3 course IDs + 2 reverse oval layouts. Index zero is unused.
   Each native track holds 6 modes x 6 classes x 5 entries of 12 bytes. */
static BYTE fr3records[4][3][29*2160+16];
static int loaded20,locked20;
static const char file20[]="SAVEDATA\\FR3-Records20.dat";
static DWORD hash20(void){
 DWORD h=2166136261u;
 for(unsigned i=0;i<sizeof fr3records;i++)h=(h^((BYTE*)fr3records)[i])*16777619u;
 return h;
}
static void open20(void){
 if(loaded20)return;
 loaded20=1;
 for(int m=0;m<4;m++)for(int j=0;j<3;j++)
  U((raceBase+0x9400)+12*m+4*j)=(DWORD)fr3records[m][j]+recordOffset96(m);
 FILE *f=fopen(file20,"rb");
 if(!f){locked20=GetFileAttributesA(file20)!=INVALID_FILE_ATTRIBUTES;return;}
 DWORD h[2];
 locked20=!(fread(h,sizeof h,1,f)==1&&h[0]==0x2001&&
  fread(fr3records,sizeof fr3records,1,f)==1&&fgetc(f)==EOF&&h[1]==hash20());
 fclose(f);
 if(locked20){memset(fr3records,0,sizeof fr3records);report("FR3 records damaged - read only");}
}
static void save20(void){
 if(!loaded20||locked20||!U((raceBase+0x9444)))return;
 const char *tmp="SAVEDATA\\FR3-Records20.tmp";
 DWORD h[]={0x2001,hash20()};
 FILE *f=fopen(tmp,"wb");
 if(!f){report("FR3 records open failed");return;}
 int ok=fwrite(h,sizeof h,1,f)==1&&fwrite(fr3records,sizeof fr3records,1,f)==1;
 if(fclose(f)||!ok||!MoveFileExA(tmp,file20,MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))
  report("FR3 records save failed");
 else report("FR3 records saved");
}
static void race20(void){
 DWORD addr=U((raceBase+0x900c)),i=0;
 if(addr>=(raceBase+0x8900)&&addr<(raceBase+0x8f80)&&!(addr&63)){
  open20();
  i=1+(addr-(raceBase+0x8900))/64;
  if(U((raceBase+0x1e00)))i=(i==19||i==20)?i+8:1+((i-1)^1);
 }
 U((raceBase+0x9444))=i;
 U((raceBase+0x9448))=U((raceBase+0x9024));
}
