#pragma once
// All text of the controller panel lives here so the tests can check it.
namespace ghl {
// Two separate native buttons: the player chooses the mode directly.
enum MainButton { ButtonAuto=0, ButtonManual=1, MainButtonCount=2 };
inline const wchar_t* mainTitle() { return L"GHLController R5"; }
inline const wchar_t* languageTitle() { return L"GHLController - Language / Idioma"; }
inline const wchar_t** languageNames() {
    static const wchar_t* names[3]={L"English",L"Portugu\u00eas (Brasil)",L"Espa\u00f1ol"};
    return names;
}
inline const wchar_t** mainLabels(unsigned lang) {
    static const wchar_t* labels[3][2]={
        {L"Controller + Auto Strum",L"Controller + Manual Strum"},
        {L"Controle + Auto Strum",L"Controle + palhetada manual"},
        {L"Mando + Auto Strum",L"Mando + rasgueo manual"}};
    return labels[lang<3?lang:0];
}
// One short line per function; blank lines separate notes / controls / modes.
inline const wchar_t* mainBody(unsigned lang) {
    static const wchar_t* bodies[3]={
        L"Developed by @heltonleiras\n"
        L"BLACK (top): [LB]  [RB]  [X]\n"
        L"WHITE (bottom): [LT]  [RT]  [A]\n"
        L"\n"
        L"Manual strum / open notes: D-pad up/down\n"
        L"Hero Power: [Y]  |  Whammy: right stick\n"
        L"Menus: D-pad up/down, [LB] select, [B] back\n"
        L"Pause: [START]  |  Open panel: [Y] + [B]\n"
        L"\n"
        L"Auto: press a fret to play.\n"
        L"Manual: hold frets and strum with D-pad.",
        L"Desenvolvido por @heltonleiras\n"
        L"PRETAS (cima): [LB]  [RB]  [X]\n"
        L"BRANCAS (baixo): [LT]  [RT]  [A]\n"
        L"\n"
        L"Palhetada manual / notas abertas: direcional cima/baixo\n"
        L"Hero Power: [Y]  |  Whammy: anal\u00f3gico direito\n"
        L"Menus: direcional cima/baixo, [LB] seleciona, [B] volta\n"
        L"Pausa: [START]  |  Abrir painel: [Y] + [B]\n"
        L"\n"
        L"Auto: pressione uma nota para tocar.\n"
        L"Manual: segure as notas e use o direcional.",
        L"Desarrollado por @heltonleiras\n"
        L"NEGRAS (arriba): [LB]  [RB]  [X]\n"
        L"BLANCAS (abajo): [LT]  [RT]  [A]\n"
        L"\n"
        L"Rasgueo manual / notas abiertas: cruceta arriba/abajo\n"
        L"Hero Power: [Y]  |  Whammy: stick derecho\n"
        L"Men\u00fas: cruceta arriba/abajo, [LB] elige, [B] vuelve\n"
        L"Pausa: [START]  |  Abrir panel: [Y] + [B]\n"
        L"\n"
        L"Auto: pulsa una nota para tocar.\n"
        L"Manual: mant\u00e9n las notas y usa la cruceta."};
    return bodies[lang<3?lang:0];
}
// Panel-state files written ONLY by older R5 builds (language / onboarding
// cache). The plugin never reads or writes them and deletes exactly these
// names. XEX files, backups and log.txt in Hdd:\Plugin are never touched.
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
