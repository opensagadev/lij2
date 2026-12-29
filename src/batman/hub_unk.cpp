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

// from lij1 legogame/hub_unk.cpp
#include <xmmintrin.h>

typedef struct nuvec_sLij1 {
    u8 pad00[0xc];
} NUVECLij1;

struct nuvec_sLij1;

typedef struct HINTLij1 {
    u8 pad00[0xc];

    // size 0x1c

    union { // size 0xc

        struct {                  // size 0xc
            i16 id;               // 0x00
            u8 flags;             // 0x02
            i8 colour_index;      // 0x03
            u32 price;            // 0x04
            f32 display_duration; // 0x08
        };
    }; // 0x00

    u8 pad18[0x5];
    u8 unknown_15[3]; // 0x1d
    u8 pad20[0x4];
} HINTLij1;

float NuVecXZDistSqr(struct nuvec_s *, struct nuvec_s *, struct nuvec_s *);
typedef float (*NuVecXZDistSqr_fn)(nuvec_sLij1 *a, nuvec_sLij1 *b, nuvec_sLij1 *d);

struct GameObject_sLij1 {
    u8 pad00[0x14];
    nuvec_sLij1 position; // 0x14
    u8 pad20[0x194];

    union {
        u32 flags1fc; // 0x1fc

        struct {
            u32 : 1;
            u32 dont_push : 1; // 0x1fc bit 1
        };

        struct {
            u32 : 8;
            u32 ai_override_control : 1; // 0x1fc bit 8
        };

        u8 b1fc; // 0x1fc low byte; bit 7 = active player (PlayerIdToGameObj)
    };

    u8 pad1b8[0x1448];
};

struct WORLDINFO_sLij1 {
    u8 pad00[0x130];
    struct LEVELDATA_s *current_level; // 0x130
    u8 pad134[0x5298];
};

extern struct WORLDINFO_s *WORLD;
extern f32 g_unk00ac16a0;
struct GameObject_sLij1;
extern "C" LEVELDATA_s *HUB_LDATA;

struct STATUSCOLLECT_s {
    u16 completion_points; // 0x00
};

extern STATUSCOLLECT_s *Game_CompletionSave;
extern i32 COMPLETIONPOINTS;
extern struct GameObject_s *Player[];
extern nuvec_sLij1 g_unk00e066e0;

i32 Percent_UpdateHint(HINTLij1 *hint) {
    if (hint->unknown_15[1] == 0 && (*(WORLDINFO_sLij1 **)&WORLD)->current_level == HUB_LDATA && g_unk00ac16a0 == 0.0f &&
        Game_CompletionSave != NULL && Game_CompletionSave->completion_points >= COMPLETIONPOINTS) {
        i32 nearby = 0;
        i32 active = 0;
        i32 index;
        for (index = 0; index < 2; ++index) {
            GameObject_sLij1 *object = ((GameObject_sLij1 **)&Player)[index];
            if (object != NULL && (object->flags1fc & 0x80) != 0) {
                ++active;
                if (((NuVecXZDistSqr_fn)NuVecXZDistSqr)(&object->position, &g_unk00e066e0, NULL) < 4.0f) {
                    ++nearby;
                }
            }
        }
        if (active > 0 && nearby == active) {
            hint->colour_index = 4;
            return 1;
        }
    }
    return 0;
}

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
