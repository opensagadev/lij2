// from lb1 batman/creaturecrate_unk.cpp

#include "../gameapi/cheats_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamecamera_unk.h"
#include "../gameapi/sfx_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "batman_types.h"
#include "worldinfo_unk.h"
#include <string.h>

struct CC_Part_s {
    u8 pad00[0x1c8 - 0x0];
    u32 f1b4;
    u8 pad1cc[0x1ec - 0x1cc];
    u32 f1d8;
    u8 pad1f0[0x228 - 0x1f0];
    u32 f228;
    u8 pad22c[0x230 - 0x22c];
    f32 f21c;
};

void FUN_0048cea0(CC_Part_s *part, f32 elapsed) {
    part->f21c -= elapsed;
    if (part->f21c <= 0.0f) {
        part->f1b4 = 0;
        part->f1d8 = 0;
    }
}

i32 FUN_0048cef0(CC_Part_s *part) {
    if (part->f21c > 0.0f) {
        return 0;
    }
    return 1;
}

i32 FUN_0048cef0(CC_Part_s *part);

void FUN_0048cea0(CC_Part_s *part, f32 elapsed);

#undef object
