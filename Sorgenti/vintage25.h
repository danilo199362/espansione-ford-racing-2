
static BYTE historic[4][2][3][64*2160+16];
static int loaded25,locked25;
static const char file25[]="SAVEDATA\\Storiche25.dat";
static DWORD hash25(void){
 DWORD h=2166136261u;
 for(unsigned i=0;i<sizeof historic;i++)h=(h^((BYTE*)historic)[i])*16777619u;
 return h;
}
static void open25(void){
 if(loaded25)return;
 loaded25=1;
 for(int m=0;m<4;m++)for(int r=0;r<2;r++)for(int j=0;j<3;j++)
  U((raceBase+0x9600)+24*m+12*r+4*j)=(DWORD)historic[m][r][j]+recordOffset96(m);
 FILE *f=fopen(file25,"rb");
 if(!f){locked25=GetFileAttributesA(file25)!=INVALID_FILE_ATTRIBUTES;return;}
 DWORD h[2];
 locked25=!(fread(h,sizeof h,1,f)==1&&h[0]==0x2501&&
  fread(historic,sizeof historic,1,f)==1&&fgetc(f)==EOF&&h[1]==hash25());
 fclose(f);
 if(locked25){memset(historic,0,sizeof historic);report("Vintage records damaged - read only");}
}
static void save25(void){
 if(!loaded25||locked25||!U((raceBase+0x9520)))return;
 const char *tmp="SAVEDATA\\Storiche25.tmp";
 DWORD h[]={0x2501,hash25()};
 FILE *f=fopen(tmp,"wb");
 if(!f){report("Vintage records open failed");return;}
 int ok=fwrite(h,sizeof h,1,f)==1&&fwrite(historic,sizeof historic,1,f)==1;
 if(fclose(f)||!ok||!MoveFileExA(tmp,file25,MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))
  report("Vintage records save failed");
 else report("Vintage records saved");
}
