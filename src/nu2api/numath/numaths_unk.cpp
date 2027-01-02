// from lb1 nu2api/numath/numaths_unk.cpp

#include "../nu2api_types.h"
#include "../nucore/nufile.h"
#include "nufloat.h"
#include "numath.h"
#include "numath_types.h"
#include "nutrig.h"
#include "nuvec4.h"
#include <stddef.h>

struct NUHALFVEC4 {
    i16 x, y, z, w;
};

i32 FUN_0061d5e0(f32 f);

void NuVec4ToNuHalfVec4(NUVEC4 *v, NUHALFVEC4 *out) {
    out->x = FUN_0061d5e0(v->x);
    out->y = FUN_0061d5e0(v->y);
    out->z = FUN_0061d5e0(v->z);
    out->w = FUN_0061d5e0(v->w);
}

// from saga-pc nu2api/numath_includes.cpp
static __inline f32 NuHalfToFloat(i16 value) {
    u16 bits = (u16)value;

    union {
        u32 bits;
        f32 value;
    } packed;

    if (bits == 0) {
        return 0.0f;
    }
    packed.bits = ((u32)(bits >> 15) << 31) | ((u32)(((bits >> 10) & 31) + 112) << 23) | ((u32)(bits & 0x3ff) << 13);
    return packed.value;
}

// from saga-pc nu2api/numath_includes.cpp
void NuHalfVec4ToNuVec4(NUHALFVEC4 *v, NUVEC4 *out) {
    out->x = NuHalfToFloat(v->x);
    out->y = NuHalfToFloat(v->y);
    out->z = NuHalfToFloat(v->z);
    out->w = NuHalfToFloat(v->w);
}

#include "./nutrig_unk.h"
#include "nuplane.h"
f32 NuLineSegToPointDistSqrEx(NUVEC *start, NUVEC *end, NUVEC *point, NUVEC *closest);

// from lij1 nu2api/numath_includes.cpp
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
#include <string.h>
#include <float.h>
struct numtx_sLij1;

typedef struct NUVEC4Lij1 {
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
} NUVEC4Lij1;

typedef struct numtx_sLij1 {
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

        NUVEC4Lij1 rows[4];
    }; // 0x00
} NUMTXLij1;

float NuMtxSSE(struct numtx_s *, struct numtx_s *);
typedef f32 (*NuMtxSSE_fn)(NUMTXLij1 *a, NUMTXLij1 *b);
extern "C" void __stdcall D3DXMatrixMultiply(NUMTXLij1 *, const NUMTXLij1 *, const NUMTXLij1 *);
void NuMtxTruncate24Bit(struct numtx_s *, struct numtx_s *);
typedef void (*NuMtxTruncate24Bit_fn)(NUMTXLij1 *, NUMTXLij1 *);
extern "C" void NuMtx24BitCorrection(NUMTXLij1 *correction, NUMTXLij1 *matrix);
extern struct numtx_s numtx_identity;
struct NUVEC4Lij1;

void NuMtx24BitCorrection(NUMTXLij1 *correction, NUMTXLij1 *matrix) {
    f32 best_error = 3.402823466e38f;
    i32 element;
    i32 pass;
    f32 step = 1.0f;
    NUMTXLij1 truncated;
    NUMTXLij1 product;
    ((NuMtxTruncate24Bit_fn)NuMtxTruncate24Bit)(&truncated, matrix);
    *correction = (*(NUMTXLij1 *)&numtx_identity);
    for (pass = 0; pass < 100; ++pass) {
        for (element = 0; element < 16; ++element) {
            f32 previous;
            f32 error;
            f32 *value;
            if (element % 4 == 3) {
                continue;
            }
            value = &correction->m00 + element;
            previous = *value;
            *value += step;
            ((u8 *)value)[0] = 0;
            D3DXMatrixMultiply(&product, correction, &truncated);
            error = ((NuMtxSSE_fn)NuMtxSSE)(&product, matrix);
            if (error >= best_error) {
                *value = previous;
            } else {
                best_error = error;
            }
            previous = *value;
            *value -= step;
            ((u8 *)value)[0] = 0;
            D3DXMatrixMultiply(&product, correction, &truncated);
            error = ((NuMtxSSE_fn)NuMtxSSE)(&product, matrix);
            if (error >= best_error) {
                *value = previous;
            } else {
                best_error = error;
            }
        }
        step *= 0.9f;
    }
}

// from saga-pc nu2api/numath_includes.cpp
typedef struct NUVEC4Tcs {
    u8 pad00[0x10];
} NUVEC4Tcs;

struct NUVEC4Tcs;

typedef union nuplane_sTcs { // size 0x10

    struct {   // size 0x10
        f32 a; // 0x0
        f32 b; // 0x4
        f32 c; // 0x8
        f32 d; // 0xc
    };

    struct {          // size 0x10
        NUVEC normal; // 0x0
        f32 distance; // 0xc
    };

    NUVEC4Tcs equation;
} NUPLANETcs;

i32 NuPtInPolyXY(NUVEC *pnt, NUVEC *t0, NUVEC *t1, NUVEC *t2);
i32 NuPtInPolyYX(NUVEC *pnt, NUVEC *t0, NUVEC *t1, NUVEC *t2);
i32 NuPtInPolyXZ(NUVEC *pnt, NUVEC *t0, NUVEC *t1, NUVEC *t2);
i32 NuPtInPolyZX(NUVEC *pnt, NUVEC *t0, NUVEC *t1, NUVEC *t2);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
extern "C" i32 NuPtInPoly(NUVEC *, NUVEC *, NUVEC *, NUVEC *, NUPLANETcs *);
i32 NuPtInPolyXY(NUVEC *pnt, NUVEC *t0, NUVEC *t1, NUVEC *t2);
i32 NuPtInPolyYX(NUVEC *pnt, NUVEC *t0, NUVEC *t1, NUVEC *t2);

i32 NuPtInPoly(NUVEC *pnt, NUVEC *t0, NUVEC *t1, NUVEC *t2, NUPLANETcs *plane) {
    union {
        f32 value;
        u32 bits;
    } magnitude;

    f32 abs_a;
    f32 abs_b;
    f32 abs_c;
    magnitude.value = plane->a;
    magnitude.bits &= 0x7fffffff;
    abs_a = magnitude.value;
    magnitude.value = plane->b;
    magnitude.bits &= 0x7fffffff;
    abs_b = magnitude.value;
    magnitude.value = plane->c;
    magnitude.bits &= 0x7fffffff;
    abs_c = magnitude.value;
    if (abs_a > abs_b) {
        if (abs_a > abs_c) {
            if (plane->a <= 0.0f) {
                return NuPtInPolyZX(pnt, t0, t1, t2);
            }
            return NuPtInPolyXZ(pnt, t0, t1, t2);
        }
        if (plane->c <= 0.0f) {
            return NuPtInPolyXY(pnt, t0, t1, t2);
        }
        return NuPtInPolyYX(pnt, t0, t1, t2);
    }
    if (abs_b > abs_c) {
        if (plane->b <= 0.0f) {
            return NuPtInPolyZX(pnt, t0, t1, t2);
        }
        return NuPtInPolyXZ(pnt, t0, t1, t2);
    }
    if (plane->c <= 0.0f) {
        return NuPtInPolyXY(pnt, t0, t1, t2);
    }
    return NuPtInPolyYX(pnt, t0, t1, t2);
}

f32 Unk_00658fc0(NUVEC *start, NUVEC *end, NUVEC *point) {
    return NuLineSegToPointDistSqrEx(start, end, point, NULL);
}

// Same-TU copy: NuVecDist only matches with this inlined, not hand-expanded.
static void NuVecSub(nuvec_s *v, nuvec_s *v0, nuvec_s *v1) {
    v->x = v0->x - v1->x;
    v->y = v0->y - v1->y;
    v->z = v0->z - v1->z;
}

f32 NuVecMag(nuvec_s *v);

f32 NuVecDistSqr(NUVEC *v0, NUVEC *v1, NUVEC *delta);

// Inline copies of NuFdiv (nuinline_unk.h, which clashes with this file),
// NuVecScale, NuVecDot and NuVecAdd (nuvec_unk.cpp) for the function below,
// which has them inlined.
static inline f32 NuFdivInline(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) {
        return 0.0f;
    }
    return a / b;
}

static inline void NuVecScaleInline(NUVEC *out, NUVEC *v, f32 s) {
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

static inline f32 NuVecDotInline(NUVEC *a, NUVEC *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void NuVecAddInline(NUVEC *out, NUVEC *a, NUVEC *b) {
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

f32 NuLineSegToPointDistSqrEx(NUVEC *start, NUVEC *end, NUVEC *point, NUVEC *closest) {
    NUVEC s_to_e;
    f32 len;
    NUVEC pnt_to_s;
    f32 dot;
    f32 dist;

    NuVecSub(&s_to_e, end, start);
    len = NuVecMag(&s_to_e);

    NuVecScaleInline(&s_to_e, &s_to_e, NuFdivInline(1.0f, len));

    NuVecSub(&pnt_to_s, point, start);
    dot = NuVecDotInline(&s_to_e, &pnt_to_s);

    if (dot <= 0.0f) {
        s_to_e = *start;
    } else if (dot >= len) {
        s_to_e = *end;
    } else {
        NuVecScaleInline(&s_to_e, &s_to_e, dot);
        NuVecAddInline(&s_to_e, &s_to_e, start);
    }

    dist = NuVecDistSqr(&s_to_e, point, &pnt_to_s);

    if (closest != NULL) {
        *closest = s_to_e;
    }

    return dist;
}
