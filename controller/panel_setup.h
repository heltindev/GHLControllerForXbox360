#pragma once
namespace ghl {
enum Onboarding { SetupRequired=0, EnglishPending, PortuguesePending, EnglishComplete, PortugueseComplete };
inline Onboarding decodeOnboarding(int value) {
    switch(value) {
    case 'e': return EnglishPending;
    case 'p': return PortuguesePending;
    case 'E': return EnglishComplete;
    case 'P': return PortugueseComplete;
    default: return SetupRequired;
    }
}
inline char encodeOnboarding(Onboarding value) {
    switch(value) {
    case EnglishPending: return 'e';
    case PortuguesePending: return 'p';
    case EnglishComplete: return 'E';
    case PortugueseComplete: return 'P';
    default: return '?';
    }
}
inline bool isPortuguese(Onboarding value) {
    return value==PortuguesePending || value==PortugueseComplete;
}
inline bool setupComplete(Onboarding value) {
    return value==EnglishComplete || value==PortugueseComplete;
}
// START can activate the adapter before the first dialog. It must not skip setup.
inline bool shouldOpenPanel(bool prompted,bool configured,Onboarding value,bool shortcut) {
    return shortcut || (!prompted && (!configured || !setupComplete(value)));
}
}
