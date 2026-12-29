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
struct menu_s;
extern "C" f32 g_unk00c8c920;
extern i32 menu_flash;

typedef struct menu_s {
    u8 pad00[0xe0];
} MENU;

extern "C" void Text3D(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green, u8 blue);
extern "C" i32 MenuStopDraw;
extern "C" void Text_MakeScore(u32 score, char *text);
#pragma pack(push, 1)
#pragma pack(pop)
extern "C" void MenuDrawBonusWin(MENU *menu);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
typedef void (*EdUiMenuCallback)(struct eduimenu_s *menu, struct eduimenu_s *parent);
typedef void (*EdUiItemCallback)(struct eduimenu_s *menu, struct eduiitem_s *item, u32 value);
typedef i32 (*NURDPGETVARFN)(char *name, f32 *value, i32 *found);

extern "C" void MenuDrawBonusWin(MENU *unused0) {
    if (MenuStopDraw == 0) {
        i32 green;
        i32 red;
        char text[256];
        Text_MakeScore(1000000, text);
        red = 255;
        green = 191;
        if (menu_flash != 0) {
            red = 191;
            green = 143;
        }
        Text3D(text, 0.0f, g_unk00c8c920, 1.0f, 1.0f, 1.0f, 1.0f, 0, red, green, 0);
    }
}

extern "C" i32 MenuStopDraw;
