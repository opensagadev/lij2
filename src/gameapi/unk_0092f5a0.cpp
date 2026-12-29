// from lij1 gameapi/gizturret_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
typedef struct GIZMO_s GIZMO;

typedef struct nuvec_s {
    f32 x; // 0x0
    f32 y; // 0x4
    f32 z;
    u8 pad_c[0x4]; // 0x8
} NUVEC;

extern "C" f32 NuFsqrt(f32 f);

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

float NuVecDot(nuvec_s *a, nuvec_s *b);
float NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);
struct nuvec_s;
typedef struct nuvec_s *(*GIZMOGETPOSFN)(GIZMO *gizmo);
typedef i32 (*GIZMOUSINGSPECIALFN)(void *out, void *world, i32 max, char *name);
struct numtx_s;
extern i32 lij1_var_00939f6c;

extern "C" void CalculateInterceptVector(nuvec_s *origin, nuvec_s *target, nuvec_s *velocity, f32 speed, nuvec_s *direction,
                                         nuvec_s *intercept);

static f32 FUN_0092ed80(i32 angle);

void GizTurret_CalculateInterceptVector(nuvec_s *origin, numtx_s *matrix, nuvec_s *target, nuvec_s *velocity, f32 speed,
                                        nuvec_s *intercept_out, nuvec_s *velocity_out, u32 fallback) {
    nuvec_s forward = {0.0f, 0.0f, -1.0f};
    NuVecMtxRotate(&forward, &forward, matrix);

    nuvec_s intercept;
    nuvec_s intercept_velocity;
    CalculateInterceptVector(origin, target, velocity, speed, &intercept, &intercept_velocity);

    nuvec_s direction;
    f32 distance = NuVecDistSqr(&intercept, origin, &direction);
    f32 length = NuFsqrt(distance);
    f32 scale;
    if (length > 0.0f) {
        scale = 1.0f / length;
    } else {
        scale = 0.0f;
    }
    direction.x *= scale;
    direction.y *= scale;
    direction.z *= scale;

    f32 dot = NuVecDot(&direction, &forward);
    if (dot > FUN_0092ed80(lij1_var_00939f6c + 0x4000) || fallback == 0) {
        if (intercept_out != NULL) {
            *intercept_out = intercept;
        }
        if (velocity_out != NULL) {
            *velocity_out = intercept_velocity;
        }
    } else {
        if (intercept_out != NULL) {
            *intercept_out = forward;
        }
        if (velocity_out != NULL) {
            *velocity_out = *origin;
        }
    }
}

static f32 FUN_0092ed80(i32 angle) {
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
