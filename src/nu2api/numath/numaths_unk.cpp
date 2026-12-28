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
