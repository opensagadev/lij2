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
typedef struct STATUSCOLLECT_s STATUSCOLLECT_s;

struct STATUSCOLLECT_s {
    // size 0x4
    u16 completion_points;
    u8 pad02[0x2];
};

typedef struct gamesave_s {
    u8 pad00[0x7d3c];

    union {                         // size 0x4
        STATUSCOLLECT_s completion; /* CustomiserCompletionSave points here */

        struct {                        // size 0x4
            u16 completion_points;      // 0x7d3c
            u8 gold_bricks;             // 0x7d3e
            u8 customizer_weirdo_flags; // 0x7d3f
        };
    }; // 0x7d3c

    u8 pad7d40[0x230];
} GAMESAVE;

extern "C" GAMESAVE Game;
struct STATUSCOLLECT_s;
extern "C" i32 menu_flash;
extern "C" char **TTab;
extern i32 COMPLETIONPOINTS;
extern f32 MenuTextScale;
extern f32 MENUDY;
extern i32 MenuA;
extern "C" i32 saveload_slotused[];
extern i32 saveload_freespace;
extern i32 SAVESIZE_ADDITIONAL;
extern "C" i32 saveload_slotused[6];
extern "C" i32 saveload_slotcode[6];
i32 GetMenuID(void);

void Text3DEx(char *, float, float, float, float, float, float, unsigned int, unsigned int, unsigned int, unsigned int, unsigned char);
typedef void (*Text3DEx_fn)(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, u8 alpha);

extern "C" void SmartTextEx(char *, f32, f32, f32, f32, f32, f32, u32, u8, u8, u8, f32, i32, void *, i32, i32);
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct GAMEPAD {
    u8 pad00[0x8];
    u32 buttons_pressed; // 0x8
    u8 pad0c[0x54];
} GAMEPAD;

extern "C" GAMEPAD GamePadStorage[64];
extern "C" i16 lij1_var_0088081c;
extern "C" i16 lij1_var_00880820;
extern "C" i16 lij1_var_008809ec;
extern "C" i16 lij1_var_00880b0c;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct GAMEPAD;
#pragma pack(push, 1)
#pragma pack(pop)
extern i32 Paused;
i32 NuKeyboard_db(i32);
i32 NuStrCpy(char *dst, const char *src);
extern "C" u32 MenuButtonHistory[15];

extern "C" void MenuUpdateButtonHistory(void) {
    const i32 menu_id = GetMenuID();
    if (Paused != 0 || menu_id != -1) {
        memset(MenuButtonHistory, 0, sizeof(MenuButtonHistory));
    } else {
        /* F5 to F8 pick a command that this build no longer has: only the test for one is left at the end. */
        i32 command = 0;
        if (NuKeyboard_db(0x3f) != 0) {
            command = 1;
        }
        if (NuKeyboard_db(0x40) != 0) {
            command = 2;
        }
        if (NuKeyboard_db(0x41) != 0) {
            command = 3;
        }
        if (NuKeyboard_db(0x42) != 0) {
            command = 4;
        }
        const u32 buttons = GamePadStorage[0].buttons_pressed;
        if (buttons != 0) {
            for (i32 index = 14; index > 0; --index) {
                MenuButtonHistory[index] = MenuButtonHistory[index - 1];
            }
            MenuButtonHistory[0] = buttons;
        }
        if (command == 0) {
            return;
        }
    }
}

void FUN_004b1d00(f32 x, f32 y, i32 highlight, i32 slot) {
    f32 spacing = (f32)(MENUDY * 0.75);
    f32 scale = (f32)(MenuTextScale * 0.75);
    char progress[32];
    char game_name[256];
    u8 red;
    u8 green;
    if (slot == -1) {
        NuStrCpy(game_name, TTab[lij1_var_0088081c]);
    } else {
        sprintf(game_name, "%s %i", TTab[lij1_var_00880820], slot + 1);
    }
    if (highlight != 0 && menu_flash != 0) {
        red = 0;
        green = 0;
    } else {
        red = 0;
        green = 0;
    }
    ((Text3DEx_fn)Text3DEx)(game_name, x, (f32)(y - spacing * 1.5), 1.0f, scale, scale, scale, 0, red, green, 0, (u8)MenuA);
    if (slot == -1 || saveload_slotused[slot] != 0) {
        i32 completion = slot == -1 ? Game.completion_points : saveload_slotcode[slot];
        sprintf(progress, "%.1f%%", (f64)(completion * 100) / COMPLETIONPOINTS);
        scale = (f32)(scale * 1.5);
        ((Text3DEx_fn)Text3DEx)(progress, x, (f32)(y + spacing * 0.5), 1.0f, scale, scale, scale, 0, 0, 191, 0, (u8)MenuA);
    } else if (saveload_freespace >= SAVESIZE_ADDITIONAL) {
        SmartTextEx(TTab[lij1_var_008809ec], x, (f32)(y + spacing * 0.5), 1.0f, scale, scale, scale, 0, 0, 0, 0, 0.45f, 2, NULL, 0, MenuA);
    } else {
        SmartTextEx(TTab[lij1_var_00880b0c], x, (f32)(y + spacing * 0.5), 1.0f, scale, scale, scale, 0, 0, 0, 0, 0.45f, 2, NULL, 0, MenuA);
    }
}

extern i32 MenuA;
extern f32 MenuTextScale;
extern f32 MENUDY;
