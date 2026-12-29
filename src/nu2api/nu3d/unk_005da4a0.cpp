// from lij1 nu2api/nu3d/numainfilter_gen_unk.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <math.h>
#include <string.h>

typedef struct nuvec4_s {
    f32 x; // 0x0
    f32 y; // 0x4
    f32 z; // 0x8
    f32 w; // 0xc
} NUVEC4;

extern "C" f32 _CIexp(f32 x, f32 y, f32 sigma);

static f32 Nu3dIncludesFabs(f32 f) {
    f32 rv;

    *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
    return rv;
}

extern "C" void PostGaussianKernel(i32 width, i32 height, NUVEC4 *taps, f32 scale) {
    f32 texel_width = 1.0f / (f32)width;
    f32 texel_height = 1.0f / (f32)height;
    f32 total = 0.0f;
    i32 count = 0;
    i32 i;
    i32 j;
    __declspec(align(16)) NUVEC4 white = {1.0f, 1.0f, 1.0f, 1.0f};

    for (i = -2; i <= 2; i++) {
        for (j = -2; j <= 2; j++) {
            if (Nu3dIncludesFabs((f32)i) + Nu3dIncludesFabs((f32)j) > 2.0) {
                continue;
            }
            taps[count].x = (f32)i * texel_width;
            taps[count].y = (f32)j * texel_height;
            taps[count].z = white.x * _CIexp((f32)i, (f32)j, 1.0f);
            taps[count].w = 0.0f;
            total += taps[count].z;
            count++;
        }
    }
    for (i = 0; i < count; i++) {
        f32 normalised = taps[i].z / total;
        taps[i].z = normalised * scale;
    }
}
