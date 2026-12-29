// from lij1 legogame/unk_004b1dc0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>

static f32 FUN_00571190(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

float NuFmod(float a, float b);
extern f32 g_unk010585ac;
extern u8 g_unk00e0882e;
extern u8 g_unk00f106bd;
extern u8 lij1_var_0091600c;
extern u8 lij1_var_0091600d;
extern u8 g_unk00f106be;
extern u8 lij1_var_0091600f;
extern u8 g_unk00e08830;
extern u8 g_unk00e08833;
extern i32 MenuA;
extern u32 PauseMenus_Align;
extern "C" f32 PauseMenus_X;
extern "C" f32 MenuTextScale;
extern f32 MENUDY;

extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha);

struct Unk004b1f10Obj {
    u8 pad00[0x98];
    f32 y; // 0x98
};

void FUN_00571290(char *text, Unk004b1f10Obj *obj, f32 y_offset, i32 big) {
    f32 t;
    i32 red;
    i32 green;
    i32 blue;
    i32 base;
    i32 alpha;
    f32 k;
    if (text != 0) {
        t = FUN_00571190((u16)(NuFmod(g_unk010585ac, 0.5f) * 2.0 * 65536.0)) * 0.5 + 0.5;
        red = (i32)(t * (lij1_var_0091600d - g_unk00e0882e) + g_unk00e0882e);
        green = (i32)(t * (g_unk00f106be - g_unk00f106bd) + g_unk00f106bd);
        blue = (i32)(t * (g_unk00e08833 - g_unk00e08830) + g_unk00e08830);
        base = (i32)(t * (lij1_var_0091600f - lij1_var_0091600c) + lij1_var_0091600c);
        alpha = (i32)(base * (MenuA * 0.0078125));
        k = (big != 0) ? 2.0f : 1.0f;
        SmartTextEx(text, PauseMenus_X, MENUDY * (big != 0 ? 2.0f : 1.0f) + obj->y + MENUDY * y_offset, 1.0f, MenuTextScale, MenuTextScale,
                    MenuTextScale, PauseMenus_Align, red, green, blue, 1.7f, 1, 0, 0, alpha);
    }
}
