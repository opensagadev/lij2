#pragma once
// After ref/saga/src/nu2api/numath/nufloat.h. Declarations only: the inline
// helpers (NuFabs, ...) are header statics in nuinline_unk.h.

#include "../nucore/common.h"
#include <math.h>

#ifdef __cplusplus

// Each file has its own copy.
static f32 NuFsqrt(f32 f) {
    if (f < 0.0f) {
        return 0.0f;
    }
    return sqrtf(f);
}

float NuFmod(float a, float b);
#else
f32 NuFsqrt(f32 f); // C TUs (gamelib/*.c) include this through nuinline_unk.h
#endif
