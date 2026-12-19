/* Menu thumbnails are native bitmap objects. Only return objects still
   linked by FR2. Never retain a pointer across a resource reset. */
static unsigned reused84,requested84;
static DWORD existing84(DWORD link,const char *name){
 if(!name)return 0;
 char dxg[80];
 size_t n=strlen(name);
 if(n<5||n>=sizeof dxg||_stricmp(name+n-4,".PSD"))return 0;
 memcpy(dxg,name,n-3);
 memcpy(dxg+n-3,"dxg",4);
 requested84++;
 for(unsigned i=0;link&&i<8192;i++,link=U(link+0x50)){
  if(U(link+0x34)!=1||U(link+0x38)!=1||!U(link+0x30))continue;
  if(!_stricmp((const char*)U(link+0x30),dxg)){
   reused84++;
   return link;
  }
 }
 return 0;
}
static void resources84(int action){
 if(!diagnostics82||!raceBase)return;
 unsigned used=0;
 const BYTE *pool=(const BYTE*)(raceBase+0x79000);
 for(unsigned i=0;i<2048;i++)used+=!!(pool[60*i+10]&2);
 char line[160];
 snprintf(line,sizeof line,"%lu graphics event=%d screens=%u/2048 thumbnails=%u reused=%u",
          GetTickCount(),action,used,requested84,reused84);
 report(line);
}
