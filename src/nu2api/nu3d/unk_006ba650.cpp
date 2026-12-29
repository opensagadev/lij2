// from lij1 nu2api/nu3d/unk_006ca660.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <math.h>
#include <stdio.h>
#include <xmemory>
#include <stddef.h>
#include <string.h>

float NuExp10(float);
typedef f32 (*NuExp10_fn)(f32, f32);

void PCBuildGammaTable(f32 exponent, f32 scale, u8 *table) {
    f32 factor = scale * 255.0f / ((NuExp10_fn)NuExp10)(255.0f, exponent);
    for (i32 i = 0; i < 256; i++) {
        f32 value = ((NuExp10_fn)NuExp10)(i, exponent) * factor;
        if (value > 255.0f) {
            value = 255.0f;
        }
        table[i] = value;
    }
}
