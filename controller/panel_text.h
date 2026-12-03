#pragma once
// R6: all text of the main controller panel lives here, so the tests can prove
// that "Change language" is always the last native button in all 3 languages.
namespace ghl {
enum MainButton { ButtonStrum=0, ButtonOriginal=1, ButtonLanguage=2, MainButtonCount=3 };
inline const wchar_t* mainTitle() { return L"GHLController R6 - IDIOMA"; }
inline const wchar_t* languageTitle() { return L"GHLController R6 - Language / Idioma"; }
inline const wchar_t** languageNames() {
    static const wchar_t* names[3]={L"English",L"Portugu\u00eas (Brasil)",L"Espa\u00f1ol"};
    return names;
}
// XShowMessageBoxUI accepts at most 3 buttons. Auto/Manual share button 0
// (the strum choice opens right after it), so the language picker is always
// directly reachable from this panel without an intermediate "More" menu.
inline const wchar_t** mainLabels(unsigned lang) {
    static const wchar_t* labels[3][3]={
        {L"Auto / Manual",L"Original guitar",L"Change language"},
        {L"Auto / Manual",L"Guitarra original",L"Alterar idioma"},
        {L"Auto / Manual",L"Guitarra original",L"Cambiar idioma"}};
    return labels[lang<3?lang:0];
}
inline const wchar_t* mainBody(unsigned lang) {
    static const wchar_t* bodies[3]={
        L"@heltonleiras | Free plugin\n"
        L"BLACK: LB / RB / X | WHITE: LT / RT / A\n"
        L"D-pad up/down: strum and menu navigation\n"
        L"LB: select | B: back | START: pause\n"
        L"Y: Hero Power | Right stick: Whammy\n"
        L"Y+B: panel | Change language: last button",
        L"@heltonleiras | Plugin gratuito\n"
        L"PRETAS: LB / RB / X | BRANCAS: LT / RT / A\n"
        L"Direcional cima/baixo: palhetada e menu\n"
        L"LB: selecionar | B: voltar | START: pausa\n"
        L"Y: Hero Power | Anal\u00f3gico direito: Whammy\n"
        L"Y+B: painel | Alterar idioma: \u00faltimo bot\u00e3o",
        L"@heltonleiras | Plugin gratuito\n"
        L"NEGRAS: LB / RB / X | BLANCAS: LT / RT / A\n"
        L"Cruceta arriba/abajo: rasgueo y men\u00fa\n"
        L"LB: elegir | B: volver | START: pausa\n"
        L"Y: Hero Power | Stick derecho: Whammy\n"
        L"Y+B: panel | Cambiar idioma: \u00faltimo bot\u00f3n"};
    return bodies[lang<3?lang:0];
}
// Panel-state files written ONLY by older R5 builds (language / onboarding
// cache). R6 never reads or writes them and deletes exactly these names.
// XEX files, backups and log.txt in Hdd:\Plugin are never touched.
inline unsigned legacyCacheCount() { return 6; }
inline const char* legacyCacheFile(unsigned index) {
    static const char* files[6]={
        "GHLModHdd:\\GuitarHeroLive\\panel-v1.cfg",
        "GHLModHdd:\\GuitarHeroLive\\panel-v1.tmp",
        "GHLModHdd:\\Plugin\\GHLController\\panel-v1.cfg",
        "GHLModHdd:\\Plugin\\GHLController\\panel-v1.tmp",
        "GHLModHdd:\\Plugin\\panel-v1.cfg",
        "GHLModHdd:\\Plugin\\panel-v1.tmp"};
    return index<6?files[index]:0;
}
}
