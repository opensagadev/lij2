// from lb1 gameapi/parts_unk.cpp

#include "../nu2api/nucore/common.h"
#include "gamelib/terrain_init.h"
#include <stddef.h>
#include "../nu2api/numath/nuinline_fn_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec4.h"
#include "../nu2api/numusic/numusic_types.h"
#include "gameapi_types.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numusic/debris_types.h"
#include "edtools/edpp_unk.h"
void DebrisEmitterOrientation(i32, i16, i16, i16);

void AddDebrisEffect(i32 *, i32, f32, f32, f32);

#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include <string.h>

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void AddRotatedDebrisEffect(i32 *handle, i32 effect, f32 x, f32 y, f32 z, i16 rotation_x, i16 rotation_y) {
    AddDebrisEffect(handle, effect, x, y, z);
    DebrisEmitterOrientation(*handle, rotation_x, rotation_y, 0);
}

struct NUSOUNDINFO;
extern "C" {
    extern NUSOUNDINFO *g_soundInfo;
}
