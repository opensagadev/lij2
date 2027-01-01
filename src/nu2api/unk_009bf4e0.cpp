// from lij1 nu2api/PCInput.cpp

#include "../nu2api/nucore/common.h"
#include <WbemIdl.h>
#include <wchar.h>
f32 NuPowCached(f32 base, f32 exponent);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)

extern "C" f32 FUN_009bf4e0(f32 period, f32 time) {
    time /= period;
    return 1.0f - 1.0f / NuPowCached(2.0f, time);
}
