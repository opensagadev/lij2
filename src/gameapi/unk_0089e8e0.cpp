// from lij1 gameapi/arcade_unk.cpp

#include "../nu2api/nucore/common.h"
#include <stddef.h>
#include <xmmintrin.h>
float NuFmod(float a, float b);
struct nuvec_s;

static f32 FUN_0089df20(i32 angle) {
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

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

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
extern TIMER_s GameTimer;
extern i32 Arcade;
extern f32 Arcade_NeedTwoPlayers_Scale;
extern TIMER GameTimer;
i32 Players_BothActive();
extern "C" char **TTab;
extern i16 *lij1_var_00ad1d54;

extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha);

void Arcade_DrawPanel(i32 paused) {
    if (Arcade != 0 && paused == 0 && Players_BothActive() == 0 && lij1_var_00ad1d54 != 0) {
        f32 pulse = FUN_0089df20((i32)(NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f) * 2.0f * 65536.0)) * (f64)0.2f + (f64)0.8f;
        SmartTextEx(TTab[*lij1_var_00ad1d54], 0.0f, -0.55f, 1.0f, Arcade_NeedTwoPlayers_Scale * (f64)0.6f,
                    Arcade_NeedTwoPlayers_Scale * (f64)0.6f, Arcade_NeedTwoPlayers_Scale * (f64)0.6f, 0, 255, 0, 0,
                    Arcade_NeedTwoPlayers_Scale * (f64)1.7f, 1, 0, 0, (i32)(pulse * 128.0));
    }
}
