// from lij1 nu2api/numath_includes.cpp

#include "../nu2api/nucore/common.h"
f32 NuExp10(f32);
extern "C" f32 NuPowFast(f32, f32);
f32 NuLog10(f32);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
f32 NuExp10(f32 value);

f32 NuPowFast(f32 base, f32 exponent) {
    f32 result;
    if (base == 0.0) {
        return 0.0;
    }
    result = NuExp10(NuLog10(base) * exponent);
    return result;
}
