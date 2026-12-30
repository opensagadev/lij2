// from lb1 gameapi/carrying_unk.cpp

#include "../nu2api/nucore/common.h"
#include <stdio.h>
#include <stdlib.h>
#include <xmmintrin.h>
#include <stddef.h>
#include <string.h>

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct nuvec_s;
typedef struct nuvec_s NUVEC;
struct nuspecial_s;

struct nuhspecial_s {
    u8 pad00[0x4];
    struct nuspecial_s *special; // 0x4
    u8 pad08[0x4];
};

struct LEVEL_OBJECT_RUNTIME_s {
    u8 pad00[0x1f84];
    nuhspecial_s special; // 0x1f84
    u8 pad1f90[0x2];
    u8 active; // 0x1f92
    u8 pad1f93;
};

struct WORLDINFO_s {
    u8 pad00[0x34c];
    LEVEL_OBJECT_RUNTIME_s *lev_objs; // 0x34c
    u8 pad350[0x5078];
};

extern WORLDINFO_s *WORLD;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);

struct nuspecial_s {
    u8 pad00[0x30];
    struct nuvec_s pos; // 0x30
    u8 pad3c[0x14];
};

float NuFmod(float a, float b);

static f32 FUN_008ea970(i32 angle) {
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

extern f32 g_unk00ecfae8;
extern f32 g_unk00ecfaec;
extern f32 g_unk00ecfaf0;
extern f32 g_unk00ecfaf4;
extern f32 g_unk00ecfaf8;
extern f32 g_unk00ecfafc;
extern f32 lb1_var_00966834;
extern f32 g_unk00ecfb04;
struct WORLDINFO_s;
static f32 FUN_008ea970(i32 angle);

i32 DrawPanel3DObjectNoAlpha(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y, f32 scale_z, u16 rotate_x, u16 rotate_y, u16 rotate_z,
                             nuhspecial_s *special, i32 rotate_order);

extern "C" void Text3D(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green, u8 blue);

WORLDINFO_s *WorldInfo_CurrentlyActive();
extern i32 ChallengeMode;
extern i32 g_unk00ec8388;
extern i32 g_unk00ec838c;
extern i32 g_unk00ec8390;
extern i32 g_unk00ec8394;

void DrawMiniKitCount(f32 time, f32 scale, i32 amount, i32 total) {
    i32 ids[3];
    ids[1] = -1;
    ids[2] = -1;
    if (ChallengeMode != 0) {
        ids[0] = g_unk00ec8388;
    } else {
        ids[0] = g_unk00ec838c;
        ids[1] = g_unk00ec8390;
        ids[2] = g_unk00ec8394;
    }
    if (ids[0] == -1 || time <= 0.0f) {
        return;
    }
    f32 factor = FUN_008ea970((i32)(time * 16384.0));
    f32 x = (g_unk00ecfae8 - g_unk00ecfaf0) * factor + g_unk00ecfaf0;
    f32 y = (((g_unk00ecfaec - g_unk00ecfaf4))) * factor + g_unk00ecfaf4;
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    for (i32 i = 0; i < 3; i++) {
        if (world->lev_objs[ids[i]].active != 0) {
            u16 pitch;
            u16 angle;
            u16 roll;
            if (i == 0) {
                angle = (u16)(i32)(NuFmod(g_unk00a95ff0.time_elapsed, 4.0f) * 0.25 * 65536.0);
                pitch = (u16)(i32)(FUN_008ea970(angle * 2) * 1820.0);
                roll = 0;
            } else {
                angle = 0;
                pitch = 0;
                if (i == 1) {
                    roll = (u16)(i32)(NuFmod(g_unk00a95ff0.time_elapsed, 15.0f) / 15.0 * -65536.0);
                } else {
                    roll = (u16)(i32)(NuFmod(g_unk00a95ff0.time_elapsed, 15.0f) / 15.0 * 65536.0);
                }
            }
            factor = g_unk00ecfaf8 * scale;
            DrawPanel3DObjectNoAlpha(x, y + g_unk00ecfafc, 1.0f, factor, factor, factor, pitch, angle, roll,
                                     &world->lev_objs[ids[i]].special, 2);
        }
    }
    char text[32];
    sprintf(text, "%i/%i", amount, total);
    factor = lb1_var_00966834 * scale;
    Text3D(text, x, y + g_unk00ecfb04, 1.0f, factor, factor, factor, 0, 255, 0, 127);
}

struct Unk00647c10Msg {
    u8 pad00[0xea];
    u16 pitch; // 0xea
    u16 angle; // 0xec
    u16 roll;  // 0xee
    u8 padf0[0x2];
    nuhspecial_s special; // 0xf2
    u8 padfe[0x2];
};

void FUN_008eae20(Unk00647c10Msg *msg, NUVEC *pos, f32 scale) {
    DrawPanel3DObjectNoAlpha(pos->x, pos->y, pos->z, scale, scale, scale, msg->pitch, msg->angle, msg->roll, &msg->special, 2);
    i32 id = g_unk00ec8390;
    if (id != -1 && WORLD->lev_objs[id].active != 0) {
        DrawPanel3DObjectNoAlpha(pos->x, pos->y, pos->z, scale, scale, scale, 0, 0,
                                 (u16)(i32)(NuFmod(g_unk00a95ff0.time_elapsed, 15.0f) / 15.0 * -65536.0), &WORLD->lev_objs[id].special, 2);
    }
    id = g_unk00ec8394;
    if (id != -1 && WORLD->lev_objs[id].active != 0) {
        DrawPanel3DObjectNoAlpha(pos->x, pos->y, pos->z, scale, scale, scale, 0, 0,
                                 (u16)(i32)(NuFmod(g_unk00a95ff0.time_elapsed, 15.0f) / 15.0 * 65536.0), &WORLD->lev_objs[id].special, 2);
    }
}
