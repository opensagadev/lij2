// from lb1 gameapi/unk_006334f0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

static f32 FUN_008bb920(i32 angle) {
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

struct nuhspecial_s {
    u8 pad00[0xc];
};

struct WORLDINFO_s {
    u8 pad00[0x53c8];
};

void NuPause(int);
typedef WORLDINFO_s *(*NuPause_fn)(void);

extern f32 g_unk00acd9c4[2];
static f32 FUN_008bb920(i32 angle);
struct WORLDINFO_s;
struct nuhspecial_s;
extern f32 HudCoinAdjustY;
extern f32 CoinTotalTargetOffsetY;
extern f32 g_unk00ecdaec;
extern f32 g_unk00ecdaf0;
extern i32 g_unk00ecdaf8[1];
extern i32 g_unk00ecdafc;

extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);

struct Unk00635e30Obj {
    u8 pad00[0x2c];
    u8 active; // 0x2c
    u8 pad2d[0x3];
};

extern "C" void Text_MakeScore(u32 score, char *text);

i32 DrawPanel3DObject(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y, f32 scale_z, u16 rotate_x, u16 rotate_y, u16 rotate_z,
                      nuhspecial_s *special, i32 rotate_order, f32 alpha);

extern f32 text3d_width;
extern i32 g_unk00ec83ac;

void CoinTotal_Draw(i32 total, f32 y, f32 scale, i32 remember_positions, f32 icon_phase, i32 red, i32 green, i32 blue) {
    char text[32];
    f32 size;
    f32 x;
    WORLDINFO_s *world = ((NuPause_fn)NuPause)();
    Text_MakeScore((u32)total, text);
    size = CoinTotalTargetOffsetY * scale;
    SmartTextEx(text, 0.0f, y + HudCoinAdjustY, 1.0f, size, size, size, 0, red, green, blue, (u8)(i32)((f64)icon_phase * 128.0));
    i32 angle = (i32)((f64)icon_phase * 16384.0);
    size = g_unk00ecdaec * scale * FUN_008bb920(angle);
    if ((*(Unk00635e30Obj **)((char *)world + 0x34c))[g_unk00ecdaf8[0]].active != 0) {
        x = (f32)(-((f64)text3d_width * 0.5) - (f64)(g_unk00ecdaf0 * scale));
        if (remember_positions != 0) {
            g_unk00acd9c4[0] = x;
        }
        DrawPanel3DObject(x, y, 1.0f, size, size, size, 0, 0, 0,
                          (nuhspecial_s *)(&(*(Unk00635e30Obj **)((char *)world + 0x34c))[g_unk00ecdaf8[0]]), 0, 1.0f);
    }
    i32 object = g_unk00ecdafc;
    if ((*(Unk00635e30Obj **)((char *)world + 0x34c))[object].active != 0) {
        x = (f32)((f64)(g_unk00ecdaf0 * scale) + (f64)text3d_width * 0.5);
        if (remember_positions != 0) {
            g_unk00acd9c4[1] = x;
        } else {
            object = g_unk00ec83ac;
        }
        DrawPanel3DObject(x, y, 1.0f, size, size, size, 0, 0, 0, (nuhspecial_s *)(&(*(Unk00635e30Obj **)((char *)world + 0x34c))[object]),
                          0, 1.0f);
    }
}
