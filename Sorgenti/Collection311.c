/* Expansion 3.1.3. Separate native extension to retain the 3.1 ABI and
   the original module fingerprint required by the Ford Challenge installer. */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#ifndef U
#define U(a) (*(DWORD*)(a))
#endif
typedef int (__cdecl *EventFn)(int,void *);
static EventFn expansion;
static BYTE *addon;
static int career;
static const struct {int donor,category;const char *shape;const wchar_t *title;} specs[]={
#include "models.inc"
};
static DWORD nodeData(DWORD n){return (n+31)&~15u;}
static int connect311(void){
    if(addon)return 1;
    EventFn fn=(EventFn)GetProcAddress(GetModuleHandleW(L"FR2X82.dll"),"Event");
    if(!fn)return 0;
    const DWORD sites[][2]={{0x4384dd,0x77580},{0x43851e,0x77620},{0x49bc57,0x4c00},{0x409d9f,0x860}};
    for(int i=0;i<4;i++){
        DWORD at=sites[i][0];
        BYTE *p=(BYTE*)(at+4+U(at)-sites[i][1]);
        MEMORY_BASIC_INFORMATION mem;
        if(!VirtualQuery(p+0x1000,&mem,sizeof mem)||mem.AllocationBase!=p||mem.State!=MEM_COMMIT||
           (mem.Protect!=PAGE_READWRITE&&mem.Protect!=PAGE_EXECUTE_READWRITE))continue;
        if(!U(p+0x1000))continue;
        expansion=fn;addon=p;return 1;
    }
    return 0;
}
static int imported311(DWORD car){
    DWORD body=car?U(car+0x174):0;if(!body)return -1;
    const char *s=(const char*)(body+0x58);
    for(int i=0;i<4&&s[0]=='.'&&s[1]=='\\';i++)s+=2;
    if(s[0]!='X'||s[1]<'0'||s[1]>'2'||s[2]<'0'||s[2]>'9'||s[3])return -1;
    int id=(s[1]-'0')*10+s[2]-'0';
    return id<24?id:-1;
}
static const wchar_t *actualName(DWORD car){
    int i=imported311(car);
    return i<0?NULL:specs[i].title;
}
/* EDX is the actual vehicle definition, EAX the donor's string index.
   Leave the translated "eliminated" prefix to the game. */
__declspec(naked) static void carNameHook(void){
    __asm {pushad}
    __asm {push edx}
    __asm {call actualName}
    __asm {add esp,4}
    __asm {test eax,eax}
    __asm {jz original}
    __asm {mov [esp+28],eax}
    __asm {popad}
    __asm {ret}
    __asm {original: popad}
    __asm {push 4b4620h}
    __asm {ret}
}
/* The persistent rival line reads the donor's text ID into EAX, losing
   the definition pointer. Re-read the same entity used by the distance
   line, every frame, including after a rival change. The two native
   "%s" formatters have room for 32 wide characters including the NUL. */
static const wchar_t *rival312(DWORD resume){
    DWORD at=resume==0x4af81f?0x7851f4:resume==0x4b2725?0x7853f0:0;
    if(!at||!U(at))return NULL;
    DWORD props=U(U(at)+4);
    int id=props?imported311(U(props+0x134)):-1;
    if(id<0)return NULL;
    return id==17?L"AIR FORCE RESERVE FORD FOCUS":specs[id].title;
}
__declspec(naked) static void rivalHook(void){
    __asm {pushad}
    __asm {push dword ptr [esp+32]}
    __asm {call rival312}
    __asm {add esp,4}
    __asm {test eax,eax}
    __asm {jz original}
    __asm {mov [esp+28],eax}
    __asm {popad}
    __asm {ret}
    __asm {original: popad}
    __asm {push 4b4620h}
    __asm {ret}
}
/* FR2 has built the native mixed list. Append the imported nodes from
   this class without touching the 25.94 shuffle or the player's choice. */
static DWORD mixed311(DWORD frame,DWORD n){
    DWORD ctx=U(0x52c5d0);
    if(!ctx||!n||n>=20||U(frame-0x44)!=1||U(ctx+0x58)!=1||U(ctx+0xb80)==3)return n;
    if(U(ctx)!=1&&U(ctx)!=3&&U(ctx)!=8)return n;
    DWORD group=U(frame-0x3c),own=U(frame-0x34),db=U(frame-0x48);
    if(!own||group<1||group>4||!db||db!=U(0x52f8b8)||U(db+4)!=35||
       !connect311()||U(addon+0x1030)||own==U(addon+0x9540)||own==U(addon+0x9544))return n;
    DWORD *pool=(DWORD*)(frame-0x98);
    for(DWORD j=0;j<n;j++)if(imported311(pool[j])>=0)return n;
    DWORD q=expansion(60,(void*)group);
    for(int k=0;q&&k<15&&n<20;k++,q=expansion(61,(void*)q)){
        DWORD car=nodeData(q);
        int i=imported311(car);
        if(i<0||specs[i].category!=(int)group||U(car+0x140)!=group||!U(car+0x188))continue;
        DWORD j=0;while(j<n&&pool[j]!=car)j++;
        if(j!=n)continue;
        if(car==own)U(frame-0x30)=n;
        pool[n++]=car;
    }
    return n;
}
__declspec(naked) static void gridHook(void){
    __asm {pushad}
    __asm {push ecx}
    __asm {push ebp}
    __asm {call mixed311}
    __asm {add esp,8}
    __asm {mov [esp+24],eax}
    __asm {popad}
    __asm {mov eax,[ebp-28h]}
    __asm {mov edi,3}
    __asm {push 470303h}
    __asm {ret}
}

#define NT 30
static const struct {const char *id;int course;} tracks[NT]={
    {"BAYA",0},
    {"BAYB",0},
    {"BAYC",0},
    {"DESA",0},
    {"DESB",0},
    {"DESC",0},
    {"FLORA",0},
    {"FLORB",0},
    {"FLORC",0},
    {"JUNGA",0},
    {"JUNGB",0},
    {"JUNGC",0},
    {"OVAL2",0},
    {"OVAL3",0},
    {"SPRING",0},
    {"SPRING2",0},
    {"ALASA",1},
    {"ALASB",3},
    {"ALASC",5},
    {"ENGA",7},
    {"ENGB",9},
    {"ENGC",11},
    {"JAPA",13},
    {"JAPB",15},
    {"JAPC",17},
    {"OVAL1F",19},
    {"OVAL2F",20},
    {"PACA",21},
    {"PACB",23},
    {"PACC",25},
};
static const char *trackArt[]={"Bay_A","Bay_B","Bay_C","Desert_A","Desert_B","Desert_C","Flor_A","Flor_B","Flor_C","Jungle_A","Jungle_B","Jungle_C","Oval_A","Oval_B","Spring_A","Spring_B","ZALASAF","ZALASBF","ZALASCF","ZENGAF","ZENGBF","ZENGCF","ZJAPAF","ZJAPBF","ZJAPCF","ZOVAL1F","ZOVAL2F","ZPACAF","ZPACBF","ZPACCF"};
static int layoutId(int course,int *reverse){
    for(int i=16;i<NT;i++){
        int idx=tracks[i].course;
        if(idx==course){*reverse=0;return i;}
        if(idx!=19&&idx!=20&&idx+1==course){*reverse=1;return i;}
    }return -1;
}
static int trackFromNode(DWORD n){
    if(!n)return -1;DWORD d=nodeData(n);
    for(int i=0;i<16;i++)if(!_stricmp((char*)d,tracks[i].id)||!_stricmp((char*)(d+0x15),trackArt[i]))return i;
    return -1;
}

/* Never edit FR2's eight-mode array. Each slot has a separate, versioned
   sidecar. Retain the prior file if a write fails. */
typedef struct {DWORD magic;BYTE earned[3][NT];} Collection311;
static Collection311 saved;
static int slot=-1,trophyPage;
/* Use one explicit directory for both sides of the atomic rename.
   A legacy 32-bit process installed in Program Files may have a virtual
   SAVEDATA tree. Do not mix the redirected and physical directories. */
static wchar_t store313[MAX_PATH],legacy313[MAX_PATH];
static int under313(const wchar_t *game,const wchar_t *root){
    size_t n=wcslen(root);
    return n&&game[1]==L':'&&!_wcsnicmp(game,root,n)&&game[n]==L'\\';
}
static int paths313(const wchar_t *game,const wchar_t *local,int useVirtual){
    wchar_t target[MAX_PATH],legacy[MAX_PATH];
    if(_snwprintf_s(legacy,MAX_PATH,_TRUNCATE,L"%ls\\SAVEDATA\\FR2Collection311",game)<0)return 0;
    if(useVirtual){
        if(!local[0]||_snwprintf_s(target,MAX_PATH,_TRUNCATE,L"%ls\\VirtualStore%ls",local,legacy+2)<0)return 0;
    }else wcscpy_s(target,MAX_PATH,legacy);
    if(wcslen(target)+40>=MAX_PATH)return 0;
    wcscpy_s(legacy313,MAX_PATH,legacy);
    wcscpy_s(store313,MAX_PATH,target);
    return 1;
}
static int resolve313(void){
    if(store313[0])return 1;
    wchar_t game[MAX_PATH],value[MAX_PATH];
    DWORD len=GetModuleFileNameW(NULL,game,MAX_PATH);
    if(!len||len>=MAX_PATH)return 0;
    wchar_t *tail=wcsrchr(game,L'\\');if(!tail)return 0;*tail=0;
    const wchar_t *roots[]={L"ProgramFiles(x86)",L"ProgramFiles",L"ProgramW6432"};
    for(int i=0;i<3;i++){
        len=GetEnvironmentVariableW(roots[i],value,MAX_PATH);
        if(len&&len<MAX_PATH&&under313(game,value)){
            len=GetEnvironmentVariableW(L"LOCALAPPDATA",value,MAX_PATH);
            return len&&len<MAX_PATH&&paths313(game,value,1);
        }
    }
    return paths313(game,L"",0);
}
static int ensure313(const wchar_t *path){
    DWORD attr=GetFileAttributesW(path);
    if(attr!=INVALID_FILE_ATTRIBUTES)return !!(attr&FILE_ATTRIBUTE_DIRECTORY);
    wchar_t parent[MAX_PATH];wcscpy_s(parent,MAX_PATH,path);
    wchar_t *tail=wcsrchr(parent,L'\\');
    if(!tail||tail<=parent+2)return 0;
    *tail=0;
    if(!ensure313(parent))return 0;
    return CreateDirectoryW(path,NULL)||GetLastError()==ERROR_ALREADY_EXISTS;
}
static int savePath(int pilot,wchar_t *file,int writing){
    if(!resolve313()||(writing&&!ensure313(store313)))return 0;
    swprintf_s(file,MAX_PATH,L"%ls\\Pilot%d.dat",store313,pilot+1);
    if(!writing&&wcscmp(store313,legacy313)&&GetFileAttributesW(file)==INVALID_FILE_ATTRIBUTES){
        DWORD err=GetLastError();
        if(err==ERROR_FILE_NOT_FOUND||err==ERROR_PATH_NOT_FOUND)
            swprintf_s(file,MAX_PATH,L"%ls\\Pilot%d.dat",legacy313,pilot+1);
    }
    return 1;
}
static int writePilot(int pilot,const Collection311 *next){
    wchar_t path[MAX_PATH],temp[MAX_PATH];
    if(pilot<0||pilot>=3||!savePath(pilot,path,1))return 0;
    swprintf_s(temp,MAX_PATH,L"%ls.%lu.tmp",path,GetCurrentProcessId());
    HANDLE f=CreateFileW(temp,GENERIC_WRITE,0,NULL,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,NULL);
    if(f==INVALID_HANDLE_VALUE)return 0;
    DWORD n=0;
    int ok=WriteFile(f,next,sizeof *next,&n,NULL)&&n==sizeof *next&&FlushFileBuffers(f);
    CloseHandle(f);
    if(!ok||!MoveFileExW(temp,path,MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)){
        DWORD err=GetLastError();DeleteFileW(temp);SetLastError(err);return 0;
    }
    if(pilot==slot)saved=*next;
    return 1;
}
// Keep PilotN.dat byte-identical for Ford Challenge and 3.1.4.
typedef struct {DWORD magic;BYTE earned[NT];DWORD best[NT][2][5];} DriftBook;
static DriftBook book;
static int bookSlot=-1;
#include "Records386.h"
// Metadata is optional. Do not extend or replace the 3.1.5 score format.
// A row is used only if its mirrored points still match the main book.
typedef struct { DWORD magic; Entry386 rows[NT][2][5]; } Labels386;
static Labels386 labels386;
static wchar_t selected386[40];
static void loadLabels386(int pilot){
    wchar_t file[MAX_PATH];
    swprintf_s(file,MAX_PATH,L"%ls\\DriftCars%d.dat",store313,pilot+1);
    HANDLE f=CreateFileW(file,GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);
    DWORD n=0;int valid=0;
    if(f!=INVALID_HANDLE_VALUE){
        valid=GetFileSize(f,NULL)==sizeof labels386&&ReadFile(f,&labels386,sizeof labels386,&n,NULL)
            &&n==sizeof labels386&&labels386.magic==0x36384344;
        CloseHandle(f);
    }
    if(!valid)memset(&labels386,0,sizeof labels386);
    labels386.magic=0x36384344;
    for(int t=0;t<NT;t++)for(int d=0;d<2;d++)for(int j=0;j<5;j++){
        Entry386 *r=&labels386.rows[t][d][j];
        if(!r->points||r->points!=book.best[t][d][j])memset(r,0,sizeof *r);
        r->car[39]=0;
    }
}
static void saveLabels386(int pilot,const Labels386 *data){
    wchar_t file[MAX_PATH],temp[MAX_PATH];
    swprintf_s(file,MAX_PATH,L"%ls\\DriftCars%d.dat",store313,pilot+1);
    swprintf_s(temp,MAX_PATH,L"%ls.%lu.tmp",file,GetCurrentProcessId());
    HANDLE f=CreateFileW(temp,GENERIC_WRITE,0,NULL,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,NULL);
    if(f==INVALID_HANDLE_VALUE)return;
    DWORD n=0;
    int ok=WriteFile(f,data,sizeof *data,&n,NULL)&&n==sizeof *data&&FlushFileBuffers(f);
    CloseHandle(f);
    if(!ok||!MoveFileExW(temp,file,MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))DeleteFileW(temp);
}
static const wchar_t *translated386(DWORD id){
    const wchar_t *value;
    __asm {mov eax,id}
    __asm {mov ecx,4b4620h}
    __asm {call ecx}
    __asm {mov value,eax}
    return value;
}
static void capture386(DWORD node){
    selected386[0]=0;
    if(!node)return;
    DWORD car=nodeData(node);
    const wchar_t *name=actualName(car);
    if(!name&&U(car+0x38))name=translated386(U(car+0x38));
    if(name)wcsncpy_s(selected386,40,name,_TRUNCATE);
}
static void publish386(int t,int dir,int highlight){
    Cars386 info;
    memcpy(info.rows,labels386.rows[t][dir],sizeof info.rows);
    info.highlight=highlight;
    expansion(316,book.best[t][dir]);
    expansion(323,&info);
}
static int loadBook(int pilot){
    bookSlot=-1;
    DriftBook next={0x35315244};
    wchar_t path[MAX_PATH];
    swprintf_s(path,MAX_PATH,L"%ls\\Drift%d.dat",store313,pilot+1);
    HANDLE f=CreateFileW(path,GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);
    if(f==INVALID_HANDLE_VALUE){
        DWORD reason=GetLastError();
        if(reason!=ERROR_FILE_NOT_FOUND&&reason!=ERROR_PATH_NOT_FOUND)return 0;
    }else{
        DWORD n=0;
        int ok=GetFileSize(f,NULL)==sizeof next&&ReadFile(f,&next,sizeof next,&n,NULL)&&n==sizeof next;
        CloseHandle(f);
        if(!ok||next.magic!=0x35315244)return 0;
        for(int i=0;i<NT;i++)if(next.earned[i]>3)return 0;
    }
    book=next;bookSlot=pilot;loadLabels386(pilot);return 1;
}
static int writeBook(int pilot,const DriftBook *next){
    wchar_t path[MAX_PATH],temp[MAX_PATH];
    if(pilot<0||pilot>=3||!resolve313()||!ensure313(store313))return 0;
    swprintf_s(path,MAX_PATH,L"%ls\\Drift%d.dat",store313,pilot+1);
    swprintf_s(temp,MAX_PATH,L"%ls.%lu.tmp",path,GetCurrentProcessId());
    HANDLE f=CreateFileW(temp,GENERIC_WRITE,0,NULL,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,NULL);
    if(f==INVALID_HANDLE_VALUE)return 0;
    DWORD n=0;
    int ok=WriteFile(f,next,sizeof *next,&n,NULL)&&n==sizeof *next&&FlushFileBuffers(f);
    CloseHandle(f);
    if(!ok||!MoveFileExW(temp,path,MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)){
        DWORD err=GetLastError();DeleteFileW(temp);SetLastError(err);return 0;
    }
    if(bookSlot==pilot)book=*next;
    return 1;
}
static void resetPilot(int pilot){
    DriftBook clear={0x35315244};
    if(writeBook(pilot,&clear)){
        static const Labels386 empty={0x36384344};
        if(pilot==bookSlot)labels386=empty;
        wchar_t file[MAX_PATH];
        swprintf_s(file,MAX_PATH,L"%ls\\DriftCars%d.dat",store313,pilot+1);
        DeleteFileW(file);
    }else if(pilot==bookSlot)bookSlot=-1;
    Collection311 blank={0x31314346};
    if(!writePilot(pilot,&blank)&&pilot==slot)slot=-1;
}
static int selectPilot(void){
    int pilot=U(0x77c960);DWORD ctx=U(0x52c5d0);
    if(ctx&&(U(ctx+0xc48)==3||U(ctx+0xc48)==5))pilot=U(0x52c554);
    if(pilot<0||pilot>=3){slot=-1;return 0;}
    if(slot==pilot)return 1;
    slot=-1;
    Collection311 next={0x31314346};
    wchar_t path[MAX_PATH];if(!savePath(pilot,path,0))return 0;
    HANDLE f=CreateFileW(path,GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);
    if(f==INVALID_HANDLE_VALUE){
        DWORD reason=GetLastError();
        if(reason!=ERROR_FILE_NOT_FOUND&&reason!=ERROR_PATH_NOT_FOUND)return 0;
    }else{
        DWORD n=0;
        int ok=GetFileSize(f,NULL)==sizeof next&&ReadFile(f,&next,sizeof next,&n,NULL)&&n==sizeof next;
        CloseHandle(f);
        if(!ok||next.magic!=0x31314346)return 0;
        for(int i=0;i<3;i++)for(int j=0;j<NT;j++)if(next.earned[i][j]>3)return 0;
    }
    loadBook(pilot);slot=pilot;saved=next;return 1;
}
static int completed(int i){
    if(slot<0||i<0||i>3)return 0;
    if(i==3){
        if(bookSlot!=slot)return 0;
        for(int t=0;t<NT;t++)if(book.earned[t]!=3)return 0;
        return 1;
    }
    for(int j=0;j<NT;j++)if(saved.earned[i][j]!=3)return 0;
    return 1;
}
static int activeTrack(DWORD ctx,int *dir){
    DWORD ptr=U(addon+0x900c),base=(DWORD)(addon+0x8900);
    *dir=!!U(addon+0x1e00);
    if(ptr){
        if(ptr<base||ptr>=base+26*64||((ptr-base)&63))return -1;
        int reverse=0,t=layoutId(1+(ptr-base)/64,&reverse);
        *dir^=reverse;return t;
    }
    for(int i=0;i<16;i++)if(!_stricmp((const char*)(ctx+8),tracks[i].id))return i;
    return -1;
}
/* 3.1.3. Snapshot the loaded course immediately after event 30. The
   settings and record screens also use the direction word as scratch.
   Never combine the course of one race with the direction of another. */
typedef struct {int mode,track,reverse,pilot,ready,challenge;} Run313;
// A Ford Challenge card runs in the same solo engine, outside the
// Collection menu. Only its score belongs in the shared track records.
static int challenge390(DWORD ctx){
    if(U(ctx+0xb80)!=2||U(ctx+0xb88)!=1||U(ctx)!=5)return 0;
    const char *card=(const char*)(ctx+0xc58);
    return !memcmp(card,"JFC21",5)&&card[5]>='0'&&card[5]<='9'&&
        card[6]>='0'&&card[6]<='9'&&(card[5]!='0'||card[6]!='0')&&
        card[7]>='1'&&card[7]<='4'&&!card[8];
}
static int scoreSource390(DWORD ctx,int menu,int extra){
    if(U(ctx+0xb88)==1)
        return (extra==2||extra==4)&&challenge390(ctx);
    return menu>0||(!menu&&U(ctx+0xb80)==2&&U(ctx+0xb88)==2);
}
static Run313 run313;
static int menu313; /* 1 after the single-player Collection screen, -1 outside */
static int playback313(void){
    DWORD replay=U(0x52febc);
    return replay&&(U(replay+8)==1||U(replay+12)==3);
}
static void log313(const char *event,int mask){
    DWORD code=GetLastError();
    if(strcmp(event,"save-error")&&!GetPrivateProfileIntA("Expansion","Telemetry",0,".\\Expansion.ini"))return;
    if(!resolve313()||!ensure313(store313))return;
    wchar_t path[MAX_PATH];swprintf_s(path,MAX_PATH,L"%ls\\Sessione.log",store313);
    FILE *f=_wfopen(path,L"a");
    if(!f)return;
    fprintf(f,"3.1.3 %s pilot=%d mode=%d course=%s reverse=%d mask=%d error=%lu\n",event,
        run313.pilot+1,run313.mode+1,tracks[run313.track].id,run313.reverse,mask,!strcmp(event,"save-error")?code:0);
    fclose(f);
}
static int extra315(int offset){
    int id=U(addon+offset);
    return id==2&&U(addon+0x9e04)?4:id;
}
static void begin313(void){
    memset(&run313,0,sizeof run313);
    DWORD ctx=U(0x52c5d0);
    if(career||!ctx||U(ctx)!=5||U(ctx+0x58)!=1||U(ctx+0xb80)==3||
       !connect311()||U(addon+0x1030)||playback313())return;
    int m=extra315(0x9024)-1;
    if(m<0||m>3||!scoreSource390(ctx,menu313,m+1)||
       (challenge390(ctx)&&m!=3)||
       U(ctx+0xc48)==3||U(ctx+0xc48)==5||!selectPilot())return;
    int dir,t=activeTrack(ctx,&dir);
    if(t<0)return;
    run313.challenge=challenge390(ctx);
    run313.mode=m;run313.track=t;run313.reverse=dir;run313.pilot=slot;
    if(m==3){
        if(bookSlot!=slot)return;
        run313.ready=1;
        capture386(U(ctx+0xc28));
        publish386(t,dir,-1);
        log313("grid",book.earned[t]);return;
    }
    run313.ready=1;
    log313("grid",saved.earned[m][t]);
}
static void result313(int won){
    if(!run313.ready||career)return;
    run313.ready=0;
    DWORD ctx=U(0x52c5d0);
    if(!ctx||U(ctx)!=5||U(ctx+0x58)!=1||U(ctx+0xb80)==3||
       U(addon+0x1030)||playback313()||!selectPilot()||slot!=run313.pilot)return;
    int m=run313.mode,t=run313.track;
    if(m==3){
        if(bookSlot!=slot)return;
        int dir=run313.reverse;
        DriftBook next=book;
        DWORD points=expansion(315,NULL),*top=next.best[t][dir];
        if(points>999999)return;
        if(!run313.challenge&&won&&expansion(71,(void*)1))next.earned[t]|=(BYTE)(1<<dir);
        int rank=-1;
        for(int k=0;k<5;k++)if(points>top[k]){
            memmove(top+k+1,top+k,(4-k)*sizeof(DWORD));top[k]=points;rank=k;break;
        }
        if(memcmp(&book,&next,sizeof next)&&!writeBook(slot,&next)){
            log313("save-error",book.earned[t]);rank=-1;
        }
        if(rank>=0){
            Entry386 *rows=labels386.rows[t][dir];
            memmove(rows+rank+1,rows+rank,(4-rank)*sizeof *rows);
            memset(rows+rank,0,sizeof *rows);
            rows[rank].points=points;
            wcscpy_s(rows[rank].car,40,selected386);
            saveLabels386(slot,&labels386);
        }
        publish386(t,dir,rank);return;
    }
    if(!won||(m==1&&!expansion(71,(void*)1))){log313("lost",saved.earned[m][t]);return;}
    Collection311 next=saved;
    next.earned[m][t]|=(BYTE)(1<<run313.reverse);
    if(next.earned[m][t]!=saved.earned[m][t]&&!writePilot(slot,&next)){
        log313("save-error",saved.earned[m][t]);
        OutputDebugStringA("Expansion 3.1.3: could not save Collection progress");
        return;
    }
    log313("won",saved.earned[m][t]);
}
__declspec(naked) static void startHook313(void){
    __asm {pushfd}
    __asm {pushad}
    __asm {call begin313}
    __asm {popad}
    __asm {popfd}
    __asm {push 4da6f0h}
    __asm {ret}
}
/* Entry to the common result handler. BL holds the native win flag,
   before the conditional write to the eight original emblems. */
__declspec(naked) static void resultHook313(void){
    __asm {pushfd}
    __asm {pushad}
    __asm {movzx eax,bl}
    __asm {push eax}
    __asm {call result313}
    __asm {add esp,4}
    __asm {popad}
    __asm {popfd}
    __asm {push 46ccc0h}
    __asm {ret}
}
static int stamp(int native){
    if(native!=5||!connect311())return 0;
    DWORD id=U(addon+0x9024);
    return id>=1&&id<=3;
}
__declspec(naked) static void stampHook(void){
    __asm {pushad}
    __asm {push edx}
    __asm {call stamp}
    __asm {add esp,4}
    __asm {test eax,eax}
    __asm {popad}
    __asm {jz original}
    __asm {ret}
    __asm {original: push 4e0030h}
    __asm {ret}
}
static int collectionMode(int native,int extra){
    return native==5&&extra>=1&&extra<=4?7+extra:-1;
}
static int soloCollectionPage(void){
    DWORD ctx=U(0x52c5d0);
    return ctx&&connect311()&&!U(addon+0x1030)&&U(ctx+0xb80)!=3&&
        collectionMode(U(ctx),extra315(0x9034))>=8;
}
static int hasCircuitEmblem(const Collection311 *s,int track,int mode){
    if(mode==11)return track>=0&&track<NT&&slot>=0&&bookSlot==slot&&book.earned[track]==3;
    return track>=0&&track<NT&&mode>=8&&mode<=10&&s->earned[mode-8][track]==3;
}
/* Only user-confirmed create/replace actions, never the game's startup
   loop which initialises all three empty slot structures on every boot. */
__declspec(naked) static void resetHook(void){
    __asm {pushad}
    __asm {push eax}
    __asm {call resetPilot}
    __asm {add esp,4}
    __asm {popad}
    __asm {push 470520h}
    __asm {ret}
}

static int circuitBadge(DWORD node,DWORD rowOffset,int native){
    int reverse=0,track=-1;
    if(!selectPilot()||rowOffset>8||(rowOffset&3))return 0;
    if(U(addon+0x9200))
        track=layoutId(U(addon+0x9460+rowOffset),&reverse);
    else track=trackFromNode(node);
    return hasCircuitEmblem(&saved,track,collectionMode(native,extra315(0x9034)));
}
__declspec(naked) static void circuitBadgeHook(void){
    __asm {pushad}
    __asm {call soloCollectionPage}
    __asm {test eax,eax}
    __asm {jz original}
    /* The native renderer binds the current node and card offset before
       this query. The expansion maps each imported card to a layout ID. */
    __asm {push dword ptr [esp+20]}
    __asm {push dword ptr [ebp-14h]}
    __asm {push dword ptr [ebp-18h]}
    __asm {call circuitBadge}
    __asm {add esp,12}
    __asm {mov [esp+28],eax}
    __asm {popad}
    __asm {ret}
    __asm {original: popad}
    __asm {push 4e0330h}
    __asm {ret}
}
static const char *circuitTexture(const char *original){
    static const char *const paths[]={"GRAPHICS\\GAME\\MODEICON\\BOOST.PSD",
        "GRAPHICS\\GAME\\MODEICON\\OVERT.PSD","GRAPHICS\\GAME\\MODEICON\\RELAY.PSD","GRAPHICS\\GAME\\MODEICON\\DRIFT.PSD"};
    DWORD ctx=U(0x52c5d0);
    if(!soloCollectionPage()||!ctx)return original;
    int mode=collectionMode(U(ctx),extra315(0x9034));
    return mode>=8?paths[mode-8]:original;
}
__declspec(naked) static void circuitTextureHook(void){
    __asm {pushad}
    __asm {push eax}
    __asm {call circuitTexture}
    __asm {add esp,4}
    __asm {mov [esp+28],eax}
    __asm {popad}
    __asm {push 459aa0h}
    __asm {ret}
}
static void property(DWORD w,DWORD table,DWORD value){
    if(!w)return;DWORD fn=U(table+4*U(w));
    __asm {mov eax,w}
    __asm {mov edx,value}
    __asm {call fn}
}
/* A positive localisation ID takes precedence over the widget's literal string. */
static void literalCaption(DWORD w,const wchar_t *text){
    property(w,0x77ae88,0);
    property(w,0x77aeac,(DWORD)text);
}
typedef struct {char path[96];DWORD texture;} ImageRef;
static ImageRef images[128];static int imageCount;
static DWORD getImage(const char *relative){
    char path[96];sprintf_s(path,sizeof path,"GRAPHICS\\GAME\\%s.dxg",relative);
    /* Keep one loader reference per image until the screen is closed. */
    for(int i=0;i<imageCount;i++)if(!_stricmp(images[i].path,path))return images[i].texture;
    if(imageCount>=sizeof images/sizeof *images||GetFileAttributesA(path)==INVALID_FILE_ATTRIBUTES)return 0;
    strcpy_s(strrchr(path,'.'),5,".PSD");DWORD result;
    __asm {lea eax,path}
    __asm {mov edx,1}
    __asm {mov ebx,2}
    __asm {mov ecx,422830h}
    __asm {call ecx}
    __asm {mov result,eax}
    if(result){strcpy_s(strrchr(path,'.'),5,".dxg");strcpy_s(images[imageCount].path,96,path);images[imageCount++].texture=result;}
    return result;
}
static void releaseImages(void){
    while(imageCount){
        DWORD texture=images[--imageCount].texture;
        for(DWORD q=U(0x5297dc);q;q=U(q+0x50))if(q==texture){
            __asm {mov eax,texture}
            __asm {mov ecx,424390h}
            __asm {call ecx}
            break;
        }
    }
}
static DWORD findWidget(DWORD root,const wchar_t *id){
    if(!root)return 0;
    DWORD result;
    __asm {mov eax,root}
    __asm {mov edx,id}
    __asm {mov ecx,458ed0h}
    __asm {call ecx}
    __asm {mov result,eax}
    return result;
}
static void positionX(DWORD w,float x){
    DWORD fn=U(0x77bb50+4*U(w));
    __asm {push x}
    __asm {mov eax,w}
    __asm {call fn}
}
static void links(DWORD *row,int n){
    for(int i=0;i<n;i++)if(row[i]&&U(row[i]+4)){
        DWORD data=U(row[i]+4);
        U(data+0x194)=row[(i+n-1)%n];U(data+0x198)=row[(i+1)%n];
    }
}

enum {CollectionPage=1,ExtraCollection=2,MainTrophies=3};
static const int trophyGroups[]={1,2,2,3,4};
static int extraAwards(void){return trophyPage==ExtraCollection?4:0;}
static const char *const icons[]={"BOOST","OVERT","RELAY","DRIFT"};
static DWORD awardRowImage(int i){
    char path[40];sprintf_s(path,sizeof path,"MODEICON\\%s",icons[i]);
    return getImage(path);
}
static int nativeCup(int id){return completed(id-1);}
__declspec(naked) static void cupHook(void){
    __asm {cmp trophyPage,2}
    __asm {jne original}
    __asm {pushad}
    __asm {push eax}
    __asm {call nativeCup}
    __asm {add esp,4}
    __asm {mov [esp+28],eax}
    __asm {popad}
    __asm {ret}
    __asm {original: push 4e0310h}
    __asm {ret}
}
static DWORD savedLeft[8],savedRight[8];
static DWORD awardButton(int i){return U(0x77f9d0+i*4);}
static void leaveAwards(int count){
    for(int i=0;i<8;i++){
        DWORD w=awardButton(i);
        U(U(w+4)+0x194)=savedLeft[i];U(U(w+4)+0x198)=savedRight[i];
        if(i<count)property(w,0x77b008,0);
    }
    property(U(0x77f9f8),0x77b008,0);
}
static void trophyGroup(DWORD button,DWORD event){
    selectPilot();
    int group=U(0x52cbac);
    if(group<1||group>4)return;
    if(trophyGroups[trophyPage]!=group){
        static const int firstPage[]={0,0,CollectionPage,MainTrophies,MainTrophies+1};
        trophyPage=firstPage[group];
    }
    int previousCount=extraAwards(),dir=event?U(event):0;
    if(dir==2||dir==3){
        int total=ARRAYSIZE(trophyGroups);
        trophyPage=(trophyPage+(dir==3?1:total-1))%total;
        __asm {mov eax,6}
        __asm {mov ecx,4d02b0h}
        __asm {call ecx}
    }
    if(previousCount)leaveAwards(previousCount);
    group=trophyGroups[trophyPage];U(0x52cbac)=group;
    __asm {mov eax,button}
    __asm {xor edx,edx}
    __asm {mov ecx,488130h}
    __asm {call ecx}
    if(group==2){
        DWORD id=0x2de;const wchar_t *label;
        __asm {mov eax,id}
        __asm {mov ecx,4b4620h}
        __asm {call ecx}
        __asm {mov label,eax}
        static wchar_t text[96];swprintf_s(text,96,L"%ls  %d/2",label,extraAwards()?2:1);
        literalCaption(U(0x77fa04),text);
    }
    int n=extraAwards();
    if(!n)return;
    DWORD row[8];
    for(int i=0;i<8;i++){
        row[i]=awardButton(i);
        DWORD data=U(row[i]+4);
        savedLeft[i]=U(data+0x194);savedRight[i]=U(data+0x198);
        property(row[i],0x779cd8,i<n);
        if(i<n){
            property(row[i],0x779d68,i+1);
            property(row[i],0x77b008,awardRowImage(i));
            /* The native Collection row already used nativeCup for its two tint states. */

        }
    }
    positionX(U(0x77f9f4),(8-n)*(*(float*)0x50197c)*(*(float*)0x501980));
    links(row,n);
}
__declspec(naked) static void trophyGroupHook(void){
    __asm {cmp addon,0}
    __asm {je original}
    __asm {pushad}
    __asm {push edx}
    __asm {push eax}
    __asm {call trophyGroup}
    __asm {add esp,8}
    __asm {popad}
    __asm {ret}
    __asm {original: push 488130h}
    __asm {ret}
}
static void trophyFocus(DWORD w){
    int i=0,n=extraAwards();
    while(i<n&&awardButton(i)!=w)i++;
    if(i==n)return;
    DWORD root=U(0x52cba8);
    static wchar_t title[96],description[224];

    static const wchar_t *const formats[]={
        L"WIN %ls ON EVERY TRACK IN BOTH DIRECTIONS TO EARN THIS CUP!",
        L"GEWINNE %ls AUF ALLEN STRECKEN IN BEIDEN RICHTUNGEN!",
        L"GAGNEZ EN MODE %ls SUR CHAQUE CIRCUIT DANS LES DEUX SENS !",
        L"VINCI IN MODALITÀ %ls SU OGNI PISTA IN ENTRAMBI I SENSI PER CONQUISTARE LA COPPA!",
        L"¡GANA EN %ls EN CADA PISTA EN AMBOS SENTIDOS!",
        L"VENÇA EM %ls EM CADA PISTA NOS DOIS SENTIDOS!",
        L"VYHRAJ V REŽIMU %ls NA VŠECH TRATÍCH V OBOU SMĚRECH!",
        L"WYGRAJ W TRYBIE %ls NA KAŻDYM TORZE W OBU KIERUNKACH!",
        L"ПОБЕДИ В РЕЖИМЕ %ls НА ВСЕХ ТРАССАХ В ОБОИХ НАПРАВЛЕНИЯХ!"};
    static const wchar_t *const fallback[]={L"TURBO",L"SORPASSO",L"STAFFETTA",L"DRIFT"};
    int lang=addon[0x1ff0];if(lang>5)lang=0;
    const wchar_t *name=i==3?L"DRIFT":(const wchar_t*)U(addon+0x6e48+12*lang+4*i);
    if(!name||!LCMapStringW(LOCALE_INVARIANT,LCMAP_UPPERCASE,name,-1,title,96))wcscpy_s(title,96,fallback[i]);
    int pack=addon[0x1ff4];
    swprintf_s(description,224,formats[pack>=6&&pack<=8?pack:lang],title);
    literalCaption(findWidget(root,L"TROPHYNAME"),title);
    literalCaption(findWidget(root,L"TROPHYDESC"),description);
    char path[40];sprintf_s(path,sizeof path,"TROPHY2\\EXP311M%d",i);
    property(U(0x77f9f8),0x77b008,getImage(path));
}
static DWORD nativeFocus=0x488990;
__declspec(naked) static void trophyFocusHook(void){
    __asm {cmp edx,0}
    __asm {jne ordinary}
    __asm {pushad}
    __asm {call extraAwards}
    __asm {test eax,eax}
    __asm {popad}
    __asm {jz ordinary}
    __asm {pushad}
    __asm {call dword ptr [nativeFocus]}
    __asm {push dword ptr [esp+28]}
    __asm {call trophyFocus}
    __asm {add esp,4}
    __asm {popad}
    __asm {ret}
    __asm {ordinary: jmp dword ptr [nativeFocus]}
}

static void tick311(int page){
    static int last=-1;
    if(!connect311())return;
    if(page==3)menu313=1;
    if(page==2||page==14||page==21||page==41){menu313=-1;run313.ready=0;}
    if(last==45){
        if(page!=45){trophyPage=0;releaseImages();}
        else if((U(0x52c838)==1||U(0x52c838)==2)&&extraAwards()){
            leaveAwards(4);trophyPage=0;
        }
    }
    last=page;
}
__declspec(naked) static void pageHook(void){
    __asm {pushfd}
    __asm {pushad}
    __asm {push eax}
    __asm {call tick311}
    __asm {add esp,4}
    __asm {popad}
    __asm {popfd}
    __asm {push 46c5d0h}
    __asm {ret}
}
typedef struct {DWORD site,original;void *fn;BYTE immediate;} Hook;
static const Hook common[]={
    {0x4af81a,0x4b4620,rivalHook},{0x4b2720,0x4b4620,rivalHook},
    {0x4afa4a,0x4b4620,carNameHook},{0x4afb44,0x4b4620,carNameHook},
    {0x4b2333,0x4b4620,carNameHook},{0x4b2386,0x4b4620,carNameHook},
    {0x4af3aa,0x4b4620,carNameHook},{0x46cf8d,0x4e0030,stampHook},
    {0x4702fb,0x03bfd845,gridHook,0x8b}
};
static const Hook separate[]={
    {0x4d8dba,0x4da6f0,startHook313},{0x46cf65,0x46ccc0,resultHook313},
    {0x46c4ba,0x46c5d0,pageHook},{0x46d90d,0x470520,resetHook},{0x47d869,0x470520,resetHook},
    {0x487481,0x4e0330,circuitBadgeHook},{0x4874ec,0x459aa0,circuitTextureHook},
    {0x487ddc,0x488130,trophyGroupHook,0xba},{0x487ec2,0x488990,trophyFocusHook,0x68},
    {0x488544,0x4e0310,cupHook},{0x488c0f,0x4e0310,cupHook}
};
static int bind311(const Hook *hooks,int n){
    DWORD pages[16],old[16],count=0,tmp;
    for(int i=0;i<n;i++){
        DWORD at=hooks[i].site,op=U(at+1);
        BYTE opcode=hooks[i].immediate?hooks[i].immediate:0xe8;
        if(*(BYTE*)at!=opcode||(hooks[i].immediate?op:at+5+op)!=hooks[i].original)return 0;
        if(opcode==0x8b&&memcmp((void*)at,"\x8b\x45\xd8\xbf\x03\0\0\0",8))return 0;
    }
    int ok=1;
    for(int i=0;i<n;i++){
        DWORD pg=hooks[i].site&~4095u,k=0;while(k<count&&pages[k]!=pg)k++;
        if(k<count)continue;
        if(!VirtualProtect((void*)pg,4096,PAGE_EXECUTE_READWRITE,&old[count])){ok=0;break;}
        pages[count++]=pg;
    }
    if(ok){
        for(int i=0;i<n;i++){
            DWORD at=hooks[i].site;
            if(hooks[i].immediate==0x8b){
                *(BYTE*)at=0xe9;U(at+1)=(DWORD)hooks[i].fn-at-5;memset((void*)(at+5),0x90,3);
            }else U(at+1)=(DWORD)hooks[i].fn-(hooks[i].immediate?0:at+5);
        }
        FlushInstructionCache(GetCurrentProcess(),NULL,0);
    }
    for(DWORD j=0;j<count;j++)VirtualProtect((void*)pages[j],4096,old[j],&tmp);
    return ok;
}
#ifndef DIRECTIONS314
__declspec(dllexport) void __cdecl InitializeASI(void){
    static LONG once;
    if((DWORD)GetModuleHandleW(NULL)!=0x400000||GetModuleHandleW(NULL)!=GetModuleHandleW(L"fr2.exe")
        ||InterlockedExchange(&once,1))return;
    wchar_t file[MAX_PATH];DWORD len=GetModuleFileNameW(NULL,file,MAX_PATH);
    if(!len||len>=MAX_PATH)return;
    wchar_t *tail=wcsrchr(file,L'\\');if(!tail||tail-file>MAX_PATH-42)return;
    wcscpy_s(tail+1,MAX_PATH-(tail+1-file),L"plugins\\FordChallenge02.asi");
    career=GetFileAttributesW(file)!=INVALID_FILE_ATTRIBUTES;
    if(!bind311(common,ARRAYSIZE(common)))OutputDebugStringA("Expansion 3.1.3: unsupported grid/name calls");
    if(!career&&!bind311(separate,ARRAYSIZE(separate)))OutputDebugStringA("Expansion 3.1.3: collection menu already in use");
}

#endif
