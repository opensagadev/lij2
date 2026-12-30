// from lb1 gameapi/unk_00639330.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct nuvec_s;
typedef struct nuvec_s NUVEC;

extern "C" f32 NuFsqrt(f32 f);

static f32 FUN_008cb000(i32 angle) {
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
    return FUN_008cb000(angle + 0x4000);
}

float NuVecXZDistSqr(NUVEC *a, NUVEC *b, NUVEC *d);

struct CHARACTERMODEL_s {
    u8 pad00[0x2];
    u8 flags; // 0x2
    u8 pad03[0x69];
};

extern i32 g_unk0096049c;
static f32 FUN_008cb000(i32 angle);
static f32 NuCosApprox(i32 angle);
f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);

struct Unk0063a2f0Def {
    u8 pad00[0x204];
    u32 flags; // 0x204
};

struct Unk0063a2f0Inner {
    u8 pad00[0x2c];
    Unk0063a2f0Def *def; // 0x2c
};

extern i32 g_unk009604a8;

struct Unk0063a360Obj {
    u8 pad00[0x10];
    f32 radius; // 0x10
    u8 pad14[0x7c];
    u16 facing; // 0x90
    u8 pad92[0x78e];
    Unk0063a360Obj *force_target; // 0x820
    char *blowup;                 // 0x824
    u8 pad828[0x20];
    i16 s9d0; // 0x848
    u8 pad84a[0xe];
    u8 b9df; // 0x858
    u8 pad859[0xe6];
    i8 b9db; // 0x93f
    u8 pad940[0x1404];
    f32 velocity_x; // 0x1d44
    u8 pad1d48[0x4];
    f32 velocity_z; // 0x1d4c
    u8 pad1d50[0x27c];
    void *model;           // 0x1fcc
    Unk0063a2f0Inner *p54; // 0x1fd0
    u8 pad1fd4[0x1c];
    nuvec_s v80; // 0x1ff0
    u8 pad1ffc[0x130];
    f32 bounds_radius; // 0x212c
};

i32 StepBackFromTarget(Unk0063a360Obj *object) {
    nuvec_s *target_position;
    char *blowup = object->blowup;
    f32 inner_distance;
    f32 outer_distance;
    f32 speed;
    f32 distance_squared;
    f32 blend;
    if (blowup != 0) {
        target_position = (nuvec_s *)(blowup + 0x90);
        if (g_unk009604a8 != -1 && object->b9db == g_unk009604a8) {
            inner_distance = object->radius * 1.75 + *(f32 *)(blowup + 0x1c);
            outer_distance = object->radius * 2.25 + *(f32 *)(blowup + 0x1c);
        } else if (g_unk0096049c != -1 && object->b9db == g_unk0096049c && object->b9df == 3) {
            inner_distance = object->radius * 0.75 + *(f32 *)(blowup + 0x1c);
            outer_distance = object->radius * 2.25 + *(f32 *)(blowup + 0x1c);
        } else {
            inner_distance = object->radius * 0.75 + *(f32 *)(blowup + 0x1c);
            outer_distance = object->radius * 1.25 + *(f32 *)(blowup + 0x1c);
        }
    } else {
        if ((object->p54->def->flags & 0x8000) == 0 || object->force_target == 0) {
            return 0;
        }
        if ((g_unk009604a8 == -1 || object->b9db != g_unk009604a8) &&
            (g_unk0096049c == -1 || object->b9db != g_unk0096049c || object->b9df != 3)) {
            return 0;
        }
        target_position = &object->force_target->v80;
        inner_distance = object->bounds_radius * 1.75 + object->force_target->bounds_radius;
        outer_distance = object->bounds_radius * 2.25 + object->force_target->bounds_radius;
    }
    if (target_position == 0) {
        return 0;
    }
    speed = AnimSpeedZ((CHARACTERMODEL_s *)object->model, object->s9d0);
    if (speed == 0.0f) {
        return 0;
    }
    distance_squared = NuVecXZDistSqr(&object->v80, target_position, 0);
    if (distance_squared >= outer_distance * outer_distance) {
        return 0;
    }
    if (inner_distance * inner_distance >= distance_squared) {
        blend = 1.0f;
    } else {
        blend = 1.0f - (NuFsqrt(distance_squared) - inner_distance) / (outer_distance - inner_distance);
    }
    speed = (-speed - speed) * blend + speed;
    object->velocity_x = FUN_008cb000(object->facing) * speed;
    object->velocity_z = speed * NuCosApprox(object->facing);
    return 1;
}
