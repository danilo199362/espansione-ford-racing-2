/* Separate lap-time tables, native layout. */
static BYTE tables[3][2][3][64*2160+16];
static const char file12[]="SAVEDATA\\Expansion12.dat";
static int opened,locked;
static DWORD checksum12(void){
 DWORD h=2166136261u;
 for(unsigned i=0;i<sizeof tables;i++)h=(h^((BYTE*)tables)[i])*16777619u;
 return h;
}
static void open12(void){
 if(opened)return;
 opened=1;
 for(int i=0;i<18;i++)U((raceBase+0x9100)+4*i)=(DWORD)tables[i/6][i/3%2][i%3]+recordOffset96(i/6+1);
 FILE *f=fopen(file12,"rb");
 if(!f){locked=GetFileAttributesA(file12)!=INVALID_FILE_ATTRIBUTES;return;}
 DWORD h[2];
 locked=!(fread(h,sizeof h,1,f)==1&&h[0]==0x1202&&fread(tables,sizeof tables,1,f)==1&&fgetc(f)==EOF&&checksum12()==h[1]);
 fclose(f);
 if(locked){memset(tables,0,sizeof tables);report("Records damaged - read only");}
}
static void save12(void){
 if(!opened||locked||!U((raceBase+0x9024))||U((raceBase+0x900c)))return;
 const char *tmp="SAVEDATA\\Expansion12.tmp";
 DWORD h[]={0x1202,checksum12()};
 FILE *f=fopen(tmp,"wb");
 if(!f){report("Records open failed");return;}
 int ok=fwrite(h,sizeof h,1,f)==1&&fwrite(tables,sizeof tables,1,f)==1;
 if(fclose(f)||!ok||!MoveFileExA(tmp,file12,MOVEFILE_REPLACE_EXISTING))report("Records save failed");
}
static DWORD hud12(DWORD player){
 static wchar_t line[32];
 if(!enabled)return 0;
 int j=player<2&&player<humans?player:0;
 if(mode==1)swprintf(line,32,L"TURBO %d S%ls",(int)ceil(cars[j].turboLeft-.000002),cars[j].boosting?L" >>>":L"");
 else if(mode==2&&finished)swprintf(line,32,L"%ls %d",hud77()->finish,score);
 else if(mode==2){
  int sec=(int)ceilf(fmaxf(0,end19-elapsed));
  const wchar_t *title=hud77()->passes;
  if(elapsed<until19)swprintf(line,32,L"%ls %d  %d S  %+d S",title,score,sec,notice19);
  else swprintf(line,32,L"%ls %d  %d S  %d/5",title,score,sec,clean19%5);
 }
 else swprintf(line,32,L"%ls %d/%d  P%d  %d/%d",hud77()->relay,1+score,relayLaps22,holder+1,score,relayLaps22-1);
 return (DWORD)line;
}
