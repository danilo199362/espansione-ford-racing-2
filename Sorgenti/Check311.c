#include <assert.h>
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
/* No fixed virtual address reservations in the test process. */
static DWORD globals313[8];
static DWORD *word313(DWORD a){
    switch(a){
        case 0x52c5d0:return globals313;
        case 0x52f8b8:return globals313+1;
        case 0x77c960:return globals313+2;
        case 0x52c554:return globals313+3;
        case 0x52febc:return globals313+4;
        case 0x7851f4:return globals313+5;
        case 0x7853f0:return globals313+6;
        case 0x52c838:return globals313+7;
        default:return (DWORD*)a;
    }
}
#define U(a) (*word313((DWORD)(a)))
#include "Collection311.c"
static __declspec(align(16)) BYTE nodes[24][0x240],bodies[24][0x70],native[0x1a0],baseMem[0xa000],ctxMem[0x1000];
static int target313=1;
static int fake(int action,void *arg){
    if(action==71)return target313;
    int group=action==60?(int)arg:0;
    for(int i=0;i<24;i++){
        if(group&&specs[i].category==group)return (int)nodes[i];
        if(action==61&&arg==nodes[i])group=specs[i].category;
    }
    return 0;
}
int main(void){
    CreateDirectoryA("SAVEDATA",NULL);
    addon=baseMem;expansion=fake;
    assert(under313(L"C:\\Program Files (x86)\\Empire Interactive\\Ford Racing 2",L"C:\\Program Files (x86)"));
    assert(!under313(L"C:\\Program Files test\\FR2",L"C:\\Program Files"));
    wchar_t sandbox[MAX_PATH],game[MAX_PATH];
    assert(GetCurrentDirectoryW(MAX_PATH,sandbox));
    swprintf_s(game,MAX_PATH,L"%ls\\Game",sandbox);
    assert(paths313(game,L"",0));
    Collection311 existing={0x31314346};
    existing.earned[0][13]=1;
    assert(writePilot(2,&existing));
    assert(paths313(game,sandbox,1));
    assert(wcsstr(store313,L"\\VirtualStore\\"));
    U(0x77c960)=2;
    assert(selectPilot()&&saved.earned[0][13]==1);
    existing.earned[0][13]=3;
    assert(writePilot(2,&existing));slot=-1;
    assert(selectPilot()&&saved.earned[0][13]==3);
    resetPilot(2);slot=-1;assert(selectPilot()&&!saved.earned[0][13]);
    assert(paths313(game,L"",0));slot=-1;
    assert(selectPilot()&&saved.earned[0][13]==1);
    assert(paths313(game,sandbox,1));slot=-1;
    U(0x52c5d0)=(DWORD)ctxMem;
    U(ctxMem+0x58)=1;U(ctxMem+0xb80)=2;
    DWORD db[]={0,35},frameWords[100]={0},frame=(DWORD)(frameWords+96);
    U(0x52f8b8)=U(frame-0x48)=(DWORD)db;
    for(int i=0;i<24;i++){
        DWORD car=nodeData((DWORD)nodes[i]);
        U(car+0x140)=specs[i].category;
        U(car+0x174)=(DWORD)bodies[i];U(car+0x188)=1;
        sprintf((char*)bodies[i]+0x58,"X%02d",i);
        assert(actualName(car)==specs[i].title);
        sprintf((char*)bodies[i]+0x58,".\\.\\X%02d",i);
        assert(actualName(car)==specs[i].title);
    }
    assert(!actualName((DWORD)native));
    DWORD target[2][2]={0},props[2][80]={0};
    for(int k=0;k<2;k++){
        DWORD where=k?0x7853f0:0x7851f4;
        DWORD resume=k?0x4b2725:0x4af81f;
        assert(!rival312(resume));
        U(where)=(DWORD)target[k];
        target[k][1]=(DWORD)props[k];
        for(int i=0;i<24;i++){
            props[k][0x134/4]=nodeData((DWORD)nodes[i]);
            const wchar_t *name=rival312(resume);
            assert(name&&wcslen(name)<32&&!wcscmp(name,i==17?L"AIR FORCE RESERVE FORD FOCUS":specs[i].title));
        }
        props[k][0x134/4]=(DWORD)native;
        assert(!rival312(resume));
    }
    for(int mode=1;mode<=8;mode++)for(int g=1;g<=4;g++){
        U(ctxMem)=mode;U(frame-0x3c)=g;U(frame-0x34)=(DWORD)native;
        U(frame-0x98)=(DWORD)native;U(frame-0x44)=1;
        DWORD n=mixed311(frame,1);
        int expected=1;
        if(mode==1||mode==3||mode==8)for(int i=2;i<24;i++)if(specs[i].category==g)expected++;
        assert(n==expected);
        for(unsigned j=1;j<n;j++)assert(specs[imported311(U(frame-0x98+4*j))].category==g);
        assert(mixed311(frame,n)==n);
        U(frame-0x44)=2;assert(mixed311(frame,1)==1);
        U(frame-0x44)=1;U(addon+0x1030)=1;assert(mixed311(frame,1)==1);U(addon+0x1030)=0;
    }
    U(ctxMem)=5;U(0x77c960)=1;U(ctxMem+0xb88)=2;
    U(addon+0x9024)=U(addon+0x9034)=1;
    strcpy((char*)ctxMem+8,"OVAL2");
    tick311(3);
    begin313();result313(0);result313(1);
    assert(!saved.earned[0][12]);
    U(addon+0x1030)=1;begin313();assert(!run313.ready);U(addon+0x1030)=0;
    U(ctxMem+0x58)=2;begin313();assert(!run313.ready);U(ctxMem+0x58)=1;
    U(ctxMem+0xc48)=3;begin313();assert(!run313.ready);U(ctxMem+0xc48)=0;
    U(0x52febc)=(DWORD)(ctxMem+0xe00);U(ctxMem+0xe0c)=3;
    begin313();assert(!run313.ready);U(0x52febc)=0;
    tick311(14);begin313();assert(!run313.ready);tick311(3);
    career=1;begin313();assert(!run313.ready);career=0;
    U(addon+0x9024)=2;target313=0;begin313();result313(1);assert(!saved.earned[1][12]);target313=1;
    U(addon+0x9024)=1;
    begin313();U(0x77c960)=2;result313(1);assert(!saved.earned[0][12]);
    U(0x77c960)=1;
    /* Reverse first, finish in a different menu state, reopen from disk.
       Two wins in the same direction do not award an emblem. */
    for(int lap=0;lap<3;lap++){
        U(addon+0x1e00)=lap<2;
        begin313();assert(run313.ready);
        U(addon+0x1e00)=0;U(ctxMem+0xb88)=0;
        result313(1);U(ctxMem+0xb88)=2;
        slot=-1;assert(selectPilot());
        assert(saved.earned[0][12]==(lap==2?3:2));
        assert(saved.earned[0][13]==0);
    }
    resetPilot(1);
    static BYTE trackNode[128];
    const char *path[]={"BOOST.PSD","OVERT.PSD","RELAY.PSD"};
    for(int m=0;m<3;m++){
        U(addon+0x9024)=m+1;
        for(int rev=0;rev<2;rev++)for(int t=0;t<NT;t++){
            int c=tracks[t].course;
            U(addon+0x1e00)=(!c||c==19||c==20)?rev:0;
            if(c&&c!=19&&c!=20)c+=rev;
            U(addon+0x900c)=c?(DWORD)(addon+0x8900+64*(c-1)):0;
            strcpy((char*)ctxMem+8,tracks[t].id);
            U(addon+0x9034)=m+1;
            begin313();assert(run313.ready&&run313.track==t&&run313.reverse==rev);
            U(addon+0x1e00)=0;U(addon+0x900c)=0;
            strcpy((char*)ctxMem+8,"BAYA");
            result313(1);result313(1);
            assert(stamp(5)&&stamp(5));
            slot=-1;
            DWORD node=(DWORD)trackNode;
            strcpy((char*)nodeData(node),tracks[t].id);
            U(addon+0x9200)=tracks[t].course;
            U(addon+0x9460+4*(t%3))=tracks[t].course;
            assert(soloCollectionPage()&&circuitBadge(node,4*(t%3),5)==rev);
            assert(strstr(circuitTexture("RACING.PSD"),path[m]));
            assert(saved.earned[m][t]==(rev?3:1));
            assert(hasCircuitEmblem(&saved,t,8+m)==rev);
            assert(completed(m)==(rev&&t==29));
        }
    }
    U(0x77c960)=0;assert(selectPilot()&&!completed(0));
    U(0x77c960)=1;assert(selectPilot()&&completed(0)&&completed(1)&&completed(2));
    resetPilot(0);assert(completed(0));resetPilot(1);assert(!completed(0));
    U(addon+0x9024)=0;assert(!stamp(5));assert(!stamp(3));
    puts("3.1.3: oval reverse first, losses, menu transitions, 180 card queries with disk reload, mixed bot pools, 24 imported names, 180 directional wins, duplicate wins, cups and profiles OK");
    return 0;
}
