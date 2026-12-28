// from lb1 nu2api/numath/numaths_unk.cpp

#include "../nu2api_types.h"
#include "../nucore/nufile.h"
#include "nufloat.h"
#include "numath.h"
#include "numath_types.h"
#include "nutrig.h"
#include "nuvec4.h"
#include <stddef.h>
#include "./nutrig_unk.h"
#include "nuplane.h"

// from saga-pc nu2api/numath_includes.cpp
f32 NuAtan2(f32 x, f32 y) {
    return (f32)(NuAtan2D(x, y) * 9.58738019107841e-5);
}
