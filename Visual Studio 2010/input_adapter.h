#pragma once
#include <string.h>

// Native XInput layout, also compiled on the PC by adapter_tests.cpp.
namespace ghl {
enum { Up=1, Down=2, Left=4, Right=8, Start=16, Back=32,
       LS=64, RS=128, LB=256, RB=512, A=4096, B=8192, X=16384, Y=32768 };
enum Mode { Original=0, AutoStrum=1, ManualStrum=2 };
struct Pad {
    unsigned short buttons;
    unsigned char lt,rt;
    short lx,ly,rx,ry;
};
struct State { unsigned int packet; Pad pad; };
inline bool activateFromStart(const State& raw,int mode,bool explicitChoice,bool modal) {
    return mode==Original && !explicitChoice && !modal
        && (raw.pad.buttons&Start)!=0 && (raw.pad.buttons&Back)==0;
}
struct Context {
    unsigned int sequence, changedAt, pulseAt, gapAt;
    unsigned short previousFrets;
    int mode;
    bool armed,pending,pulse,gap,hasOutput,shortcutDrain;
    Pad last;
};
inline unsigned short frets(const Pad& p) {
    return (p.buttons&LB ? 1:0) | (p.buttons&RB ? 2:0) | (p.buttons&X ? 4:0)
         | (p.lt>=64 ? 8:0) | (p.rt>=64 ? 16:0) | (p.buttons&A ? 32:0);
}
inline bool optionsChord(const Pad& p) { return (p.buttons&(Y|B))==(Y|B); }
inline bool optionsRequested(unsigned short buttons,bool& latched) {
    // A partial release must not re-arm the shortcut.
    if(!(buttons&(Y|B)))latched=false;
    return (buttons&(Y|B))==(Y|B) && !latched;
}
inline void reset(Context& c) { memset(&c,0,sizeof(c)); }
inline State output(Context& c, const Pad& p) {
    if(!c.hasOutput || memcmp(&p,&c.last,sizeof(p))) {
        ++c.sequence; c.last=p; c.hasOutput=true;
    }
    State result={c.sequence,p}; return result;
}
inline State translate(Context& c,const State& raw,int mode,unsigned int now,bool suppress=false) {
    if(mode==Original) { reset(c); return raw; }
    if(c.mode!=mode) { reset(c); c.mode=mode; c.sequence=raw.packet; }
    Pad p; memset(&p,0,sizeof(p));
    unsigned short mask=frets(raw.pad);
    if(suppress) {
        c.armed=false; c.previousFrets=0; c.pending=c.pulse=c.gap=false;
        return output(c,p);
    }
    // Consume the whole shortcut and drain either key after partial release.
    if(optionsChord(raw.pad))c.shortcutDrain=true;
    if(c.shortcutDrain) {
        c.pending=c.pulse=c.gap=false;c.previousFrets=0;
        if(raw.pad.buttons&(Y|B))return output(c,p);
        c.shortcutDrain=false;
    }
    // A held while closing the system dialog must not become a note.
    if(!c.armed) {
        if(mask || (raw.pad.buttons & (B|Y|Back|Up|Down))) {
            // Preserve START even during the release handoff. Keep carried-over
            // frets neutral, and avoid carrying a BACK press into START.
            if((raw.pad.buttons&Start) && !(raw.pad.buttons&Back))p.buttons=Start;
            return output(c,p);
        }
        c.armed=true;
    }
    p.buttons=raw.pad.buttons & (Up|Down|Left|Right|Start);
    if(mask&1)p.buttons|=A;
    if(mask&2)p.buttons|=B;
    if(mask&4)p.buttons|=Y;
    if(mask&8)p.buttons|=X;
    if(mask&16)p.buttons|=LB;
    if(mask&32)p.buttons|=RB;
    if(raw.pad.buttons&Y)p.buttons|=Back;
    // GHL uses LY for strumming, RX for tilt, and RY (0..32767) for whammy.
    p.ry=raw.pad.ry == -32768 ? 32767 : (raw.pad.ry<0 ? -raw.pad.ry : raw.pad.ry);
    if(mask!=c.previousFrets) {
        if(mask & ~c.previousFrets) { c.pending=true; c.changedAt=now; }
        else if(c.pending)c.changedAt=now;
        c.previousFrets=mask;
    }
    if(!mask)c.pending=false;
    bool up=(raw.pad.buttons&Up)!=0,down=(raw.pad.buttons&Down)!=0;
    if(up || down) {
        p.ly=up==down ? 0 : up ? 32767 : -32768;
        c.pending=c.pulse=c.gap=false;
    } else if(mode==AutoStrum) {
        if(c.pulse && now-c.pulseAt>=24) {
            c.pulse=false; c.gap=true; c.gapAt=now;
        }
        if(c.gap && now-c.gapAt>=16)c.gap=false;
        if(!c.pulse && !c.gap && c.pending && now-c.changedAt>=12) {
            c.pending=false; c.pulse=true; c.pulseAt=now;
        }
        // Only the axis is synthesized: avoid auto-navigating menus on a fret.
        if(c.pulse)p.ly=-32768;
    } else c.pending=c.pulse=c.gap=false;

    return output(c,p);
}
// The ordinary-pad manager is used only for menu A/B. Its navigation and
// START stay neutral: the guitar manager supplies those once, avoiding duplicates.
inline State translateMenu(Context& c,const State& raw,int mode,bool suppress=false) {
    if(mode==Original) { reset(c);return raw; }
    if(c.mode!=mode) { reset(c);c.mode=mode;c.sequence=raw.packet; }
    Pad p;memset(&p,0,sizeof(p));
    if(suppress) { c.armed=false;return output(c,p); }
    if(optionsChord(raw.pad))c.shortcutDrain=true;
    if(c.shortcutDrain) {
        if(raw.pad.buttons&(Y|B))return output(c,p);
        c.shortcutDrain=false;
    }
    if(!c.armed) {
        if(raw.pad.buttons&(A|B|Y))return output(c,p);
        c.armed=true;
    }
    p.buttons=raw.pad.buttons&(A|B);
    return output(c,p);
}
inline bool relativeBranch(unsigned int source,unsigned int target,unsigned int& instruction) {
    // Both addresses are in the Xbox title address range, avoiding signed overflow.
    int delta=(int)(target-source);
    if((target&3) || (source&3) || delta < -0x2000000 || delta > 0x1fffffc)return false;
    instruction=0x48000000 | ((unsigned int)delta&0x03fffffc);return true;
}
}
