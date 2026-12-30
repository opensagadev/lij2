// from lb1 gameapi/gamemessages_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdio.h>
#include <string.h>
float NuFmod(float a, float b);

static f32 NuFabs(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
}

static f32 FUN_008dd070(i32 angle) {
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

static f32 NuCosApprox(i32 angle) {
    return FUN_008dd070(angle + 0x4000);
}

struct nuvec_s;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

typedef struct nuvec_s NUVEC;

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

extern TIMER_s GameTimer;
static f32 NuFabs(f32 f);
static f32 FUN_008dd070(i32 angle);
static f32 NuCosApprox(i32 angle);

void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);

struct FancyView_005d4480 {
    u8 pad00[0x100];
    u8 f5; // 0x100
    u8 f6; // 0x101
    u8 f7; // 0x102
    u8 pad103[0x8];
    u8 f100; // 0x10b
    u8 f4;   // 0x10c
    u8 pad10d[0x3];
};

extern char *lb1_var_00a95800;
extern const f64 g_unk00851460;

struct Unk005d4220Opts {
    u8 pad00[0xc];
    u8 fc; // 0xc
};

struct OPTIONSSAVE_s;
extern "C" OPTIONSSAVE_s *Game_OptionsSave;
extern char *lb1_var_00a957fc;

void FUN_008dec70(FancyView_005d4480 *v, nuvec_s *pos, f32 scale) {
    f32 size = (Unk005d4220Opts *)Game_OptionsSave != 0 && ((Unk005d4220Opts *)Game_OptionsSave)->fc != 0 ? 0.85f : 1.0f;
    f32 width = size * 0.25;
    i32 alpha =
        (i32)((FUN_008dd070((i32)(u16)(i32)(NuFmod(GameTimer.time_elapsed_mod_seconds, 0.25f) * 4.0 * 65536.0)) * (f64)0.2f + (f64)0.8f) *
              (i32)v->f7);
    f64 rise = scale * (f64)0.3f;
    Text3DEx(lb1_var_00a95800, pos->x, pos->y + rise, pos->z, scale, scale, scale, v->f100, v->f4, v->f5, v->f6, alpha);
    Text3DEx(lb1_var_00a957fc, pos->x, pos->y - rise, pos->z, scale, scale, scale, v->f100, v->f4, v->f5, v->f6, alpha);
    Text3DEx(">", pos->x - scale * width, pos->y, pos->z, scale, scale, scale, v->f100, v->f4, v->f5, v->f6, alpha);
    Text3DEx("<", pos->x + scale * width, pos->y, pos->z, scale, scale, scale, v->f100, v->f4, v->f5, v->f6, alpha);
}

void FUN_008deed0(FancyView_005d4480 *v, nuvec_s *pos, f32 scale) {
    if (0) {
        // Something in this object calls these and the call is optimised out: the
        // original has a copy of each. Which function it is isn't known.
        NuFabs(0);
        NuCosApprox(0);
    }
    i32 alpha =
        (i32)((FUN_008dd070((i32)(u16)(i32)(NuFmod(GameTimer.time_elapsed_mod_seconds, 0.25f) * 4.0 * 65536.0)) * (f64)0.2f + (f64)0.8f) *
              (i32)v->f7);
    u8 g = v->f5;
    u8 r = v->f4;
    u8 b = v->f6;
    u8 al = v->f100;
    Text3DEx(lb1_var_00a95800, pos->x, pos->y + scale * g_unk00851460, pos->z, scale, scale, scale, al, r, g, b, alpha);
}
