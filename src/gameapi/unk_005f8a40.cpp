// from lb1 gameapi/unk_005f8a40.cpp

#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
extern TERRSURFACE_s SurfaceTypes[32];
// The layer surfaces, indexed by terrain layer. The last entry has no name; the
// original's unused name bytes there hold the tail of a 1.0f.
extern TERRSURFACE_s LayerTypes[17];

static u8 *g_unk0105d360 = 0;

static u8 *g_unk0105d364 = 0;

struct TERRSURFACE_s;
extern f32 FRAMETIME;

void FUN_00889770(nuvec_s *normal, nuvec_s *movement, nuvec_s *result, i32 mode) {
    f32 correction;
    correction = (-movement->x * normal->x) + (-movement->y * normal->y) + (-movement->z * normal->z);
    if (mode == 2) {
        correction = correction + FRAMETIME * (f64)0.015f;
    } else if (mode == 1) {
        correction = correction - FRAMETIME * (f64)0.006f;
    } else if (mode == 3) {
        correction = correction - FRAMETIME * (f64)0.05f;
    }
    result->x = movement->x + normal->x * correction;
    result->y = movement->y + normal->y * correction;
    result->z = movement->z + normal->z * correction;
}

i32 FindNameInTable(const char *name) {
    for (i32 i = 0; i < 32; i++) {
        if (NuStrICmp(SurfaceTypes[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

i32 FindNameInTable2(const char *name) {
    for (i32 i = 0; i < 17; i++) {
        if (NuStrICmp(LayerTypes[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void CopyTables_00889bb0(u8 **cursor) {
    u8 *p = (u8 *)(((u32)*cursor + 3) & ~3);
    *cursor = p;
    g_unk0105d360 = p;
    NuMemCpy(p, SurfaceTypes, 0x380);
    p = (u8 *)(((u32)*cursor + 0x383) & ~3);
    *cursor = p;
    g_unk0105d364 = p;
    NuMemCpy(p, LayerTypes, 0x1dc);
    *cursor += 0x1dc;
}

i32 FindNameInTable(const char *name);

i32 FindNameInTable2(const char *name);

struct TERRSURFACE_s;
