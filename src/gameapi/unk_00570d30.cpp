// from lij1 legogame/unk_004b5c40.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>

typedef struct menu_s {
    u8 pad00[0x14];
    i16 menu; // 0x14
    u8 pad16[0xca];
} MENU;

extern "C" f32 g_unk00c8c920;
extern "C" i32 MenuStopDraw;
extern "C" char **TTab;
extern i32 menu_flash;

extern "C" void SmartText(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, i32 align, i32 red, i32 green, i32 blue, f32 max_width,
                          i32 center);

extern i16 lij1_var_009c596c;

void MenuDrawBonusComplete(MENU *menu) {
    i32 red;
    i32 green;
    if (MenuStopDraw != 0) {
        return;
    }
    red = 255;
    green = 191;
    if (menu_flash != 0) {
        red = 191;
        green = 143;
    }
    SmartText(TTab[lij1_var_009c596c], 0.0f, g_unk00c8c920, 1.0f, 1.0f, 1.0f, 1.0f, 0, red, green, 0, 1.7f, 1);
}
