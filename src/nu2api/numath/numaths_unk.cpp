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
