// from lb1 batman/powerup_unk.cpp

#include "../gameapi/area_unk.h"
#include "../gameapi/cheats_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamecamera_unk.h"
#include "../gameapi/gamemsg_unk.h"
#include "../gameapi/gameobject_unk.h"
#include "../gameapi/sfx_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "adaptivedifficulty_unk.h"
#include "batman_types.h"
#include "worldinfo_unk.h"
#include <string.h>

struct PupPickupView {
    u8 pad00[0x3c];
    char position[14];
    u8 pad16[0x40];
    unsigned char model_variant;
};

void Pup_CollectCoin(void *world, PupPickupView *pickup, int type, void *object, int flags);

u8 CoinTab[4] = {0, 1, 2, 3};

void GizmoPickup_CollectCoin(WORLDINFO_s *world, nuvec_s *position, i32 type_index, i32 model_variant, GameObject_s *object, i32 ignored);

void GizmoPickup_CollectCoin(WORLDINFO_s *world, nuvec_s *pos, i32 type, i32 variant, GameObject_s *object, i32 flags);

void Pup_CollectCoin(void *world, PupPickupView *pickup, int type, void *object, int flags) {
    GizmoPickup_CollectCoin((WORLDINFO_s *)world, (nuvec_s *)&pickup->position, type, pickup->model_variant, (GameObject_s *)object, flags);
}

void MakePartVector(nuvec_s *out, nuvec_s *a, f32 f);

void FUN_0048e780(i32 type_id, void *position, nuvec_s *velocity, f32 lifetime, f32 scale, i32 unused);

void FUN_0048e780(i32 type_id, void *position, nuvec_s *velocity, f32 lifetime, f32 scale, i32 unused);

// from lij1 legogame/unk_0048c490.cpp
#include <xmmintrin.h>
int qrand(void);

typedef struct nuvec_sLij1 {
    u8 pad00[0xc];
} NUVECLij1;

struct nuvec_sLij1;

struct GameObject_sLij1 {
    u8 pad00[0x1fc];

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

    u8 pad200[0x280];

    union {
        u32 flags480; // 0x480

        struct {
            u32 flags480_lo : 26;
            u32 move_range_type : 2; // 0x480 bits 26-27
            u32 flags480_hi : 4;
        };

        struct {
            u32 : 18;
            u32 zero_acceleration : 1; // 0x480 bit 18
        };

        struct {
            u32 : 5;
            u32 b480_5 : 1; // 0x480 bits 5, 6, 9: ResetPlayerAI clears them
            u32 b480_6 : 1;
            u32 : 2;
            u32 b480_9 : 1;
            u32 : 1;
            u32 b480_11 : 1; // Action_SetSide clears it on a side change
        };
    };

    u8 pad484[0x560];

    union {
        u32 flags9e4; // 0x9e4

        struct {
            u32 : 7;
            u32 facing_reversed : 1; // 0x9e4 bit 7, ObjOpponentStillThere
        };
    };

    u8 pad9e8[0xa24];

    union {
        u32 flags140c; // 0x140c

        struct {
            u32 : 26;
            u32 portal_enabled : 1;     // 0x140c bit 26, PortalGameObject
            u32 portal_update_room : 1; // 0x140c bit 27, PortalGameObject
        };

        struct {
            u32 flags140c_lo : 24;
            u32 respawnable : 1;       // 0x140c bit 24
            u32 respawn_at_origin : 1; // 0x140c bit 25
        };

        struct {
            u32 : 21;
            u32 predictive_aim : 1; // 0x140c bit 21, EngageBlowup "predictive"
        };

        struct {
            u32 : 29;
            u32 catch_up_forbidden : 1; // 0x140c bit 29
        };

        struct {
            u32 : 30;
            u32 cannot_drop_in : 1; // 0x140c bit 30
        };

        struct {
            u32 : 8;
            u32 keep_weapon_out : 1; // 0x140c bit 8
        };

        struct {
            u32 : 13;
            u32 can_attack : 1; // 0x140c bit 13
        };
    };

    union {
        u32 flags1410; // 0x1410

        struct {
            u32 flags1410_lo : 15;
            u32 doomed_take_damage : 1; // 0x1410 bit 15
            u32 flags1410_hi : 16;
        };

        struct {
            u32 : 9;
            u32 dont_set_stopped : 1; // 0x1410 bit 9
        };

        struct {
            u32 : 28;
            u32 not_with_party : 1; // 0x1410 bit 28
        };

        struct {
            u32 : 25;
            u32 b1410_25 : 1; // 0x1410 bit 25, ResetPlayerAI clears it
        };

        struct {
            u32 : 8;
            u32 dont_move : 1; // 0x1410 bit 8
        };

        struct {
            u32 : 16;
            u32 still_do_take_hit_anim : 1; // 0x1410 bit 16
            u32 : 9;
            u32 invulnerable : 1; // 0x1410 bit 26
        };
    };

    union {
        u32 flags1414; // 0x1414

        struct {
            u32 flags1414_lo : 25;
            u32 item_ignore_los : 1; // 0x1414 bit 25
        };

        struct {
            u32 : 15;
            u32 spline_follow_terrain : 1; // 0x1414 bit 15
        };

        struct {
            u32 : 13;
            u32 ignore_slide_terrain : 1; // 0x1414 bit 13
        };

        struct {
            u32 : 10;
            u32 awkward_shape_override : 1; // 0x1414 bit 10
        };

        struct {
            u32 : 27;
            u32 no_idle_speed : 1; // 0x1414 bit 27
        };

        struct {
            u32 : 8;
            u32 no_time_based_update : 1; // 0x1414 bit 8
        };

        struct {
            u32 : 4;
            u32 can_be_carried : 1; // 0x1414 bit 4
        };

        struct {
            u32 : 26;
            u32 ignore_last_safe_path_pos : 1; // 0x1414 bit 26
        };

        struct {
            u32 : 16;
            u32 use_one_at_once : 1; // 0x1414 bit 16
        };
    };

    union {
        u32 flags1418; // 0x1418

        struct {
            u32 flags1418_lo : 13;
            u32 can_be_mind_controlled : 1; // 0x1418 bit 13
        };

        struct {
            u32 : 22;
            u32 whip_disabled : 1; // 0x1418 bit 22
        };

        struct {
            u32 : 8;
            u32 ignore_phobia : 1; // 0x1418 bit 8
        };

        struct {
            u32 : 7;
            u32 dont_target_others_opponent : 1; // 0x1418 bit 7
        };

        struct {
            u32 : 10;
            u32 deflect_bolts : 1; // 0x1418 bit 10
        };

        struct {
            u32 : 3;
            u32 process_when_deactivated : 1; // 0x1418 bit 3
        };

        struct {
            u32 : 17;
            u32 woozy : 1; // 0x1418 bit 17
        };

        struct {
            u32 : 9;
            u32 can_be_targetted_by_cable : 1; // 0x1418 bit 9
        };
    };

    u8 pad141c[0x22c];
};

struct WORLDINFO_sLij1 {
    u8 pad00[0x53c8];
};

extern struct WORLDINFO_s *WORLD;
extern struct GameObject_s *Player[];
void GizmoPickup_CollectCoin(struct WORLDINFO_s *, struct nuvec_s *, int, int, struct GameObject_s *, int);
typedef void (*GizmoPickup_CollectCoin_fn)(WORLDINFO_sLij1 *world, nuvec_sLij1 *pos, i32 type, i32 variant, GameObject_sLij1 *object,
                                           i32 flags);
extern "C" void SetCoinType(i32 a, void *out);

void FUN_008c0690(char *obj) {
    char buf[0xbc];
    if (netclient == 0 && (*(u32 *)(obj + 0x148) & 0x200)) {
        char *p = ((char **)&Player)[0];
        i32 ea = p && (p[0x1fc] & 0x80);
        i32 eb = ((char **)&Player)[1] && (((char **)&Player)[1][0x1fc] & 0x80);
        if (ea) {
            if (eb) {
                p = ((char **)&Player)[qrand() / 0x8000];
            }
        } else if (eb) {
            p = ((char **)&Player)[1];
        } else {
            return;
        }
        if (p) {
            SetCoinType(*(i16 *)(obj + 0x142), buf);
            ((GizmoPickup_CollectCoin_fn)GizmoPickup_CollectCoin)((*(WORLDINFO_sLij1 **)&WORLD), (nuvec_sLij1 *)(obj + 0x30),
                                                                  *(u8 *)(buf + 0x25), *(u8 *)(buf + 0x16), (GameObject_sLij1 *)p, 1);
        }
    }
}

// from lb1 gameapi/unk_006334f0.cpp
#include <stddef.h>
#include <stdlib.h>

extern i32 netclient;

extern i32 g_unk0105f778;
extern i32 g_unk0105d0f4;
extern u32 g_unk01059b58;

i32 FUN_008bebf0(char *worldLb1, i32 *o1, i32 *o2, i32 *o3, i32 *o4, i32 *o5, i32 *o6, i32 *o7);

struct Cfg00636110 {
    u8 pad00[0xc0];
    u32 f7c; // 0xc0
    u8 padc4[0x40];
    u32 fb4; // 0x104
};

struct Obj00636110 {
    u8 pad00[0x134];
    Cfg00636110 *cfg; // 0x134
};

void SetBonusCoinTarget(Obj00636110 *w) {
    u32 v;
    if ((w->cfg != 0 && (v = w->cfg->fb4) > 0) || (v = g_unk0105f778) != 0) {
        g_unk01059b58 = v;
        return;
    }
    i32 t;
    v = FUN_008bebf0((char *)w, &t, 0, 0, 0, 0, 0, 0);
    g_unk01059b58 = v;
    if (g_unk0105d0f4 != 0 && w->cfg != 0 && (w->cfg->f7c & 0x40000) != 0) {
        v = (u32)t;
        g_unk01059b58 = v;
    }
    if (v > 1000000) {
        g_unk01059b58 = 1000000;
    }
    if (netclient != 0) {
        g_unk01059b58 = 1000000;
    }
}

void FUN_008c0ba0(unsigned char *counts, int a2, int a3, float f4, float f5, float f6) {
    for (int i = 0; i < 4; i++) {
        int idx = ((u8 **)GizmoPickupSys)[1][i];
        for (int j = 0; j < counts[idx]; j++) {
            nuvec_s v;
            MakePartVector(&v, (nuvec_s *)a2, f4);
            ((void (*)(int, int, nuvec_s *, float, float, int))FUN_0048e780)(idx, a3, &v, f5, f6, 1);
        }
    }
}
