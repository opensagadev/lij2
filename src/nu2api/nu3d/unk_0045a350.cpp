// from lij1 nu2api/nu3d/nucamera_gen.cpp

#include "../../nu2api/nucore/common.h"
extern "C" f32 NuAtan2DAF(f32 dx, f32 dy);

extern "C" f32 NuCameraFocalLenToFOV(f32 focal_length) {
    f32 ratio = (f32)(17.5 / focal_length);
    f32 result = (f32)(NuAtan2DAF(ratio, 1.0f) * 9.58738019107841e-5 * 2.0);
    return result;
}
