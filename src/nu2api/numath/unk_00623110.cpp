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
