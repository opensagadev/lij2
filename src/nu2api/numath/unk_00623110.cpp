// from lb1 nu2api/numath/nutrig_gen.cpp

#include "../nu2api_types.h"

typedef i32 NUANG;

// from saga-pc nu2api/numath_includes.cpp
i32 NuPower2(i32 value) {
    i32 power;

    if (value >= 128) {
        power = 128;
    } else {
        power = 1;
    }
    while (power < value) {
        power += power;
    }
    return power;
}

// from saga-pc nu2api/numath_includes.cpp
void NuAng2AltSol(NUANG *out_x, NUANG *out_y, NUANG *out_z, NUANG x, NUANG y, NUANG z) {
    *out_x = x + 0x8000;
    *out_y = -0x8000 - y;
    *out_z = z + 0x8000;
}

// from lij1 nu2api/numath_includes.cpp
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
#include <float.h>
extern "C" i32 NuPowFirstTime;
f32 NuPowCached(f32 base, f32 exponent);
extern int NuPowHead;
extern f32 NuPowVal[];
extern f32 NuPowKeyY[];
extern f32 NuPowKeyX[];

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

// from saga-pc nu2api/numath_includes.cpp
i32 NuMiscNextPow2(i32 value) {
    i32 shift;
    for (shift = 0; (1 << shift) < value; shift++) {
    }
    return 1 << shift;
}

// from saga-pc nu2api/numath_includes.cpp
extern "C" i32 NuMiscPow2Exp(i32 value) {
    i32 shift = 0;
    while (value > 1) {
        value >>= 1;
        ++shift;
    }
    return shift;
}

// from saga-pc nu2api/numath_includes.cpp
extern "C" i32 NuMiscNextPow2Exp(i32 value) {
    i32 shift = 0;
    while ((1 << shift) < value) {
        ++shift;
    }
    return shift;
}
