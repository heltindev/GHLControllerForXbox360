// Experimental DashLaunch system module. Patches only the two verified GHL wrappers.
#include <xtl.h>
#include <stdio.h>
extern "C" void* _ReturnAddress();
#pragma intrinsic(_ReturnAddress)
#include "input_adapter.h"
#include "panel_setup.h"
#include "native_profiles.h"

extern "C" {
DWORD XexGetModuleHandle(PCSTR,PHANDLE);
DWORD XexGetProcedureAddress(HANDLE,DWORD,PVOID*);
DWORD ExCreateThread(PHANDLE,DWORD,LPDWORD,PVOID,LPTHREAD_START_ROUTINE,LPVOID,DWORD);
VOID XapiThreadStartup(VOID (__cdecl*)(VOID*),VOID*);
LONG KeDelayExecutionThread(CHAR,BOOL,PLARGE_INTEGER);
LONG KeWaitForSingleObject(PVOID,DWORD,DWORD,BOOLEAN,PLARGE_INTEGER);
VOID ObDereferenceObject(PVOID);
}
struct ObjectString { USHORT length,maximum; PCHAR buffer; };
extern "C" LONG ObCreateSymbolicLink(ObjectString*,ObjectString*);
struct ExecutionId { DWORD media,version,base,title; BYTE tail[8]; };
typedef DWORD (*CurrentTitleFn)();
typedef DWORD (*ExecutionFn)(ExecutionId**);
typedef VOID (*SweepFn)(PVOID,DWORD);
static CurrentTitleFn currentTitle=0,loaderState=0;
static ExecutionFn execution=0;
static SweepFn sweepInstructions=0;
static volatile LONG stopRequested=0,attached=0,uiUser=-1;
static volatile LONG modes[4]={0},physicalGamepad[4]={0};
static volatile LONG configured[4]={0},autoStarted[4]={0};
static volatile LONG stateCalls[4]={0},startEdges[4]={0},lastRaw[4]={0},lastMapped[4]={0};
static DWORD startAt[4]={0};
static CRITICAL_SECTION locks[4];
static ghl::Context contexts[4],menuContexts[4];
static volatile LONG menuCapsSeen=0,menuStateSeen=0,guitarStateSeen=0;
static DWORD CapsAddress=0,StateAddress=0,CapsStub=0,StateStub=0;
static const ghl::NativeProfile* activeProfile=0;
static unsigned int capsBranch=0,stateBranch=0;
static bool storage=false;
static volatile ghl::Onboarding onboarding=ghl::SetupRequired;
static bool onboardingDirty=false;
static const char* onboardingPath="GHLModHdd:\\GuitarHeroLive\\panel-v1.cfg";
static PVOID uiThread=0;
static DWORD uiEpoch=0,activeEpoch=0;
static void delay(DWORD ms) {
    LARGE_INTEGER interval;interval.QuadPart=-(LONGLONG)ms*10000;
    KeDelayExecutionThread(0,FALSE,&interval);
}
static PVOID resolve(const char* name,DWORD ordinal) {
    HANDLE h=0;PVOID p=0;
    if(XexGetModuleHandle(name,&h)!=0 || !h)return 0;
    return XexGetProcedureAddress(h,ordinal,&p)==0?p:0;
}
static void log(const char* event,DWORD value=0) {
    if(!storage)return;
    FILE* f=fopen("GHLModHdd:\\GuitarHeroLive\\log.txt","ab");
    if(!f)return;
    fseek(f,0,SEEK_END);
    long n=ftell(f);
    if(n>1024*1024) { fclose(f);f=fopen("GHLModHdd:\\GuitarHeroLive\\log.txt","wb");if(!f)return; }
    fprintf(f,"tick_ms=%lu event=%s value=%08lX\n",GetTickCount(),event,value);fclose(f);
}
static void mountStorage() {
    char link[]="\\System??\\GHLModHdd:";
    char device[]="\\Device\\Harddisk0\\Partition1";
    ObjectString a={(USHORT)strlen(link),(USHORT)sizeof(link),link};
    ObjectString b={(USHORT)strlen(device),(USHORT)sizeof(device),device};
    // An existing link can be valid (e.g. after a resident plugin reload).
    LONG status=ObCreateSymbolicLink(&a,&b);
    if(status<0 && status!=(LONG)0xc0000035)return;
    for(unsigned i=0;i<20 && !stopRequested;++i) {
        storage=CreateDirectoryA("GHLModHdd:\\GuitarHeroLive",0)!=FALSE || GetLastError()==ERROR_ALREADY_EXISTS;
        if(storage)return;
        delay(100);
    }
}
static void loadOnboarding() {
    if(!storage)return;
    FILE* f=fopen(onboardingPath,"rb");if(!f)return;
    int value=fgetc(f),tail=fgetc(f);fclose(f);
    onboarding=tail==EOF?ghl::decodeOnboarding(value):ghl::SetupRequired;
    log("panel_setup_loaded",onboarding);
}
static void flushOnboarding() {
    if(!onboardingDirty || !storage)return;
    const char* temp="GHLModHdd:\\GuitarHeroLive\\panel-v1.tmp";
    HANDLE f=CreateFileA(temp,GENERIC_WRITE,0,0,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,0);
    if(f==INVALID_HANDLE_VALUE) { log("panel_setup_save_failed",GetLastError());return; }
    char value=ghl::encodeOnboarding(onboarding);
    DWORD written=0;
    bool ok=WriteFile(f,&value,1,&written,0)!=FALSE && written==1;
    if(ok)ok=FlushFileBuffers(f)!=FALSE;
    CloseHandle(f);
    // Preserve the old valid setup until the replacement has been flushed.
    if(ok && !MoveFileExA(temp,onboardingPath,MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)) {
        // Some FATX implementations may reject replace/write-through rename.
        // A flushed one-byte direct write is the compatibility fallback.
        log("panel_setup_rename_fallback",GetLastError());
        f=CreateFileA(onboardingPath,GENERIC_WRITE,0,0,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,0);
        ok=f!=INVALID_HANDLE_VALUE;
        if(ok) {
            written=0;
            ok=WriteFile(f,&value,1,&written,0)!=FALSE && written==1;
            if(ok)ok=FlushFileBuffers(f)!=FALSE;
            CloseHandle(f);
        }
        DeleteFileA(temp);
    }
    if(ok) {
        onboardingDirty=false;log("panel_setup_saved",onboarding);
    } else {
        log("panel_setup_save_failed",GetLastError());DeleteFileA(temp);
    }
}
static void saveOnboarding(ghl::Onboarding value) {
    onboarding=value;onboardingDirty=true;
    if(!storage) { log("panel_setup_storage_unavailable");return; }
    flushOnboarding();
}
static bool supportedTitle() {
    if(!currentTitle || !loaderState || !execution || currentTitle()!=0x41560920 || loaderState()!=5)return false;
    __try {
        ExecutionId* e=0;
        return execution(&e)==0 && e && ghl::nativeProfile(e->title,e->media,e->version,e->base)
               && currentTitle()==0x41560920;
    } __except(EXCEPTION_EXECUTE_HANDLER) { return false; }
}
static void resetUsers() {
    for(unsigned i=0;i<4;++i) {
        InterlockedExchange(&modes[i],0);InterlockedExchange(&physicalGamepad[i],0);
        InterlockedExchange(&configured[i],0);InterlockedExchange(&autoStarted[i],0);
        EnterCriticalSection(&locks[i]);ghl::reset(contexts[i]);ghl::reset(menuContexts[i]);LeaveCriticalSection(&locks[i]);
    }
}
extern "C" DWORD WINAPI GhlGetCapabilities(DWORD user,DWORD flags,XINPUT_CAPABILITIES* caps) {
    DWORD caller=(DWORD)_ReturnAddress();
    DWORD rc=XInputGetCapabilities(user,flags,caps);
    if(user<4) {
        bool ordinary=rc==0 && caps && caps->Type==XINPUT_DEVTYPE_GAMEPAD && caps->SubType==XINPUT_DEVSUBTYPE_GAMEPAD;
        InterlockedExchange(&physicalGamepad[user],ordinary?1:0);
        if(ordinary && attached && ghl::menuCapsCaller(activeProfile,caller) && !InterlockedExchange(&menuCapsSeen,1))log("menu_caps_route",caller);
        if(ordinary && attached && modes[user] && !ghl::menuCapsCaller(activeProfile,caller)) {
            // Capability masks, not current button values. Match the six-fret protocol.
            caps->SubType=XINPUT_DEVSUBTYPE_GUITAR_ALTERNATE;
            caps->Flags=0x001c;
            memset(&caps->Gamepad,0,sizeof(caps->Gamepad));
            caps->Gamepad.wButtons=0xf37f;
            caps->Gamepad.sThumbLY=-1;
            caps->Gamepad.sThumbRX=-1;
            caps->Gamepad.sThumbRY=-1;
            memset(&caps->Vibration,0,sizeof(caps->Vibration));
        }
    }
    return rc;
}
extern "C" DWORD WINAPI GhlGetState(DWORD user,XINPUT_STATE* state) {
    DWORD caller=(DWORD)_ReturnAddress();
    DWORD rc=XInputGetState(user,state);
    if(user>=4 || !state)return rc;
    EnterCriticalSection(&locks[user]);
    InterlockedIncrement(&stateCalls[user]);
    if(rc==ERROR_SUCCESS) {
        if((state->Gamepad.wButtons&XINPUT_GAMEPAD_START) && !(lastRaw[user]&XINPUT_GAMEPAD_START))InterlockedIncrement(&startEdges[user]);
        lastRaw[user]=state->Gamepad.wButtons;
    }
    if(rc!=ERROR_SUCCESS) { ghl::reset(contexts[user]);ghl::reset(menuContexts[user]); }
    else if(attached && physicalGamepad[user]) {
        C_ASSERT(sizeof(ghl::State)==sizeof(XINPUT_STATE));
        ghl::State raw,out;memcpy(&raw,state,sizeof(raw));
        DWORD now=GetTickCount();
        if(ghl::activateFromStart(raw,modes[user],configured[user]!=0,uiUser>=0)) {
            // First START can activate the adapter if the choice dialog has not
            // opened or could not open. An explicit Original choice is respected.
            startAt[user]=now;InterlockedExchange(&autoStarted[user],1);
            InterlockedExchange(&configured[user],1);InterlockedExchange(&modes[user],ghl::AutoStrum);
        }
        // Capability polling may precede state polling in the same game frame.
        // Hold the first START briefly so the guitar input manager sees its edge.
        if(autoStarted[user] && now-startAt[user]<150)raw.pad.buttons|=ghl::Start;
        if(ghl::menuStateCaller(activeProfile,caller)) {
            if(!InterlockedExchange(&menuStateSeen,1))log("menu_state_route",caller);
            out=ghl::translateMenu(menuContexts[user],raw,modes[user],uiUser==(LONG)user);
        } else {
            if(!InterlockedExchange(&guitarStateSeen,1))log("guitar_state_route",caller);
            out=ghl::translate(contexts[user],raw,modes[user],now,uiUser==(LONG)user);
        }
        memcpy(state,&out,sizeof(out));
    } else { ghl::reset(contexts[user]);ghl::reset(menuContexts[user]); }
    if(rc==ERROR_SUCCESS)lastMapped[user]=state->Gamepad.wButtons;
    LeaveCriticalSection(&locks[user]);
    return rc;
}
static void flushCode(DWORD address,DWORD size=4) {
    __dcbst(0,(const void*)address);__sync();
    sweepInstructions((PVOID)address,size);__sync();
}
static void writeFarStub(DWORD address,DWORD target) {
    volatile DWORD* p=(volatile DWORD*)address;
    p[0]=0x3d600000 | (target>>16); // lis r11,hi
    p[1]=0x616b0000 | (target&0xffff); // ori r11,r11,lo
    p[2]=0x7d6903a6; // mtctr r11
    p[3]=0x4e800420; // bctr
}
static bool hookWrappers() {
    if(!sweepInstructions || !supportedTitle())return false;
    __try {
        ExecutionId* e=0;if(execution(&e)!=0 || !e)return false;
        activeProfile=ghl::nativeProfile(e->title,e->media,e->version,e->base);
        if(!activeProfile)return false;
        CapsAddress=activeProfile->caps;StateAddress=activeProfile->state;
        CapsStub=activeProfile->stub;StateStub=CapsStub+16;
        log("selected_native_profile",activeProfile->version);
    } __except(EXCEPTION_EXECUTE_HANDLER) { log("profile_read_failed");return false; }
    if(!ghl::relativeBranch(CapsAddress,CapsStub,capsBranch)
       || !ghl::relativeBranch(StateAddress,StateStub,stateBranch)) { log("branch_out_of_range");return false; }
    __try {
        if(*(const volatile DWORD*)CapsAddress==capsBranch && *(const volatile DWORD*)StateAddress==stateBranch) {
            const volatile DWORD* a=(const volatile DWORD*)CapsStub;
            const volatile DWORD* b=(const volatile DWORD*)StateStub;
            DWORD ca=(DWORD)&GhlGetCapabilities,st=(DWORD)&GhlGetState;
            if(a[0]!=(0x3d600000|(ca>>16)) || a[1]!=(0x616b0000|(ca&0xffff))
               || a[2]!=0x7d6903a6 || a[3]!=0x4e800420
               || b[0]!=(0x3d600000|(st>>16)) || b[1]!=(0x616b0000|(st&0xffff))
               || b[2]!=0x7d6903a6 || b[3]!=0x4e800420)return false;
            InterlockedExchange(&attached,1);log("input_wrappers_reattached");return true;
        }
        // Verify the complete tiny wrappers and independent input-manager call sites.
        const DWORD capExpected[]={activeProfile->wrapperBranch,0};
        const DWORD stateExpected[]={0x7c852378,0x38800001,activeProfile->wrapperBranch,0};
        for(unsigned i=0;i<2;++i)if(((const volatile DWORD*)CapsAddress)[i]!=capExpected[i]) { log("caps_signature_mismatch",CapsAddress+4*i);return false; }
        for(unsigned i=0;i<4;++i)if(((const volatile DWORD*)StateAddress)[i]!=stateExpected[i]) { log("state_signature_mismatch",StateAddress+4*i);return false; }
        for(unsigned i=0;i<4;++i)if(*(volatile DWORD*)activeProfile->calls[i].address!=activeProfile->calls[i].word) { log("input_caller_mismatch",activeProfile->calls[i].address);return false; }
        if(*(volatile DWORD*)activeProfile->capsSlot!=(DWORD)resolve("xam.xex",400)
           || *(volatile DWORD*)activeProfile->stateSlot!=(DWORD)resolve("xam.xex",401)) { log("input_import_mismatch");return false; }
        for(unsigned i=0;i<8;++i)if(((const volatile DWORD*)CapsStub)[i]!=0)return false;
        // Verified zero padding within an existing XEX executable page. Finish both
        // stubs and flush the cache before any game instruction can branch here.
        writeFarStub(CapsStub,(DWORD)&GhlGetCapabilities);
        writeFarStub(StateStub,(DWORD)&GhlGetState);flushCode(CapsStub,32);
        // One aligned branch per wrapper. No live 16-byte detour or displaced prologue.
        InterlockedExchange((volatile LONG*)CapsAddress,(LONG)capsBranch);flushCode(CapsAddress);
        InterlockedExchange((volatile LONG*)StateAddress,(LONG)stateBranch);flushCode(StateAddress);
        InterlockedExchange(&attached,1);log("input_wrappers_attached");return true;
    } __except(EXCEPTION_EXECUTE_HANDLER) { log("hook_memory_fault");return false; }
}
static bool hooksIntact() {
    __try { return *(volatile DWORD*)CapsAddress==capsBranch && *(volatile DWORD*)StateAddress==stateBranch; }
    __except(EXCEPTION_EXECUTE_HANDLER) { return false; }
}
static bool panelActive(DWORD epoch) {
    return !stopRequested && epoch==activeEpoch && attached && supportedTitle();
}
static bool showPanel(DWORD user,DWORD epoch,const char* stage,LPCWSTR title,
                      LPCWSTR body,DWORD count,LPCWSTR* buttons,DWORD& selection) {
    selection=0xffffffff;
    if(!panelActive(epoch))return false;
    MESSAGEBOX_RESULT result={0};result.dwButtonPressed=0xffffffff;
    XOVERLAPPED overlapped={0};
    overlapped.hEvent=CreateEvent(NULL,TRUE,FALSE,NULL);
    if(!overlapped.hEvent) { log("panel_event_failed",GetLastError());return false; }
    log(stage,user);
    DWORD rc=XShowMessageBoxUI(user,title,body,count,buttons,0,XMB_NOICON,&result,&overlapped);
    if(rc==ERROR_IO_PENDING) {
        DWORD bytes=0;rc=XGetOverlappedResult(&overlapped,&bytes,TRUE);
    }
    CloseHandle(overlapped.hEvent);
    log("panel_native_result",rc);log("panel_native_button",result.dwButtonPressed);
    if(rc!=ERROR_SUCCESS || result.dwButtonPressed>=count || !panelActive(epoch)) { log("panel_cancelled_or_failed",rc);return false; }
    selection=result.dwButtonPressed;
    return true;
}
// Do not stack native Guide dialogs or let a held confirmation select the next one.
static bool betweenPanels(DWORD user,DWORD epoch) {
    delay(250);
    DWORD start=GetTickCount();
    while(panelActive(epoch) && GetTickCount()-start<5000) {
        XINPUT_STATE raw={0};
        if(XInputGetState(user,&raw)!=ERROR_SUCCESS)return false;
        if(!(raw.Gamepad.wButtons&(XINPUT_GAMEPAD_A|XINPUT_GAMEPAD_B|XINPUT_GAMEPAD_Y)))return true;
        delay(25);
    }
    return false;
}
static DWORD chooseControllerBody(LPVOID parameter) {
    DWORD user=(DWORD)parameter,epoch=uiEpoch,selected=0xffffffff;
    // Console-wide setup; only acknowledged steps are skipped on the next opening.
    if(onboarding==ghl::SetupRequired) {
        LPCWSTR languages[]={L"English",L"Portugu\u00eas (Brasil)"};
        if(!showPanel(user,epoch,"panel_language_open",L"GHLController - Language / Idioma",
            L"Choose your language / Escolha seu idioma.\n\nDeveloped by / Desenvolvido por @heltonleiras",
            2,languages,selected))return 0;
        saveOnboarding(selected==1?ghl::PortuguesePending:ghl::EnglishPending);
        log("panel_language_selected",selected);
        if(!betweenPanels(user,epoch))return 0;
    }
    bool pt=ghl::isPortuguese(onboarding);
    if(!ghl::setupComplete(onboarding)) {
        LPCWSTR notice[]={pt?L"Continuar":L"Continue"};
        if(!showPanel(user,epoch,"panel_free_notice_open",pt?L"Projeto 100% gratuito":L"100% Free Project",
            pt?L"Este plugin \u00e9 totalmente gratuito. Se voc\u00ea pagou por ele, recomendamos solicitar seu dinheiro de volta.\n\nDesenvolvido por @heltonleiras."
              :L"This plugin is completely free. If you paid for it, we recommend asking the seller for a refund.\n\nDeveloped by @heltonleiras.",
            1,notice,selected))return 0;
        saveOnboarding(pt?ghl::PortugueseComplete:ghl::EnglishComplete);
        if(!betweenPanels(user,epoch))return 0;
    }
    else log("panel_setup_skipped",onboarding);
    // Retry a failed write at the next explicit panel opening, without replaying setup.
    flushOnboarding();
    LPCWSTR english[]={L"Controller + Auto Strum",L"Controller + Manual Strum",L"Original guitar / disable"};
    LPCWSTR portuguese[]={L"Controle + Auto Strum",L"Controle + palhetada manual",L"Guitarra original / desativar"};
    // XShowMessageBoxUI supports plain text, not embedded images.
    // Bracketed button labels are intentionally portable across Guide fonts.
    LPCWSTR body=pt?
        L"Desenvolvido por @heltonleiras\n\n"
        L"PRETAS (cima): [LB]  [RB]  [X]\nBRANCAS (baixo): [LT]  [RT]  [A]\n"
        L"Palhetada / notas abertas: direcional cima/baixo\nHero Power: [Y] | Whammy: anal\u00f3gico direito\n"
        L"Menus do jogo: direcional cima/baixo navega.\n[LB] seleciona / [B] volta / [START] pausa.\n"
        L"Auto Strum: solte e pressione para repetir notas.\n[Y] + [B]: abrir painel.\n\nEscolha o modo abaixo:"
        :
        L"Developed by @heltonleiras\n\n"
        L"BLACK (top): [LB]  [RB]  [X]\nWHITE (bottom): [LT]  [RT]  [A]\n"
        L"Strum / open notes: D-pad up/down\nHero Power: [Y] | Whammy: right stick\n"
        L"Game menus: D-pad up/down to navigate.\n[LB] select / [B] back / [START] pause.\n"
        L"Auto Strum: release and press again to repeat notes.\n[Y] + [B]: open panel.\n\nChoose a mode below:";
    if(!showPanel(user,epoch,"panel_controller_open",L"GHLController R5",
        body,3,pt?portuguese:english,selected)) {
        log("controller_dialog_failed_or_cancelled_start_available");return 0;
    }
    LONG mode=selected==0 ? ghl::AutoStrum : selected==1 ? ghl::ManualStrum : ghl::Original;
    // Wait for the native completion and let the closing animation settle before handing input back.
    delay(250);
    if(panelActive(epoch)) {
        EnterCriticalSection(&locks[user]);ghl::reset(contexts[user]);ghl::reset(menuContexts[user]);
        InterlockedExchange(&configured[user],1);InterlockedExchange(&autoStarted[user],0);
        InterlockedExchange(&modes[user],mode);LeaveCriticalSection(&locks[user]);
        log("controller_mode_player",(user<<16)|mode);
    }
    return 0;
}
static DWORD WINAPI chooseController(LPVOID parameter) {
    __try { return chooseControllerBody(parameter); }
    __except(EXCEPTION_EXECUTE_HANDLER) { log("controller_dialog_exception");return 0; }
}
static bool dispatch(DWORD user) {
    if(uiThread || !supportedTitle() || !attached)return false;
    uiEpoch=activeEpoch;InterlockedExchange(&uiUser,(LONG)user);
    DWORD rc=ExCreateThread((PHANDLE)&uiThread,0x10000,0,(PVOID)XapiThreadStartup,
                           chooseController,(PVOID)user,0x100|0x80); // title context + object reference
    if(rc!=0 || !uiThread) { uiThread=0;InterlockedExchange(&uiUser,-1);log("ui_thread_failed",rc);return false; }
    return true;
}
// XNotifyQueueUI is an undocumented XAM export. Invoke only from the same
// title-context thread type used by the proven native panel; no dashboard patch.
typedef VOID (*NotifyQueueFn)(DWORD,DWORD,ULONGLONG,LPCWSTR,PVOID);
static DWORD WINAPI startupNotice(LPVOID) {
    __try {
        if(!panelActive(uiEpoch))return 0;
        NotifyQueueFn notify=(NotifyQueueFn)resolve("xam.xex",656);
        if(!notify) { log("startup_toast_export_missing");return 0; }
        static const WCHAR message[]=L"GHLController R5 starting. Press Y + B simultaneously to open the panel.";
        // Global user index: do not depend on a signed-in Xbox Live profile.
        notify(0x22,0xff,XNOTIFY_SYSTEM,message,0);
        log("startup_toast_queued");
        // Allow the toast to appear before the existing automatic controller panel.
        delay(1500);
    } __except(EXCEPTION_EXECUTE_HANDLER) { log("startup_toast_exception"); }
    return 0;
}
static bool dispatchStartupNotice() {
    if(uiThread || !attached || !supportedTitle())return false;
    uiEpoch=activeEpoch;
    DWORD rc=ExCreateThread((PHANDLE)&uiThread,0x10000,0,(PVOID)XapiThreadStartup,
                           startupNotice,0,0x100|0x80);
    if(rc!=0 || !uiThread) { uiThread=0;log("startup_toast_thread_failed",rc);return false; }
    return true;
}
static DWORD WINAPI worker(LPVOID) {
    currentTitle=(CurrentTitleFn)resolve("xam.xex",463);
    loaderState=(CurrentTitleFn)resolve("xam.xex",1191);
    execution=(ExecutionFn)resolve("xam.xex",640);
    sweepInstructions=(SweepFn)resolve("xboxkrnl.exe",171);
    mountStorage();loadOnboarding();log("plugin_started_r5_stable");
    if(!currentTitle || !loaderState || !execution || !sweepInstructions) { log("required_export_missing");return 0; }
    bool session=false,attempted=false,noticeAttempted=false,prompted[4]={false};bool latched[4]={false};
    DWORD readyAt=0,lastInputLog=0,lastObservedTitle=0,lastObservedLoader=0xffffffff;
    LONG loggedStart[4]={0},loggedAuto[4]={0};
    while(!stopRequested) {
        DWORD observedTitle=currentTitle(),observedLoader=loaderState();
        if(observedTitle!=lastObservedTitle || observedLoader!=lastObservedLoader) {
            lastObservedTitle=observedTitle;lastObservedLoader=observedLoader;
            log("observed_title",observedTitle);log("observed_loader_state",observedLoader);
            if(observedTitle==0x41560920) {
                __try { ExecutionId* e=0;DWORD rc=execution(&e);log("execution_query",rc);
                    if(rc==0 && e) { log("observed_media",e->media);log("observed_version",e->version);log("observed_base",e->base); }
                } __except(EXCEPTION_EXECUTE_HANDLER) { log("execution_query_fault"); }
            }
        }
        if(uiThread) {
            LARGE_INTEGER timeout;timeout.QuadPart=0;
            if(KeWaitForSingleObject(uiThread,0,0,FALSE,&timeout)==0) {
                ObDereferenceObject(uiThread);uiThread=0;InterlockedExchange(&uiUser,-1);
                log("panel_thread_closed");
            }
        }
        if(!supportedTitle()) {
            if(session) {
                InterlockedExchange(&attached,0);++activeEpoch;resetUsers();
                // Never write old title addresses after a title unload.
                session=false;attempted=false;noticeAttempted=false;memset(prompted,0,sizeof(prompted));
                memset(latched,0,sizeof(latched));log("title_left");
            }
            delay(100);continue;
        }
        if(!session) { session=true;++activeEpoch;readyAt=GetTickCount();log("supported_title_entered"); }
        if(!attempted) {
            attempted=true;
            if(!hookWrappers())log("unsupported_signature_or_hook_failed");
        }
        if(attached && !hooksIntact()) {
            InterlockedExchange(&attached,0);resetUsers();log("input_hooks_changed");
        }
        if(attached && GetTickCount()-lastInputLog>=1000) {
            lastInputLog=GetTickCount();
            for(DWORD i=0;i<4;++i) {
                if(startEdges[i]!=loggedStart[i] || autoStarted[i]!=loggedAuto[i]) {
                    loggedStart[i]=startEdges[i];loggedAuto[i]=autoStarted[i];
                    log("start_raw_player",(i<<24)|((DWORD)lastRaw[i]&0xffff));
                    log("start_mapped_player",(i<<24)|((DWORD)lastMapped[i]&0xffff));
                    log("start_mode_player",(i<<24)|modes[i]);
                    log("state_calls_player",(i<<24)|((DWORD)stateCalls[i]&0xffffff));
                }
            }
        }
        if(attached && GetTickCount()-readyAt>=1000 && !uiThread && !noticeAttempted) {
            noticeAttempted=true;dispatchStartupNotice();
        }
        if(attached && GetTickCount()-readyAt>=2000 && !uiThread) {
            for(DWORD i=0;i<4;++i) {
                XINPUT_CAPABILITIES caps={0};XINPUT_STATE raw={0};
                bool ordinary=XInputGetCapabilities(i,XINPUT_FLAG_GAMEPAD,&caps)==0 && caps.SubType==XINPUT_DEVSUBTYPE_GAMEPAD;
                InterlockedExchange(&physicalGamepad[i],ordinary?1:0);
                if(!ordinary || XInputGetState(i,&raw)!=0) {
                    prompted[i]=false;latched[i]=false;InterlockedExchange(&modes[i],0);
                    InterlockedExchange(&configured[i],0);InterlockedExchange(&autoStarted[i],0);continue;
                }
                bool requested=ghl::optionsRequested(raw.Gamepad.wButtons,latched[i]);
                if(ghl::shouldOpenPanel(prompted[i],configured[i]!=0,onboarding,requested)) {
                    if(dispatch(i)) { prompted[i]=true;latched[i]=true;if(requested)log("options_shortcut_y_b",i);break; }
                }
            }
        }
        delay(50);
    }
    // Unloading a resident module during a game is unsupported; remove it then reboot.
    return 0;
}
BOOL APIENTRY DllMain(HANDLE,DWORD reason,LPVOID) {
    if(reason==DLL_PROCESS_ATTACH) {
        for(unsigned i=0;i<4;++i) { InitializeCriticalSection(&locks[i]);ghl::reset(contexts[i]);ghl::reset(menuContexts[i]); }
        HANDLE thread=0;
        DWORD rc=ExCreateThread(&thread,0x10000,0,(PVOID)XapiThreadStartup,worker,0,0x2|0x1);
        if(rc!=0 || !thread)return FALSE;
        SetThreadPriority(thread,THREAD_PRIORITY_LOWEST);ResumeThread(thread);CloseHandle(thread);
    } else if(reason==DLL_PROCESS_DETACH)InterlockedExchange(&stopRequested,1);
    return TRUE;
}
