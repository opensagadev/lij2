// from lb1 nu2api/nu3d/numainfilter_gen_unk.cpp

#include "../nucore/common.h"
#include "../numath/nuinline_unk.h"
#include "../numath/numtx.h"
#include "../numath/numtx_api.h"
#include "../numath/numtx_inline_unk.h"
#include "../numath/nutrig_unk.h"
#include "nu3d_types.h"
#include "nudynamiclight_unk.h"
#include "pc/devicestatecache_unk.h"
#include "../numath/nuvec.h"
#include "../numath/nuvec4.h"
#include "nulightstate_unk.h"
#include <math.h>
#include <string.h>
extern i32 PCDeviceSamplerInvalidation[][2];

void Unk_005d84d0(void) {
    for (i32 i = 0; i != 16; i++) {
        ((u32(*)[2])PCDeviceSamplerInvalidation)[i][0] = 0xffffffff;
        ((u32(*)[2])PCDeviceSamplerInvalidation)[i][1] = 0xffffffff;
    }
}

struct NuMotionFilterGen_febd0 {
    u8 unk_00[0x30];
    NUMTX previous; // 0x30
    NUMTX current;  // 0x70
    f32 scale;      // 0xb0
    f32 maximum;    // 0xb4
    f32 falloff;    // 0xb8
    void SetMotion(const NUMTX *previous, const NUMTX *current, f32 scale, f32 maximum, f32 falloff);
};

// from saga-pc nu2api/nu3d_includes.cpp
void NuMotionFilterGen_febd0::SetMotion(const NUMTX *previous, const NUMTX *current, f32 scale, f32 maximum, f32 falloff) {
    this->previous = *previous;
    this->current = *current;
    this->scale = scale;
    this->maximum = maximum;
    this->falloff = falloff;
}

extern "C" f32 PostGaussianWeight(f32 x, f32 y, f32 sigma) {
    f32 exponent = -(x * x + y * y) / (2.0f * sigma * sigma);
    f32 numerator = (f32)exp((f64)exponent);
    f32 variance = 6.2831855f * sigma * sigma;
    f32 denominator = (f32)sqrt((f64)variance);
    return numerator / denominator;
}
