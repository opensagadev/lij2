// from lij1 legoapi/utilities.cpp

#include "../nu2api/nucore/common.h"
#include <stddef.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
#include <string.h>
#include <stdlib.h>
struct nuhspecial_s_5a2ee0;
struct numtx_s;

typedef struct nuvec_s {
    // size 0xc
    f32 x;
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

extern "C" f32 NuVecNorm(NUVEC *out, NUVEC *input);

typedef struct NUVEC4 {
    // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    u8 pad0c[0x4];
} NUVEC4;

typedef struct numtx_s {
    // size 0x40

    union { // size 0x40

        struct {     // size 0x40
            f32 m00; // 0x00
            f32 m01; // 0x04
            f32 m02; // 0x08
            f32 m03; // 0x0c
            f32 m10; // 0x10
            f32 m11; // 0x14
            f32 m12; // 0x18
            f32 m13; // 0x1c
            f32 m20; // 0x20
            f32 m21; // 0x24
            f32 m22; // 0x28
            f32 m23; // 0x2c

            union { // size 0xc

                struct {     // size 0xc
                    f32 m30; // 0x30
                    f32 m31; // 0x34
                    f32 m32; // 0x38
                };

                NUVEC translation;
            }; // 0x30

            f32 m33; // 0x3c
        };

        NUVEC4 rows[4];
    }; // 0x00
} NUMTX;

void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right);
struct nuhspecial_s;
typedef struct nuhspecial_s nuhspecial_s;

struct nuhspecial_s {
    u8 pad00[0x4];
    NUMTX *special; // 0x4
    u8 pad08[0x4];
};

struct NUVEC4;
extern "C" NUMTX *NuCameraGetMtx(void);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)

int NuSpecialDrawAt(struct nuhspecial_s *, struct numtx_s *, int);
typedef i32 (*NuSpecialDrawAt_fn)(nuhspecial_s *, NUMTX *);

#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
extern "C" void VecRotateAxis(NUVEC *, u16, NUVEC *);
extern "C" i32 DrawPanel3DObjectMtxNoAlpha(nuhspecial_s *, NUMTX *);
i32 NuSpecialExistsFn(nuhspecial_s *special);

int NuSpecialDrawAtAlpha(struct nuhspecial_s *, struct numtx_s *, float, int);
typedef i32 (*NuSpecialDrawAtAlpha_fn)(nuhspecial_s *, NUMTX *, f32);

f32 FUN_007c4840(i32 angle);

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

void VecRotateAxis(nuvec_s *vector, u16 angle, nuvec_s *axis) {
    f32 cosine;
    f32 sine;
    nuvec_s result;
    f64 complement;
    f64 tx;
    f64 ty;
    f64 tz;
    f64 xy;
    f64 xz;
    f64 yz;
    f64 sx;
    f64 sy;
    f64 sz;
    NuVecNorm(axis, axis);
    cosine = FUN_007c4840(angle + 0x4000);
    sine = FUN_007c4840(angle);
    f64 c = cosine;
    complement = 1.0 - c;
    tx = axis->x * complement;
    xy = axis->y * tx;
    sz = axis->z * sine;
    xz = axis->z * tx;
    sy = sine * axis->y;
    result.x = 0.0;
    result.x += (axis->x * tx + cosine) * vector->x;
    result.x += (xy - sz) * vector->y;
    result.x += (sy + xz) * vector->z;
    ty = axis->y * complement;
    yz = axis->z * ty;
    sx = axis->x * sine;
    result.y = 0.0;
    result.y += (xy + sz) * vector->x;
    result.y += (axis->y * ty + cosine) * vector->y;
    result.y += (yz - sx) * vector->z;
    tz = axis->z * complement;
    result.z = 0.0;
    result.z += (xz - sy) * vector->x;
    result.z += (sx + yz) * vector->y;
    result.z += (axis->z * tz + cosine) * vector->z;
    vector->x = result.x;
    vector->y = result.y;
    vector->z = result.z;
}

int NuSpecialExistsFn(nuhspecial_s_5a2ee0 *sp);

i32 DrawPanel3DObjectMtx(nuhspecial_s *special, numtx_s *matrix, float alpha) {
    if (alpha <= 0.0f) {
        return 0;
    }
    numtx_s aligned;
    if ((u32)matrix & 0xf) {
        aligned = *matrix;
        matrix = &aligned;
    }
    if (special != NULL && NuSpecialExistsFn(special) != 0) {
        NuMtxMulVU0(matrix, matrix, NuCameraGetMtx());
        ((NuSpecialDrawAtAlpha_fn)NuSpecialDrawAtAlpha)(special, matrix, alpha);
    }
    return 0;
}

i32 DrawPanel3DObjectMtxNoAlpha(nuhspecial_s *special, numtx_s *matrix) {
    numtx_s aligned;
    if ((u32)matrix & 0xf) {
        aligned = *matrix;
        matrix = &aligned;
    }
    if (special == NULL || NuSpecialExistsFn(special) == 0) {
        return 0;
    }
    NuMtxMulVU0(matrix, matrix, NuCameraGetMtx());
    return ((NuSpecialDrawAt_fn)NuSpecialDrawAt)(special, matrix);
}
