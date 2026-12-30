// from lb1 gameapi/utilities_unk.cpp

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

typedef struct numtx_s {
    f32 m00;
    f32 m01;
    f32 m02;
    f32 m03;
    f32 m10;
    f32 m11;
    f32 m12;
    f32 m13;
    f32 m20;
    f32 m21;
    f32 m22;
    f32 m23;
    f32 m30;
    f32 m31;
    f32 m32;
    f32 m33;
} NUMTX;

struct numtx_s;
struct nuvec_s;
typedef struct numtx_s NUMTX;
typedef struct nuvec_s NUVEC;
struct nuspecial_s;

struct nuhspecial_s {
    u8 pad00[0x8];
    struct nuspecial_s *special; // 0x8
    u8 pad0c[0x4];
};

struct LEVEL_OBJECT_RUNTIME_s {
    nuhspecial_s special; // 0x0
    u8 pad0c[0x2];
    u8 active; // 0xe
    u8 pad0f;
};

struct WORLDINFO_s {
    u8 pad00[0x34c];
    LEVEL_OBJECT_RUNTIME_s *lev_objs; // 0x34c
    u8 pad350[0x5078];
};

struct nuspecial_s {
    u8 pad00[0x50];
};

typedef struct numtx_s NUMTX;

static f32 FUN_007c4840(i32 angle) {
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

void NuMtxSetRotationY(NUMTX *m, i32 a);
void NuMtxTranslate(NUMTX *m, NUVEC *v);
void NuMtxPreScaleU(NUMTX *m, f32 s);
void NuMtxRotateX(NUMTX *m, i32 a);
void NuMtxRotateZ(NUMTX *m, i32 a);

typedef struct FLOORTARGETOBJ_s {
    u8 pad00[0x4];
    nuhspecial_s special; // 0x4
    u16 angle;            // 0x10
    u8 pad12[0x2];
} FLOORTARGETOBJ;

typedef struct FLOORTARGET_s {
    FLOORTARGETOBJ obj[2]; // 0x0
    f32 cycle;             // 0x28
    f32 timer;             // 0x2c
} FLOORTARGET;

extern FLOORTARGET g_unk00ec747c;
static f32 FUN_007c4840(i32 angle);
int NuSpecialExistsFn(nuhspecial_s *sp);

int NuSpecialDrawAtAlpha(struct nuhspecial_s *, struct numtx_s *, float, int);
typedef i32 (*NuSpecialDrawAtAlpha_fn)(nuhspecial_s *handle, numtx_s *matrix, f32 alpha);

void FUN_007c7470(WORLDINFO_s *world, nuvec_s *position, u16 x_rotation, u16 z_rotation, f32 alpha, f32 scale, i32 object0, i32 object1) {
    if (position->y == 2000000.0f || scale <= 0.0f) {
        return;
    }
    i32 objects[2];
    numtx_s matrix;
    objects[0] = object0;
    objects[1] = object1;
    f32 pulse = FUN_007c4840((i32)(g_unk00ec747c.timer / g_unk00ec747c.cycle * 65536.0f)) * 0.2f + 0.8f;
    pulse *= alpha;
    for (i32 i = 0; i < 2; i++) {
        nuhspecial_s *special;
        if (objects[i] != -1) {
            if (world->lev_objs[objects[i]].active == 0) {
                continue;
            }
            special = &world->lev_objs[objects[i]].special;
        } else {
            special = &g_unk00ec747c.obj[i].special;
            if (NuSpecialExistsFn(special) == 0) {
                continue;
            }
        }
        NuMtxSetRotationY(&matrix, g_unk00ec747c.obj[i].angle);
        if (z_rotation != 0) {
            NuMtxRotateZ(&matrix, z_rotation);
        }
        if (x_rotation != 0) {
            NuMtxRotateX(&matrix, x_rotation);
        }
        if (scale != 1.0f) {
            NuMtxPreScaleU(&matrix, scale);
        }
        NuMtxTranslate(&matrix, position);
        ((NuSpecialDrawAtAlpha_fn)NuSpecialDrawAtAlpha)(special, &matrix, pulse);
    }
}
