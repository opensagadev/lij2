// from lb1 gameapi/lighting_unk.cpp

#include "../batman/pcsettings_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nu3d/nucamera.h"
#include "../nu2api/nu3d/nudynamiclight_unk.h"
#include "../nu2api/nu3d/nulightstate_unk.h"
#include "../nu2api/nu3d/nurndrlibscene.h"
#include "../nu2api/nu3d/nuspecial.h"
#include <xmmintrin.h>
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
extern nuvec_s PanelLightingColours[3];
extern NUVEC g_unk00eca74c[3];
extern nuvec_s PanelLightingAmbient;
extern NUVEC g_unk00eca794;
void NuRndrSetDirectionalLightsPS(nuvec_s *a0, nuvec_s *a1, nuvec_s *a2, nuvec_s *a3, nuvec_s *a4, nuvec_s *a5);

void NuRndrSetAmbientLightPS(NUVEC *colour);

extern PcGlobalLightingState PCGlobalLightingState;

static i32 LightingSetAmbientLight(NUVEC *ambient) {
    PCGlobalLightingState.ambient = *ambient;
    return ((i32(*)(const NUVEC *))NuRndrSetAmbientLightPS)(ambient);
}

static void ZeroLightSetupPrivate(NUVEC *direction0, NUVEC *colour0, NUVEC *direction1, NUVEC *colour1, NUVEC *direction2, NUVEC *colour2) {
    PCGlobalLightingState.direction[0] = *direction0;
    PCGlobalLightingState.direction[1] = *direction1;
    PCGlobalLightingState.direction[2] = *direction2;
    PCGlobalLightingState.intensity[0] = *colour0;
    PCGlobalLightingState.intensity[1] = *colour1;
    PCGlobalLightingState.intensity[2] = *colour2;
    NuRndrSetDirectionalLightsPS(direction0, colour0, direction1, colour1, direction2, colour2);
}

// Out-of-line copy of LightingSetAmbientLight above (its callers inline it).
static i32 LightingSetAmbientLight(NUVEC *ambient);

static __forceinline i32 LightingSetSpecularLight(NUVEC *direction, NUVEC4 *intensity);

// from saga-pc legoapi/lighting.cpp
void SetLights(NUVEC *colour0, NUVEC *direction0, NUVEC *colour1, NUVEC *direction1, NUVEC *colour2, NUVEC *direction2, NUVEC *ambient) {
    ZeroLightSetupPrivate(direction0, colour0, direction1, colour1, direction2, colour2);
    LightingSetAmbientLight(ambient);
}

extern nuvec_s APIObjectZeroMomentumPC;
extern NUVEC LightingUnitDirection;
extern NUVEC g_unk00fb4b9c;
extern i32 g_unk00fb4ba8;
extern NUVEC4 g_unk029f1bec;
extern i32 g_unk00fb4bbc;
i32 NuRndrSetSpecularLightPS(const NUVEC *direction, const NUVEC4 *intensity);

static __forceinline i32 LightingSetSpecularLight(NUVEC *direction, NUVEC4 *intensity) {
    if (direction != NULL) {
        g_unk00fb4b9c = *direction;
        g_unk00fb4ba8 = 0;
    } else {
        g_unk00fb4ba8 = 1;
    }
    if (intensity != NULL) {
        g_unk029f1bec = *intensity;
        g_unk00fb4bbc = 1;
    } else {
        g_unk00fb4bbc = 0;
    }
    return NuRndrSetSpecularLightPS(direction, intensity);
}

static __forceinline void PanelLightScale(NUVEC *out, const NUVEC *in, f32 s) {
    out->x = in->x * s;
    out->y = in->y * s;
    out->z = in->z * s;
}

// from saga-pc legoapi/lighting.cpp SetPanelLights
void FUN_0083c740(f32 intensity) {
    NUVEC colours[3];
    NUVEC ambient;
    NUVEC *selected_colours;
    NUVEC *selected_ambient;
    intensity *= 0.5;
    if (intensity != 1.0f) {
        i32 i = 0;
        do {
            PanelLightScale(&colours[i], &PanelLightingColours[i], intensity);
            i++;
        } while (i < 3);
        PanelLightScale(&ambient, &PanelLightingAmbient, intensity);
        selected_colours = colours;
        selected_ambient = &ambient;
    } else {
        selected_colours = PanelLightingColours;
        selected_ambient = &PanelLightingAmbient;
    }
    ZeroLightSetupPrivate(&g_unk00eca74c[0], &selected_colours[0], &g_unk00eca74c[1], &selected_colours[1], &g_unk00eca74c[2],
                          &selected_colours[2]);
    LightingSetAmbientLight(selected_ambient);
    LightingSetSpecularLight(&g_unk00eca794, NULL);
}

// from saga-pc legoapi/lighting.cpp
void SetZeroLights(void) {
    NUVEC black = {0, 0, 0};
    ZeroLightSetupPrivate(&LightingUnitDirection, &black, &LightingUnitDirection, &black, &LightingUnitDirection, &black);
    LightingSetAmbientLight(&APIObjectZeroMomentumPC);
}

#undef SHADOW_WORLD

#undef SHADOW_LIGHT

struct WORLDINFO_s;

struct RtlWorldView {
    char pad0[0x2af4];
    char *entries;
};

extern "C" i32 rtlFindByUserId(char *entries, u32 user_id);

char *RtlFindEntryByUserId(u32 user_id) {
    char *entries = ((RtlWorldView *)WorldInfo_CurrentlyActive())->entries;
    i32 idx = rtlFindByUserId(((RtlWorldView *)WorldInfo_CurrentlyActive())->entries, user_id);
    if (idx == -1) {
        return 0;
    }
    return entries + idx * 0x8c + 4;
}

struct WORLDINFO_s *WorldInfo_CurrentlyActive(void);
