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

static f32 NuCosApprox(i32 angle) {
    return FUN_008bb920(angle + 0x4000);
}

static void NuVec4Copy(f32 *dst, f32 *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

struct numtx_s;

extern "C" struct numtx_s vumtx_identity;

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

typedef struct numtx_s NUMTX;
typedef struct numtx_s NUMTX;

static f32 FUN_008bb920(i32 angle);
static f32 NuCosApprox(i32 angle);
static void NuVec4Copy(f32 *dst, f32 *src);

void PickupSetRotationX(f32 *matrix, i32 angle) {
    f32 cosine = NuCosApprox(angle);
    f32 sine = FUN_008bb920(angle);
    NuVec4Copy(&matrix[0], &((f32 *)&vumtx_identity)[0]);
    matrix[4] = 0.0f;
    matrix[5] = cosine;
    matrix[6] = sine;
    matrix[7] = 0.0f;
    matrix[8] = 0.0f;
    matrix[9] = -sine;
    matrix[10] = cosine;
    matrix[11] = 0.0f;
    NuVec4Copy(&matrix[12], &((f32 *)&vumtx_identity)[12]);
}
