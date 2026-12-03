#pragma once
namespace ghl {
enum Language { English=0, Portuguese, Spanish };
enum Onboarding { SetupRequired=0, EnglishPending, PortuguesePending, SpanishPending, EnglishComplete, PortugueseComplete, SpanishComplete };
inline bool setupComplete(Onboarding value) {
    return value>=EnglishComplete && value<=SpanishComplete;
}
inline Language language(Onboarding value) {
    if(value==PortuguesePending || value==PortugueseComplete)return Portuguese;
    if(value==SpanishPending || value==SpanishComplete)return Spanish;
    return English;
}
inline Onboarding selectLanguage(Onboarding previous,unsigned choice) {
    if(choice>Spanish)return previous;
    return (Onboarding)((setupComplete(previous)?EnglishComplete:EnglishPending)+choice);
}
inline Onboarding acknowledge(Onboarding value) {
    if(value==SetupRequired || setupComplete(value))return value;
    return (Onboarding)(EnglishComplete+language(value));
}
inline bool shouldOpenPanel(bool prompted,bool configured,Onboarding value,bool shortcut) {
    return shortcut || (!prompted && (!configured || !setupComplete(value)));
}
}
