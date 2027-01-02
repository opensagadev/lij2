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

// from lb1 batman/hub_unk.cpp
#include <xmmintrin.h>

typedef struct AREADATA_sLb1_521880 {
    u8 pad00[0xa4];
    i16 levels[0xe]; // 0xa4
    u32 flags;       // 0xc0
    u8 padc4[0x10];
    i16 minikit_id; // 0xd4
    u8 padd6[0x752];
} AREADATALb1_521880;

struct StreamState00ab39d0Lb1_521880 {
    i32 abort; // 0x0
    u8 pad04[0x8];
    volatile i32 current; // 0xc
};

extern struct StreamState00ab39d0 g_unk00ab39d0;

typedef struct LEVELDATA_sLb1_521880 {
    u8 pad00[0x40];
    char name[0x20]; // 0x40
    u8 pad60[0x4];
    u32 flags; // 0x64
    u8 pad68[0xe8];
} LEVELDATALb1_521880;

struct HubMkLevel {
    u8 pad00[0xa8];
    i16 id; // 0xa8
    u8 padaa[0x2];
};

struct LEVELDATA_sLb1_521880;
extern struct AREADATA_s ADataList[];
typedef struct LEVELDATA_sLb1_521880 LEVELDATALb1_521880;
struct AREADATA_sLb1_521880;
typedef struct LEVELDATA_sLb1_521880 LEVELDATALb1_521880;
struct MINIKIT;

struct HubMkWorld {
    u8 pad00[0x130];
    HubMkLevel *current_level; // 0x130
    u8 pad134[0xdc];
    MINIKIT **minikits; // 0x210
    u8 pad214[0x224];
    f32 *area_entries; // 0x438
    u8 pad43c[0x27b8];
};

extern i32 AREACOUNT;
extern LEVELDATA_sLb1_521880 *BatcaveLevels[6];
struct nulstnode_s *bgGetProcActive(void);

void MiniKit_Load(MINIKIT *minikit, i32 id, variptr_u *buf, variptr_u *end, i32 unused);

void MiniKit_InitPieces(MINIKIT *minikit, i32 count, variptr_u *buf, variptr_u *end);

void FUN_00521880(HubMkWorld *w, variptr_u *buf, variptr_u *end) {
    i32 i;
    u32 mask;
    u32 size;
    buf->addr = (buf->addr + 3) & ~3u;
    w->area_entries = (f32 *)buf->void_ptr;
    buf->addr = (AREACOUNT * 0x80 + 3 + buf->addr) & ~3u;
    w->minikits = (MINIKIT **)buf->void_ptr;
    size = AREACOUNT * 4;
    memset(w->minikits, 0, size);
    buf->addr += size;
    for (i = 0; i < AREACOUNT; i++) {
        w->minikits[i] = 0;
    }
    mask = 0;
    if (w->current_level != 0) {
        if (w->current_level == (void *)BatcaveLevels[1]) {
            mask = 0x8000;
        } else if (w->current_level == (void *)BatcaveLevels[2]) {
            mask = 0x4000;
        }
    }
    for (i = 0; i < AREACOUNT; i++) {
        i32 count;
        i32 id;
        u32 flags;
        if (bgGetProcActive() != 0 && (*(StreamState00ab39d0Lb1_521880 *)&g_unk00ab39d0).current == w->current_level->id &&
            (*(StreamState00ab39d0Lb1_521880 *)&g_unk00ab39d0).abort != 0) {
            return;
        }
        flags = ((AREADATALb1_521880 *)(char *)(*(AREADATA_sLb1_521880 **)&ADataList))[i].flags;
        if ((mask & flags) == 0) {
            if ((flags & 0x100) != 0) {
                count = 0xf;
            } else {
                count = (flags & 0x10) != 0 ? 10 : 0;
            }
            id = ((AREADATALb1_521880 *)(char *)(*(AREADATA_sLb1_521880 **)&ADataList))[i].minikit_id;
            if (count > 0 && id != -1) {
                w->minikits[i] = (MINIKIT *)buf->void_ptr;
                buf->addr += 0x18;
                MiniKit_Load(w->minikits[i], id, buf, end, 0);
                if (*(i32 *)w->minikits[i] != 0) {
                    MiniKit_InitPieces(w->minikits[i], count, buf, end);
                    ((char *)w->minikits[i])[9] = (char)i;
                } else {
                    w->minikits[i] = 0;
                    buf->addr -= 0x18;
                }
            }
        }
    }
}

struct MINIKIT {
    u8 pad00[0x18];
};

typedef struct LEVELDATA_sLb1_521880 LEVELDATALb1_521880;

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

// from lb1 batman/hub_unk.cpp
struct AISYS_s;
struct nuspecial_s;
struct AISYS_s;

typedef struct nugscn_sLb1 {
    u8 pad00[0x1d4];

    struct {            // size 0xc
        u8 *data;       // 0x1d4
        u32 size;       // 0x1d8
        u32 unknown_08; // 0x1dc
    } ingest;           // 0x1d4

    u8 pad1e0[0x2c];
} NUGSCN;

struct nugscn_sLb1;

struct nuhspecial_sLb1 {
    u8 pad00[0x4];
    struct nuspecial_s *special; // 0x4
    u8 pad08[0x4];
};

struct GameObject_sLb1;

typedef struct AREADATA_sLb1 {
    u8 pad00[0xa4];
    i16 levels[0xe]; // 0xa4
    u32 flags;       // 0xc0
    u8 padc4[0x10];
    i16 minikit_id; // 0xd4
    u8 padd6[0x752];
} AREADATALb1;

struct GameObject_sLb1 {
    u8 pad00[0x1f8];

    union {
        u32 flags1f8; // 0x1f8
        u8 b1f8;      // 0x1f8 low byte

        struct {
            u32 b1f8_0 : 1; // 0x1f8 bit 0
            u32 : 9;
            u32 creature : 1; // 0x1f8 bit 10
            u32 b1f8_11 : 1;  // 0x1f8 bit 11
            u32 : 6;
            u32 network_controlled : 1; // 0x1f8 bit 18
        };
    };

    union {
        u32 flags1fc; // 0x1fc

        struct {
            u8 : 7;
            u8 player_controlled : 1; // 0x1fc bit 7, tested as a byte
        };

        // low byte; bit 7 = active player (PlayerIdToGameObj)
        u8 b1fc;

        struct {
            u32 b1fc_0 : 1;    // 0x1fc bit 0
            u32 dont_push : 1; // 0x1fc bit 1
            u32 b1fc_2 : 1;    // 0x1fc bit 2
            u32 b1fc_3 : 1;    // 0x1fc bit 3
            u32 b1fc_4 : 1;    // 0x1fc bit 4
            u32 : 1;
            u32 b1fc_6 : 1;              // 0x1fc bit 6
            u32 player_active : 1;       // 0x1fc bit 7
            u32 ai_override_control : 1; // 0x1fc bit 8
            u32 b1fc_9 : 1;              // 0x1fc bit 9
            u32 : 2;
            u32 is_character : 1; // 0x1fc bit 12
            u32 b1fc_13 : 1;      // 0x1fc bit 13
            u32 jumping : 1;      // 0x1fc bit 14
            u32 : 1;
            u32 b1fc_16 : 1; // 0x1fc bit 16
            u32 b1fc_17 : 1; // 0x1fc bit 17
        };
    };

    u8 pad200[0x280];

    union {
        u32 flags480; // 0x480

        struct {
            u32 b480_0 : 1; // 0x480 bit 0
            u32 : 2;
            u32 ai_following_formation : 1; // 0x480 bit 3
            u32 b480_4 : 1;                 // 0x480 bit 4
            u32 b480_5 : 1;                 // 0x480 bit 5
            u32 b480_6 : 1;                 // 0x480 bit 6
            u32 : 2;
            u32 b480_9 : 1; // 0x480 bit 9
            u32 : 1;
            u32 b480_11 : 1; // 0x480 bit 11
            u32 : 6;
            u32 zero_acceleration : 1;      // 0x480 bit 18
            u32 ai_intermediate_target : 1; // 0x480 bit 19
            u32 b480_20 : 1;                // 0x480 bit 20
            u32 : 5;
            u32 move_range_type : 2; // 0x480 bit 26-27
        };
    };

    u8 pad484[0x560];

    union {
        u32 context_variant_flags; // 0x9e4
        u8 b9e4;                   // 0x9e4 low byte

        struct {
            u8 pad9e4[2];
            u8 b9e6; // 0x9e6
        };

        struct {
            u32 b9e4_0 : 1; // 0x9e4 bit 0
            u32 : 2;
            u32 smashed : 1;         // 0x9e4 bit 3
            u32 b9e4_4 : 1;          // 0x9e4 bit 4
            u32 on_zipup : 1;        // 0x9e4 bit 5
            u32 hit_done : 1;        // 0x9e4 bit 6
            u32 facing_reversed : 1; // 0x9e4 bit 7
            u32 b9e4_8 : 1;          // 0x9e4 bit 8
            u32 grabbing : 1;        // 0x9e4 bit 9
            u32 b9e4_10 : 1;         // 0x9e4 bit 10
            u32 : 9;
            u32 placed : 1;  // 0x9e4 bit 20
            u32 b9e4_21 : 1; // 0x9e4 bit 21
            u32 : 1;
            u32 end_right : 1; // 0x9e4 bit 23
            u32 end_left : 1;  // 0x9e4 bit 24
            u32 b9e4_25 : 1;   // 0x9e4 bit 25
        };

        struct {
            u32 : 23;
            u32 swing_forward : 1; // 0x9e4 bit 23, on a grapple
        };
    };

    u8 pad9e8[0x924];

    union {
        u32 flags130c; // 0x130c
        u8 b130c;      // 0x130c low byte

        struct {
            u32 : 5;
            u32 update_skipped : 1; // 0x130c bit 5
            u32 : 13;
            u32 weapon_animation : 1; // 0x130c bit 19
        };
    };

    union {
        u32 flags1310; // 0x1310
        u8 b1310;      // 0x1310 low byte

        struct {
            u32 b1310_0 : 1; // 0x1310 bit 0
            u32 b1310_1 : 1; // 0x1310 bit 1
            u32 : 17;
            u32 hit_side : 3; // 0x1310 bit 19-21
            u32 : 1;
            u32 b1310_23 : 1; // 0x1310 bit 23
        };
    };

    u8 pad1314[0xf8];

    union {
        u32 flags140c; // 0x140c

        struct {
            u32 b140c_0 : 1; // 0x140c bit 0
            u32 : 7;
            u32 keep_weapon_out : 1; // 0x140c bit 8
            u32 : 4;
            u32 can_attack : 1; // 0x140c bit 13
            u32 : 1;
            u32 made_noise : 1; // 0x140c bit 15
            u32 : 2;
            u32 b140c_18 : 1; // 0x140c bit 18
            u32 : 2;
            u32 predictive_aim : 1; // 0x140c bit 21
            u32 : 2;
            u32 respawnable : 1;        // 0x140c bit 24
            u32 respawn_at_origin : 1;  // 0x140c bit 25
            u32 portal_enabled : 1;     // 0x140c bit 26
            u32 portal_update_room : 1; // 0x140c bit 27
            u32 players_only : 1;       // 0x140c bit 28
            u32 catch_up_forbidden : 1; // 0x140c bit 29
            u32 cannot_drop_in : 1;     // 0x140c bit 30
            u32 sees_hidden : 1;        // 0x140c bit 31
        };
    };

    union {
        u32 flags1410; // 0x1410
        u8 b1410;      // 0x1410 low byte

        struct {
            u32 b1410_0 : 1; // 0x1410 bit 0
            u32 : 1;
            u32 prefers_players : 1; // 0x1410 bit 2
            u32 : 2;
            u32 cannot_be_seen : 1; // 0x1410 bit 5
            u32 : 2;
            u32 dont_move : 1;        // 0x1410 bit 8
            u32 dont_set_stopped : 1; // 0x1410 bit 9
            u32 : 4;
            u32 catch_up : 1;               // 0x1410 bit 14
            u32 doomed_take_damage : 1;     // 0x1410 bit 15
            u32 still_do_take_hit_anim : 1; // 0x1410 bit 16
            u32 : 8;
            u32 b1410_25 : 1;     // 0x1410 bit 25
            u32 invulnerable : 1; // 0x1410 bit 26
            u32 : 1;
            u32 not_with_party : 1; // 0x1410 bit 28
        };

        struct {
            u32 flags1410_lo : 15;
        };
    };

    union {
        u32 flags1414; // 0x1414
        u8 b1414;      // 0x1414 low byte

        struct {
            u8 pad1414[2];
            u8 b1416; // 0x1416
        };

        struct {
            u32 b1414_0 : 1; // 0x1414 bit 0
            u32 : 3;
            u32 can_be_carried : 1;       // 0x1414 bit 4
            u32 b1414_5 : 1;              // 0x1414 bit 5
            u32 b1414_6 : 1;              // 0x1414 bit 6
            u32 b1414_7 : 1;              // 0x1414 bit 7
            u32 no_time_based_update : 1; // 0x1414 bit 8
            u32 : 1;
            u32 awkward_shape_override : 1; // 0x1414 bit 10
            u32 b1414_11 : 1;               // 0x1414 bit 11
            u32 : 1;
            u32 ignore_slide_terrain : 1; // 0x1414 bit 13
            u32 : 1;
            u32 spline_follow_terrain : 1; // 0x1414 bit 15
            u32 use_one_at_once : 1;       // 0x1414 bit 16
            u32 : 7;
            u32 b1414_24 : 1;                  // 0x1414 bit 24
            u32 item_ignore_los : 1;           // 0x1414 bit 25
            u32 ignore_last_safe_path_pos : 1; // 0x1414 bit 26
            u32 no_idle_speed : 1;             // 0x1414 bit 27
            u32 b1414_28 : 1;                  // 0x1414 bit 28
            u32 b1414_29 : 1;                  // 0x1414 bit 29
            u32 b1414_30 : 1;                  // 0x1414 bit 30
        };
    };

    union {
        u32 flags1418; // 0x1418

        struct {
            u32 b1418_0 : 1; // 0x1418 bit 0
            u32 : 1;
            u32 can_move_when_deactivated : 1; // 0x1418 bit 2
            u32 process_when_deactivated : 1;  // 0x1418 bit 3
            u32 : 3;
            u32 dont_target_others_opponent : 1; // 0x1418 bit 7
            u32 ignore_phobia : 1;               // 0x1418 bit 8
            u32 can_be_targetted_by_cable : 1;   // 0x1418 bit 9
            u32 deflect_bolts : 1;               // 0x1418 bit 10
            u32 : 2;
            u32 can_be_mind_controlled : 1; // 0x1418 bit 13
            u32 b1418_14 : 1;               // 0x1418 bit 14
            u32 : 1;
            u32 b1418_16 : 1; // 0x1418 bit 16
            u32 woozy : 1;    // 0x1418 bit 17
            u32 : 3;
            u32 near_techno : 1;         // 0x1418 bit 21
            u32 whip_disabled : 1;       // 0x1418 bit 22
            u32 b1418_23 : 1;            // 0x1418 bit 23
            u32 no_object_collision : 1; // 0x1418 bit 24
            u32 : 3;
            u32 b1418_28 : 1; // 0x1418 bit 28
        };
    };

    u8 pad141c[0x22c];
};

typedef struct LEVELDATA_sLb1 {
    u8 pad00[0x40];
    char name[0x20]; // 0x40
    u8 pad60[0x4];
    u32 flags; // 0x64
    u8 pad68[0xe8];
} LEVELDATALb1;

struct WORLDINFO_sLb1 {
    u8 pad00[0x130];
    struct LEVELDATA_sLb1 *current_level; // 0x130
    struct AREADATA_sLb1 *area;           // 0x134
    u8 pad138[0x4c];
    nugscn_sLb1 *current_gscn; // 0x184
    u8 pad188[0x2b8];
    AISYS_s *aisys; // 0x440
    u8 pad444[0x4f84];
};

int NuSpecialFind(struct nugscn_s *, struct nuhspecial_s *, char *, int);
typedef i32 (*NuSpecialFind_fn)(nugscn_sLb1 *scene, nuhspecial_sLb1 *dest, char *name, i32 flags);

struct Unk49e860Slot {
    GameObject_sLb1 *obj; // 0x0
    nuhspecial_sLb1 sp;   // 0x4
};

extern Unk49e860Slot g_unk00f0c2bc[3];
struct GameObject_s *GetNamedGameObject(struct AISYS_s *, char *);
typedef GameObject_sLb1 *(*GetNamedGameObject_fn)(AISYS_s *aisys, char *name);
struct LEVELDATA_sLb1;
typedef struct LEVELDATA_sLb1 LEVELDATALb1;
struct AREADATA_sLb1;
typedef struct LEVELDATA_sLb1 LEVELDATALb1;
struct nuhspecial_sLb1;
struct WORLDINFO_sLb1;

// from lij1 legogame/hub_unk.cpp
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <d3d9types.h>
struct nuvec_s;

typedef struct AREASAVE_sLb1_521ad0 {
    u8 pad00[0x10];
} AREASAVE_sLb1_521ad0;

struct GAMESAVE_s;
extern "C" GAMESAVE_s Game;
void BackupMenu(void);

typedef struct menu_sLb1_521ad0 {
    u8 pad00[0x14];
    i16 menu; // 0x14
    u8 pad16[0x1e];
    i32 selected_item; // 0x34
    u8 pad38[0xc];
    u32 buttons_pressed; // 0x44
    u8 pad48[0x1c];
    i32 confirm_pressed; // 0x64
    u8 pad68[0x78];
} MENULb1_521ad0;

void GameAudio_PlaySfx(int, struct nuvec_s *, int, int);
typedef void (*GameAudio_PlaySfx_fn)(char *name, struct nuvec_s *position);
extern u8 MissionPacket[];

extern unsigned int *g_unk01056bb0;
extern i32 g_unk00f0cb4c;
extern f32 g_unk00f0cbb8;
void MakeMenuPacket();
void Hint_CancelCurrent(void);
extern i32 g_unk00f0cbbc;
extern i32 lij1_var_009c26cc;
extern f32 CoinTotalScale;
extern i32 lij1_var_009c2708;

void FUN_00521ad0(MENULb1_521ad0 *menu) {
    if (g_unk00f0cbb8 <= 0.0f) {
        for (i32 i = 0; i < 2; i++) {
            if (((u8 *)MissionPacket)[i] == 0) {
                continue;
            }
            if ((GamePad[i].buttons_pressed & (*(u32 *)&g_unk01056bb0)) != 0) {
                MakeMenuPacket();
                Hint_CancelCurrent();
                BackupMenu();
                g_unk00f0cbbc = 0;
            }
            if (menu->confirm_pressed != 0) {
                if (menu->selected_item == 0) {
                    *(i32 *)(((u8 *)&Game) + 0x7d38) -= lij1_var_009c26cc;
                    ((u8 *)(*(AREASAVE_sLb1_521ad0 **)&HubMiniKitArea))[g_unk00f0cb4c * 16 + 8] = 1;
                    *(u16 *)(((u8 *)&Game) + 0x7d48) += 1;
                    CoinTotalScale = 1.5f;
                    lij1_var_009c2708 += 1;
                    ((GameAudio_PlaySfx_fn)GameAudio_PlaySfx)("Shop_BuyCheat", 0);
                    g_unk00f0cbbc = 0;
                    BackupMenu();
                } else {
                    g_unk00f0cbbc = 0;
                    BackupMenu();
                }
            }
        }
    }
}

void InitializeDummyChars(WORLDINFO_sLb1 *wi) {
    g_unk00f0c2bc[0].obj = ((GetNamedGameObject_fn)GetNamedGameObject)(wi->aisys, "dummychar_1");
    ((NuSpecialFind_fn)NuSpecialFind)(wi->current_gscn, &g_unk00f0c2bc[0].sp, "batCar_door", 0);
    g_unk00f0c2bc[1].obj = ((GetNamedGameObject_fn)GetNamedGameObject)(wi->aisys, "dummychar_3");
    ((NuSpecialFind_fn)NuSpecialFind)(wi->current_gscn, &g_unk00f0c2bc[1].sp, "batBoat_door", 0);
    g_unk00f0c2bc[2].obj = ((GetNamedGameObject_fn)GetNamedGameObject)(wi->aisys, "dummychar_5");
    ((NuSpecialFind_fn)NuSpecialFind)(wi->current_gscn, &g_unk00f0c2bc[2].sp, "batWing_door", 0);
}

typedef struct LEVELDATA_sLb1 LEVELDATALb1;

i32 Percent_UpdateHint(HINTLij1 *hint) {
    if (hint->unknown_15[1] == 0 && (*(WORLDINFO_sLij1 **)&WORLD)->current_level == HUB_LDATA && g_unk00ac16a0 == 0.0f &&
        Game_CompletionSave != NULL && Game_CompletionSave->completion_points >= COMPLETIONPOINTS) {
        i32 nearby = 0;
        i32 active = 0;
        i32 index;
        for (index = 0; index < 2; ++index) {
            GameObject_sLij1 *object = ((GameObject_sLij1 **)&Player)[index];
            if (object != NULL && (object->flags1fc & 0x100) != 0) {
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

// from lb1 batman/hub_unk.cpp
struct menu_sLb1;

typedef struct menu_sLb1 {
    u8 pad00[0x14];
    i16 menu; // 0x14
    u8 pad16[0x1e];
    i32 selected_item; // 0x34
    u8 pad38[0xc];
    u32 buttons_pressed; // 0x44
    u8 pad48[0x14];
    i32 left_pressed; // 0x5c
    u8 pad60[0x4];
    i32 confirm_pressed; // 0x64
    u8 pad68[0x78];
} MENULb1;

i32 Episode_CountOpenAreas(i32 episode, i32 area);
void Hint_CancelCurrent(void);
void MakeMenuPacket();

struct Hub4988f0Inner {
    u8 pad00[0xc];
    i16 areas[10]; // 0xc
    u8 pad20;
    u8 count;   // 0x21
    u8 episode; // 0x22
    u8 pad23;
};

struct Hub4988f0Obj {
    u8 pad00[0x15];
    u8 cursor; // 0x15
    u8 pad16[0x2];
    Hub4988f0Inner *inner; // 0x18
};

struct menu_s *NewMenuBatte(int, int, int);
typedef MENULb1 *(*NewMenuBatte_fn)(i32 menu_id, i32 menu_y, i32 unused);
extern Hub4988f0Obj *g_unk0105d5a8;

// from saga-pc legogame/hub.cpp
#include <new>
struct WORLDINFO_sTcs;
struct level_data_s;

typedef struct HINTTcs {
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

    u8 pad0c[0x8];
    u8 completed; // 0x14
    u8 pad15[0x7];
} HINTTcs;

typedef struct gamesave_s {
    u8 pad00[0x7c1d];

    union { // size 0x1
        u8 losttemple_trailer_watched;
        u8 lost_temple_area_complete;
        u8 bolt_unlocked; /* the shop's Bolt entry is unlocked */
    }; // 0x7c1d

    u8 pad7c1e[0x22e];
} GAMESAVE;

enum FADETYPE_VALUE {
    FADE_TYPE_NONE = -1,
    FADE_TYPE_SCREEN = 0,
    FADE_TYPE_WIPE = 1,
    FADE_TYPE_STILL_WIPE = 2,
    FADE_TYPE_STILL = 3,
};

struct FADEINFO_sTcs;

struct FADETYPETcs {     // size 0x4
    FADETYPE_VALUE type; // 0x0
};

class FadeBase {
  public:
    FADEINFO_sTcs *info;

    FadeBase() : info(NULL) {
    }

    virtual ~FadeBase() {
    }

    virtual void Init(FADEINFO_sTcs *info) = 0;
    virtual void InitFade() = 0;
    virtual void UpdateFade() = 0;
    virtual void DrawFade() = 0;
    virtual FADETYPE_VALUE GetFadeType() const = 0;
};

struct FADEINFO_sTcs {
    u8 pad00[0x4];
    f32 fade; // 0x4
    u8 pad08[0x8];
    i32 stage; // 0x10
    u8 pad14[0x10];
    FADETYPE_VALUE pending_type; // 0x24
    i32 fade_started;            // 0x28
};

class FadeSystemTcs : public FADEINFO_sTcs { // size 0x2c
  public:
    FadeSystemTcs();
    ~FadeSystemTcs();

    void SetFadeStarted(i32 started) {
        fade_started = started;
    }

    i32 GetFadeStarted() {
        return fade_started;
    }

    f32 GetFade() {
        return fade;
    }

    void SetFade(f32 value) {
        fade = value;
    }

    FADEINFO_sTcs *GetInfo() {
        return this;
    }

    FADETYPE_VALUE GetPendingType() {
        return pending_type;
    }

    void Init();
    void Update();
    void Draw();
    void SetStage(char stage);
    i32 SetFade(FADETYPETcs const &type, u32 frames);
    i32 AddFade(FadeBase *fade);
};

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
typedef struct FadeBase FadeBase;
extern "C" i32 IndyUnlocked_UpdateHint(HINTTcs *);

typedef struct level_data_s {
    u8 pad00[0x130];
} LEVELDATATcs;

typedef struct WORLDINFO_sTcs {
    u8 pad00[0x128];
    struct level_data_s *current_level; // 0x128
    u8 pad12c[0x5080];
} WORLDINFO;

extern struct WORLDINFO_s *WORLD;
extern struct FadeSystem FadeSys;

extern "C" i32 IndyUnlocked_UpdateHint(HINTTcs *hint) {
    if (hint->completed == 0 && (*(WORLDINFO **)&WORLD)->current_level == (*(struct level_data_s **)&HUB_LDATA) &&
        (*(FadeSystemTcs *)&FadeSys).fade == 0.0f && (*(GAMESAVE *)&Game).losttemple_trailer_watched != 0) {
        hint->colour_index = 4;
        return 1;
    }
    return 0;
}

void Unk_004988f0(Hub4988f0Obj *obj) {
    if (obj && obj->inner && Episode_CountOpenAreas(obj->inner->episode, -1)) {
        MakeMenuPacket();
        g_unk0105d5a8 = obj;
        ((NewMenuBatte_fn)NewMenuBatte)(0x15, -1, -1);
        Hint_CancelCurrent();
    }
}

int Episode_CountOpenAreas(struct AreaList00648de0 *list, int *num_done);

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
