// from lij1 legogame/menu.cpp

#include "../nu2api/nucore/common.h"
#include <stddef.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
#include <string.h>
#include <stdio.h>
struct eduiitem_s;
struct eduimenu_s;
struct gameobject_s;
extern "C" void ResumeGame(i32 play_sound);
struct menu_s;
extern "C" char **TTab;
extern "C" f32 PauseMenus_X;
struct FRAME_PAD;

typedef struct menu_s {
    u8 pad00[0x14];
    i16 menu; // 0x14
    u8 pad16[0x82];
    f32 draw_y; // 0x98
    u8 pad9c[0x44];
} MENU;

extern f32 MenuTextScale;
extern f32 MENUDY;
extern i32 MenuA;
void BackupMenu(void);
extern "C" void GameDrawMenuEntry(MENU *menu, char *text);
extern "C" void SmartTextEx(char *, f32, f32, f32, f32, f32, f32, u32, u8, u8, u8, f32, i32, void *, i32, i32);
extern "C" i32 MenuStopDraw;
extern "C" i8 DropInConfigurationPlayer;
extern "C" i8 DropInPendingPlayer;
extern "C" void MenuUpdateControlSetup(MENU *);
extern "C" void MenuDrawPauseRestart(MENU *);
i32 PcControlUpdate(struct FRAME_PAD *, struct FRAME_PAD *, f32);

typedef struct gameobject_s {
    u8 pad00[0x15b0];
} GAMEOBJECT;

extern "C" GAMEOBJECT *player;

typedef struct FRAME_PAD {
    u8 pad00[0xa4];
} FRAME_PAD;

typedef void (*EdUiMenuCallback)(struct eduimenu_s *menu, struct eduimenu_s *parent);
typedef void (*EdUiItemCallback)(struct eduimenu_s *menu, struct eduiitem_s *item, u32 value);
typedef i32 (*NURDPGETVARFN)(char *name, f32 *value, i32 *found);
extern "C" void NuPadMapPlayerToPort(i32 player, i32 port);
extern f32 FRAMETIME;
extern "C" struct FRAME_PAD **Game_NuPad;

void MenuUpdateControlSetup(MENU *) {
    i32 result = PcControlUpdate(Game_NuPad[0], Game_NuPad[1], FRAMETIME);
    if (DropInConfigurationPlayer >= 0) {
        if (result == 3) {
            DropInPendingPlayer = DropInConfigurationPlayer;
            DropInConfigurationPlayer = -1;
            ResumeGame(0);
        } else if (result == 2) {
            NuPadMapPlayerToPort(DropInConfigurationPlayer, -1);
            DropInConfigurationPlayer = -1;
            ResumeGame(0);
        }
    } else if (!result) {
        BackupMenu();
    }
}

extern i16 lij1_var_009c5258;
extern i16 lij1_var_009c5248;
extern i32 MenuA;
extern u8 g_unk00f106bc;
extern u8 g_unk00e0882d;
extern u8 g_unk00e0882c;
extern u32 g_unk0105d46c;
extern f32 MenuTextScale;
extern f32 MENUDY;
extern f32 PauseMenus_X;
extern i16 lij1_var_009c5224;
extern "C" i32 MenuStopDraw;

extern "C" struct FRAME_PAD **Game_NuPad;
struct menu_sLb1;

typedef struct menu_sLb1 {
    u8 pad00[0x14];
    i16 menu; // 0x14
    u8 pad16[0x1e];
    i32 selected_item; // 0x34
    u8 pad38[0x2c];
    i32 confirm_pressed; // 0x64
    u8 pad68[0x78];
} MENULb1;

extern u8 g_unk00f106bf;
void BackupMenu(void);
extern f32 FRAMETIME;
extern i32 UsePlayerList;
void FUN_0047f270(i32);
void FUN_0080ec50();
i32 PcControlUpdate(struct FRAME_PAD *, struct FRAME_PAD *, f32);

void FUN_0056fd70(MENULb1 *) {
    if (!PcControlUpdate(Game_NuPad[0], Game_NuPad[1], FRAMETIME)) {
        BackupMenu();
        if (g_unk00f106bf) {
            g_unk00f106bf = 0;
        } else {
            FUN_0047f270(0);
            FUN_0080ec50();
            UsePlayerList = 2;
        }
    }
}

i32 PcControlUpdate(struct FRAME_PAD *first, struct FRAME_PAD *second, f32 elapsed);

extern "C" FRAME_PAD **Game_NuPad;

void MenuDrawPauseRestart(MENU *menu) {
    if (MenuStopDraw == 0) {
        SmartTextEx(TTab[lij1_var_009c5224], PauseMenus_X, (f32)(menu->draw_y - MENUDY * 1.5), 1.0f, MenuTextScale, MenuTextScale,
                    MenuTextScale, g_unk0105d46c, g_unk00e0882c, g_unk00e0882d, g_unk00f106bc, 1.7f, 1, 0, 0, MenuA);
    }
    GameDrawMenuEntry(menu, TTab[lij1_var_009c5248]);
    GameDrawMenuEntry(menu, TTab[lij1_var_009c5258]);
}
