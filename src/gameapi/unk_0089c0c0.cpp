// from lb1 batman/hub_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct nuhspecial_s {
    u8 pad00[0xc];
};

struct nuvec_s;
typedef struct nuvec_s NUVEC;
extern struct TIMER_s g_unk00a95ff0;

struct TIMER_s {
    // size 0x10
    union {
        struct {
            f32 time_elapsed;             // 0x00
            f32 last_time_elapsed;        // 0x04
            f32 time_elapsed_mod_seconds; // 0x08
        };

        nuvec_s elapsed_components; // 0x00
    };

    u8 pad0c[0x4];
};

typedef struct TIMER_s TIMER;
i32 NuStrCpy(char *dst, const char *src);
float NuFmod(float a, float b);

static f32 FUN_0089be30(i32 angle) {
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

struct LEVEL_OBJECT_RUNTIME_s {
    u8 pad00[0x10];
};

struct WORLDINFO_s {
    u8 pad00[0x2b04];
    LEVEL_OBJECT_RUNTIME_s *lev_objs; // 0x2b04
    u8 pad2b08[0x28c0];
};

extern WORLDINFO_s *WORLD;
extern const f32 g_unk008513fc;
extern f32 g_unk00ecbfa4;
static f32 FUN_0089be30(i32 angle);
struct nuhspecial_s;

void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);

extern f32 g_unk00ecfafc;
extern f32 g_unk00ecfb00;
extern f32 g_unk00ecfb04;
extern TIMER g_unk00a95ff0;

i32 DrawPanel3DObjectNoAlpha(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y, f32 scale_z, u16 rotate_x, u16 rotate_y, u16 rotate_z,
                             nuhspecial_s *special, i32 rotate_order);

extern f32 PANEL_REDBRICKSCALE;

void Hub_DrawImportantBrick(i32 object, f32 x, f32 y, f32 alpha, i32 count, i32 total) {
    char text[32];
    u16 rotation = (u16)(i32)((f64)NuFmod(g_unk00a95ff0.time_elapsed, g_unk008513fc) * 0.25 * 65536.0);
    f32 scale = FUN_0089be30((i32)(alpha * 16384.0)) * PANEL_REDBRICKSCALE;
    if (object != -1) {
        DrawPanel3DObjectNoAlpha(x, g_unk00ecfafc + y - g_unk00ecfb04, 1.0f, scale, scale, scale,
                                 (u16)(-910 - (i32)(FUN_0089be30(rotation * 2) * -1820.0)), rotation, 0,
                                 (nuhspecial_s *)((char *)WORLD->lev_objs + object * 8), 2);
    }
    if (count > -1 && total > -1) {
        if (total == 1) {
            NuStrCpy(text, count == total ? "$" : "X");
        } else {
            sprintf(text, "%i/%i", count, total);
        }
        Text3DEx(text, x, y, 1.0f, g_unk00ecfb00 * g_unk00ecbfa4, g_unk00ecfb00, g_unk00ecfb00, 0, 0xff, 0, 0x7f, (u8)(i32)(alpha * 128.0));
    }
}

struct WORLDINFO_s;

void Hub_DrawImportantBrick(i32 id, f32 x, f32 y, f32 alpha, i32 count, i32 total);
