// from lij1 nu2api/nu3d/nurndrstat_android_unk.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <string.h>
extern f32 g_unk00f2c2cc;
extern f32 g_unk00f8c26c;
extern f32 g_unk00f8508c;

static inline f32 FogFarOr(f32 zero, f32 v) {
    return v <= zero ? 30000.0f : v;
}

void NuRndrGetFogParams(f32 *a, f32 *b, f32 *c) {
    f32 v = FogFarOr(0.0f, g_unk00f2c2cc);
    *a = v;
    *b = g_unk00f8c26c;
    *c = g_unk00f8508c;
}
