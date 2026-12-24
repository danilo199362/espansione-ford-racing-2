/* Expansion 3.1.4. Reuse 3.1.3's exact circuit mapping and storage rules.
   The original ASI stays installed and remains the only writer of PilotN.dat. */
#define DIRECTIONS314
#include "Collection311.c"
#define DIR_MAGIC 0x34314344u
typedef struct { DWORD magic; BYTE masks[8][NT]; } Directions;
static Directions dirs;
static int owner=-1;
static int path314(int pilot,wchar_t *file,int write){
    if(pilot<0||pilot>=3||!resolve313()||(write&&!ensure313(store313)))return 0;
    swprintf_s(file,MAX_PATH,L"%ls\\Directions%d.dat",store313,pilot+1);
    return 1;
}
static int read314(int pilot){
    if(owner==pilot&&pilot>=0)return 1;
    owner=-1;
    wchar_t file[MAX_PATH];if(!path314(pilot,file,0))return 0;
    Directions next={DIR_MAGIC};
    HANDLE f=CreateFileW(file,GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_DELETE,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);
    if(f==INVALID_HANDLE_VALUE){
        DWORD err=GetLastError();
        if(err!=ERROR_FILE_NOT_FOUND&&err!=ERROR_PATH_NOT_FOUND)return 0;
    }else{
        DWORD n=0;
        int ok=GetFileSize(f,NULL)==sizeof next&&ReadFile(f,&next,sizeof next,&n,NULL)&&n==sizeof next;
        CloseHandle(f);
        if(!ok||next.magic!=DIR_MAGIC)return 0;
        for(int i=0;i<8;i++)for(int t=0;t<NT;t++)if(next.masks[i][t]>3)return 0;
    }
    dirs=next;owner=pilot;return 1;
}
static int write314(int pilot,const Directions *next){
    wchar_t file[MAX_PATH],temp[MAX_PATH];
    if(!path314(pilot,file,1))return 0;
    swprintf_s(temp,MAX_PATH,L"%ls.%lu.tmp",file,GetCurrentProcessId());
    HANDLE f=CreateFileW(temp,GENERIC_WRITE,0,NULL,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,NULL);
    if(f==INVALID_HANDLE_VALUE)return 0;
    DWORD n=0;
    int ok=WriteFile(f,next,sizeof *next,&n,NULL)&&n==sizeof *next&&FlushFileBuffers(f);
    CloseHandle(f);
    if(!ok||!MoveFileExW(temp,file,MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)){
        DWORD err=GetLastError();DeleteFileW(temp);SetLastError(err);return 0;
    }
    if(owner==pilot)dirs=*next;
    return 1;
}
static Run313 race;
static int validWin,notify,hadCup;
/* Sorpasso used only the adjusted-time table through 3.1.87.
   Never reinterpret times as points. Store the total and the car together. */
enum {PassMagic388=0x3838504f};
static Labels386 passes388;
static int passPilot388=-1;
static int passPath388(int pilot,wchar_t *file,int write){
    return pilot>=0&&pilot<3&&resolve313()&&(!write||ensure313(store313))&&
        _snwprintf_s(file,MAX_PATH,_TRUNCATE,L"%ls\\Overtake%d.dat",store313,pilot+1)>0;
}
static int readPass388(int pilot){
    wchar_t file[MAX_PATH];passPilot388=-1;
    if(!passPath388(pilot,file,0))return 0;
    memset(&passes388,0,sizeof passes388);passes388.magic=PassMagic388;
    HANDLE f=CreateFileW(file,GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_DELETE,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);
    if(f==INVALID_HANDLE_VALUE){
        DWORD err=GetLastError();
        if(err!=ERROR_FILE_NOT_FOUND&&err!=ERROR_PATH_NOT_FOUND)return 0;
    }else{
        DWORD n=0;
        int valid=GetFileSize(f,NULL)==sizeof passes388&&ReadFile(f,&passes388,sizeof passes388,&n,NULL)
            &&n==sizeof passes388&&passes388.magic==PassMagic388;
        CloseHandle(f);
        if(!valid)return 0;
        for(int t=0;t<NT;t++)for(int d=0;d<2;d++){
            Entry386 *r=passes388.rows[t][d];
            for(int j=0;j<5;j++)if(r[j].points>999999||r[j].car[39]||
                (j&&r[j].points>r[j-1].points))return 0;
        }
    }
    passPilot388=pilot;
    return 1;
}
static int writePass388(int pilot){
    wchar_t file[MAX_PATH],temp[MAX_PATH];
    if(!passPath388(pilot,file,1)||
       _snwprintf_s(temp,MAX_PATH,_TRUNCATE,L"%ls.%lu.tmp",file,GetCurrentProcessId())<0)return 0;
    HANDLE f=CreateFileW(temp,GENERIC_WRITE,0,NULL,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,NULL);
    if(f==INVALID_HANDLE_VALUE)return 0;
    DWORD n=0;
    int ok=WriteFile(f,&passes388,sizeof passes388,&n,NULL)&&n==sizeof passes388&&FlushFileBuffers(f);
    CloseHandle(f);
    if(ok&&MoveFileExW(temp,file,MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))return 1;
    DeleteFileW(temp);return 0;
}
static void passTable388(int rank){
    Cars386 page;
    memcpy(page.rows,passes388.rows[race.track][race.reverse],sizeof page.rows);
    page.highlight=rank;
    expansion(325,&page);
}
static void finishPass388(void){
    if(passPilot388!=race.pilot)return;
    int points=expansion(324,NULL);
    if(points<=0||points>999999)return;
    Entry386 *rows=passes388.rows[race.track][race.reverse];
    int k=0;while(k<5&&rows[k].points>=(DWORD)points)k++;
    if(k==5)return;
    Entry386 prior[5];memcpy(prior,rows,sizeof prior);
    memmove(rows+k+1,rows+k,(4-k)*sizeof *rows);
    memset(rows+k,0,sizeof *rows);
    rows[k].points=points;
    wcscpy_s(rows[k].car,40,selected386);
    if(!writePass388(race.pilot)){
        memcpy(rows,prior,sizeof prior);
        OutputDebugStringA("Sorpasso: cannot save points");
        return;
    }
    passTable388(k);
}
static void reset314(int pilot){
    Directions blank={DIR_MAGIC};
    if(pilot<0||pilot>=3)return;
    wchar_t passFile[MAX_PATH];
    if(passPath388(pilot,passFile,0)&&!DeleteFileW(passFile)&&GetLastError()!=ERROR_FILE_NOT_FOUND)
        OutputDebugStringA("Sorpasso: record reset failed");
    if(passPilot388==pilot)passPilot388=-1;
    if(!write314(pilot,&blank)){
        OutputDebugStringA("Expansion 3.1.4: direction reset failed");
        if(owner==pilot)owner=-1;
    }
    if(slot==pilot)slot=-1;
    if(race.pilot==pilot)race.ready=validWin=notify=0;
}
static int finished314(int m){
    if(m<0||m>=8||owner<0)return 0;
    for(int t=0;t<NT;t++)if(dirs.masks[m][t]!=3)return 0;
    return 1;
}
#ifndef BASE_CUP
#define BASE_CUP(p,i) (*(BYTE*)(0x79ba14+9*(p)+(i)+1))
#endif
static int fullCollection(void){
    if(!selectPilot()||!read314(slot))return 0;
    for(int i=0;i<8;i++)if(!BASE_CUP(slot,i))return 0;
    return completed(0)&&completed(1)&&completed(2);
}
static void page314(int page){
    if(page==3)menu313=1;
    if(page==2||page==14||page==21||page==41){
        menu313=-1;race.ready=validWin=notify=0;
    }
}
// HIGH.UI normally starts with the standard lap table on FR2 circuits.
// Keep the bank selected at race start, independently of Collection awards.
typedef struct {
    DWORD mode,pilot,course,reverse,vintage,group;
    int campaign,pending;
} Lap392;
static Lap392 lap392;
static void startLap392(DWORD ctx,int extra){
    if((extra!=1&&extra!=3)||U(ctx)!=5||U(0x77c960)>=3||U(addon+0x9e04))return;
    int fc=challenge390(ctx);
    if(!fc&&!scoreSource390(ctx,menu313,extra))return;
    DWORD course=U(addon+0x9444);
    if(course>28||!!course!=!!U(addon+0x900c))return;
    lap392.mode=extra;
    lap392.pilot=U(0x77c960);
    lap392.course=course;
    lap392.reverse=!!U(addon+0x1e00);
    lap392.vintage=!!U(addon+0x9520);
    lap392.campaign=fc;
}
static int sameLap392(void){
    DWORD ctx=U(0x52c5d0);
    return lap392.mode&&ctx&&U(ctx)==5&&U(ctx+0x58)==1&&U(ctx+0xb80)!=3&&
        !U(addon+0x1030)&&!playback313()&&U(0x77c960)==lap392.pilot&&
        U(addon+0x9024)==lap392.mode&&U(addon+0x9448)==lap392.mode&&
        U(addon+0x9444)==lap392.course&&!!U(addon+0x900c)==!!lap392.course&&
        !!U(addon+0x9520)==lap392.vintage&&!!U(addon+0x1e00)==lap392.reverse&&
        !U(addon+0x9028)&&!U(addon+0x9e04);
}
// FordCareer filters board 1 to protect the time-trial target. Accept
// only qualified native laps routed to an existing expansion-only bank.
// The stock sorter still handles initials, the fastest five and saving.
static int campaignLap392(void){
    if(!lap392.campaign||!lap392.pending||!sameLap392()||
       U(0x79ba38)!=1||U(0x79ba44)!=0x4ae1c0||
       U(0x79ba3c)!=lap392.group||U(0x79ba40)<=0x3f800000||
       U(0x79ba40)>=0x7f800000||(!lap392.course&&U(0x79ba30)>=32))return 0;
    DWORD m=lap392.mode,rev=lap392.reverse;
    DWORD offset=lap392.vintage?0x9600+24*m+(lap392.course?0:12*rev):
        lap392.course?0x9400+12*m:0x9100+24*(m-1)+12*rev;
    return U(addon+offset+4*lap392.pilot)!=0;
}
static DWORD prevInsert392;
__declspec(naked) static void insert392(void){
    __asm {pushad}
    __asm {call campaignLap392}
    __asm {test eax,eax}
    __asm {popad}
    __asm {jz regular}
    __asm {push 4e0d90h}
    __asm {ret}
    __asm {regular: jmp dword ptr [prevInsert392]}
}
static void requestLap392(void){
    lap392.pending=0;
    if(!sameLap392()||U(0x79ba38)!=1||U(0x79ba44)!=0x4ae1c0||
       !(U(0x530058)&0xff00)||U(0x79ba3c)<1||U(0x79ba3c)>5)return;
    lap392.group=U(0x79ba3c);
    lap392.pending=1;
    // A time outside the top five skips insertion. Still display this track.
    DWORD node=U(U(0x52c5d0)+0xc34);
    if(node)U(0x79ba48)=node;
    U(0x79ba50)=lap392.group;
    U(0x79ba58)=1;
}
static void selectLap392(void){
    if(!lap392.pending)return;
    lap392.pending=0;
    DWORD ctx=U(0x52c5d0);
    if(!ctx||U(ctx+0xb98)!=16||U(0x77c960)!=lap392.pilot||
       U(addon+0x9448)!=lap392.mode||U(addon+0x1030))return;
    U(addon+0x9020)=lap392.mode;
    U(addon+0x9440)=lap392.course;
    U(addon+0x1e04)=lap392.reverse;
    U(addon+0x9528)=lap392.vintage;
    U(0x77f7b4)=lap392.vintage?1:lap392.group;
    U(0x77f7b8)=1;
}
static void start314(void){
    memset(&lap392,0,sizeof lap392);
    memset(&race,0,sizeof race);validWin=notify=hadCup=0;
    DWORD ctx=U(0x52c5d0);
    if(!ctx||U(ctx)<1||U(ctx)>8||U(ctx+0x58)!=1||U(ctx+0xb80)==3||
       U(ctx+0xc48)==3||U(ctx+0xc48)==5||!connect311()||U(addon+0x1030)||playback313())return;
    int extra=extra315(0x9024);
    startLap392(ctx,extra);
    if(!scoreSource390(ctx,menu313,extra))return;
    race.challenge=challenge390(ctx);
    // The Collection plugin owns the Drift score book. Only Sorpasso
    // needs a separate career callback here. Neither awards a cup.
    if(race.challenge&&extra!=2)return;
    int dir,t=activeTrack(ctx,&dir);
    if(t<0)return;
    int m=collectionMode(U(ctx),extra315(0x9024));
    if(m<0)m=(int)U(ctx)-1;
    slot=-1;
    if(!selectPilot()||(!race.challenge&&!read314(slot)))return;
    race.pilot=slot;race.mode=m;race.track=t;race.reverse=dir;race.ready=1;
    if(m==9&&readPass388(slot)){
        capture386(U(ctx+0xc28));
        passTable388(-1);
    }
    if(!race.challenge&&m>=8)hadCup=completed(m-8);
}
/* Called immediately after the 3.1.3 result handler. For extra modes only
   trust the persisted transition, including the Overtake target test. */
static void result314(int won){
    if(!race.ready)return;
    race.ready=0;
    DWORD ctx=U(0x52c5d0);
    int m=race.mode,t=race.track;
    if(!ctx||U(ctx)!=(m>=8?5:m+1)||U(ctx+0x58)!=1||U(ctx+0xb80)==3||
       U(addon+0x1030)||playback313()||U(0x77c960)!=race.pilot)return;
    if(m==9)finishPass388(); /* A completed timeout may still beat a score. */
    if(race.challenge||!won)return;
    if(m>=8){
        slot=-1;
        if(!selectPilot()||slot!=race.pilot)return;
        notify=!hadCup&&completed(m-8);
        return;
    }
    if(!read314(race.pilot))return;
    Directions next=dirs;
    next.masks[m][t]|=(BYTE)(1<<race.reverse);
    if(next.masks[m][t]!=dirs.masks[m][t]&&!write314(race.pilot,&next)){
        OutputDebugStringA("Expansion 3.1.4: direction save failed");return;
    }
    validWin=1;
}
static int eligible314(int mode){
    return validWin&&race.mode+1==mode&&owner==race.pilot&&U(0x77c960)==owner&&finished314(mode-1);
}
static int stamp314(DWORD index,int mode){
    /* Native course indices belong only to FR2. Never stamp an imported
       layout into its donor's slot or use the shared RACING slot for extras. */
    return validWin&&race.pilot==owner&&U(0x77c960)==owner&&mode==race.mode+1&&
        race.track<16&&index<U(0x79b9bc)&&dirs.masks[race.mode][race.track]==3;
}
static int badge314(DWORD node,DWORD offset,int mode){
    DWORD ctx=U(0x52c5d0);
    if(!ctx||!connect311()||U(addon+0x1030)||U(ctx+0xb80)==3||mode<1||mode>8||
       collectionMode(mode,extra315(0x9034))>=8)return -1;
    if(offset>8||(offset&3)||!read314((int)U(0x77c960)))return 0;
    int rev=0,t=U(addon+0x9200)?layoutId(U(addon+0x9460+offset),&rev):trackFromNode(node);
    if(t<0)return 0;
    if(dirs.masks[mode-1][t]==3)return 1;
    /* An existing cup preserves only its original, recorded FR2 badges.
       No native record exists for any imported circuit. */
    return t<16&&BASE_CUP(owner,mode-1)?-1:0;
}

typedef struct {DWORD kind,choice; const char *picture[2]; DWORD label[2],items,value[2];} CupPage;
#define CUP_TAG 0x33435550
static const char *const artwork[]={"EXP311M0","EXP311M1","EXP311M2","EXP311M3"};
static const wchar_t *title314(int i){
    if(i==3)return L"DRIFT";
    static const wchar_t *const fallback[]={L"TURBO",L"SORPASSO",L"STAFFETTA"};
    static wchar_t title[96];
    int lang=addon[0x1ff0];if(lang>5)lang=0;
    const wchar_t *name=(const wchar_t*)U(addon+0x6e48+12*lang+4*i);
    if(name&&LCMapStringW(LOCALE_INVARIANT,LCMAP_UPPERCASE,name,-1,title,96))return title;
    return fallback[i];
}
static void award314(void){
    int i=race.mode-8;
    if(!notify||i<0||i>3||U(0x77c960)!=race.pilot||slot!=race.pilot||!completed(i))return;
    DWORD n=U(0x79b820);
    if(n>=10||U(0x79b824)>n)return;
    CupPage *q=(CupPage*)&U(0x79b828+n*sizeof(CupPage));
    memset(q,0,sizeof *q);
    q->kind=8;q->picture[0]=artwork[i];q->items=1;
    q->label[1]=CUP_TAG;q->value[1]=i;
    U(0x79b820)++;U(0x79b824)++;notify=0;
}

static DWORD prevStart,prevResult,prevStamp,prevBadge,prevPage,prevReset,prevName;
__declspec(naked) static void startEvent(void){
    __asm {pushfd}
    __asm {pushad}
    __asm {call start314}
    __asm {popad}
    __asm {popfd}
    __asm {jmp dword ptr [prevStart]}
}
__declspec(naked) static void resultEvent(void){
    __asm {call dword ptr [prevResult]}
    __asm {pushfd}
    __asm {pushad}
    __asm {movzx eax,bl}
    __asm {push eax}
    __asm {call result314}
    __asm {add esp,4}
    __asm {popad}
    __asm {popfd}
    __asm {ret}
}
__declspec(naked) static void stampEvent(void){
    __asm {pushad}
    __asm {push edx}
    __asm {push eax}
    __asm {call stamp314}
    __asm {add esp,8}
    __asm {test eax,eax}
    __asm {popad}
    __asm {jz skip}
    __asm {jmp dword ptr [prevStamp]}
    __asm {skip: ret}
}
__declspec(naked) static void badgeEvent(void){
    __asm {pushad}
    __asm {push edx}
    __asm {push dword ptr [ebp-14h]}
    __asm {push dword ptr [ebp-18h]}
    __asm {call badge314}
    __asm {add esp,12}
    __asm {test eax,eax}
    __asm {js other}
    __asm {mov [esp+28],eax}
    __asm {popad}
    __asm {ret}
    __asm {other: popad}
    __asm {jmp dword ptr [prevBadge]}
}
__declspec(naked) static void pageEvent(void){
    __asm {pushfd}
    __asm {pushad}
    __asm {push eax}
    __asm {call page314}
    __asm {add esp,4}
    __asm {popad}
    __asm {popfd}
    __asm {jmp dword ptr [prevPage]}
}
__declspec(naked) static void resetEvent(void){
    __asm {pushad}
    __asm {push eax}
    __asm {call reset314}
    __asm {add esp,4}
    __asm {popad}
    __asm {jmp dword ptr [prevReset]}
}
__declspec(naked) static void eligibleEvent(void){
    __asm {pushad}
    __asm {push eax}
    __asm {call eligible314}
    __asm {add esp,4}
    __asm {mov [esp+28],eax}
    __asm {popad}
    __asm {ret}
}
__declspec(naked) static void collectionEvent(void){
    __asm {pushad}
    __asm {call fullCollection}
    __asm {mov [esp+28],eax}
    __asm {popad}
    __asm {ret}
}
__declspec(naked) static void awardEvent(void){
    __asm {pushfd}
    __asm {pushad}
    __asm {call award314}
    __asm {popad}
    __asm {popfd}
    __asm {push 4df470h}
    __asm {ret}
}
__declspec(naked) static void nameEvent(void){
    __asm {pushad}
    __asm {mov edx,[ebp-18h]}
    __asm {cmp dword ptr [edx],8}
    __asm {jne ordinary}
    __asm {cmp dword ptr [edx+20],CUP_TAG}
    __asm {jne ordinary}
    __asm {cmp dword ptr [edx+32],3}
    __asm {ja ordinary}
    __asm {push dword ptr [edx+32]}
    __asm {call title314}
    __asm {add esp,4}
    __asm {mov [esp+28],eax}
    __asm {popad}
    __asm {ret}
    __asm {ordinary: popad}
    __asm {jmp dword ptr [prevName]}
}
/* Shared callbacks must be chained after the optional career module, which
   checks the identity of the 3.1.3 callbacks during its own startup. */
static HMODULE startPlugin314(const wchar_t *file){
    HMODULE h=GetModuleHandleW(file);
    if(!h)h=LoadLibraryW(file);
    if(!h)return NULL;
    void (__cdecl *start)(void)=(void (__cdecl *)(void))GetProcAddress(h,"InitializeASI");
    if(!start)return NULL;
    start();return h;
}
static DWORD prevRecord315;
// Menu 38 -> menu 16: keep the game's own HIGH.UI, focus, moving
// window, OK action and transition to the post-race menu. Never give
// the native lap-time writer a Drift score or a retired attempt.
static Records386 high386;
static int pending386;
static wchar_t driver388[4];
static void captureDriver388(void){
    // Same UTF-16 profile field as FR2's 00470D10, before the race unloads.
    // Both score books are per pilot. FR2 stores three initials per record.
    DWORD pilot=U(0x77c960);
    const wchar_t *name=pilot<3?(const wchar_t*)&U(0x77d424+0xd34*pilot):NULL;
    wcsncpy_s(driver388,4,name&&name[0]?name:L"---",3);
}
static int request386(void){
    pending386=0;
    if(!addon||!expansion||U(addon+0x1030))return 0;
    requestLap392();
    Records386 *data=(Records386*)expansion(322,NULL);
    if(!data)return 0;
    high386=*data;
    captureDriver388();
    pending386=1;
    return 1;
}
__declspec(naked) static void records315(void){
    __asm {pushad}
    __asm {call request386}
    __asm {test eax,eax}
    __asm {popad}
    __asm {jz regular}
    __asm {mov eax,530058h}
    __asm {mov word ptr [eax],0}
    __asm {xor eax,eax}
    __asm {ret}
    __asm {regular: jmp dword ptr [prevRecord315]}
}
static void cell386(DWORD list,const wchar_t *text,DWORD colour){
    // Identical font, alignment flags and callee cleanup to 0047FDDB.
    __asm {push colour}
    __asm {push 1}
    __asm {xor ebx,ebx}
    __asm {xor ecx,ecx}
    __asm {mov eax,text}
    __asm {mov edx,list}
    __asm {mov edi,467e10h}
    __asm {call edi}
}
static const wchar_t *car386(const Entry386 *r){
    return r->points&&r->car[0]?r->car:L"---";
}
typedef struct {
    const wchar_t *pilot,*vehicle;
    wchar_t place[4],points[16];
    DWORD colour;
} ScoreRow388;
static ScoreRow388 rows388[5];
static void format388(const wchar_t *empty,DWORD gold,DWORD white){
    for(int k=0;k<5;k++){
        const Entry386 *r=high386.list.rows+k;
        ScoreRow388 *row=rows388+k;
        row->colour=r->points&&!high386.retired&&k==high386.list.highlight?gold:white;
        swprintf_s(row->place,4,L"%d",k+1);
        row->pilot=r->points?driver388:L"F.R";
        row->vehicle=r->points?car386(r):empty;
        swprintf_s(row->points,16,L"%lu",r->points);
    }
}
// Original score branch 004800E0 -> 0047FEBB. The native audio routine
// observes the player's speech settings. 0x22 is for lap times only.
static int highScore390(void){
    int k=high386.list.highlight;
    return !high386.retired&&k>=0&&k<5&&high386.list.rows[k].points>0;
}
static void speak390(void){
    __asm {pushad}
    __asm {mov eax,18h}
    __asm {mov ecx,4d06d0h}
    __asm {call ecx}
    __asm {popad}
}
static int fill386(void){
    if(!pending386){selectLap392();return 0;}
    pending386=0;
    DWORD ctx=U(0x52c5d0);
    if(!ctx||U(ctx+0xb98)!=16)return 0;
    DWORD place=U(0x77f7a0),pilot=U(0x77f7a4),vehicle=U(0x77f7a8),points=U(0x77f7ac);
    if(!place||!pilot||!vehicle||!points)return 0;
    // 0047FD1C and 0047FDC1: native track title, rank gutter and three
    // localized columns. HIGH.UI supplies the right alignment of points.
    property(U(0x77f794),0x77ae88,0x26c);
    for(int k=0;k<4;k++){
        DWORD list=U(0x77f7a0+4*k);
        __asm {mov eax,list}
        __asm {mov ecx,467d90h}
        __asm {call ecx}
    }
    DWORD gold=U(0x77f1b0);
    cell386(place,L"",gold);
    cell386(pilot,translated386(0xe7),gold);
    cell386(vehicle,translated386(0xe4),gold);
    cell386(points,translated386(0xfa),gold);
    format388(translated386(0xa9),gold,U(0x77f1a8));
    for(int k=0;k<5;k++){
        ScoreRow388 *r=rows388+k;
        cell386(place,r->place,r->colour);
        cell386(pilot,r->pilot,r->colour);
        cell386(vehicle,r->vehicle,r->colour);
        cell386(points,r->points,r->colour);
    }
    property(findWidget(U(0x52ca98),L"NOTVALID"),0x77ae88,0);
    if(highScore390())speak390();
    return 1;
}
__declspec(naked) static void highHook386(void){
    __asm {pushad}
    __asm {call fill386}
    __asm {test eax,eax}
    __asm {popad}
    __asm {jz regular}
    __asm {ret}
    __asm {regular: push 47fcd0h}
    __asm {ret}
}
static int bind314(HMODULE base,HMODULE fc){
    Hook hooks[]={
        {0x4d8dba,0,startEvent},{0x46cf65,0,resultEvent},{0x46cf8d,0,stampEvent},
        {0x487481,0,badgeEvent},{0x46c4ba,0,pageEvent},
        {0x46d90d,0,resetEvent},{0x47d869,0,resetEvent},{0x484748,0,nameEvent},
        {0x46ca95,0,records315},{0x4e1277,0,insert392},{0x4df4cd,0x4e0370,eligibleEvent},{0x46c290,0x4df470,awardEvent},
        {0x4df55b,0x4e03c0,collectionEvent},{0x4e04b1,0x4e03c0,collectionEvent},
        {0x4e04b8,0x4e03c0,collectionEvent},{0x47fa6e,0x47fcd0,highHook386}
    };
    DWORD *chain[]={&prevStart,&prevResult,&prevStamp,&prevBadge,&prevPage,&prevReset,&prevReset,&prevName,&prevRecord315,&prevInsert392};
    for(int k=0;k<ARRAYSIZE(chain);k++){
        DWORD at=hooks[k].site,fn=at+5+U(at+1);
        if((k!=7||fn!=0x4b4620)&&(k!=8||fn!=0x4e10b0)&&(k!=9||fn!=0x4e0d90)){
            MEMORY_BASIC_INFORMATION mem;
            if(!VirtualQuery((void*)fn,&mem,sizeof mem)||mem.State!=MEM_COMMIT||
              !((k<7&&mem.AllocationBase==base)||(k>=4&&fc&&mem.AllocationBase==fc)))return 0;
        }
        if(*chain[k]&&fn!=*chain[k])return 0;
        *chain[k]=hooks[k].original=fn;
    }
    return bind311(hooks,ARRAYSIZE(hooks));
}
__declspec(dllexport) void __cdecl InitializeASI(void){
    static LONG once;
    if((DWORD)GetModuleHandleW(NULL)!=0x400000||GetModuleHandleW(NULL)!=GetModuleHandleW(L"fr2.exe")
        ||InterlockedExchange(&once,1))return;
    wchar_t file[MAX_PATH];DWORD len=GetModuleFileNameW(NULL,file,MAX_PATH);
    if(!len||len>=MAX_PATH)return;
    wchar_t *tail=wcsrchr(file,L'\\');if(!tail||tail-file>MAX_PATH-42)return;
    size_t left=MAX_PATH-(++tail-file);
    wcscpy_s(tail,left,L"plugins\\FR2Collection311.asi");
    HMODULE base=startPlugin314(file),fc=NULL;
    if(!base)return;
    wcscpy_s(tail,left,L"plugins\\FordCareer.asi");
    if(GetFileAttributesW(file)!=INVALID_FILE_ATTRIBUTES){
        fc=startPlugin314(file);if(!fc)return;
    }
    if(!bind314(base,fc))OutputDebugStringA("Expansion 3.1.4: incompatible Collection callbacks");
}
