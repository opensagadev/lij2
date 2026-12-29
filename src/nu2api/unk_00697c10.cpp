// from lij1 nu2api/numath_includes.cpp

#include "../nu2api/nucore/common.h"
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
f32 NuExp10(f32);
f32 NuLog10(f32);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
extern "C" void *NuAllocUntracked(int size, const char *file, int line);
extern f32 *NuLog10Table;
extern int NuLog10FirstTime;

f32 NuLog10(f32 value) {
    f32 exponent;
    f32 counter;
    f32 position;
    f32 fraction;
    i32 index;
    if (NuLog10FirstTime) {
        NuLog10Table = static_cast<f32 *>(NuAllocUntracked(36000, "c:\\projects\\indy_branch\\nu2api\\numath\\nutrig_gen.cpp", 810));
        if (NuLog10Table == 0) {
            return 0.0f;
        }
        for (counter = 1000.0f; counter <= 9999.0f; counter += 1.0f) {
            f32 arg = (f32)(counter / 1000.0);
            NuLog10Table[(i32)counter - 1000] = (f32)log10((double)arg);
        }
        NuLog10FirstTime = 0;
    }
    if (value <= 0.0f) {
        return FLT_MAX;
    }
    exponent = 3.0f;
    if (value >= 10000.0f) {
        while (value > 10000.0f) {
            value *= 0.1f;
            exponent += 1.0f;
        }
    } else if (value < 1000.0f) {
        while (value < 1000.0f) {
            value *= 10.0f;
            exponent -= 1.0f;
        }
    }
    position = value - 1000.0f;
    index = (i32)position;
    fraction = position - index;
    if (index < 8999) {
        return NuLog10Table[index + 1] * fraction + NuLog10Table[index] * (1.0f - fraction) + exponent;
    }
    return NuLog10Table[index] + exponent;
}

extern f32 *NuExp10Table;
extern int NuExp10FirstTime;

f32 NuExp10(f32 value) {
    f32 result;
    f32 counter;
    f32 position;
    f32 fraction;
    i32 exponent;
    i32 index;
    if (NuExp10FirstTime) {
        NuExp10Table = static_cast<f32 *>(NuAllocUntracked(40000, "c:\\projects\\indy_branch\\nu2api\\numath\\nutrig_gen.cpp", 871));
        if (NuExp10Table == 0) {
            return 0.0f;
        }
        for (counter = 0.0f; counter <= 9999.0f; counter += 1.0f) {
            f32 arg = (f32)(counter / 10000.0);
            NuExp10Table[(i32)counter] = (f32)pow(10.0, (double)arg);
        }
        NuExp10FirstTime = 0;
    }
    if (value == FLT_MAX) {
        return FLT_MAX;
    }
    exponent = (i32)value;
    value -= exponent;
    if (value < 0.0f) {
        --exponent;
        value += 1.0f;
    }
    position = (f32)(value * 10000.0);
    index = (i32)position;
    fraction = position - index;
    if (index < 9999) {
        result = NuExp10Table[index + 1] * fraction + NuExp10Table[index] * (1.0f - fraction);
    } else {
        result = NuExp10Table[index];
    }
    if (exponent > 0) {
        while (exponent > 0) {
            result *= 10.0f;
            --exponent;
        }
    } else if (exponent < 0) {
        while (exponent < 0) {
            result *= 0.1f;
            ++exponent;
        }
    }
    return result;
}
