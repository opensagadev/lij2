// from lb1 nu2api/numath/nutrig_gen.cpp

#include "../nu2api_types.h"
#include "../nucore/common.h"
#include "./nutrig_unk.h"
#include <float.h>
#include <math.h>
int NuPowFirstTime = 1;

int NuPowHead = 0;

typedef i32 NUANG;

// from saga-pc nu2api/numath_includes.cpp
NUANG NuAngAdd(NUANG a, NUANG b) {
    NUANG sum = (a + b) & 0xffff;
    // VC8 uses cmp 0x8000; jl for this normalization.
    if (sum >= 0x8000) {
        sum -= 0x10000;
    }
    return sum;
}

// from saga-pc nu2api/numath_includes.cpp
NUANG NuAngSub(NUANG a, NUANG b) {
    NUANG difference = (a - b) & 0xffff;
    if (difference >= 0x8000) {
        difference -= 0x10000;
    }
    return difference;
}

extern f32 NuPowKeyX[32];
extern f32 NuPowKeyY[32];
extern f32 NuPowVal[32];

f32 NuPowCached(f32 base, f32 exponent) {
    i32 i;
    f32 result;
    if (base == 0.0f) {
        return 0.0f;
    }
    if (NuPowFirstTime != 0) {
        NuPowFirstTime = 0;
        for (i = 0; i < 32; ++i) {
            NuPowKeyX[i] = FLT_MAX;
        }
    }
    for (i = 0; i < 32; ++i) {
        if (NuPowKeyX[i] == base && NuPowKeyY[i] == exponent) {
            return NuPowVal[i];
        }
    }
    result = expf(exponent * logf(base));
    NuPowKeyX[NuPowHead] = base;
    NuPowKeyY[NuPowHead] = exponent;
    NuPowVal[NuPowHead] = result;
    NuPowHead = (NuPowHead + 1) & 31;
    return result;
}
