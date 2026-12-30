// from lb1 gameapi/gamemessages_unk.cpp

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gamecamera_unk.h"
#include "gamemsg_unk.h"
#include "timer_unk.h"
#include <stdio.h>
#include <string.h>
struct GameObject_s;

typedef struct DETONATOR_s {
    nuvec_s pos; // 0x00
    u32 padc[(0x24 - 0xc) / 4];
    GameObject_s *owner; // 0x24
    u8 pad28;
    u8 flags; // 0x29
    u8 pad2a[0x30 - 0x2a];
    f32 timer;               // 0x30
    GameObject_s *character; // 0x34
    void *node;              // 0x38
    u32 pad3c[(0x5c - 0x3c) / 4];
    u8 f5c; // 0x5c
    u8 pad5d[3];
} DETONATOR_s;

typedef struct DETONATORTYPE_s {
    f32 f00;         // 0x00
    f32 f04;         // 0x04
    u16 u08;         // 0x08
    u16 u0a;         // 0x0a
    i16 light;       // 0x0c
    u16 u0e;         // 0x0e
    u32 v10[3];      // 0x10
    u16 pad1c;       // 0x1c
    u16 u1e;         // 0x1e
    u16 u20;         // 0x20
    u16 u22;         // 0x22
    u16 u24;         // 0x24
    u16 u26;         // 0x26
    i16 u28;         // 0x28
    u16 u2a;         // 0x2a
    char name[0x10]; // 0x2c
    u32 u3c;         // 0x3c
} DETONATORTYPE;

typedef struct DETONATORSYS_s {
    DETONATOR_s *detonators;
    // 0x00
    DETONATORTYPE bombs[3];
    u8 padc4[0xc8 - 0xc4];
    i16 param_c8;
    // 0xc8
    i16 param_ca;
    // 0xca
    i16 param_cc;
    // 0xcc
    i16 param_ce;
    // 0xce
    void (*callback)(DETONATOR_s *, float &);
    u8 padd4[0x144 - 0xd4];
    // 0x04, 0x40 each (GetBombLight shl 6, bound 0xc5)
    u8 count;
    // 0xc4
    u8 bomb_count; // 0xd0
} DETONATORSYS_s;

f32 g_unk00960f94 = 0.3f;

DETONATORSYS_s *Detonator = 0;

struct nuhspecial_s;
struct nuhspecial_s;
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

i16 Detonators_GetBombLight(i16 bomb) {
    if (Detonator != 0 && bomb >= 0 && bomb < Detonator->bomb_count) {
        return Detonator->bombs[bomb].light;
    }
    return -1;
}

void Detonators_Reset() {
    if (Detonator != 0) {
        memset(Detonator->detonators, 0, Detonator->count * sizeof(DETONATOR_s));
    }
}

extern CHEAT_s g_unk00dfb180[74];
extern i32 g_unk00960b00;
i32 Cheat_IsOn(CHEAT_s *cheat);

// What FindFreeSlot reads of the thrower: obj->p54->p24->b236.
struct DETTHROWER_s {
    u8 pad0[0x54];

    struct {
        u8 pad0[0x24];

        struct {
            u8 pad0[0x236];
            i8 detonator_type; // 0x236
        } *p24;
    } *p54;
};

// close: orig loads obj into ebx before the Detonator test; ours after it.
static DETONATOR_s *Detonator_FindFreeSlot(GameObject_s *obj) {
    if (Detonator != 0) {
        i32 type = ((DETTHROWER_s *)obj)->p54->p24->detonator_type;
        i16 max;
        if (Cheat_IsOn(&g_unk00dfb180[g_unk00960b00]) && type == 0) {
            max = type + 6;
        } else {
            max = type == 2.0f ? 1 : 3;
        }
        i32 limit = max;
        i32 owned = 0;
        i32 slot = -1;
        for (i32 i = 0; i < Detonator->count; i++) {
            DETONATOR_s *det = &Detonator->detonators[i];
            if (det->flags & 1) {
                if (det->owner == obj && ++owned == limit) {
                    return 0;
                }
            } else if (slot == -1) {
                slot = i;
            }
        }
        if (slot != -1) {
            return &Detonator->detonators[slot];
        }
    }
    return 0;
}

DETONATOR_s *Detonator_FindNearest(nuvec_s *pos, float range, GameObject_s *owner) {
    DETONATOR_s *best = 0;
    if (Detonator != 0) {
        DETONATOR_s *d = Detonator->detonators;
        f32 best_dist = range != 0.0f ? range * range : 1.0e9f;
        for (i32 i = 0; i < Detonator->count; i++, d++) {
            if ((d->flags & 1) && (owner == 0 || d->owner == owner)) {
                f32 dist = NuVecDistSqr(pos, &d->pos, 0);
                if (dist < best_dist) {
                    best_dist = dist;
                    best = d;
                }
            }
        }
    }
    return best;
}

DETONATOR_s *Detonator_FindOldest(GameObject_s *owner, f32 range) {
    DETONATOR_s *oldest = 0;
    if (Detonator != 0) {
        f32 oldest_time = -1.0f;
        DETONATOR_s *d = Detonator->detonators;
        for (i32 i = 0; i < Detonator->count; i++, d++) {
            if ((d->flags & 1) && d->owner == owner && d->timer > oldest_time) {
                if (!(range > 0.0f) || (d->flags & 2) ||
                    !(NuVecDistSqr((nuvec_s *)((char *)d + 0xc), (nuvec_s *)((char *)owner + 0x1ff0), 0) > range)) {
                    oldest_time = d->timer;
                    oldest = d;
                }
            }
        }
    }
    return oldest;
}

DETONATOR_s *Detonator_FindCharacterDetonator(GameObject_s *character) {
    if (Detonator != 0) {
        DETONATOR_s *list = Detonator->detonators;
        DETONATOR_s *det = list;
        for (i32 i = 0; i < Detonator->count; i++, det++) {
            if ((det->flags & 1) && list[i].character == character) {
                return &list[i];
            }
        }
    }
    return 0;
}

struct DetDrawWorld {
    u8 pad00[0x12c - 0x0];
    i32 f12c;
    u8 pad130[0x34c - 0x130];
    struct DetDrawSpecial *specials;
    u8 pad350[0x2b08 - 0x350]; // 0x2b04
};

struct DetDrawSpecial {
    u8 pad_pad0[0x4];
    u8 pad0[0x8];
    u8 fe; // 0x0e
    u8 pad_padf[0x6];
    u8 padf;
};

// The flag byte at DETONATOR_s +0x29: bit 1 holds the last draw result.
struct DetDrawFlags {
    u8 b0 : 1;
    u8 drawn : 1;
};

struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;

struct Unk5d5f70P {
    u8 pad00[0x1ff0 - 0x0];
    NUVEC pos;
    u8 pad1ffc[0x212c - 0x1ffc];
    f32 f1dc;
};

struct Unk5d5f70Obj {
    char pad0[0x2c];
    u16 angle;
    char pad2e[6];
    Unk5d5f70P *p;
    i32 FUN_0087b7e0();
};

extern "C" i32 NewRayCastScaleYMask(NUVEC *position, NUVEC *movement, f32 radius, f32 scale_y, i32 scan_flags, u32 terrain_mask, i32 unk);

// from lb1 gameapi/unk_005d5590.cpp
#include <xmmintrin.h>
struct Unk_GameObject54;

struct nuvec_sLb1;
struct numtx_s;

typedef struct nuvec_sLb1 {
    f32 x;
    f32 y;
    f32 z;
} NUVECLb1;

typedef struct nuvec_sLb1 NUVECLb1;
struct GameObject_s;

typedef struct DETONATOR_sLb1 {
    nuvec_sLb1 pos; // 0x0
    u8 pad0c[0x18];
    GameObject_s *owner; // 0x24
    u8 pad28;            // 0x28
    u8 flags;            // 0x29
    u8 pad2a[0xa];
    GameObject_s *character; // 0x34
    void *node;              // 0x38
    u8 pad3c[0x24];
} DETONATOR_sLb1;

typedef struct DETONATORTYPE_sLb1 {
    u8 pad00[0x26];
    i16 u26; // 0x26
    u8 pad28[0x14];
    void *callback; // 0x3c
} DETONATORTYPELb1;

typedef struct DETONATORSYS_sLb1 {
    u8 pad00[0x80];
    DETONATOR_sLb1 *detonators; // 0x80
    DETONATORTYPELb1 bombs[3];  // 0x84
    u8 count;                   // 0x144
    u8 pad145[0x3];
    i16 param_c8; // 0x148
    u8 pad14a[0x6];
    void (*callback)(DETONATOR_sLb1 *, float &); // 0x150
} DETONATORSYS_sLb1;

struct APIDEBRISSYS_sLb1 {
    u8 pad00[0xc];
};

typedef struct partdebrissys_sLb1 {
    u8 pad00[0xc];
} PARTDEBRISSYSLb1;

typedef struct GAMECAMERA_sLb1 {
    u8 pad00[0x240];
} GAMECAMERALb1;

extern struct GAMECAMERA_s *GameCam;

struct GameObject_s {
    u8 pad00[0x54];
    Unk_GameObject54 *p54; // 0x54
    u8 pad58[0x184];
    f32 radius; // 0x1dc
    u8 pad1e0[0x18];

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

extern struct DETONATORSYS_s *Detonator;
void GameAudio_PlaySfx(int, struct nuvec_s *, int, int);
typedef void (*GameAudio_PlaySfx_fn)(i32 sfx, nuvec_sLb1 *position, i32 flags, i32 volume);
void FUN_0078ed80(f32 a, f32 b, i32 c, i32 d);
void GameCam_NewShake(struct GAMECAMERA_s *, float, float, float, int);
typedef void (*GameCam_NewShake_fn)(GAMECAMERA_sLb1 *camera, f32 amount, f32 duration, f32 speed);

struct DETWORLD_s {
    u8 pad00[0x138];
    void *debris;      // 0x138
    void *part_debris; // 0x13c
    u8 pad140[0x5140];
    void *antinode_sys; // 0x5280
};

struct EXPLOSION;
struct EXPLOSION *AddExplosion(struct nuvec_s *, float, float, struct GameObject_s *, int, int, int);
typedef EXPLOSION *(*AddExplosion_fn)(nuvec_sLb1 *position, float radius, float strength, GameObject_s *object, i32 effect, i32 flags,
                                      i32 b);
void FUN_008eb690(int, struct nuvec_s *, int);
typedef i32 (*FUN_008eb690_fn)(APIDEBRISSYS_sLb1 *system, i32 type, nuvec_sLb1 *position);
void AddPartDebris(struct partdebrissys_s *, int, struct nuvec_s *);
typedef void (*AddPartDebris_fn)(partdebrissys_sLb1 *sys, i32 index, nuvec_sLb1 *position);
i32 KillGameObject(GameObject_s *obj, i32 a, i32 b);
void GameAntinode_UnregisterAntiNode(void *system, void *node);
extern void (*g_unk01059be0)(GameObject_s *object);

void Detonator_Explode(DETWORLD_s *world, struct DETONATOR_s *det_, i32 clear_char) {
    DETONATOR_sLb1 *det = (DETONATOR_sLb1 *)det_;
    if (world != 0 && det != 0) {
        nuvec_sLb1 *pos;
        i32 i;
        i16 sfx;
        i32 type;
        f32 radius;
        EXPLOSION *explosion;
        GameObject_s *character;

        if (clear_char != 0) {
            det->character = 0;
        }
        if ((*(void (*(*))(DETONATOR_sLb1 *det)) & g_unk01059be0) != 0) {
            (*(void (*(*))(DETONATOR_sLb1 *det)) & g_unk01059be0)(det);
        }
        pos = (nuvec_sLb1 *)((u8 *)det + 0xc);
        for (i = 0; i < 3; i++) {
            ((FUN_008eb690_fn)FUN_008eb690)((APIDEBRISSYS_sLb1 *)world->debris, (&(*(DETONATORSYS_sLb1 **)&Detonator)->param_c8)[i], pos);
        }
        ((AddPartDebris_fn)AddPartDebris)((partdebrissys_sLb1 *)world->part_debris,
                                          *(i16 *)((u8 *)(*(DETONATORSYS_sLb1 **)&Detonator) + 0xce), pos);
        FUN_0078ed80(1.0f, 0.1f, 0, 0);
        sfx = (*(DETONATORSYS_sLb1 **)&Detonator)->bombs[det->pad28].u26;
        if (sfx >= 0) {
            ((GameAudio_PlaySfx_fn)GameAudio_PlaySfx)(sfx, (nuvec_sLb1 *)det, 0, 0);
        }
        ((GameCam_NewShake_fn)GameCam_NewShake)((*(GAMECAMERA_sLb1 **)&GameCam), 1.0f, 1.0f, 1.0f);
        radius = 0.75f;
        if ((*(DETONATORSYS_sLb1 **)&Detonator)->callback != 0) {
            (*(DETONATORSYS_sLb1 **)&Detonator)->callback(det, radius);
        }
        type = det->pad28;
        if ((f64)type != 2.0) {
            explosion = ((AddExplosion_fn)AddExplosion)(pos, radius, 0.5f, 0, -1, 0x20067, type);
        } else {
            explosion = ((AddExplosion_fn)AddExplosion)(pos, radius, 0.5f, 0, -1, 0x4061, type);
        }
        *((u8 *)explosion + 0x33) = *((u8 *)det + 0x5c);
        det->flags &= 0xfe;
        det->owner = 0;
        if (det->node != 0) {
            GameAntinode_UnregisterAntiNode(world->antinode_sys, det->node);
            det->node = 0;
        }
        character = det->character;
        if (character != 0) {
            if ((*(u32 *)((u8 *)character + 0x4c) & 0x2000) != 0 && *((u8 *)character + 0x6e) == 0) {
                if ((f64)det->pad28 == 2.0) {
                    ((AddExplosion_fn)AddExplosion)(pos, radius, 0.5f, 0, -1, 0x4061, det->pad28);
                    KillGameObject(det->character, 2, 0);
                } else {
                    KillGameObject(character, 1, 1);
                }
            }
            det->character = 0;
        }
    }
}

i32 Unk5d5f70Obj::FUN_0087b7e0() {
    NUVEC b;
    NUVEC a;
    i32 z = 0;
    a = p->pos;
    b.x = b.y = 0.0f;
    b.z = p->f1dc + 0.1f;
    NuVecRotateY(&b, &b, angle);
    if (NewRayCastScaleYMask(&a, &b, 0.0f, 1.0f, z, z, 0xffff)) {
        z = 1;
    }
    IgnoreWallSplines = 0;
    return z;
}

struct DetDrawOwner {
    u8 pad00[0x18c0 - 0x0];
    f32 f126c;
    u8 pad18c4[0x1a3c - 0x18c4];
    u32 flags_130c; // 0x130c
};

i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *m);

void FUN_0087b870() {
    if (Detonator != 0) {
        DETONATOR_s *d = Detonator->detonators;
        f32 mtx[16];
        for (i32 i = 0; i < Detonator->count; i++, d++) {
            d->flags &= 0xfd;
            if ((d->flags & 1) && d->pad28 <= Detonator->bomb_count) {
                if ((i16)Detonator->bombs[d->pad28].u0a >= 0) {
                    NuMtxSetRotationY((numtx_s *)mtx, *(u16 *)((u8 *)d + 0x2c));
                    NuMtxRotateZ((numtx_s *)mtx, *(u16 *)((u8 *)d + 0x2e));
                    NuMtxRotateX((numtx_s *)mtx, *(u16 *)((u8 *)d + 0x2a));
                    NuMtxTranslate((numtx_s *)mtx, (nuvec_s *)d);
                    NuSpecialDrawAt((nuhspecial_s *)(&((DetDrawWorld *)WORLD)->specials[(i16)Detonator->bombs[d->pad28].u0a]),
                                    (numtx_s *)mtx);
                    NuMtxPreTranslate((numtx_s *)mtx, (nuvec_s *)&Detonator->bombs[d->pad28].v10);
                }
                if (GameTimer.update_count % 6 < 3 &&
                    (d->timer >= Detonator->bombs[d->pad28].f00 ||
                     (d->owner != 0 && *((u8 *)d->owner + 0x6e) == 0 && ((DetDrawOwner *)d->owner)->f126c >= g_unk00960f94))) {
                    u16 l = Detonator->bombs[d->pad28].light;
                    if (l != 0xffff) {
                        if (((DetDrawWorld *)WORLD)->specials[(i16)l].fe != 0) {
                            u8 c = NuSpecialDrawAt((nuhspecial_s *)(&((DetDrawWorld *)WORLD)->specials[(i16)l]), (numtx_s *)mtx);
                            ((DetDrawFlags *)&d->flags)->drawn = c;
                            i16 sfx = Detonator->bombs[d->pad28].u22;
                            if (sfx >= 0) {
                                GameAudio_PlaySfx(sfx, (nuvec_s *)d, 0, 0);
                            }
                            if (d->owner != 0) {
                                ((DetDrawOwner *)d->owner)->flags_130c |= 0x100000;
                            }
                        }
                    }
                } else {
                    u16 l = Detonator->bombs[d->pad28].u0e;
                    if (l != 0xffff) {
                        if (((DetDrawWorld *)WORLD)->specials[(i16)l].fe != 0) {
                            u8 c = NuSpecialDrawAt((nuhspecial_s *)(&((DetDrawWorld *)WORLD)->specials[(i16)l]), (numtx_s *)mtx);
                            ((DetDrawFlags *)&d->flags)->drawn = c;
                        }
                    }
                }
            }
        }
    }
}

struct nuvec_s;
struct WORLDINFO_s;
