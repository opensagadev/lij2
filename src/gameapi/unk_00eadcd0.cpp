#include "../nu2api/nucore/common.h"
#include <stddef.h>

struct nufpar_s;

void PCOptionsReadFileVersion(struct nufpar_s *);
void PCOptionsReadScreenWidth(struct nufpar_s *);
void PCOptionsReadScreenHeight(struct nufpar_s *);
void PCOptionsReadWindowWidth(struct nufpar_s *);
void PCOptionsReadWindowHeight(struct nufpar_s *);
void PCOptionsReadWindowLeft(struct nufpar_s *);
void PCOptionsReadWindowTop(struct nufpar_s *);
void PCOptionsReadScreenRefreshRate(struct nufpar_s *);
void FUN_006887e0(nufpar_s *parser);
void PCOptionsReadFSAA(struct nufpar_s *);
void PCOptionsReadWidescreen(struct nufpar_s *);
void FUN_00688860(nufpar_s *parser);
void FUN_00688880(nufpar_s *parser);
void FUN_006888a0(nufpar_s *parser);
void FUN_006888c0(nufpar_s *parser);
void FUN_006888e0(nufpar_s *parser);
void PCOptionsReadSFXVolume(struct nufpar_s *);
void PCOptionsReadMusicVolume(struct nufpar_s *);
void PCOptionsReadMasterVolume(struct nufpar_s *);
void FUN_00688960(nufpar_s *parser);
void PCOptionsReadMouseSensitivity(struct nufpar_s *);
void PCOptionsReadInvertY(struct nufpar_s *);
void PCOptionsReadVibration(struct nufpar_s *);
void PCOptionsReadBloomEnabled(struct nufpar_s *);
void FUN_00688a00(nufpar_s *parser);
void FUN_00688a20(nufpar_s *parser);
void PCOptionsReadDesiredShadowMethod(struct nufpar_s *);
void PCOptionsReadShadowsEnabled(struct nufpar_s *);
void FUN_00688a80(nufpar_s *parser);
void PCOptionsReadSpeedBlurEnabled(struct nufpar_s *);
void FUN_00688ac0(nufpar_s *parser);
void FUN_00688af0(nufpar_s *parser);
void FUN_00688b10(nufpar_s *parser);
void FUN_00688b30(nufpar_s *parser);
void FUN_00688b70(nufpar_s *parser);
void FUN_00688b50(nufpar_s *parser);
void FUN_00688b90(nufpar_s *parser);
void PCOptionsReadUseHires(struct nufpar_s *);
void PCOptionsReadUseHiresPending(struct nufpar_s *);
void PCOptionsReadForceShaderModel(struct nufpar_s *);
void FUN_00688c10(nufpar_s *parser);

char *g_unk00eadcd0[56] = {
    "Hat Up",
    "Hat Right",
    "Hat Down",
    "Hat Left",
    "Button",
    "Low",
    "High",
    "Analogue %d (%s)",
    "X Axis",
    "Y Axis",
    "Z Axis",
    "X Rotation",
    "Y Rotation",
    "Z Rotation",
    "Left Stick Left",
    "Left Stick Right",
    "Left Stick Up",
    "Left Stick Down",
    "Right Stick Left",
    "Right Stick Right",
    "Right Stick Up",
    "Right Stick Down",
    "Button Y",
    "Button B",
    "Button A",
    "Button X",
    "Left Shoulder",
    "Right Shoulder",
    "Left Trigger",
    "Right Trigger",
    "Left Thumb Stick",
    "Right Thumb Stick",
    "Start",
    "Back",
    "Mouse X",
    "Mouse Y",
    "Mouse Z",
    "Mouse Left",
    "Mouse Up",
    "Mouse Wheel Down",
    "Mouse Right",
    "Mouse Down",
    "Mouse Wheel Up",
    "Mouse Left Button",
    "Mouse Right Button",
    "Mouse Middle Button",
    "Mouse Button %d",
    "No Input",
    "Controller Not Supported",
    "Not Enough Buttons",
    "You must configure these items",
    "You must configure all items",
    "POV Up",
    "POV Right",
    "POV Down",
    "POV Left",
};

char *g_unk00eade90[57] = {
    "Navigatiepad Omhoog",
    "Navigatiepad Rechts",
    "Navigatiepad Omlaag",
    "Navigatiepad Links",
    "Knop",
    "Laag",
    "Hoog",
    "Analoog %d (%s)",
    "X As",
    "Y As",
    "Z As",
    "X Rotatie",
    "Y Rotatie",
    "Z Rotatie",
    "Linker Stick Links",
    "Linker Stick Rechts",
    "Linker Stick Omhoog",
    "Linker Stick Omlaag",
    "Rechter Stick Links",
    "Rechter Stick Rechts",
    "Rechter Stick Omhoog",
    "Rechter Stick Omlaag",
    "Knop Y",
    "Knop B",
    "Knop A",
    "Knop X",
    "Linker Schouder",
    "Rechter Schouder",
    "Linker Trekker",
    "Rechter trekker",
    "Linker joystick",
    "Rechter joystick",
    "Start",
    "Terug",
    "Muis X",
    "Muis Y",
    "Muis Z",
    "Muis Left",
    "Muis omhoog",
    "Muiswiel omlaag",
    "Muis rechts",
    "Muis omlaag",
    "Muiswiel omhoog",
    "Linkermuisknop",
    "Rechtermuisknop",
    "Middelste muisknop",
    "Muisknop N",
    "Geen invoer",
    "Controller niet ondersteund",
    "Niet genoeg knoppen",
    "Je moet deze knoppen configureren",
    "Je moet alle knoppen configureren",
    "Perspectief omhoog",
    "Perspectief naar rechts",
    "Perspectief omlaag",
    "Perspectief naar links",
    "Hatteknapp opp",
};

char *g_unk00eadf78[4] = {
    "Hatteknapp ned",
    "Hatteknapp venstre",
    "Knapp",
    "Lav",
};

char *g_unk00eadf8c[8] = {
    "Analog %d (%s)", "X-akse", "Y-akse", "Z-akse", "X-rotasjon", "Y-rotasjon", "Z-rotasjon", "Venstre styrespak venstre",
};

char *g_unk00eadfc8[5] = {
    "Y-knapp", "B-knapp", "A-knapp", "X-knapp", "Venstre skulderknapp",
};

char *g_unk00eadff0[8] = {
    "Start", "Tilbake", "Mus X", "Mus Y", "Mus Z", "Mus venstre", "Mus opp", "Musehjul ned",
};

char *g_unk00eae06c[7] = {
    "Analog %d (%s)", "X-axel", "Y-axel", "Z-axel", "X-rotation", "Y-rotation", "Z-rotation",
};

char *g_unk00eae0a8[7] = {
    "Knapp Y", "Knapp B", "Knapp A", "Knapp X", "L-knapp", "R-knapp", "LT",
};

char *g_unk00eae0d0[5] = {
    "Start", "Tillbaka", "Mus X", "Mus Y", "Mus Z",
};

char *g_unk00eae144[11] = {
    "Matala",     "Korkea",     "Analoginen %d (%s)", "X-akseli",          "Y-akseli",          "Z-akseli",
    "X-rotaatio", "Y-rotaatio", "Z-rotaatio",         "Vasen sauva vasen", "Vasen sauva oikea",
};

char *g_unk00eae1a0[10] = {
    "Vasen liipaisin", "Oikea sauva",     "Vasen peukalosauva", "Oikea peukalosauva", "Aloita",
    "Takaisin",        "Hiiren X-akseli", "Hiiren Y-akseli",    "Hiiren Z-akseli",    "Hiiri vasemmalle",
};

char *g_unk00eae1dc[4] = {
    "Hiiren vasen painike",
    "Hiiren oikea painike",
    "Hiiren rullapainike",
    "Hiiren painike N",
};

char *g_unk00eae204[7] = {
    "Kuva oikealle", "Kuva alas", "Kuva vasemmalle", "Direc. p/ cima", "Direc. p/ direita", "Direc. p/ baixo", "Direc. p/ esq.",
};

char *g_unk00eae248[8] = {
    "Deixe o direc. p/ esq.", "Deixe o direc. p/ dir.", "Deixe o direc. p/ cima", "Deixe o direc. p/ baixo",
    "Direc. dir. p/ esq",     "Direc. dir. p/ dir.",    "Direc. dir. p/ cima",    "Direc. dir. p/ baixo",
};

char *g_unk00eae278[17] = {
    "Gatilho Inf. Esq.",
    "Gatilho Inf. Dir.",
    "Gatilho Inf. Esq.",
    "Gatilho direito",
    "Direcional esquerdo",
    "Direcional direito",
    "Iniciar",
    "Voltar",
    "X Mouse",
    "Y Mouse",
    "Z Mouse",
    "Mouse para a esquerda",
    "Mouse para cima",
    "Mouse roda para baixo",
    "Mouse para a direita",
    "Mouse para baixo",
    "Mouse roda para cima",
};

char *g_unk00eae2e0[30] = {
    "Ponto de vista para cima",
    "Ponto de vista para a direita",
    "Ponto de vista para baixo",
    "Ponto de vista para a esquerda",
    "BMD Haut",
    "BMD Droite",
    "BMD Bas",
    "BMD Gauche",
    "Touche",
    "Basse",
    "Haute",
    "%d (%s) analogique",
    "Axe X",
    "Axe Y",
    "Axe Z",
    "Rotation X",
    "Rotation Y",
    "Rotation Z",
    "Stick analogique gauche - Gauche",
    "Stick analogique gauche - Droite",
    "Stick analogique gauche - Haut",
    "Stick analogique gauche - Bas",
    "Stick analogique droit - Gauche",
    "Stick analogique droit - Droite",
    "Stick analogique droit - Haut",
    "Stick analogique droit - Bas",
    "Touche Y",
    "Touche B",
    "Touche A",
    "Touche X",
};

char *g_unk00eae368[22] = {
    "Stick analogique gauche",
    "Stick analogique droit",
    "Touche START",
    "Retour",
    "Souris X",
    "Souris Y",
    "Souris Z",
    "Souris vers la gauche",
    "Souris vers le haut",
    "Molette souris vers le bas",
    "Souris vers la droite",
    "Souris vers le bas",
    "Molette souris vers le haut",
    "Bouton souris gauche",
    "Bouton souris droit",
    "Bouton souris milieu",
    "Souris bouton N",
    "Aucune touche saisie",
    "Manette non pris en charge",
    "Pas assez de boutons",
    "Vous devez configurer ces touches",
    "Vous devez configurer toutes les touches",
};

char *g_unk00eae3dc[14] = {
    "Tasto direzionale sinistra",
    "Pulsante",
    "Bassa",
    "Alta",
    "Analogue %d (%s)",
    "Asse X",
    "Asse Y",
    "Asse Z",
    "Rotazione X",
    "Rotazione Y",
    "Rotazione Z",
    "Levetta sinistra a sinistra",
    "Levetta sinistra a destra",
    "Levetta sinistra in su",
};

char *g_unk00eae428[17] = {
    "Pulsante Y",
    "Pulsante B",
    "Pulsante A",
    "Pulsante X",
    "Pulsante dorsale sinistro",
    "Pulsante dorsale destro",
    "Grilletto sinistro",
    "Grilletto destro",
    "Pulsante levetta sinistro",
    "Pulsante levetta destro",
    "Start",
    "Indietro",
    "Mouse X",
    "Mouse Y",
    "Mouse Z",
    "Mouse a sinistra",
    "Mouse su",
};

char *g_unk00eae478[12] = {
    "Rotella del mouse su",
    "Tasto sinistro del mouse",
    "Tasto destro del mouse",
    "Tasto centrale del mouse",
    "Tasto N del mouse",
    "Nessun Input",
    "Controller non supportato",
    "Non ci sono abbastanza tasti",
    "Devi configurare queste voci",
    "Devi configurare tutte le voci",
    "Pdv su",
    "Pdv destra",
};

char *g_unk00eae4ac[34] = {
    "Pdv sinistra",
    "Steuerkreuz oben",
    "Steuerkreuz rechts",
    "Steuerkreuz unten",
    "Steuerkreuz links",
    "Taste",
    "Niedrig",
    "Hoch",
    "Analog %d (%s)",
    "X-Achse",
    "Y-Achse",
    "Z-Achse",
    "X-Rotation",
    "Y-Rotation",
    "Z-Rotation",
    "Linker Stick links",
    "Linker Stick rechts",
    "Linker Stick oben",
    "Linker Stick unten",
    "Rechter Stick links",
    "Rechter Stick rechts",
    "Rechter Stick oben",
    "Rechter Stick unten",
    "Y-Taste",
    "B-Taste",
    "A-Taste",
    "X-Taste",
    "Linke Schultertaste",
    "Rechte Schultertaste",
    "Linker Schalter",
    "Rechter Schalter",
    "Linker Stick",
    "Rechter Stick",
    "Start",
};

char *g_unk00eae538[13] = {
    "Maus X",     "Maus Y",       "Maus Z",          "Maus Links",       "Maus Oben",          "Mausrad Unten", "Maus Rechts",
    "Maus Unten", "Mausrad Oben", "Linke Maustaste", "Rechte Maustaste", "Mittlere Maustaste", "Maustaste N",
};

char *g_unk00eae57c[5] = {
    "You must configure all items", "Ansicht Oben", "Ansicht Rechts", "Ansicht Unten", "Ansicht Links",
};

char *g_unk00eae5c8[8] = {
    "Stick izquierdo a la izquierda", "Stick izquierdo a la derecha", "Stick izquierdo arriba", "Stick izquierdo abajo",
    "Stick derecho a la izquierda",   "Stick derecho a la derecha",   "Stick derecho arriba",   "Stick derecho abajo",
};

char *g_unk00eae5f8[6] = {
    "Gatillo superior izquierdo", "Gatillo superior derecho", "Gatillo inferior izquierdo",
    "Gatillo inferior derecho",   "Stick izquierdo",          "Stick derecho",
};

char *g_unk00eae650[9] = {
    "Mando no compatible",
    "No hay botones suficientes",
    "Tienes que configurar estos elementos",
    "Tienes que configurar todos los elementos",
    "Vista arriba",
    "Vista derecha",
    "Vista abajo",
    "Vista izquierda",
    "Hat-switch Op",
};

char *g_unk00eae678[4] = {
    "Hat-switch ned",
    "Hat-switch venstre",
    "knap",
    "Lav",
};

char *g_unk00eae68c[4] = {
    "Analog %d (%s)",
    "X-aksen",
    "Y-aksen",
    "Z-aksen",
};

char *g_unk00eae6c8[5] = {
    "Knap Y", "Knap B", "Knap A", "Knap X", "Venstre skulderknap",
};

char *g_unk00eae6fc[5] = {
    "Mus Y", "Mus Z", "Mus venstre", "Mus op", "Mushjul ned",
};

char *g_unk00eae734[4] = {
    "Ikke nok knapper",
    "Du skal konfigurere disse genstande",
    "Du skal konfigurere alle genstande",
    "POV op",
};

char *g_unk00eae75c[5] = {
    "Kapturek w lewo", "Przycisk", "Niska", "Wysoka", "Analogowy (%s) %d",
};

char *g_unk00eae7a8[8] = {
    "Przycisk Y", "Przycisk B", "Przycisk A", "Przycisk X", "Lewy przycisk przedni", "Prawy przycisk przedni", "Lewy spust", "Prawy spust",
};

char *g_unk00eae7d8[4] = {
    "Myszka X",
    "Myszka Y",
    "Myszka Z",
    "Myszka w lewo",
};

char *g_unk00eae82c[8] = {
    "Widok w lewo", "Fel", "Jobbra", "Balra", "Le", "gomb", "Alacsony", "Magas",
};

char *g_unk00eae888[12] = {
    "Y gomb",     "B gomb",      "A gomb",      "X gomb",       "Bal kar", "Jobb kar",
    "Bal ravasz", "Jobb ravasz", "Bal ujjgomb", "Jobb ujjgomb", "Start",   "Vissza",
};

char *g_unk00eae900[4] = {
    "POV fel",
    "POV jobbra",
    "POV le",
    "POV balra",
};

char *g_unk00eaea0c[7] = {
    "Analog %d (%s)", "Osa X", "Osa Y", "Osa Z", "Rotace X", "Rotace Y", "Rotace Z",
};

char *g_unk00eaebf4[7] = {
    "Ctrl G", "Ctrl Sin.", "Strg L.", "Ctrl Izq.", "V. Ctrl", "B. Ctrl", "L.Ctrl",
};

char *g_unk00eaec54[8] = {
    "Maj D", "Shift Des.", "Umsch. R.", "Mayus Der.", "H. Shift", "J. Shift", "P.Shift", "P. Shift",
};

char *g_unk00eaecb4[7] = {
    "Alt G", "Alt Sin.", "Alt L.", "Alt Izq.", "V. Alt", "B. Alt", "L.Alt",
};

char *g_unk00eaece4[5] = {
    "Espace", "Spazio", "Leertaste", "Espacio", "Mellemrumstast",
};

char *g_unk00eaf044[8] = {
    "Ctrl D", "Ctrl Des.", "Strg R.", "Ctrl Der.", "H. Ctrl", "J. Ctrl", "P.Ctrl", "P.Ctrl",
};

char *g_unk00eaf0a8[4] = {
    "RSIST",
    "S-Abf",
    "PETSIS",
    "Print Screen",
};

char *g_unk00eaf0d4[8] = {
    "Alt D", "Alt Des.", "lt R.", "Alt Der.", "H. Alt", "J. Alt", "P.Alt", "P.Alt",
};

char *g_unk00eaf1a4[5] = {
    "Page Up", "Pg Up", "Pg Up", "Page Up", "Page Up",
};

char *g_unk00eaf1c4[5] = {
    "Gauche", "Freccia Sin.", "Pfeil L.", "Flecha Izq.", "Pil Venstre",
};

char *g_unk00eaf1f4[4] = {
    "Droite",
    "Freccia Des.",
    "Pfeil R.",
    "Flecha Der.",
};

char *g_unk00eaf224[4] = {
    "Fin",
    "Fine",
    "Ende",
    "Fin",
};

char *g_unk00eaf294[5] = {
    "Page Down", "Pg Down", "Pg Down", "Page Down", "Page Down",
};

char *g_unk00eaf2b4[4] = {
    "Inser",
    "Inserisci",
    "Einfg",
    "Insert",
};

char *g_unk00eaf2e4[4] = {
    "Suppr",
    "Canc.",
    "Entf",
    "Supr",
};

char *g_unk00eaf314[7] = {
    "Windows G", "Win Sin.", "Win-Taste L.", "Win Izq.", "V. Windowsknap", "B. Win", "L.Win",
};

char *g_unk00eaf344[8] = {
    "Windows D", "Win Des.", "Win-Taste R.", "Win Der.", "H. Windowsknap", "J. Win", "P.Win", "P.Win",
};

char *g_unk00eaf3c8[4] = {
    "Minus",
    "Equals",
    "Backspace",
    "Tab",
};

char *g_unk00eaf434[4] = {
    "Semicolon",
    "Apostrophe",
    "Grave",
    "L. Shift",
};

char *g_unk00eaf464[33] = {
    "Comma",  "Stop",   "For. Slash", "R. Shift", "Num. *", "L. Alt", "Space",  "Caps Lock", "F1",          "F2",     "F3",
    "F4",     "F5",     "F6",         "F7",       "F8",     "F9",     "F10",    "Num Lock",  "Scroll Lock", "Num. 7", "Num. 8",
    "Num. 9", "Num. -", "Num. 4",     "Num. 5",   "Num. 6", "Num. +", "Num. 1", "Num. 2",    "Num. 3",      "Num. 0", "Num. Point",
};

char *g_unk00eaf5d8[8] = {
    "PREVTRACK", "AT", "COLON", "UNDERLINE", "KANJI", "STOP", "AX", "UNLABELED",
};

char *g_unk00eaf6d4[5] = {
    "End", "Down", "Pg. Down", "Insert", "Delete",
};

char *g_unk00eaf704[5] = {
    "L. Win", "R. Win", "APPS", "POWER", "SLEEP",
};

char *g_unk00eaf72c[9] = {
    "WEBSEARCH", "WEBFAVORITES", "WEBREFRESH", "WEBSTOP", "WEBFORWARD", "WEBBACK", "MYCOMPUTER", "MAIL", "MEDIASELECT",
};

struct Entry00eb09f0 { // size 0x8
    char *name;        // 0x0
    void *fn04;        // 0x4
};

Entry00eb09f0 g_unk00eb09f0[45] = {
    {"FileVersion", (void *)PCOptionsReadFileVersion},
    {"ScreenWidth", (void *)PCOptionsReadScreenWidth},
    {"ScreenHeight", (void *)PCOptionsReadScreenHeight},
    {"WindowWidth", (void *)PCOptionsReadWindowWidth},
    {"WindowHeight", (void *)PCOptionsReadWindowHeight},
    {"WindowLeft", (void *)PCOptionsReadWindowLeft},
    {"WindowTop", (void *)PCOptionsReadWindowTop},
    {"ScreenRefreshRate", (void *)PCOptionsReadScreenRefreshRate},
    {"VerticalSync", (void *)FUN_006887e0},
    {"FSAA", (void *)PCOptionsReadFSAA},
    {"Widescreen", (void *)PCOptionsReadWidescreen},
    {"AspectRatio", (void *)PCOptionsReadWidescreen},
    {"TextureQuality", (void *)FUN_00688860},
    {"SoftParticles", (void *)FUN_00688880},
    {"ForceMultithreadedD3D", (void *)FUN_006888a0},
    {"IgnoreVendorPresets", (void *)FUN_006888c0},
    {"Brightness", (void *)FUN_006888e0},
    {"SFXVolume", (void *)PCOptionsReadSFXVolume},
    {"MusicVolume", (void *)PCOptionsReadMusicVolume},
    {"MasterVolume", (void *)PCOptionsReadMasterVolume},
    {"MusicEnabled", (void *)FUN_00688960},
    {"MouseSensitivity", (void *)PCOptionsReadMouseSensitivity},
    {"InvertY", (void *)PCOptionsReadInvertY},
    {"Vibration", (void *)PCOptionsReadVibration},
    {"BloomEnabled", (void *)PCOptionsReadBloomEnabled},
    {"ExposureControlEnabled", (void *)FUN_00688a00},
    {"DoFEnabled", (void *)FUN_00688a20},
    {"DesiredShadowMethod", (void *)PCOptionsReadDesiredShadowMethod},
    {"ShadowsEnabled", (void *)PCOptionsReadShadowsEnabled},
    {"DesiredDynamicLightQuality", (void *)FUN_00688a80},
    {"SpeedBlurEnabled", (void *)PCOptionsReadSpeedBlurEnabled},
    {"MotionBlurEnabled", (void *)FUN_00688ac0},
    {"ProcessColourEnabled", (void *)FUN_00688af0},
    {"EdgeAAEnabled", (void *)FUN_00688b10},
    {"SSAOEnabled", (void *)FUN_00688b30},
    {"LensFilterEnabled", (void *)FUN_00688b70},
    {"RingEffectEnabled", (void *)FUN_00688b50},
    {"AllowVendorExtensions", (void *)FUN_00688b90},
    {"UseHires", (void *)PCOptionsReadUseHires},
    {"UseHiresPending", (void *)PCOptionsReadUseHiresPending},
    {"ForceShaderModel", (void *)PCOptionsReadForceShaderModel},
    {"BloomMethod", (void *)FUN_00688c10},
    {"ShadowMethod", (void *)FUN_00688c10},
    {"SpeedBlurSupported", (void *)FUN_00688c10},
    {NULL, NULL},
};

struct Entry00eb0b5c { // size 0x8
    char *name;        // 0x0
    u32 unk04;         // 0x4
};

Entry00eb0b5c g_unk00eb0b5c[41] = {
    {"Quit", 1},
    {"Quit to Windows", 2},
    {"Quit to Demos Menu", 3},
    {"Return to game", 4},
    {"Low", 5},
    {"Medium", 6},
    {"High", 7},
    {"Resume", 8},
    {"Accept", 10},
    {"Back", 9},
    {"Decline", 11},
    {"Yes", 12},
    {"No", 13},
    {"OK", 14},
    {"Cancel", 15},
    {"On", 16},
    {"Off", 17},
    {"Reset To Defaults", 18},
    {"Video Settings", 19},
    {"Screen Resolution", 20},
    {"Refresh Rate", 21},
    {"Vertical Sync", 22},
    {"Aspect Ratio", 23},
    {"Enhanced Graphics", 24},
    {"From Screen-Res", 25},
    {"Use current settings", 26},
    {"Texture Quality", 27},
    {"Revert", 28},
    {"You must restart the game for these changes to take effect!", 29},
    {"Effects Settings", 30},
    {"FSAA", 31},
    {"Externally Set", 32},
    {"Shadows", 33},
    {"Bloom", 34},
    {"Depth of Field", 35},
    {"Speed Blur", 36},
    {"Dynamic Light Quality", 37},
    {"Edge AA", 38},
    {"Ambient Occlusion", 39},
    {"Show Game Controls", 40},
    {NULL, 0},
};

struct Entry00eb0ca4 { // size 0x8
    char *name;        // 0x0
    u32 unk04;         // 0x4
};

Entry00eb0ca4 g_unk00eb0ca4[41] = {
    {"Quit", 1},
    {"Quit to Windows", 2},
    {"Quit to Demos Menu", 3},
    {"Return to game", 4},
    {"Low", 5},
    {"Medium", 6},
    {"High", 7},
    {"Resume", 8},
    {"Accept", 9},
    {"Decline", 10},
    {"Back", 11},
    {"Yes", 12},
    {"No", 13},
    {"OK", 14},
    {"Cancel", 15},
    {"On", 16},
    {"Off", 17},
    {"Reset To Defaults", 18},
    {"Video Settings", 19},
    {"Screen Resolution", 20},
    {"Refresh Rate", 21},
    {"Vertical Sync", 22},
    {"Aspect Ratio", 23},
    {"Enhanced Graphics", 24},
    {"From Screen-Res", 25},
    {"Use current settings", 26},
    {"Texture Quality", 27},
    {"Revert", 28},
    {"You must restart the game for these changes to take effect!", 29},
    {"Effects Settings", 30},
    {"FSAA", 31},
    {"Externally Set", 32},
    {"Shadows", 33},
    {"Bloom", 34},
    {"Depth of Field", 35},
    {"Speed Blur", 36},
    {"Dynamic Light Quality", 37},
    {"Edge AA", 38},
    {"Ambient Occlusion", 39},
    {"Show Game Controls", 40},
    {NULL, 0},
};

struct Entry00eb0e24 { // size 0x8
    char *name;        // 0x0
    u32 unk04;         // 0x4
};

Entry00eb0e24 g_unk00eb0e24[10] = {
    {"Reprendre", 8}, {"Accepter", 9}, {"Refuser", 10}, {"Retour", 11}, {"Oui", 12},
    {"Non", 13},      {"OK", 14},      {"Annuler", 15}, {"Avec", 16},   {"Sans", 17},
};

struct Entry00eb0f54 { // size 0x8
    char *name;        // 0x0
    u32 unk04;         // 0x4
};

Entry00eb0f54 g_unk00eb0f54[6] = {
    {"Gering", 5}, {"Mittel", 6}, {"Hoch", 7}, {"Fortsetzen", 8}, {"Annehmen", 9}, {"Ablehnen", 10},
};

struct Entry00eb0f8c { // size 0x8
    char *name;        // 0x0
    u32 unk04;         // 0x4
};

Entry00eb0f8c g_unk00eb0f8c[6] = {
    {"Ja", 12}, {"Nein", 13}, {"OK", 14}, {"Abbrechen", 15}, {"Ein", 16}, {"Aus", 17},
};

struct Entry00eb101c { // size 0x8
    char *name;        // 0x0
    u32 unk04;         // 0x4
};

Entry00eb101c g_unk00eb101c[5] = {
    {"Effekteinstellungen", 30}, {"FSAA", 31}, {"Extern konfiguriert", 32}, {"Schatten", 33}, {"Bloomeffekt", 34},
};

struct Entry00eb1064 { // size 0x18
    char *name;        // 0x0
    u32 unk04;         // 0x4
    char *text08;      // 0x8
    u32 unk0c;         // 0xc
    char *text10;      // 0x10
    u32 unk14;         // 0x14
};

Entry00eb1064 g_unk00eb1064[4] = {
    {"Umgebungsverdeckung", 39, "Show Game Controls", 40, NULL, 0},
    {"Esci", 1, "Torna a Windows", 2, "Esci al Menu Demo", 3},
    {"Torna al gioco", 4, "Bassa", 5, "Media", 6},
    {"Alta", 7, "Riprendi", 8, "Accetta", 9},
};

struct Entry00eb10dc { // size 0x8
    char *name;        // 0x0
    u32 unk04;         // 0x4
};

Entry00eb10dc g_unk00eb10dc[14] = {
    {"No", 13},
    {"OK", 14},
    {"Annulla", 15},
    {"On", 16},
    {"Off", 17},
    {"Impostazioni predefinite", 18},
    {"Video", 19},
    {"Risoluzione schermo", 20},
    {"Frequenza di aggiornamento", 21},
    {"Sincronizzazione verticale", 22},
    {"Rapporto", 23},
    {"Grafica migliorata", 24},
    {"Da risoluzione", 25},
    {"Usa impostazioni attuali", 26},
};

struct Entry00eb1164 { // size 0x8
    char *name;        // 0x0
    u32 unk04;         // 0x4
};

Entry00eb1164 g_unk00eb1164[4] = {
    {"Effetti", 30},
    {"FSAA", 31},
    {"Impostato esternamente", 32},
    {"Ombre", 33},
};

struct Entry00eb11a4 { // size 0x10
    char *name;        // 0x0
    u32 unk04;         // 0x4
    char *text08;      // 0x8
    u32 unk0c;         // 0xc
};

Entry00eb11a4 g_unk00eb11a4[7] = {
    {"Edge AA", 38, "Ambient Occlusion", 39},
    {"Show Game Controls", 40, NULL, 0},
    {"Salir", 1, "Salir a Windows", 2},
    {"Salir al menu del demo", 3, "Volver al juego", 4},
    {"Baja", 5, "Media", 6},
    {"Alta", 7, "Reanudar", 8},
    {"Aceptar", 9, "Rechazar", 10},
};

struct Entry00eb1284 { // size 0x8
    char *name;        // 0x0
    u32 unk04;         // 0x4
};

Entry00eb1284 g_unk00eb1284[4] = {
    {"R. pantalla", 25},
    {"Usar ajustes de actuales", 26},
    {"Calidad de textura", 27},
    {"Revertir", 28},
};

struct Entry00eb12ac { // size 0x8
    char *name;        // 0x0
    u32 unk04;         // 0x4
};

Entry00eb12ac g_unk00eb12ac[6] = {
    {"Ajustes de efectos", 30}, {"AAPC", 31}, {"Ajustado externamente", 32}, {"Sombras", 33}, {"Bloom", 34}, {"Profundidad de campo", 35},
};

struct Entry00eb135c { // size 0x8
    char *name;        // 0x0
    u32 unk04;         // 0x4
};

Entry00eb135c g_unk00eb135c[9] = {
    {"Tilbage", 11}, {"Ja", 12},       {"Nej", 13},
    {"OK", 14},      {"Annuller", 15}, {"Til", 16},
    {"Fra", 17},     {"Nulstil", 18},  {"Grafikindstillinger", 19},
};

struct Entry00eb1404 { // size 0x8
    char *name;        // 0x0
    u32 unk04;         // 0x4
};

Entry00eb1404 g_unk00eb1404[4] = {
    {"Ekstern", 32},
    {"Skygger", 33},
    {"Bloom", 34},
    {"Synsdybde", 35},
};

struct Entry00eb142c { // size 0x8
    char *name;        // 0x0
    u32 unk04;         // 0x4
};

Entry00eb142c g_unk00eb142c[5] = {
    {"Dynamisk lys-kvalitet", 37}, {"Kant-AA", 38}, {"Ambient Occlusion", 39}, {"Show Game Controls", 40}, {NULL, 0},
};

struct Entry00eb14a4 { // size 0x8
    char *name;        // 0x0
    u32 unk04;         // 0x4
};

Entry00eb14a4 g_unk00eb14a4[5] = {
    {"Wstecz", 11}, {"Tak", 12}, {"Nie", 13}, {"OK", 14}, {"Anuluj", 15},
};

struct Entry00eb15ec { // size 0x8
    char *name;        // 0x0
    u32 unk04;         // 0x4
};

Entry00eb15ec g_unk00eb15ec[4] = {
    {"Vissza", 11},
    {"Igen", 12},
    {"Nem", 13},
    {"Rendben", 14},
};

struct Entry00eb173c { // size 0x8
    char *name;        // 0x0
    u32 unk04;         // 0x4
};

Entry00eb173c g_unk00eb173c[6] = {
    {"Ano", 12}, {"Ne", 13}, {"OK", 14}, {"Storno", 15}, {"Zap", 16}, {"Vyp", 17},
};

struct Entry00eb2c08 { // size 0x10
    char *name;        // 0x0
    u32 unk04;         // 0x4
    i32 unk08;         // 0x8
    u32 unk0c;         // 0xc
};

Entry00eb2c08 g_unk00eb2c08[41] = {
    {"viewProj", 7, -1, 20},
    {"SEMANTIC_MTXVIEWPROJECTION", 1, 0, 2},
    {"fog_params", 5, -1, 68},
    {"SEMANTIC_FOG_PARAMS", 1, 4, 1},
    {"vs_view", 7, -1, 19},
    {"SEMANTIC_MTXVIEW", 1, 5, 1},
    {"vs_viewInverseTranspose", 21, -1, 89},
    {"SEMANTIC_VIEWINVERSETRANSPOSE", 1, 5, 1},
    {"worldCamPos", 5, -1, 90},
    {"SEMANTIC_WORLDCAMPOS", 1, 9, 0},
    {"vs_projection_params", 5, -1, 69},
    {"SEMANTIC_PROJECTION_PARAMS", 1, 10, 1},
    {"vs_inverse_projection_xy", 5, -1, 143},
    {"SEMANTIC_INVERSE_PROJECTION_XY", 1, 54, 1},
    {"vs_frustum_params", 5, -1, 70},
    {"SEMANTIC_FRUSTUM_PARAMS", 1, 11, 1},
    {"ps2ShineMtx", 7, -1, 72},
    {"SEMANTIC_MTXSHINEPS2", 1, 13, 1},
    {"vs_screenSize", 5, -1, 63},
    {"SEMANTIC_SCREENSIZE", 1, 17, 1},
    {"uvOffset01", 5, -1, 65},
    {"SEMANTIC_UVOFFSET01", 1, 18, 0},
    {"vs_layer0_diffuse", 5, -1, 147},
    {"SEMANTIC_DIFFUSECOLOR0_VS", 0, 19, 0},
    {"bitangentFlip", 1, -1, 10},
    {"SEMANTIC_BINORMALFLIP", 0, 20, 0},
    {"dappleLimit", 1, -1, 81},
    {"SEMANTIC_DAPPLELIMIT", 0, 21, 0},
    {"vtf_kOffset", 1, -1, 109},
    {"SEMANTIC_KVTFOFFSET", 0, 22, 0},
    {"vtf_kHeight", 1, -1, 15},
    {"SEMANTIC_KVTFHEIGHT", 0, 23, 0},
    {"vs_incandescentGlow", 5, -1, 145},
    {"SEMANTIC_INCANDESCENTGLOW_VS", 1, 24, 0},
    {"vs_ambientColor", 5, -1, 146},
    {"SEMANTIC_AMBIENTCOLOR_VS", 1, 25, 0},
    {"uvOffset23", 5, -1, 66},
    {"SEMANTIC_UVOFFSET23", 0, 26, 0},
    {"fxAttributes", 5, -1, 79},
    {"SEMANTIC_FXATTRIBUTES", 0, 27, 0},
    {"wind_params", 5, -1, 87},
};

struct Entry00eb2ec8 { // size 0x10
    char *name;        // 0x0
    u32 unk04;         // 0x4
    i32 unk08;         // 0x8
    u32 unk0c;         // 0xc
};

Entry00eb2ec8 g_unk00eb2ec8[5] = {
    {"vs_lightParams", 5, 7, 3},           {"SEMANTIC_LIGHTPARAMS_VS", 1, 28, 2}, {"vs_lightColors", 5, 4, 34},
    {"SEMANTIC_LIGHTCOLORS_VS", 1, 28, 2}, {"vs_sceneAmbientColor", 5, -1, 144},
};

struct Entry00eb3568 { // size 0x10
    char *name;        // 0x0
    u32 unk04;         // 0x4
    i32 unk08;         // 0x8
    u32 unk0c;         // 0xc
};

Entry00eb3568 g_unk00eb3568[13] = {
    {"fs_projection_params", 5, -1, 69},
    {"SEMANTIC_PROJECTION_PARAMS", 1, 35620, 1},
    {"fs_inverse_projection_xy", 5, -1, 143},
    {"SEMANTIC_INVERSE_PROJECTION_XY", 1, 71, 1},
    {"fs_frustum_params", 5, -1, 70},
    {"SEMANTIC_FRUSTUM_PARAMS", 1, 37, 1},
    {"fs_viewportScaleBias", 5, -1, 121},
    {"SEMANTIC_VIEWPORT_SCALEBIAS", 1, 70, 0},
    {"envRotation", 6, -1, 107},
    {"SEMANTIC_MTXENVROTATION", 0, 35878, 0},
    {"layer0_diffuse", 5, -1, 52},
    {"SEMANTIC_DIFFUSECOLOR0", 0, -1, 0},
    {"incandescentGlow", 5, -1, 2},
};

struct Entry00eb3648 { // size 0x10
    char *name;        // 0x0
    u32 unk04;         // 0x4
    i32 unk08;         // 0x8
    u32 unk0c;         // 0xc
};

Entry00eb3648 g_unk00eb3648[82] = {
    {"layer1_diffuse", 5, -1, 53},
    {"SEMANTIC_DIFFUSECOLOR1", 0, -1, 0},
    {"specular_params", 5, -1, 13},
    {"SEMANTIC_SPECULAR_PARAMS", 0, -1, 0},
    {"fresnel_params", 5, -1, 120},
    {"SEMANTIC_FRESNEL_PARAMS", 0, -1, 0},
    {"surface_params", 5, -1, 11},
    {"SEMANTIC_SURFACE_PARAMS", 0, -1, 0},
    {"ambientColor", 5, -1, 0},
    {"SEMANTIC_AMBIENTCOLOR", 1, 15, 0},
    {"envmap_params", 5, -1, 14},
    {"SEMANTIC_ENVMAP_PARAMS", 0, -1, 0},
    {"surface_params2", 5, -1, 12},
    {"SEMANTIC_SURFACE_PARAMS2", 0, -1, 0},
    {"specular_specular", 4, -1, 58},
    {"SEMANTIC_SPECULARCOLOR", 0, -1, 0},
    {"layer2_diffuse", 5, -1, 54},
    {"SEMANTIC_DIFFUSECOLOR2", 0, -1, 0},
    {"layer3_diffuse", 5, -1, 55},
    {"SEMANTIC_DIFFUSECOLOR3", 0, -1, 0},
    {"diffenv_params", 5, -1, 91},
    {"SEMANTIC_DIFFENV_PARAMS", 0, -1, 0},
    {"refraction_color", 5, -1, 60},
    {"SEMANTIC_REFRACTCOLOR", 0, -1, 0},
    {"refraction_kIndex", 1, -1, 61},
    {"SEMANTIC_KREFRACTIVEINDEX", 0, -1, 0},
    {"lego_params", 5, -1, 71},
    {"SEMANTIC_LEGO_PARAMS", 0, -1, 0},
    {"specular2_specular", 4, -1, 59},
    {"SEMANTIC_SPECULARCOLOR2", 0, -1, 0},
    {"vtf_kNormal", 1, -1, 16},
    {"SEMANTIC_KVTFNORMAL", 0, -1, 0},
    {"carpaint_params", 5, -1, 83},
    {"SEMANTIC_CARPAINT_PARAMS", 0, -1, 0},
    {"brdf_params", 5, -1, 17},
    {"SEMANTIC_BRDF_PARAMS", 0, -1, 0},
    {"carpaint_tints", 5, 4, 84},
    {"SEMANTIC_CARPAINT_TINTS", 0, -1, 0},
    {"fractal_params", 5, -1, 92},
    {"SEMANTIC_FRACTAL_PARAMS", 0, -1, 0},
    {"layer_kOpacities", 5, -1, 56},
    {"SEMANTIC_KOPACITIES", 0, -1, 0},
    {"perm_sampler", 18, -1, 93},
    {"SEMANTIC_TEXTUREPERM", 0, -1, 0},
    {"permgrad_sampler", 18, -1, 94},
    {"SEMANTIC_TEXTUREPERMGRAD", 0, -1, 0},
    {"texAnimMap_sampler", 18, -1, 97},
    {"SEMANTIC_TEXTUREANIMMAP", 0, -1, 0},
    {"texAnimCurves_sampler", 18, -1, 98},
    {"SEMANTIC_TEXTUREANIMCURVES", 0, -1, 0},
    {"layer0_sampler", 18, -1, 37},
    {"SEMANTIC_TEXTUREDIFFUSEA", 0, -1, 0},
    {"layer1_sampler", 18, -1, 38},
    {"SEMANTIC_TEXTUREDIFFUSEB", 0, -1, 0},
    {"layer2_sampler", 18, -1, 39},
    {"SEMANTIC_TEXTUREDIFFUSEC", 0, -1, 0},
    {"layer3_sampler", 18, -1, 40},
    {"SEMANTIC_TEXTUREDIFFUSED", 0, -1, 0},
    {"specular_sampler", 18, -1, 41},
    {"SEMANTIC_TEXTURESPECULAR", 0, -1, 0},
    {"specular2_sampler", 18, -1, 42},
    {"SEMANTIC_TEXTURESPECULAR2", 0, -1, 0},
    {"surface_sampler", 18, -1, 43},
    {"SEMANTIC_TEXTUREBUMP", 0, -1, 0},
    {"surface2_sampler", 18, -1, 44},
    {"SEMANTIC_TEXTUREBUMP2", 0, -1, 0},
    {"detailSurface_sampler", 18, -1, 45},
    {"SEMANTIC_TEXTUREDETAILBUMP", 0, -1, 0},
    {"ps2_shinemap_sampler", 18, -1, 49},
    {"SEMANTIC_TEXTUREPS2SHINE", 0, -1, 0},
    {"vtfNormal_sampler", 18, -1, 50},
    {"SEMANTIC_TEXTUREVTFNORMAL", 0, -1, 0},
    {"backBuffer_sampler", 18, -1, 62},
    {"SEMANTIC_BACKBUFFER", 0, -1, 0},
    {"diffenvmap_samplerCube", 20, -1, 82},
    {"SEMANTIC_TEXTUREDIFFENVCUBE", 0, -1, 0},
    {"envmap_samplerCube", 20, -1, 47},
    {"SEMANTIC_TEXTUREENVCUBE", 0, -1, 0},
    {"stencil_sampler", 18, -1, 140},
    {"SEMANTIC_TEXTURESTENCIL", 0, -1, 0},
    {"colour_sampler", 18, -1, 141},
    {"SEMANTIC_TEXTURECOLOUR", 0, -1, 0},
};

char *g_unk00eb5680[14] = {
    "NOTSET",     "PADDIGITAL",    "PADANALOGUEPOS", "PADANALOGUENEG",  "MOUSEDIGITAL",    "MOUSEMOVEPOS", "MOUSEMOVENEG",
    "KEYDIGITAL", "KEYDIGITALPOS", "KEYDIGITALNEG",  "KEYANALOGUEPAIR", "PADANALOGUEPAIR", "FORCEDMOUSEX", "FORCEDMOUSEY",
};
