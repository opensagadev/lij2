// from lb1 gameapi/area_unk.cpp

#include "area_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "bolt_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "timer_unk.h"
#include <stdio.h>
#include "../batman/leveldata_unk.h"
#include "timer_unk.h"
#include <string.h>
static i32 g_unk00ed1278 = 30;

i32 qrand(void);

extern nuvec_s v010;
extern i16 temp_zrot;
extern u16 temp_xrot;
extern f32 AreaPickupScale;
extern f32 AreaPickupGravity;
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);

void MakePartVector(nuvec_s *out, nuvec_s *normal, f32 scale) {
    if (normal != 0) {
        i32 spread;
        u16 z_random;
        u16 x_random;
        FindAnglesZX(normal, 0, 0);
        *out = v010;
        spread = g_unk00ed1278 * 2 + 1;
        z_random = (u16)(qrand() / (65535 / ((spread << 16) / 360) + 1) - ((g_unk00ed1278 << 16) / 360));
        x_random = (u16)(qrand() / (65535 / ((spread << 16) / 360) + 1) - ((g_unk00ed1278 << 16) / 360));
        NuVecRotateZ(out, out, (u16)(z_random + temp_zrot));
        NuVecRotateX(out, out, (u16)(x_random + temp_xrot));
        NuVecScale(out, out, scale);
    } else {
        f64 random = (f64)qrand() * (f64)(1.0f / 65535.0f);
        out->x = (f32)(random + random - 1.0);
        if (AreaPickupGravity == 0.0f) {
            out->y = 0.0f;
        } else {
            out->y = (f64)qrand() * (1.0f / 65535.0f) + 1.0;
        }
        random = (f64)qrand() * (f64)(1.0f / 65535.0f);
        out->z = (f32)(random + random - 1.0);
        NuVecScale(out, out, AreaPickupScale);
    }
}
