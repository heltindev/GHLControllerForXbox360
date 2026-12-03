#include "input_adapter.h"
#include "panel_setup.h"
#include "panel_text.h"
#include "native_profiles.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>
using namespace ghl;
static State empty() { State s;memset(&s,0,sizeof(s));return s; }
static void arm(Context& c,int mode=AutoStrum) { reset(c);translate(c,empty(),mode,0); }
static unsigned int word(FILE* f,unsigned int base,unsigned int address) {
    assert(address>=base && fseek(f,address-base,SEEK_SET)==0);
    unsigned char b[4];assert(fread(b,1,4,f)==4);
    return (unsigned int)b[0]<<24 | (unsigned int)b[1]<<16 | (unsigned int)b[2]<<8 | b[3];
}
static void checkNativeFixture(unsigned int version,const char* filename,unsigned int base) {
    const NativeProfile* p=nativeProfile(0x41560920,0x7b22125d,version,6);assert(p);
    FILE* f=fopen(filename,"rb");assert(f);
    assert(word(f,base,p->caps)==p->wrapperBranch && word(f,base,p->caps+4)==0);
    assert(word(f,base,p->state)==0x7c852378 && word(f,base,p->state+4)==0x38800001);
    assert(word(f,base,p->state+8)==p->wrapperBranch && word(f,base,p->state+12)==0);
    for(int i=0;i<4;++i)assert(word(f,base,p->calls[i].address)==p->calls[i].word);
    if(version==6)for(int i=0;i<8;++i)assert(word(f,base,p->stub+4*i)==0);
    fclose(f);
    unsigned int branch=0;assert(relativeBranch(p->caps,p->stub,branch));
    assert(relativeBranch(p->state,p->stub+16,branch));
}
int main() {
    assert(language(SetupRequired)==English && !setupComplete(SetupRequired));
    for(unsigned i=0;i<=Spanish;++i) {
        Onboarding pending=selectLanguage(SetupRequired,i);
        assert(language(pending)==(Language)i && !setupComplete(pending));
        Onboarding complete=acknowledge(pending);
        assert(setupComplete(complete) && language(complete)==(Language)i);
        for(unsigned j=0;j<=Spanish;++j) {
            Onboarding changed=selectLanguage(complete,j);
            assert(setupComplete(changed) && language(changed)==(Language)j);
        }
        assert(selectLanguage(complete,99)==complete);
        assert(shouldOpenPanel(false,true,pending,false));
        assert(!shouldOpenPanel(false,true,complete,false));
        assert(shouldOpenPanel(true,true,complete,true));
    }
    assert(acknowledge(SetupRequired)==SetupRequired);
    assert(shouldOpenPanel(false,true,SetupRequired,false));
    assert(shouldOpenPanel(false,false,SpanishComplete,false));
    assert(!shouldOpenPanel(true,false,SpanishPending,false));
    puts("PASS: session setup, all three languages, notice acknowledgement, language switching, START cannot bypass setup");
    // Panel guard: exactly two separate buttons (Auto / Manual), no language and
    // no "original guitar" button, and a body that stays readable.
    assert(MainButtonCount==2 && ButtonAuto==0 && ButtonManual==1);
    for(unsigned lang=0;lang<=Spanish;++lang) {
        const wchar_t** labels=mainLabels(lang);
        for(unsigned i=0;i<(unsigned)MainButtonCount;++i) {
            assert(labels[i] && labels[i][0]);
            assert(!wcsstr(labels[i],L"idioma") && !wcsstr(labels[i],L"anguage") && !wcsstr(labels[i],L"riginal"));
        }
        assert(wcsstr(labels[ButtonAuto],L"Auto") && wcsstr(labels[ButtonManual],L"anual"));
        assert(wcscmp(labels[ButtonAuto],labels[ButtonManual])!=0);
        const wchar_t* body=mainBody(lang);
        unsigned lines=1,blanks=0,run=0,longest=0;
        for(const wchar_t* c=body;;++c) {
            if(*c==L'\n' || *c==0) { if(run==0)++blanks;if(run>longest)longest=run;run=0;if(*c==0)break;++lines; }
            else ++run;
        }
        assert(lines<=12 && blanks==2 && longest<=60);
        assert(wcsstr(body,L"[LB]") && wcsstr(body,L"[RT]") && wcsstr(body,L"[Y] + [B]") && wcsstr(body,L"@heltonleiras"));
        assert(!wcsstr(body,L"R6") && !wcsstr(body,L"LANG FIX"));
    }
    assert(wcscmp(mainLabels(English)[ButtonAuto],L"Controller + Auto Strum")==0);
    assert(wcscmp(mainLabels(English)[ButtonManual],L"Controller + Manual Strum")==0);
    // Out-of-range language falls back to English instead of reading past the table.
    assert(mainLabels(99)==mainLabels(English) && mainBody(99)==mainBody(English));
    assert(wcscmp(mainTitle(),L"GHLController R5")==0);
    // The startup language picker still offers all three languages.
    const wchar_t** names=languageNames();
    assert(wcscmp(names[0],L"English")==0 && wcsstr(names[1],L"Portugu") && wcsstr(names[2],L"Espa"));
    // Cache cleanup may delete ONLY the old panel-state files, never XEX/backups/log.
    assert(legacyCacheCount()==6 && legacyCacheFile(legacyCacheCount())==0);
    for(unsigned i=0;i<legacyCacheCount();++i) {
        const char* path=legacyCacheFile(i);assert(path);
        assert(strncmp(path,"GHLModHdd:\\",11)==0);
        size_t n=strlen(path);
        assert(strcmp(path+n-12,"panel-v1.cfg")==0 || strcmp(path+n-12,"panel-v1.tmp")==0);
        assert(!strstr(path,".xex") && !strstr(path,"log.txt") && !strstr(path,"backup"));
    }
    puts("PASS: two separate Auto/Manual buttons in EN/PT/ES, no language/original buttons, readable body, cache cleanup limited to old panel-v1 files");
    const char* fixtures[]={"../native/default.exe","../console/tu7-text.bin"};
    const unsigned int versions[]={6,0x706},bases[]={0x82000000,0x821d0000};
    for(int i=0;i<2;++i) {
        FILE* f=fopen(fixtures[i],"rb");
        if(f) { fclose(f);checkNativeFixture(versions[i],fixtures[i],bases[i]);puts("PASS: local native fixture"); }
        else printf("SKIP: private fixture not provided: %s\n",fixtures[i]);
    }
    assert(!nativeProfile(0x41560920,0x7b22125d,0x606,6));
    assert(!nativeProfile(0x41560920,0x4a135223,0x706,6));
    assert(!nativeProfile(0xfffe07d1,0x7b22125d,0x706,6));
    assert(sizeof(Pad)==12 && sizeof(State)==16);
    Context c; arm(c); State s=empty();
    const unsigned short expected[]={A,B,Y,X,LB,RB};
    for(int i=0;i<6;++i) {
        arm(c,ManualStrum);s=empty();
        if(i==0)s.pad.buttons=LB;
        if(i==1)s.pad.buttons=RB;
        if(i==2)s.pad.buttons=X;
        if(i==3)s.pad.lt=64;
        if(i==4)s.pad.rt=64;
        if(i==5)s.pad.buttons=A;
        assert(translate(c,s,ManualStrum,100).pad.buttons==expected[i]);
    }
    arm(c,ManualStrum);s=empty();s.pad.lt=63;s.pad.rt=63;
    assert(translate(c,s,ManualStrum,100).pad.buttons==0);
    arm(c);s=empty();
    s.pad.buttons=A|LB|X|RB;s.pad.lt=255;s.pad.rt=255;
    State o=translate(c,s,AutoStrum,100);
    assert((o.pad.buttons&(A|B|Y|X|LB|RB))==(A|B|Y|X|LB|RB));
    assert(o.pad.ly==0); // chord settling
    assert(translate(c,s,AutoStrum,112).pad.ly==-32768);
    assert(translate(c,s,AutoStrum,136).pad.ly==0);
    assert(translate(c,s,AutoStrum,180).pad.ly==0); // held chord cannot retrigger
    translate(c,empty(),AutoStrum,190);
    assert(translate(c,s,AutoStrum,200).pad.ly==0);
    assert(translate(c,s,AutoStrum,212).pad.ly==-32768); // same note re-pressed
    arm(c);s=empty();s.pad.lt=255;translate(c,s,AutoStrum,100);
    s.pad.buttons=LB;translate(c,s,AutoStrum,108);
    assert(translate(c,s,AutoStrum,112).pad.ly==0);
    assert(translate(c,s,AutoStrum,120).pad.ly==-32768); // staggered chord, one pulse
    s.pad.buttons=0;translate(c,s,AutoStrum,150);
    assert(translate(c,s,AutoStrum,200).pad.ly==0); // releasing one fret isn't a strum
    arm(c,ManualStrum);s=empty();s.pad.lt=255;
    assert(translate(c,s,ManualStrum,100).pad.ly==0);
    s.pad.buttons=Up;assert(translate(c,s,ManualStrum,120).pad.ly==32767);
    s.pad.buttons=Down;assert(translate(c,s,ManualStrum,130).pad.ly==-32768);
    s.pad.buttons=Up|Down;assert(translate(c,s,ManualStrum,140).pad.ly==0);
    s.pad.buttons=Y|Start;s.pad.ry=-32768;
    o=translate(c,s,ManualStrum,200);
    assert(o.pad.buttons==(Back|Start|X) && o.pad.ry==32767 && o.pad.rx==0);
    s.packet=400;assert(!memcmp(&s,&(o=translate(c,s,Original,201)),sizeof(s)));
    // Choice must drain held dialog buttons, including during subsequent suppression.
    reset(c);s=empty();s.pad.buttons=A;
    assert(translate(c,s,AutoStrum,0).pad.buttons==0);
    translate(c,empty(),AutoStrum,1);
    assert(translate(c,s,AutoStrum,20).pad.buttons==RB);
    translate(c,s,AutoStrum,21,true);
    assert(translate(c,s,AutoStrum,22).pad.buttons==0);
    // START must advance the splash even while a closing dialog's fret is held.
    reset(c);s=empty();s.pad.buttons=A|Start;
    assert(translate(c,s,AutoStrum,100).pad.buttons==Start);
    s.pad.buttons=A;assert(translate(c,s,AutoStrum,101).pad.buttons==0);
    s.pad.buttons=A|Y|B;assert(translate(c,s,AutoStrum,102).pad.buttons==0);
    s.pad.buttons=Start;assert(translate(c,s,AutoStrum,103).pad.buttons==Start);
    assert(translate(c,s,AutoStrum,104,true).pad.buttons==0); // modal still has priority
    assert(activateFromStart(s,Original,false,false));
    assert(!activateFromStart(s,Original,true,false)); // explicit guitar/pass-through choice
    assert(!activateFromStart(s,Original,false,true)); // don't steal input from a modal
    s.pad.buttons=Back|Start;assert(!activateFromStart(s,Original,false,false));
    // A has independent meanings: menu confirm versus only white fret 3.
    Context menu;arm(c);arm(menu);s=empty();s.pad.buttons=A;
    assert(translate(c,s,AutoStrum,10).pad.buttons==RB);
    assert(translateMenu(menu,s,AutoStrum).pad.buttons==A);
    assert(translate(c,s,AutoStrum,22).pad.ly==-32768);
    assert(translateMenu(menu,s,AutoStrum).pad.ly==0);
    s.pad.buttons=B;assert(translate(c,s,AutoStrum,30).pad.buttons==0);
    assert(translateMenu(menu,s,AutoStrum).pad.buttons==B);
    s.pad.buttons=Start|Down;assert(translateMenu(menu,s,AutoStrum).pad.buttons==0);
    assert(translate(c,s,AutoStrum,40).pad.buttons==(Start|Down));
    // Reopening requires both keys to be released after the previous dialog.
    bool latched=true;
    assert(!optionsRequested(Y|B,latched));
    assert(!optionsRequested(Y,latched) && latched);
    assert(!optionsRequested(Y|B,latched));
    assert(!optionsRequested(B,latched) && latched);
    assert(!optionsRequested(0,latched) && !latched);
    assert(optionsRequested(Y|B,latched));
    // The shortcut never leaks either command, including a staggered release.
    s.pad.buttons=Y|B;assert(optionsChord(s.pad));
    assert(translate(c,s,AutoStrum,50).pad.buttons==0);
    assert(translateMenu(menu,s,AutoStrum).pad.buttons==0);
    s.pad.buttons=Y;
    assert(translate(c,s,AutoStrum,60).pad.buttons==0);
    assert(translateMenu(menu,s,AutoStrum).pad.buttons==0);
    translate(c,empty(),AutoStrum,70);translateMenu(menu,empty(),AutoStrum);
    s.pad.buttons=Y;assert(translate(c,s,AutoStrum,80).pad.buttons==Back);
    s.pad.buttons=B;assert(translateMenu(menu,s,AutoStrum).pad.buttons==B);
    translateMenu(menu,s,AutoStrum,true);
    assert(translateMenu(menu,s,AutoStrum).pad.buttons==0);
    translateMenu(menu,empty(),AutoStrum);
    assert(translateMenu(menu,s,AutoStrum).pad.buttons==B);
    const NativeProfile* profile=nativeProfile(0x41560920,0x7b22125d,0x706,6);
    assert(menuCapsCaller(profile,0x82b79dd0) && !menuCapsCaller(profile,0x82b7a628));
    assert(menuStateCaller(profile,0x82b79de0) && !menuStateCaller(profile,0x82b7a638));
    assert(!menuStateCaller(0,0x82b79de0));
    // Two users maintain separate edges and synthetic packet counters.
    Context other;arm(other);s=empty();s.pad.lt=255;arm(c);
    translate(c,s,AutoStrum,100);assert(translate(other,empty(),AutoStrum,112).pad.ly==0);
    o=translate(c,s,AutoStrum,112);unsigned int packet=o.packet;
    assert(translate(c,s,AutoStrum,113).packet==packet);
    assert(translate(c,s,AutoStrum,136).packet!=packet); // timer changes packet, physical pad didn't
    // Tick wrapping must not strand a pulse.
    arm(c);translate(c,s,AutoStrum,0xfffffff0);
    assert(translate(c,s,AutoStrum,0xfffffffc).pad.ly==-32768);
    assert(translate(c,s,AutoStrum,0x20).pad.ly==0);
    unsigned int branch=0;
    assert(relativeBranch(0x82b4b308,0x83401000,branch));
    assert(((branch&0x03fffffc)+0x82b4b308)==0x83401000);
    assert(!relativeBranch(0x82b4b308,0x91c00000,branch));
    assert(!relativeBranch(0x82b4b308,0x83401002,branch));
    puts("PASS: six-fret layout, separate menu A/B, Y+B quarantine, auto/manual strum, START handoff, modal priority, whammy, isolation, packets, tick wrap, branch bounds");
}
