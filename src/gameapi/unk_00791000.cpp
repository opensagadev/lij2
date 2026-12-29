// from lij1 legoapi/text.cpp

#include "../nu2api/nucore/common.h"
#include <new>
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

typedef struct menu_s {
    u8 pad00[0xa];
    i16 selected_row; // 0xa
    u8 pad0c[0x8];
    i16 menu; // 0x14
    u8 pad16[0x1e];
    i32 selected_item; // 0x34
    u8 pad38[0x58];
    f32 item_scale; // 0x90
    f32 draw_x;     // 0x94
    f32 draw_y;     // 0x98
    u8 pad9c[0x8];
    f32 centre_offset; // 0xa4
    u8 pada8[0x38];
} MENU;

extern f32 MenuTextScale;
extern f32 MENUDY;
extern i32 MenuA;
extern "C" f32 dme_sy;
extern f32 menu_pulsate;
extern u8 MENUENTRYR;
extern u8 MENUENTRYG;
extern u8 MENUENTRYB;
extern u8 MENUFLASH0R;
extern u8 MENUFLASH0G;
extern u8 MENUFLASH0B;
extern u8 MENUFLASH1R;
extern u8 MENUFLASH1G;
extern u8 MENUFLASH1B;
extern "C" f32 dme_sx;
extern "C" i32 dme_rgb;
extern "C" i32 dme_align;
extern "C" u8 dme_r;
extern "C" u8 dme_g;
extern "C" u8 dme_b;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
struct menu_s;
extern i32 menu_flash;
extern "C" char **TTab;
extern "C" void SmartTextEx(char *, f32, f32, f32, f32, f32, f32, u32, u8, u8, u8, f32, i32, void *, i32, i32);
extern "C" i32 MenuStopDraw;
extern "C" void GameDrawMenuEntry(MENU *menu, char *text);
extern char **TTab;
extern i32 Text_MaxStrings_Overall;
extern u32 *Text_StringBits;
void FUN_00790c80(char *input, char *output);
extern f32 MenuTextScale;
extern f32 MENUDY;

extern "C" void MenuDrawViewTextStrings(MENU *menu) {
    char text[2048];
    i32 i;
    menu->item_scale = 2.0f;
    menu->centre_offset = MENUDY * 2.0f;
    menu->draw_x = -0.75f;
    menu->draw_y = (f32)-menu->selected_row * menu->centre_offset;
    for (i = 0; i < Text_MaxStrings_Overall; ++i) {
        f32 y;
        i32 red;
        i32 green;
        i32 blue;
        dme_sx = 0.6f;
        dme_sy = menu->item_scale;
        dme_align = 0;
        GameDrawMenuEntry(menu, " ");
        y = menu->draw_y - menu->centre_offset;
        if (MenuStopDraw != 0) {
            continue;
        }
        if (!(y >= -1.25f && y < 1.25f)) {
            continue;
        }
        if ((Text_StringBits[i / 32] & (1U << (i & 31))) != 0) {
            if (i == menu->selected_item) {
                if (menu_flash != 0) {
                    red = MENUFLASH0R;
                    green = MENUFLASH0G;
                    blue = MENUFLASH0B;
                } else {
                    red = MENUFLASH1R;
                    green = MENUFLASH1G;
                    blue = MENUFLASH1B;
                }
                if (menu_pulsate > 0.0f) {
                    red = (i32)(MENUFLASH0R * (f64)menu_pulsate + MENUFLASH1R * (1.0 - menu_pulsate));
                    green = (i32)(MENUFLASH0G * (f64)menu_pulsate + MENUFLASH1G * (1.0 - menu_pulsate));
                    blue = (i32)(MENUFLASH0B * (f64)menu_pulsate + MENUFLASH1B * (1.0 - menu_pulsate));
                }
            } else {
                red = MENUENTRYR;
                green = MENUENTRYG;
                blue = MENUENTRYB;
            }
        } else {
            if (i == menu->selected_item) {
                if (menu_flash != 0) {
                    red = green = blue = 255;
                } else {
                    red = 255;
                    green = 191;
                    blue = 0;
                }
            } else {
                red = 255;
                green = blue = 0;
            }
        }
        dme_r = (u8)red;
        dme_g = (u8)green;
        dme_b = (u8)blue;
        dme_rgb = 1;
        sprintf(text, "%i", i);
        SmartTextEx(text, -0.76f, y, 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 8, red, green, blue, 0.09000003f, 1, NULL, 0,
                    MenuA);
        if (TTab[i] != NULL) {
            dme_rgb = 1;
            FUN_00790c80(TTab[i], text);
            SmartTextEx(text, -0.74f, y, 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 2, red, green, blue, 1.59f, 2, NULL, 0, MenuA);
        }
    }
}
