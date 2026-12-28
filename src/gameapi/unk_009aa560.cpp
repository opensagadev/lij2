// from lb1 gameapi/menu_unk.cpp

#include "../batman/pcsettings_unk.h"
#include "../nu2api/nu3d/pc/pc_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nuapi_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gameapi_types.h"
#include <stdio.h>
#include <string.h>
#include "../nu2api/nu3d/numtl.h"
#include "menu_unk.h"
void MenuEnterSaveConfirm(MENU *menu);

void Unk_009aaa60(void);

void MenuEnterAutoSaveCancel(MENU *menu);

void MenuEnterVideoConfirm(MENU *menu);

// MENUHEADERR/G/B and header_r/g/b are also static in saveload_unk.cpp,
// probably one file in the original: MenuEnterSave needs them static.
extern u8 MENUHEADERR;

extern u8 MENUNORMALB;
extern u8 MENUENTRYR;
extern u8 MENUWARNG;
extern u8 MENUWARNB;
extern u8 MENUFLASH0R;
extern u8 MENUFLASH1G;
extern i32 header_r;
extern u8 MENUHEADERG;
extern u8 MENUHEADERB;
extern i32 header_g;
extern i32 header_b;
extern f32 MenuVideoConfirmDuration;
extern i32 MenuVideoConfirmWait;

// name is a pairing hint (saga-pc-guess): verify
void MenuEnterVideoConfirm(MENU *menu) {
    MenuVideoConfirmDuration = 15.0f;
    MenuVideoConfirmWait = 3;
    menu->selected_row = 1;
}

extern GAMEMENU_s GameMenu[10];
extern i32 g_unk00ed45fc;
extern u8 MENUNORMALR;
extern u8 MENUNORMALG;
extern u8 MENUNORMALB;
extern u8 MENUENTRYR;
extern u8 MENUENTRYG;
extern u8 MENUENTRYB;
extern u8 MENUWARNR;
extern u8 MENUWARNG;
extern u8 MENUWARNB;
extern u8 MENUFLASH0R;
extern u8 MENUFLASH0G;
extern u8 MENUFLASH0B;
extern u8 MENUFLASH1R;
extern u8 MENUFLASH1G;
extern u8 MENUFLASH1B;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
void MenuSetColours(u8 normal_r, u8 normal_g, u8 normal_b, u8 entry_r, u8 entry_g, u8 entry_b, u8 header_r, u8 header_g, u8 header_b,
                    u8 warn_r, u8 warn_g, u8 warn_b, u8 flash0_r, u8 flash0_g, u8 flash0_b, u8 flash1_r, u8 flash1_g, u8 flash1_b) {
    MENUNORMALR = normal_r;
    MENUNORMALG = normal_g;
    MENUNORMALB = normal_b;
    MENUENTRYR = entry_r;
    MENUENTRYG = entry_g;
    MENUENTRYB = entry_b;
    MENUHEADERR = header_r;
    MENUHEADERG = header_g;
    MENUHEADERB = header_b;
    MENUWARNR = warn_r;
    MENUWARNG = warn_g;
    MENUWARNB = warn_b;
    MENUFLASH0R = flash0_r;
    MENUFLASH0G = flash0_g;
    MENUFLASH0B = flash0_b;
    MENUFLASH1R = flash1_r;
    MENUFLASH1G = flash1_g;
    MENUFLASH1B = flash1_b;
}

extern f32 MenuTopY;
extern f32 MENUBOTY;

void _MenuSetTopBottom(f32 top, f32 bottom) {
    MenuTopY = top;
    MENUBOTY = bottom;
}

extern i32 saveload_slotused[6];
extern i32 memcard_slot;
extern i32 MENUSFX_MENUNOENTRY;
extern i32 SAVESLOTS;
extern i32 Menu_InHeaderSave;

extern i32 MENUSFX_MENUMOVE;
extern i32 g_unk00ed460c;
extern i32 MENUSFX_MENUBACK;

void MenuRegisterSoundFX(int a, int b, int c, int d) {
    MENUSFX_MENUMOVE = a;
    g_unk00ed460c = b;
    MENUSFX_MENUBACK = c;
    MENUSFX_MENUNOENTRY = d;
}

extern i32 MenuValidated;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
void MenuRepeat(i32 *held, i32 *repeat, f32 *repeat_time, u8 *repeat_count, f32 interval, f32 elapsed) {
    if (*held != 0) {
        if (*repeat_time > 0.0f) {
            *repeat_time -= elapsed;
            if (*repeat_time <= 0.0f) {
                *repeat = 1;
                *repeat_time = interval;
                ++*repeat_count;
            }
        }
    } else {
        *repeat_time = 0.5f;
        *repeat_count = 0;
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
extern "C" i32 GameMenuIsOpen(void) {
    return GameMenu[g_unk00ed45fc].menu != -1;
}

extern i32 memcard_loadcorrupt;
extern i32 memcard_loadfailed;
extern i32 memcard_loadstarted;
extern i32 memcard_loadneeded;
extern i32 MenuLoadStarted;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
extern "C" void MenuRequestLoad(void) {
    MenuLoadStarted = 1;
    memcard_loadneeded = 1;
    memcard_loadstarted = 0;
    memcard_loadfailed = 0;
    memcard_loadcorrupt = 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
extern "C" void MenuRequestSave(void) {
    memcard_saveneeded = 1;
    memcard_savestarted = 0;
    memcard_savefailed = 0;
}

extern i32 Menu_Overwriteflag;

// from saga-pc gameapi/gamemenuall.cpp
void MenuEnterSaveConfirm(MENU *menu) {
    i32 slot = Menu_InHeaderSave != 0 ? SAVESLOTS : memcard_slot;
    Menu_Overwriteflag = saveload_slotused[slot] != 0;
}

extern i32 memcard_autosavedisabled;
extern i32 memcard_autosaveenabled;
extern i32 MenuASCancelFinished;

void Unk_009aaa60(void) {
    memcard_autosaveenabled = 1;
    memcard_autosavedisabled = 0;
}

// from saga-pc gameapi/gamemenuall.cpp
void MenuEnterAutoSaveCancel(MENU *menu) {
    if (MenuASCancelFinished == 0) {
        memcard_autosaveenabled = 0;
        memcard_autosavedisabled = 0;
        menu->last_row = 0;
    }
}

extern i32 g_unk0109b220;
extern i32 g_unk0109b224;
extern i32 memcard_savestarted;
extern i32 saveload_slotused[6];

i32 Unk_009aaca0(void) {
    return MenuValidated != 0 ? g_unk0109b220 : 0;
}

i32 Unk_009aacb0(void) {
    return MenuValidated != 0 ? g_unk0109b224 : 0;
}

extern i32 g_unk00ed45fc;
extern i32 MENUSFX_MENUMOVE;
extern i32 g_unk00ed460c;
extern i32 MENUSFX_MENUBACK;
extern i32 MENUSFX_MENUNOENTRY;
extern f32 MenuTopY;
extern f32 MENUBOTY;
extern u8 MENUNORMALR;
extern u8 MENUNORMALG;
extern u8 MENUENTRYG;
extern u8 MENUENTRYB;
extern u8 MENUWARNR;
extern u8 MENUFLASH0G;
extern u8 MENUFLASH0B;
extern u8 MENUFLASH1R;
extern u8 MENUFLASH1B;
extern GAMEMENU_s GameMenu[10];
extern f32 MenuVideoConfirmDuration;
extern i32 MenuVideoConfirmWait;
extern i32 MenuLoadStarted;
extern i32 Menu_Overwriteflag;
extern i32 MenuASCancelFinished;
extern i32 MenuValidated;
extern i32 g_unk0109b220;
extern i32 g_unk0109b224;
extern u8 MENUNORMALB;
extern u8 MENUENTRYR;
extern u8 MENUWARNG;
extern u8 MENUWARNB;
extern u8 MENUFLASH0R;
extern u8 MENUFLASH1G;
extern i32 g_unk00ed45fc;
extern i32 MENUSFX_MENUMOVE;
extern i32 g_unk00ed460c;
extern i32 MENUSFX_MENUBACK;
extern i32 MENUSFX_MENUNOENTRY;
extern f32 MenuTopY;
extern f32 MENUBOTY;
extern u8 MENUNORMALR;
extern u8 MENUNORMALG;
extern u8 MENUENTRYG;
extern u8 MENUENTRYB;
extern u8 MENUWARNR;
extern u8 MENUFLASH0G;
extern u8 MENUFLASH0B;
extern u8 MENUFLASH1R;
extern u8 MENUFLASH1B;
extern GAMEMENU_s GameMenu[10];
extern f32 MenuVideoConfirmDuration;
extern i32 MenuVideoConfirmWait;
extern i32 MenuLoadStarted;
extern i32 Menu_Overwriteflag;
extern i32 MenuASCancelFinished;
extern i32 MenuValidated;
extern i32 g_unk0109b220;
extern i32 g_unk0109b224;
extern u8 MENUNORMALB;
extern u8 MENUENTRYR;
extern u8 MENUWARNG;
extern u8 MENUWARNB;
extern u8 MENUFLASH0R;
extern u8 MENUFLASH1G;
