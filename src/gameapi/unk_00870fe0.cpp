// from lij1 legogame/unk_004dca30.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>

static f32 FUN_00870be0(i32 angle) {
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

extern f32 g_unk00ecb4ec;
extern f32 g_unk00ecb4f0;
extern f32 g_unk0105d2c0[];

f32 FUN_00870fe0(i32 index) {
    if (index == -1) {
        return g_unk00ecb4ec;
    }
    if (index != 0 && index != 1) {
        return g_unk00ecb4ec;
    }
    return g_unk00ecb4ec +
           (g_unk00ecb4f0 - g_unk00ecb4ec) * (1.0f - (FUN_00870be0(0x4000 - (i32)(g_unk0105d2c0[index] * -32768.0)) + 1.0f) * 0.5);
}
