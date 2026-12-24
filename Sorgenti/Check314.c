/* Offline integration checks. No access to installed game data. */
#include <assert.h>
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
static DWORD vars314[8],queue314[100];
static BYTE cups[3][8];
#define BASE_CUP(p,i) cups[p][i]
static wchar_t initials388[3][16]={L"AAA",L"TEO",L"XYZ"};
static DWORD ticket392[12],ui392[3],valid392;
static DWORD *word314(DWORD a){
    if(a>=0x79ba30&&a<=0x79ba58)return ticket392+(a-0x79ba30)/4;
    if(a>=0x77f7b0&&a<=0x77f7b8)return ui392+(a-0x77f7b0)/4;
    if(a==0x530058)return &valid392;
    for(int k=0;k<3;k++)if(a==0x77d424+k*0xd34)return (DWORD*)initials388[k];
    switch(a){
        case 0x52c5d0:return vars314;
        case 0x77c960:return vars314+1;
        case 0x52c554:return vars314+2;
        case 0x52febc:return vars314+3;
        case 0x79b9bc:return vars314+4;
    }
    if(a>=0x79b820&&a<0x79b820+sizeof(queue314))return queue314+(a-0x79b820)/4;
    return (DWORD*)a;
}
#define U(a) (*word314((DWORD)(a)))
#include "Directions314.c"
static BYTE data314[0xa000],ctx314[0x1000],sample[160];
static int target=1;
static DWORD testPoints384=5432,passPoints388;
static Records386 testPage386;
static int fake314(int action,void *arg){
    if(action==324)return passPoints388;
    if(action==325||action==323){testPage386.list=*(Cars386*)arg;return 0;}
    if(action==322)return (int)&testPage386;
    if(action==315)return testPoints384;if(action==316)return 0;assert(action==71);return target;}
static void grid(int m,int t,int reverse){
    U(ctx314)=m>=8?5:m+1;
    U(addon+0x9024)=U(addon+0x9034)=m==11?2:m>=8?m-7:0;
    U(addon+0x9e04)=m==11;
    int c=tracks[t].course;
    U(addon+0x1e00)=(!c||c==19||c==20)?reverse:0;
    if(c&&c!=19&&c!=20)c+=reverse;
    U(addon+0x900c)=c?(DWORD)(addon+0x8900+64*(c-1)):0;
    U(addon+0x9444)=c+((c==19||c==20)&&reverse?8:0);
    U(addon+0x9448)=U(addon+0x9024);
    strcpy((char*)ctx314+8,tracks[t].id);
    start314();begin313();
}
static void finish(int win){
    U(addon+0x1e00)=0;U(addon+0x900c)=0;
    strcpy((char*)ctx314+8,"BAYA");
    result313(win);result314(win);result314(1);
}
int main(void){
    wchar_t game[MAX_PATH];assert(GetCurrentDirectoryW(MAX_PATH,game));
    assert(paths313(game,L"",0));assert(sizeof(CupPage)==36);
    addon=data314;expansion=fake314;
    U(0x52c5d0)=(DWORD)ctx314;U(ctx314+0x58)=1;U(ctx314+0xb80)=2;U(ctx314+0xb88)=2;
    U(0x79b9bc)=16;U(0x77c960)=0;
    reset314(0);resetPilot(0);reset314(1);resetPilot(1);
    page314(14);grid(0,0,1);assert(!race.ready);
    page314(3);tick311(3);
    U(ctx314+0x58)=2;grid(2,1,1);assert(!race.ready);U(ctx314+0x58)=1;
    U(addon+0x1030)=1;grid(1,1,1);assert(!race.ready);U(addon+0x1030)=0;
    DWORD replay[4]={0,0,1,0};U(0x52febc)=(DWORD)replay;
    grid(1,1,1);assert(!race.ready);U(0x52febc)=0;
    grid(4,0,1);U(0x77c960)=1;finish(1);assert(!validWin);U(0x77c960)=0;
    cups[0][0]=1;U(addon+0x9200)=U(addon+0x9460)=1;
    assert(!badge314(0,0,1));U(addon+0x9200)=0;
    strcpy((char*)nodeData((DWORD)sample),"BAYA");
    assert(badge314((DWORD)sample,0,1)==-1);cups[0][0]=0;
    target=0;grid(9,1,0);finish(1);assert(!notify&&!saved.earned[1][1]);target=1;
    for(int m=0;m<12;m++){
        for(int t=0;t<NT;t++)for(int k=0;k<4;k++){
            int rev=(t+m)%2^(k==3),won=k!=0;
            grid(m,t,rev);
            assert(race.ready&&race.track==t&&race.mode==m&&race.reverse==rev);
            finish(won);slot=owner=-1;
            assert(read314(0)&&selectPilot());
            int mask=m==11?book.earned[t]:m>=8?saved.earned[m-8][t]:dirs.masks[m][t];
            assert(mask==(!won?0:k==3?3:(1<<rev)));
            int last=k==3&&t==NT-1;
            assert(stamp314(t,m>=8?5:m+1)==(m<8&&k==3&&t<16));
            assert(!stamp314(16,m+1));
            DWORD n=(DWORD)sample,offset=4*(t%3);
            strcpy((char*)nodeData(n),tracks[t].id);
            U(addon+0x9200)=U(addon+0x9460+offset)=tracks[t].course;
            int value=badge314(n,offset,m>=8?5:m+1);
            if(m>=8){assert(value==-1);value=circuitBadge(n,offset,5);}
            assert(value==(k==3));
            assert(eligible314(m+1)==(last&&m<8));
            if(m>=8)assert(!eligible314(5));
            if(last&&m<8)cups[0][m]=1;
            assert(fullCollection()==(m==11||(m==10&&last)));
            assert(notify==(m>=8&&last));
            memset(queue314,0,sizeof queue314);queue314[0]=queue314[1]=1;queue314[2]=6;
            award314();award314();
            assert(queue314[0]==1+(last&&m>=8)&&queue314[1]==queue314[0]&&queue314[2]==6);
            if(last&&m>=8){
                CupPage *q=(CupPage*)(queue314+2)+1;
                assert(q->kind==8&&q->label[1]==CUP_TAG&&q->items==1&&q->value[1]==m-8);
                assert(!strcmp(q->picture[0],artwork[m-8]));
                if(m==11){
                    assert(q->kind==8&&q->value[1]==3&&!wcscmp(title314(q->value[1]),L"DRIFT"));
                    assert(!strcmp(q->picture[0],"EXP311M3")&&!notify);
                    award314();assert(queue314[0]==2&&queue314[1]==2);
                    puts("OK Drift cup: native mode trophy page, correct name and picture once");
                }
                printf("Cup %ls / %s / native page %lu once\n",title314(m-8),q->picture[0],q->kind);
            }
        }
        grid(m,29,0);finish(1);assert(!notify);
    }
    assert(completed(3)&&book.best[0][0][0]==5432&&book.best[0][1][0]==5432);
    U(0x77c960)=1;assert(!fullCollection()&&!finished314(0)&&!completed(1));
    reset314(1);resetPilot(1);U(0x77c960)=0;assert(fullCollection());
    reset314(0);resetPilot(0);owner=slot=-1;
    assert(read314(0)&&!finished314(0)&&selectPilot()&&!completed(1));
    assert(!fullCollection()&&!completed(3)&&!book.best[0][0][0]);
    // No podium or emblem required for a solo score. A duplicate
    // result callback and a multiplayer grid must not write it twice.
    DWORD samples384[]={26550,20364,1000,123,9999,7777,1111,0};
    DWORD expected384[]={26550,20364,9999,7777,1111};
    for(int j=0;j<8;j++){
        testPoints384=samples384[j];grid(11,0,0);finish(0);result313(0);
        slot=-1;assert(selectPilot()&&!book.earned[0]&&!book.best[0][1][0]);
    }
    assert(!memcmp(expected384,book.best[0][0],sizeof expected384));
    // Event 315 supplies zero when the player retires. Confirm
    // persistence across reloading the same track and reverse direction.
    testPoints384=0;
    for(int dir=0;dir<=1;dir++){
        grid(11,0,dir);finish(0);slot=-1;assert(selectPilot());
        assert(!book.earned[0]&&!book.best[0][1][0]);
        assert(!memcmp(expected384,book.best[0][0],sizeof expected384));
    }
    testPoints384=80000;U(ctx314+0x58)=2;grid(11,0,0);finish(1);
    U(ctx314+0x58)=1;U(addon+0x1030)=1;grid(11,0,0);finish(1);U(addon+0x1030)=0;
    slot=-1;assert(selectPilot()&&!memcmp(expected384,book.best[0][0],sizeof expected384));
    U(0x77c960)=1;assert(selectPilot()&&!book.best[0][0][0]);
    assert(!wcscmp(car386(&labels386.rows[0][0][0]),L"---"));
    static BYTE car[1024],body[512];
    U(ctx314+0xc28)=(DWORD)car;U(nodeData((DWORD)car)+0x174)=(DWORD)body;
    for(int i=0;i<24;i++){
        sprintf_s((char*)body+0x58,16,"X%02d",i);
        testPoints384=50000+i;grid(11,20,1);finish(0);
        slot=-1;assert(selectPilot()&&testPage386.list.highlight==0);
        assert(book.best[20][1][0]==50000+i&&!book.best[20][0][0]);
        for(int j=0;j<=i&&j<5;j++)assert(!wcscmp(car386(&labels386.rows[20][1][j]),specs[i-j].title));
    }
    testPoints384=50021;grid(11,20,1);finish(0);assert(testPage386.list.highlight==3);
    testPoints384=0;grid(11,20,1);finish(0);assert(request386()&&pending386);
    assert(high386.list.highlight==-1&&high386.list.rows[0].points==50023);
    U(addon+0x1030)=1;assert(!request386()&&!pending386);U(addon+0x1030)=0;
    format388(L"VUOTO",55,33);
    assert(!wcscmp(rows388[0].pilot,L"TEO")&&!wcscmp(rows388[0].points,L"50023"));
    assert(!wcscmp(rows388[0].place,L"1")&&!wcscmp(rows388[4].place,L"5"));
    assert(!wcscmp(rows388[0].vehicle,specs[23].title));
    for(int k=0;k<5;k++)assert(rows388[k].colour==33);
    const DWORD scores[]={300,600,450,1250,850,450,0,2650};
    for(int k=0;k<ARRAYSIZE(scores);k++){
        passPoints388=scores[k];
        grid(9,20,1);finish(k==7);
        assert(request386());
        format388(L"VUOTO",55,33);
        if(k==0){
            assert(rows388[0].colour==55&&rows388[1].colour==33);
            assert(!wcscmp(rows388[1].pilot,L"F.R")&&!wcscmp(rows388[1].vehicle,L"VUOTO"));
            assert(!wcscmp(rows388[1].points,L"0"));
        }
        if(k==6)assert(high386.list.highlight==-1);
    }
    const DWORD sorted[]={2650,1250,850,600,450};
    memset(&passes388,0,sizeof passes388);
    assert(readPass388(1));
    for(int k=0;k<5;k++){
        assert(passes388.rows[20][1][k].points==sorted[k]);
        assert(!wcscmp(passes388.rows[20][1][k].car,specs[23].title));
        assert(!passes388.rows[20][0][k].points&&!passes388.rows[0][1][k].points);
    }
    assert(book.best[20][1][0]==50023);
    passPoints388=0;grid(9,20,1);finish(0);
    assert(request386()&&high386.list.rows[0].points==2650&&high386.list.highlight==-1);
    assert(readPass388(0)&&!passes388.rows[20][1][0].points);
    passPoints388=3200;U(0x77c960)=0;grid(9,0,0);finish(1);
    assert(request386()&&!wcscmp(driver388,L"AAA"));
    reset314(1);assert(readPass388(1)&&!passes388.rows[20][1][0].points);
    assert(readPass388(0)&&passes388.rows[0][0][0].points==3200);
    U(0x77c960)=1;
    puts("OK HIGH.UI Drift + Sorpasso: pilot, vehicle, points, gold row, empty slots, ties, reload, direction and pilot isolation");
    resetPilot(1);slot=-1;assert(selectPilot()&&!labels386.rows[20][1][0].points);
    U(0x77c960)=0;assert(selectPilot()&&book.best[0][0][0]==26550);
    // FC07 Falcon and all other Drift / Overtake cards. Same real
    // profile books with no stamps or trophies awarded by a career race.
    U(0x77c960)=2;reset314(2);resetPilot(2);
    page314(2);tick311(2);U(ctx314+0xb88)=1;
    char *card=(char*)ctx314+0xc58;
    const int events[][4]={
        {7,23,0,21},{18,1,1,10},{25,21,0,11},{36,20,1,7},{52,15,0,-1},{69,27,1,14},
        {15,19,0,12},{27,26,0,-1},{39,22,1,-1},{41,27,0,-1},{42,24,1,4},{58,25,1,-1}};
    for(int e=0;e<12;e++)for(int grade=1;grade<=3;grade++){
        int id=events[e][0],t=events[e][1],dir=events[e][2],model=events[e][3],drift=e<6;
        sprintf_s(card,9,"JFC21%02d%d",id,grade);
        if(model>=0)sprintf_s((char*)body+0x58,16,"X%02d",model);
        else strcpy_s((char*)body+0x58,16,"GT90");
        int pts=drift?23856+grade:2300+grade*50;
        testPoints384=passPoints388=pts;grid(drift?11:9,t,dir);
        assert(drift?run313.ready&&!race.ready:race.ready&&!run313.ready);
        finish(1);result313(1);assert(!notify&&!validWin&&request386());
        assert(highScore390());format388(L"VUOTO",55,33);
        assert(!wcscmp(rows388[0].pilot,L"XYZ")&&rows388[0].colour==55);
        if(model>=0)assert(!wcscmp(rows388[0].vehicle,specs[model].title));
        assert(_wtoi(rows388[0].points)==pts);
        slot=-1;assert(selectPilot()&&readPass388(2));
        assert(!book.earned[t]&&!saved.earned[1][t]);
        Entry386 *r=drift?labels386.rows[t][dir]:passes388.rows[t][dir];
        assert(r[0].points==pts&&!r[grade].points);
        if(drift)assert(book.best[t][dir][0]==pts&&!book.best[t][!dir][0]);
        else assert(!passes388.rows[t][!dir][0].points);
        high386.retired=1;assert(!highScore390());
        high386.retired=0;high386.list.highlight=-1;assert(!highScore390());
    }
    strcpy_s(card,9,"JFC21071");testPoints384=passPoints388=0;
    grid(11,23,0);finish(0);assert(request386()&&!highScore390());
    assert(high386.list.rows[0].points==23859);
    grid(1,23,0);assert(!run313.ready&&!race.ready);
    grid(8,23,0);assert(!run313.ready&&!race.ready);
    U(ctx314+0x58)=2;grid(11,23,0);assert(!run313.ready&&!race.ready);U(ctx314+0x58)=1;
    strcpy_s(card,9,"INVALID");grid(9,23,0);assert(!run313.ready&&!race.ready);
    // A subsequent Collection victory still stamps only its own direction.
    U(ctx314+0xb88)=2;page314(3);tick311(3);
    testPoints384=24000;grid(11,23,1);finish(1);
    assert(book.earned[23]==2&&book.best[23][0][0]==23859&&book.best[23][1][0]==24000);
    // Exercise both halves of the native lap path around the HIGH.UI reset.
    for(int fc=0;fc<=1;fc++)for(int m=8;m<=10;m+=2)
    for(int t=0;t<NT;t++)for(int d=0;d<2;d++){
        U(ctx314+0xb88)=fc?1:2;page314(fc?2:3);
        strcpy_s(card,9,m==8?"JFC21041":"JFC21031");grid(m,t,d);
        unsigned extra=m-7,c=U(addon+0x9444),rev=U(addon+0x1e00);
        assert(lap392.mode==extra&&lap392.campaign==fc&&lap392.course==c);
        DWORD bank=c?0x9400+12*extra:0x9100+24*(extra-1)+12*rev;
        U(addon+bank+8)=0x5000000;
        valid392=0x101;
        U(0x79ba30)=1;U(0x79ba38)=1;U(0x79ba3c)=4;
        U(0x79ba40)=0x42a00000;U(0x79ba44)=0x4ae1c0;
        requestLap392();
        assert(lap392.pending&&campaignLap392()==fc);
        U(0x77c960)=1;assert(!campaignLap392());U(0x77c960)=2;
        U(addon+bank+8)=0;assert(!campaignLap392());U(addon+bank+8)=0x5000000;
        U(0x79ba38)=2;assert(!campaignLap392());U(0x79ba38)=1;
        U(addon+0x9024)=0;assert(!campaignLap392());
        U(addon+0x9020)=U(addon+0x9440)=U(addon+0x1e04)=0;
        U(ctx314+0xb98)=16;selectLap392();
        assert(!lap392.pending&&U(addon+0x9020)==extra&&U(addon+0x9440)==c);
        assert(U(addon+0x1e04)==rev&&U(0x77f7b4)==4&&U(0x77f7b8)==1);
    }
    for(int m=0;m<12;m++)if(m!=8&&m!=10){
        grid(m,0,0);requestLap392();assert(!lap392.pending&&!campaignLap392());
    }
    puts("OK 392: 240 Turbo/Relay results, both menus, bank, pilot, direction, mode and standard records isolated");
    puts("OK 390: FC07 Falcon Lost Village + 11 other cards x 3 grades, reload, no career stamps, cue gating and return to Collection");
    puts("OK Drift 386: 24 imported car names, ties, highlight, profile, reset, retirement and reload");
    puts("OK Drift 384: top five after reload, loss, reverse, profile and multiplayer isolation");
    puts("3.1.5: 12 modes x 30 circuits x 2 directions, losses, duplicates, reloads, resets, pilots and trophy queue OK");
    return 0;
}
