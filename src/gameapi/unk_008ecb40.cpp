// from lij1 legogame/unk_004e1d70.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
extern "C" i32 NuSPrintf(char *dest, const char *format, ...);
extern f32 g_unk00ac16a0;
void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);
extern f32 FRAMETIME;
f32 SeekLinearF(f32 current, f32 target, f32 step);
extern f32 g_unk00ec6394;
extern f32 lij1_var_00918b14;
extern f32 lij1_var_00918b18;
extern f32 lij1_var_00918b1c;

void DrawTimer(i32 value, i32 flag, i32 reset) {
    char buf[16];
    if (reset != 0) {
        lij1_var_00918b18 = 1.0f;
        lij1_var_00918b1c = 0.0f;
        return;
    }
    if (flag != 0) {
        lij1_var_00918b18 = 2.0f;
    }
    lij1_var_00918b18 = SeekLinearF(lij1_var_00918b18, 1.0f, FRAMETIME + FRAMETIME);
    if (g_unk00ac16a0 == 0.0f) {
        if (lij1_var_00918b1c < 1.0f) {
            lij1_var_00918b1c = lij1_var_00918b1c + (FRAMETIME + FRAMETIME);
            if (lij1_var_00918b1c > 1.0f) {
                lij1_var_00918b1c = 1.0f;
            }
        }
        NuSPrintf(buf, "%d", value);
        f32 t = lij1_var_00918b14 * lij1_var_00918b18;
        Text3DEx(buf, 0.0f, g_unk00ec6394, 1.0f, t, t, t, 0, 0xff, 0, 0xff, (u8)(i32)(lij1_var_00918b1c * 128.0));
    }
}
