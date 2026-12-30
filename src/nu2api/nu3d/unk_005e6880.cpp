// from lij1 nu2api/nu3d/numtl_unk.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
#include <stddef.h>
#include <float.h>
extern "C" f32 NuFsqrt(f32 f);
extern "C" i32 NuAtan2D(f32 dx, f32 dy);

static f32 NuSinApprox(i32 angle) {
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
    u8 pad_c[0x4];
} NUVEC;

extern "C" void NuRndrAnglesBetweenPoints(NUVEC *direction, f32 *pitch, f32 *yaw) {
    *yaw = (f32)NuAtan2D(direction->x, direction->z);
    *pitch = (f32)NuAtan2D(-direction->y, NuFsqrt(direction->x * direction->x + direction->z * direction->z));
}

void FUN_005e6920(NUVEC *v, f32 a, f32 b) {
    i32 ia = (i32)a;
    f32 sA = NuSinApprox(ia);
    f32 cA = NuSinApprox(ia + 0x4000);
    i32 ib = (i32)b;
    f32 sB = NuSinApprox(ib);
    f32 cB = NuSinApprox(ib + 0x4000);
    f32 t = v->y * sA + v->z * cA;
    v->y = v->y * cA - v->z * sA;
    v->z = t * cB - v->x * sB;
    v->x = v->x * cB + t * sB;
}

extern NUVEC g_unk00f8c2a8[8];

void FUN_005e69d0(NUVEC *direction) {
    NUVEC angles; // x = pitch, y = yaw
    f32 length;
    i32 i;
    NuRndrAnglesBetweenPoints(direction, &angles.x, &angles.y);
    if (angles.x < 8192.0f) {
        angles.x = 8192.0f;
    }
    length = NuFsqrt(direction->x * direction->x + direction->y * direction->y + direction->z * direction->z);
    direction->x = 0.0f;
    direction->y = 0.0f;
    direction->z = length;
    FUN_005e6920(direction, angles.x, angles.y);
    for (i = 0; i < 8; i++) {
        i32 angle = i * 0x10000 / 8;
        g_unk00f8c2a8[i].x = NuSinApprox(angle + 0x4000);
        g_unk00f8c2a8[i].y = -NuSinApprox(angle);
        g_unk00f8c2a8[i].z = 0.0f;
        FUN_005e6920(&g_unk00f8c2a8[i], angles.x, angles.y);
    }
}
