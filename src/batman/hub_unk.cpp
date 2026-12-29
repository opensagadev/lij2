// from lb1 batman/hub_unk.cpp

#include "../gameapi/addpart_unk.h"
#include "../gameapi/area_unk.h"
#include "../gameapi/customiser_settings_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/fadesys_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamepads_unk.h"
#include "../gameapi/gizmoblowup_unk.h"
#include "../gameapi/menu_unk.h"
#include "../gameapi/rtlhelper_unk.h"
#include "../gameapi/streamstate_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/nu3d/nudynamiclight_unk.h"
#include "../nu2api/nucore/nupad.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numath.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/vuvec_unk.h"
#include "adaptivedifficulty_unk.h"
#include "leveldata_unk.h"
#include "pcsettings_unk.h"
#include "worldinfo_unk.h"
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
i32 HubIconWibbleRate[4] = {0};

u16 HubIconWibbleAngle[4] = {0};

f32 HubIconWibbleTime[4] = {0};

void fun_00476b70() {
    for (i32 i = 0; i < 4; i++) {
        HubIconWibbleAngle[i] = qrand();
        HubIconWibbleTime[i] = 0.0f;
    }
}

extern f32 FRAMETIME;

// from saga-pc legogame/hub.cpp
void HubUpdateIconWibble(void) {
    for (i32 i = 0; i < 4; ++i) {
        const f32 remaining = HubIconWibbleTime[i] - FRAMETIME;
        HubIconWibbleTime[i] = remaining;
        if (remaining <= 0) {
            HubIconWibbleRate[i] = (i32)(qrand() * (1.0f / 65535.0f) * 262144.0 - 131072.0);
            HubIconWibbleTime[i] = (f32)(qrand() * (1.0f / 65535.0f) * 2.0 + 1.0);
        }
        HubIconWibbleAngle[i] = (u16)(i32)((f64)HubIconWibbleAngle[i] + (f64)HubIconWibbleRate[i] * FRAMETIME);
    }
}

extern f32 HubMiniKitPanelTime;

extern i32 HubMiniKitArea;

extern i32 HubEpisode;

extern i32 g_unk009c9130;

extern f32 HubStatsTime;

extern i32 g_unk009c96f4;

struct HUBAREAINFO_s;

typedef struct HUBAREAINFO_s HUBAREAINFO;

HUBAREAINFO *HubAreaInfo_FindFromAreaIndex(i32 index);

i32 Unk_00521a70(void) {
    if (g_unk009c9130 != 0) {
        return g_unk009c96f4;
    }
    HUBAREAINFO *info = HubAreaInfo_FindFromAreaIndex(HubMiniKitArea);
    if (info) {
        return *(i32 *)((char *)info + 0x3c);
    }
    return 0;
}

extern i32 HubLastArea;

extern f32 HubEpisodeTime;

extern i32 HubArea;

extern f32 HubAreaTime;

// from saga-pc legogame/hub.cpp
extern "C" void Hub_ResetPanel(void) {
    HubAreaTime = 0.0f;
    HubArea = -1;
    HubEpisodeTime = 0.0f;
    HubLastArea = -1;
    HubStatsTime = 0.0f;
    HubEpisode = -1;
    HubMiniKitPanelTime = 0.0f;
    HubMiniKitArea = -1;
}

// from saga-pc legogame/hub.cpp
extern "C" i32 Hub_PanelBusy(void) {
    return HubArea != -1 || HubLastArea != -1 || HubMiniKitArea != -1 || HubEpisode != -1;
}
