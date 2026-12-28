// from lb1 nu2api/numusic/sfx_unk.cpp

#include "../gamelib/crc_unk.h"
#include "../nucore/common.h"
#include "../nucore/numem.h"
#include "../nucore/nustring.h"
#include "../numath/nufloat.h"
#include "../nusound/nusound_api.h"
#include "numusic_types.h"
#include "sfx_id.h"
#include <string.h>
#include "../nufile/nufpar.h"
#include "../numath/nuvec.h"
extern f32 debris_render_global_time;

struct SFX_GROUP { // size 0x8
    i16 first_sample;
    i16 sample_count;
    i16 cursor;
    i16 unknown_0006;
};

extern "C" {
    extern SFX_GROUP NuSound3Groups[240];
}

extern "C" {
    extern char plathitid[8];
}

extern "C" {
    extern i32 g_sfxFileCount;
}

extern "C" {
    extern u16 SfxBits[100];
}

extern "C" {
    extern u16 g_globalSfxBits[100];
}

#include <stddef.h>
#include <stdlib.h>
#include "debris_types.h"
#include "../numath/numtx.h"
extern f32 debris_render_panel_time;
void DebrisTimeSlip(i32);

extern f32 debris_render_global_time;
#include "../numath/numtx_inline_unk.h"
void DebrisTimeSlip(i32 group);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisProcessTimeSlip(void) {
    if (debris_render_global_time < globaltime - 1.0) {
        DebrisTimeSlip(0);
    } else if (globaltime > 900.0) {
        debris_render_global_time -= 800.0;
    }
    if (debris_render_panel_time < panelglobaltime - 1.0) {
        DebrisTimeSlip(1);
    } else if (panelglobaltime > 900.0) {
        debris_render_panel_time -= 800.0;
    }
}

extern "C" {
    extern i32 g_numGroups;
}
