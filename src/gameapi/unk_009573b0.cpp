// from lb1 gameapi/lighting_unk.cpp

#include "../batman/pcsettings_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nu3d/nucamera.h"
#include "../nu2api/nu3d/nudynamiclight_unk.h"
#include "../nu2api/nu3d/nulightstate_unk.h"
#include "../nu2api/nu3d/nurndrlibscene.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec4.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gamecamera_unk.h"
#include "gamepads_unk.h"
#include "timer_unk.h"
#include <stdio.h>
#include <string.h>
struct WORLDINFO_s;
#undef SHADOW_WORLD

#undef SHADOW_LIGHT

extern "C" i32 LookupDebrisEffectPageOnly(char *name, char page);
extern void DebrisStatusAlwaysOn(i32 *handle);
extern void DebrisStatusAlwaysOff(i32 *handle);
struct WORLDINFO_s *WorldInfo_CurrentlyActive(void);

struct UnkWorldPage {
    char pad0[0x2adc];
    u8 page; // 0x2adc
};

void Particles_SetDebrisAlwaysOn(char *name, i32 on) {
    i32 handle = LookupDebrisEffectPageOnly(name, ((UnkWorldPage *)WorldInfo_CurrentlyActive())->page);
    if (handle != -1) {
        if (on != 0) {
            DebrisStatusAlwaysOn(&handle);
        } else {
            DebrisStatusAlwaysOff(&handle);
        }
    }
}
