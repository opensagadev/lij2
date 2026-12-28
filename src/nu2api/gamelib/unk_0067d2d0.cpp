// from lb1 nu2api/gamelib/unk_0067d2d0.cpp

#include "../nu3d/nucamera.h"
#include "../numath/nuinline_unk.h"
#include "../numath/nutrig.h"
#include "../numath/nutrig_unk.h"
#include "../numusic/debris_types.h"
f32 NuRainUVs[8] = {0.7265625f, 0.171875f, 0.75f, 0.20703125f, 0.75f, 0.171875f, 0.7734375f, 0.0087890625f};

f32 NuRainFall = 0.0f;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nurain.c
void NuRainSetTexture(f32 u0, f32 v0, f32 u1, f32 v1) {
    f32 left = u0 * 0.00390625;
    f32 right;
    f32 middle;
    NuRainUVs[0] = left;
    NuRainUVs[1] = v0 * 0.00390625;
    right = u1 * 0.00390625;
    NuRainUVs[2] = right;
    middle = (v0 + v1) * 0.001953125;
    NuRainUVs[3] = middle;
    NuRainUVs[5] = middle;
    NuRainUVs[4] = left;
    NuRainUVs[6] = right;
    NuRainUVs[7] = (v1 - v0) * 0.00048828125;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nurain.c
void NuRainSetFall(f32 fall) {
    if (fall < 0.0f) {
        NuRainFall = 0.0f;
    } else if (fall > 1.0f) {
        NuRainFall = 1.0f;
    } else {
        NuRainFall = fall;
    }
}
