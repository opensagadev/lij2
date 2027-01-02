// from lb1 batman/gameai_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
struct AiAlertPacket;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct AIPATHCNX_s;

typedef struct AIPATHINFO_s {
    u8 pad00[0x4];
    AIPATHCNX_s *connection; // 0x4
    u8 pad08[0x6];

    union {
        u16 flags_word; // 0x0e

        struct {
            u16 on_path : 1;
            u16 was_on_path : 1;
            u16 route_checked : 1;
            u16 narrow_path : 1;
        };

        u8 flags;
    };

    f32 distance; // 0x10
    u8 pad14[0x8];
} AIPATHINFO;

struct Unk_GameObject54_24 {
    u8 pad00[0x13c];

    union {
        u32 flags13c; // 0x13c, ability bits (Condition_HasAbility)
        u8 b13c;      // 0x13c low byte

        struct {
            u32 : 3;
            u32 no_tiptoe : 1; // 0x13c bit 3
            u32 : 3;
            u32 dont_move_character : 1; // 0x13c bit 7
            u32 : 4;
            u32 b13c_12 : 1; // 0x13c bit 12
            u32 : 8;
            u32 four_point_suspension : 1; // 0x13c bit 21
            u32 : 9;
            u32 b13c_31 : 1; // 0x13c bit 31
        };
    };

    u8 pad140[0x4];

    union {
        u32 flags144; // 0x144
        u8 b144;      // 0x144 low byte

        struct {
            u8 pad144[2];
            u8 b146; // 0x146
        };

        struct {
            u32 : 3;
            u32 b144_3 : 1; // 0x144 bit 3
        };
    };

    union {
        u32 flags148; // 0x148
        u8 b148;      // 0x148 low byte

        struct {
            u32 : 29;
            u32 on_rails : 1; // 0x148 bit 29
        };
    };

    union {
        u32 flags14c; // 0x14c, 0x10000000 = Condition_GotGun override
        u8 b14c;      // 0x14c low byte

        struct {
            u32 : 21;
            u32 b14c_21 : 1; // 0x14c bit 21
            u32 : 3;
            u32 b14c_25 : 1; // 0x14c bit 25
        };
    };

    u8 pad150[0xe8];
};

struct Unk_GameObject54 {
    u8 pad00[0x4];

    union {
        u32 model_flags; // 0x04
        u8 b4;           // 0x04 low byte

        struct {
            u32 : 5;
            u32 protocol : 1; // 0x04 bit 5
            u32 : 7;
            u32 vehicle : 1; // 0x04 bit 13
        };
    };

    u8 pad08[0x1c];
    Unk_GameObject54_24 *p24; // 0x24
    u8 pad28[0x18];
};

struct GameObject_s {
    u8 pad00[0x54];
    Unk_GameObject54 *p54; // 0x54
    u8 pad58[0x4];
    nuvec_s position; // 0x5c
    u8 pad68[0x18];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0x16c];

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

    u8 pad200[0x30];
    f32 view_distance;           // 0x230
    f32 hear_distance;           // 0x234
    f32 max_view_height;         // 0x238
    f32 min_view_height;         // 0x23c
    f32 ai_visibility_extension; // 0x240
    u8 pad244[0x2c];

    union {
        u64 mask270; // 0x270, bit per object (RemoveGameObject)

        struct {
            i32 awareness;      // 0x270
            i32 seen_opponents; // 0x274
        };
    };

    u8 pad278[0x18];

    union {
        u8 process290[0x3c8 - 0x290]; // 0x290  AISCRIPTPROCESS_s

        struct {
            u32 u290;          // 0x290
            u8 *script294;     // 0x294
            void *ai_state;    // 0x298
            void *action_node; // 0x29c
            void *next_state;  // 0x2a0
            f32 f2a4;          // 0x2a4
            u8 pad2a8[0x2b4 - 0x2a8];
            f32 script_timer; // 0x2b4
            u8 pad2b8[0x2e4 - 0x2b8];
            u32 active_refs[4];                      // 0x2e4
            u32 u2f4;                                // 0x2f4
            u8 action_data_1;                        // 0x2f8
            u8 action_data_2;                        // 0x2f9
            u16 action_data_6;                       // 0x2fa
            void *action_data_3;                     // 0x2fc
            f32 action_data_4;                       // 0x300
            f32 action_data_5;                       // 0x304
            nuvec_s script_action_position;          // 0x308
            AIPATHINFO script_destination_path_info; // 0x314
            f32 action_timer;                        // 0x330
            i32 ai_area;                             // 0x334
            void *ai_locator;                        // 0x338
            void *locator_set;                       // 0x33c
            u8 pad340[0x344 - 0x340];
            u8 creature_set; // 0x344
            u8 pad345[0x358 - 0x345];
            void *takeover_script_link;         // 0x358
            void *alternate_processor;          // 0x35c
            GameObject_s *ai_owner;             // 0x360 (process290 + 0xd0), AddGameObject
            void *nearest_opponent;             // 0x364
            f32 nearest_opponent_metric;        // 0x368
            void *pending_nearest_opponent;     // 0x36c
            f32 pending_nearest_metric;         // 0x370
            void *ai_opponent;                  // 0x374
            f32 ai_opponent_metric;             // 0x378
            void *pending_opponent;             // 0x37c
            f32 pending_opponent_metric;        // 0x380
            GameObject_s *dont_avoid_character; // 0x384
            nuvec_s creature_origin;            // 0x388
            nuvec_s movement_destination;       // 0x394
            f32 movement_stopping_distance;     // 0x3a0
            nuvec_s movement_position;          // 0x3a4
            f32 mover_height;                   // 0x3b0
            i16 s3b4;                           // 0x3b4, ResetPlayerAI: -1
            i16 s3b6;                           // 0x3b6, ResetPlayerAI: -1
            i16 s3b8;                           // 0x3b8, ResetPlayerAI: -1
            u8 pad3ba[0x3c0 - 0x3ba];
            u64 route_mask; // 0x3c0
        };
    };

    u8 pad3c8[0xb8];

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

    u8 pad484[0x557];
    char character_context; // 0x9db
    u8 pad9dc[0x8];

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

    u8 pad1314[0xc4];
    GameObject_s *alert_target; // 0x13d8
    u8 pad13dc[0x30];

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

    u8 pad141c[0x1cc];
    GameObject_s *opponent; // 0x15e8
    u8 pad15ec[0x5c];
};

extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;

struct AIPATHCNX_s {
    u8 pad00[0x10];
    u8 node_indices[2]; // 0x10
    u8 pad12[0x6];
    f32 distance; // 0x18
    u8 pad1c[0xc];
};

struct nuvec_s;
typedef struct nuvec_s NUVEC;
struct AiAlertObj;

struct AiAlertObj {
    AiAlertObj *owner; // 0x0, the object itself
    AiAlertPacket *ai; // 0x4
    char pad8[0x54 - 8];

    struct {
        char pad0[4];
        u32 : 19;
        u32 untargetable : 1; // 0x4 bit 19
        u32 : 12;
        char pad8[0x24 - 8];

        struct {
            char pad0[0x13c];
            u32 flags;
        } *p;
    } *p54;

    char pad58[0x5c - 0x58];
    nuvec_s position; // 0x5c
    char pad68[0x80 - 0x68];
    nuvec_s collision_position; // 0x80
    char pad8c[0x1f8 - 0x8c];
    u32 flags1f8;

    union {
        u32 flags1fc;

        struct {
            u32 : 7;
            u32 is_player : 1; // 0x1fc bit 7
            u32 : 4;
            u32 is_character : 1; // 0x1fc bit 12
            u32 : 19;
        };
    };

    char pad200[0x230 - 0x200];
    f32 view_distance;           // 0x230
    f32 hear_distance;           // 0x234
    f32 max_view_height;         // 0x238
    f32 min_view_height;         // 0x23c
    f32 ai_visibility_extension; // 0x240
    char pad244[0x259 - 0x244];
    u8 object_id; // 0x259
    char pad25a[0x270 - 0x25a];
    u64 awareness; // 0x270
    char pad278[0x9db - 0x278];
    u8 character_context; // 0x9db
    char pad9dc[0x13c8 - 0x9dc];
    u64 seen_opponents;       // 0x13c8
    u64 excluded_opponents;   // 0x13d0
    AiAlertObj *alert_target; // 0x13d8
    f32 alert_timer;          // 0x13dc
    char pad13e0[0x140c - 0x13e0];
    u32 : 15;
    u32 made_noise : 1; // 0x140c bit 15
    u32 : 12;
    u32 players_only : 1; // 0x140c bit 28
    u32 : 2;
    u32 sees_hidden : 1; // 0x140c bit 31
    u32 : 2;
    u32 prefers_players : 1; // 0x1410 bit 2
    u32 : 2;
    u32 cannot_be_seen : 1; // 0x1410 bit 5
    u32 : 26;
    char pad1414[4];
    u32 : 7;
    u32 shares_opponents : 1; // 0x1418 bit 7
    u32 : 24;
    char pad141c[0x15b0 - 0x141c];
    i16 id; // 0x15b0
    char pad15b2[0x15b6 - 0x15b2];
    i16 portal_room; // 0x15b6
    char pad15b8[0x15e8 - 0x15b8];
    AiAlertObj *forced_opponent; // 0x15e8
};

typedef struct AREADATA_s {
    u8 pad00[0x7c];
    u32 flags; // 0x7c
    u8 pad80[0x3c];
} AREADATA;

typedef struct climb_slot_s {
    // size 0x20
    nuvec_s normal;
    f32 impact_x;            // 0xc
    f32 impact_z;            // 0x10
    AIPATHCNX_s *connection; // 0x14
    u8 pad18[0x4];
    u32 flags; // 0x1c
} CLIMB_SLOT;

typedef struct climb_system_s {
    // size 0x8
    struct climb_slot_s *objects;
    u16 count; // 0x4
    u8 pad06[0x2];
} CLIMB_SYSTEM;

struct GameObject_s;

typedef struct LEVELDATA_s {
    u8 pad00[0x64];
    u32 flags; // 0x64
    u8 pad68[0xe8];
} LEVELDATA;

struct WORLDINFO_s {
    u8 pad00[0x11c];
    u8 reset_flags; // 0x11c
    u8 pad11d[0xf];
    struct LEVELDATA_s *current_level; // 0x12c
    struct AREADATA_s *area;           // 0x130
    u8 pad134[0x29a4];
    u8 *rooms_visible_ptr; // 0x2ad8
    u8 pad2adc[0x28ec];
};

extern WORLDINFO_s *WORLD;
extern GameObject_s *Player[8];
extern "C++" i32 Unk_00920730(char *obj);

i32 FUN_00497a80(char *obj) {
    if (obj != NULL && *(f32 *)(obj + 0x18d8) > 0.0f && Unk_00920730(obj) != 0) {
        return 1;
    }
    return 0;
}

extern f32 g_alertConstA;
extern f32 g_alertConstB;
extern nuvec_s g_unk009c5fc8;
extern AiAlertObj *g_alertObjA;
extern f32 g_unk009c5ffc;
extern nuvec_s g_alertPosB;
extern AiAlertObj *g_alertObjB;
extern f32 g_alertTimerB;

struct Unk443cf0Obj {
    struct Inner {
        char pad0[0x140c];
        u32 f140c;
        char pad1410[0x1464 - 0x1410];
        f32 f1464;
        char pad1468[4];
        f32 f146c;
    };

    struct Mid {
        char pad0[0x2c];

        struct {
            char pad0[0x14c];
            u32 f14c;
        } *p24;
    };

    Inner *p0;
    char pad4[0x1fcc];
    Mid *p54;
    char pad58[0x1f8 - 0x58];
    u32 f1f8;
    u32 f1fc;
    char pad200[0x234 - 0x200];
    f32 f234;
    char pad238[0x259 - 0x238];
    u8 f259;
};

struct Unk443cf0World {
    u8 pad00[0x218];

    struct {
        u32 a;
        u32 b;
        u64 mask;
    } *f29d0;
};

extern i32 party_under_cover;

i32 FUN_00497ac0(Unk443cf0Obj *a, Unk443cf0Obj *b, f32 dist, u64 mask, f32 dx, f32 dz) {
    if (party_under_cover != 0 && !(a->p54->p24->f14c & 0x400) && !(b->p54->p24->f14c & 0x400) && !(a->p0->f140c & 0x80000000) &&
        !(b->p0->f140c & 0x80000000) && (!(a->f1f8 & 0x400) || !(b->f1f8 & 0x400))) {
        return 0;
    }
    if (((1ULL << b->f259) & mask) != 0) {
        return 1;
    }
    if ((((u64 *)((Unk443cf0World *)WORLD)->f29d0)[a->f259 + 1] & (1ULL << b->f259)) == 0) {
        return 0;
    }
    if (a->f1fc & 0x800) {
        return 1;
    }
    f32 dot = a->p0->f1464 * dx + a->p0->f146c * dz;
    if (dot >= 0.0f) {
        return 1;
    }
    if (dist < a->f234 && (b->p0->f140c & 0x8000)) {
        return 1;
    }
    return 0;
}

void AlertSurroundingCreatures(GameObject_s *object, nuvec_s *pos, int flag) {
    AiAlertObj *obj = (AiAlertObj *)object;
    if (obj != 0) {
        if (!(obj->flags1fc & 1) || !(obj->flags1fc & 0x2000) || (obj->p54->p->flags & 0x8000)) {
            return;
        }
        if (flag != 0) {
            g_alertObjB = obj;
            g_alertPosB = *pos;
            g_alertTimerB = g_alertConstB;
        }
        if (obj->flags1f8 & 5) {
            return;
        }
    }
    g_alertObjA = obj;
    g_unk009c5fc8 = *pos;
    g_unk009c5ffc = g_alertConstA;
}

extern GameObject_s *player;

struct Ai445230Data {
    u8 pad00[0x10];
    u32 f4; // 0x10
};

struct Ai445230Obj {
    u8 pad00[0x48];
    u32 flags1f8; // 0x48
    u32 flags1fc; // 0x4c
    u8 pad50[0x1e];
    u8 dead;      // 0x6e
    u8 object_id; // 0x6f
    u8 pad70[0x114];
    void *opponent;              // 0x184
    f32 opponent_metric;         // 0x188
    void *nearest_opponent;      // 0x18c
    f32 nearest_opponent_metric; // 0x190
    void *pending_nearest;       // 0x194
    f32 pending_nearest_metric;  // 0x198
    void *pending_opponent;      // 0x19c
    f32 pending_opponent_metric; // 0x1a0
    u8 pad1a4[0x110];
    u32 ai_flags; // 0x2b4
    u8 pad2b8[0x14b0];
    void *takeover_source; // 0x1768
    u8 pad176c[0x540];
    u64 seen_opponents; // 0x1cac
    u8 pad1cb4[0xc];
    void *alert_target; // 0x1cc0
    u8 pad1cc4[0x34];
    u32 flags1410; // 0x1cf8
    u8 pad1cfc[0x188];
    Ai445230Data *disguise; // 0x1e84
    u8 pad1e88[0x148];
    Ai445230Data *data; // 0x1fd0
    u8 pad1fd4[0x25c];
    u64 awareness; // 0x2230
};

extern i32 FreePlay;
extern i32 lb1_var_00936e34;
extern i32 party_cant_be_under_cover;

static __forceinline u32 AiBaddieFlags(Ai445230Data *data) {
    if (data != NULL) {
        return data->f4 & 0x204;
    }
    return 0;
}

static __forceinline u32 AiObjBaddieFlags(Ai445230Obj *obj) {
    if (obj != NULL) {
        return obj->data->f4 & 0x204;
    }
    return 0;
}

// from saga-pc legogame/gameai.cpp
#include <new>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <float.h>
#include <stdio.h>
struct nuhspecial_s;
f32 NuVecDist(NUVEC *v0, NUVEC *v1, NUVEC *dist);
struct AIPACKET;
struct AISYS;
struct APIOBJECT;
struct gameobject_s;
extern NUVEC g_unk009c5fc8;
extern f32 g_unk009c5ffc;
extern i32 nbaddies_can_see_players;

extern "C" void GameCreatureOpponentSelection(struct AISYS *, i32, struct APIOBJECT **, i32, struct APIOBJECT **, i32, struct APIOBJECT **,
                                              u64, f32);

extern struct AiAlertObj *g_alertObjA;
typedef struct AISYS AISYS;

struct AISYS {
    u8 pad00[0x1719];
    u8 goody_idx;    // 0x1719
    i16 reset_flags; // 0x171a
};

typedef i32 AIFINDALTERNATIVESPECIALOBJECT(AISYS *systemTcs, struct nuhspecial_s *special);
struct WORLDINFO_sTcs;

typedef struct animpacket_s {
    u8 pad00[0x1fac];
    u8 flags; // 0x1fac
    u8 pad1fad[0x3];
} ANIMPACKET;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct PLAYERCHARACTERCONFIG;
struct characterdata_s;
typedef struct AIPACKET AIPACKET;

typedef struct APIOBJECTSYS {
    u8 pad00[0x4];
    struct gameobject_s *objects; // 0x4
    u64 line_of_sight[64];        // 0x8
    u8 pad208[0x8];

    union { // size 0x8

        struct {                   // size 0x8
            u8 flags;              // 0x210
            u8 state_211[3];       // 0x211
            u8 unknown_214_b[0x4]; // 0x214
        };

        struct {            // size 0x4
            u32 flags_word; // 0x210
        };
    }; // 0x210
} APIOBJECTSYS;

#define APIOBJECT_SIDE_BADDIE 0x1
#define APIOBJECT_SIDE_NEUTRAL 0x4
#define APIOBJECT_PREFERS_PLAYERS 0x40000000
#define APIOBJECT_MADE_NOISE 0x800
#define APIOBJECT_CANNOT_BE_SEEN 0x2
#define CHARACTER_CONTEXT_STUNNED 90
#define AIPACKET_OPPONENT_IS_A_THREAT 0x800
#define AIPACKET_PENDING_OPPONENT_IS_A_THREAT 0x1000
#define AIPACKET_DRAWS_ATTENTION 0x4000
#define AIPACKET_NEEDS_LINE_OF_SIGHT 0x20000

struct AIPACKET {
    u8 pad00[0xd0];
    struct gameobject_s *owner;                 // 0xd0
    struct APIOBJECT *nearest_opponent;         // 0xd4
    f32 nearest_opponent_metric;                // 0xd8
    struct APIOBJECT *pending_nearest_opponent; // 0xdc
    f32 pending_nearest_metric;                 // 0xe0
    struct APIOBJECT *opponent;                 // 0xe4
    f32 opponent_metric;                        // 0xe8
    struct APIOBJECT *pending_opponent;         // 0xec
    f32 pending_opponent_metric;                // 0xf0
    u8 padf4[0xf4];

    union { // size 0x4
        u32 flags;

        struct {                // size 0x4
            u8 flags_low;       // 0x1e8
            u8 selection_flags; // 0x1e9
            u8 route_flags;     // 0x1ea
            u8 priority_flags;  // 0x1eb
        };

        struct {                        // size 0x4
            u32 : 9;                    // 0x1e8:0
            u32 circle_clockwise : 1;   // 0x1e8:9
            u32 : 5;                    // 0x1e8:10
            u32 antinode_clockwise : 1; // 0x1e8:15
            u32 : 16;                   // 0x1e8:16
        };
    }; // 0x1e8

    u8 pad1ec[0x20];
};

typedef struct APIOBJECT {
    u8 pad00[0x14];
    NUVEC position; // 0x14
    u8 pad20[0x2c];

    union { // size 0x4
        u32 flags_low;

        struct {                       // size 0x4
            u32 : 7;                   // 0x1fc:0
            u32 player_controlled : 1; // 0x1fc:7
            u32 : 9;                   // 0x1fc:8
            u32 ignore_antinodes : 1;  // 0x1fc:17
            u32 : 14;                  // 0x1fc:18
        };
    }; // 0x1fc

    u8 pad50[0x1f];
    u8 object_id; // 0x6f
    u8 pad70[0x8];
    u64 awareness; // 0x78
    u8 pad80[0x1efc];
    // size 0x2b8
    struct gameobject_s *owner;
    AIPACKET *ai; // 0x1f80
    u8 pad1f84[0x4c];
    struct characterdata_s *character_data; // 0x1fd0
    u8 pad1fd4[0x1c];
    NUVEC collision_position; // 0x1ff0
    u8 pad1ffc[0x14c];
    f32 ai_visibility_extension; // 0x2148
    u8 pad214c[0x30];
    f32 view_distance;   // 0x217c
    f32 hear_distance;   // 0x2180
    f32 max_view_height; // 0x2184
    f32 min_view_height; // 0x2188
} APIOBJECT;

#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERPACKET {
    u8 pad00[0xf1];
    i8 character_context; // 0xf1
    u8 padf2[0x696];
} PLAYERPACKET;

typedef struct gameobject_s {
    u8 pad00[0x14];
    NUVEC position; // 0x14
    u8 pad20[0x28];

    union { // size 0x4
        u32 flags_1f8;

        struct {                        // size 0x4
            u32 : 10;                   // 0x01f8:0
            u32 creature : 1;           // 0x01f8:10 (APIOBJECT_CREATURE)
            u32 : 7;                    // 0x01f8:11
            u32 network_controlled : 1; // 0x01f8:18 (moved by MovePlayer_NETWORK)
        };
    }; // 0x01f8

    union { // size 0x4
        u8 flags_1fc;
        u16 flags_1fc_half;
        u32 flags_1fc_word;

        struct {                      // size 0x4
            u32 : 12;                 // 0x01fc:0
            u32 character : 1;        // 0x01fc:12 (APIOBJECT_FLAG_CHARACTER)
            u32 flags_1fc_bit_13 : 1; // 0x01fc:13
            u32 in_jump_context : 1;  // 0x01fc:14 (character_context is CHARACTER_CONTEXT_JUMP)
        };

        struct {                        // size 0x4
            u32 flags_1fc_bit_0 : 1;    // 0x01fc:0
            u32 flags_1fc_bit_1 : 1;    // 0x01fc:1
            u32 flags_1fc_bits_2_6 : 5; // 0x01fc:2
            u32 player_controlled : 1;  // 0x01fc:7
            u32 ai_controlled : 1;      // 0x01fc:8
        };
    }; // 0x01fc

    u8 pad50[0x1f];
    /* slot index in the object systemTcs (APIObjectCreate) */
    u8 object_id;
    u8 pad70[0x8];
    u64 awareness; // 0x78
    u8 pad80[0x6b4];
    PLAYERPACKET player; // 0x734
    u8 padebc[0xdf0];
    u64 seen_opponents; // 0x1cac
    u8 pad1cb4[0x4];
    u64 excluded_opponents;            // 0x1cb8
    struct gameobject_s *alert_target; // 0x1cc0
    f32 g_unk009c5ffc;                 // 0x1cc4
    u8 pad1cc8[0x2c];

    union { // size 0x4
        u32 portal_flags;

        struct {                           // size 0x4
            u32 : 6;                       // 0x0eec:0
            u32 can_hit_force_objects : 1; // 0x0eec:6 (APIOBJECT_CAN_HIT_FORCE_OBJECTS)
            u32 : 13;                      // 0x0eec:7
            u32 respawnable : 1;           // 0x0eec:20
            u32 respawn_at_origin : 1;     // 0x0eec:21
            u32 portal : 1;                // 0x0eec:22
            u32 portal_update_room : 1;    // 0x0eec:23
            u32 targets_players_only : 1;  // 0x0eec:24
        };

        struct {              // size 0x4
            u8 combat_flags;  // 0x0eec
            u8 combat_flags2; // 0x0eed
            u8 combat_flags3; // 0x0eee
            u8 combat_flags4; // 0x0eef
        };
    }; // 0x0eec

    union { // size 0x4
        u32 flags_ef0;

        struct {              // size 0x4
            u8 bolt_flags;    // 0x0ef0
            u8 unknown_ef1;   // 0x0ef1
            u8 turning_flags; // 0x0ef2
            u8 flags_ef3;     // 0x0ef3
        };

        struct {                               // size 0x4
            u32 : 9;                           // 0x0ef0:0
            u32 alternate_variant : 1;         // 0x0ef0:9 (a coin toss at spawn: bob, geonosian look)
            u32 : 1;                           // 0x0ef0:10
            u32 doomed_escape_take_damage : 1; // 0x0ef0:11
            u32 still_take_hit : 1;            // 0x0ef0:12
            u32 : 8;                           // 0x0ef0:13
            u32 character_toggled : 1;         // 0x0ef0:21
            u32 invulnerable : 1;              // 0x0ef0:22
            u32 : 5;                           // 0x0ef0:23
            u32 cannot_be_forced_back : 1;     // 0x0ef0:28 (APIOBJECT_CANNOT_BE_FORCED_BACK)
        };
    }; // 0x0ef0

    u8 pad1cfc[0x1cc];
    i16 id; // 0x1ec8
    u8 pad1eca[0x4];

    union { // size 0x2
        i16 portal_room;
        u16 reflection_z;
    }; // 0x106a

    u8 pad1ed0[0x3c];
    struct gameobject_s *opponent; // 0x1f0c
    u8 pad1f10[0x6c];

    // size 0x10d8

    union { // size 0x4c

        struct {                         // size 0x4c
            struct gameobject_s *objptr; // 0x0000
            AIPACKET *ai;                // 0x0004
            ANIMPACKET anim_packet;      // 0x0008
        };

        struct {                             // size 0x40
            u8 unknown_0000_animation[0x39]; // 0x0000
            u8 anim_blending;                // 0x0039
            u8 unknown_003a[4];              // 0x003a
            i16 animation_index;             // 0x003e
        };
    }; // 0x0000

    u8 pad1fc8[0x8];
    struct characterdata_s *character_data; // 0x1fd0
    u8 pad1fd4[0x1c];
    NUVEC collision_position; // 0x1ff0
    u8 pad1ffc[0x14c];
    f32 ai_visibility_extension; // 0x2148
    u8 pad214c[0x30];
    f32 view_distance;   // 0x217c
    f32 hear_distance;   // 0x2180
    f32 max_view_height; // 0x2184
    f32 min_view_height; // 0x2188
} GAMEOBJECT;

struct APIOBJECTSYS;

typedef struct WORLDINFO_sTcs {
    u8 pad00[0x118];

    union { // size 0x8
        u32 reset_words[2];

        struct {             // size 0x8
            u32 initialized; // 0x0114
            i32 reset_flags; // 0x0118
        };
    }; // 0x0114

    u8 pad120[0xf8];
    struct APIOBJECTSYS *object_sys; // 0x218
    u8 pad21c[0x104];
    u8 *rooms_visible_ptr; // 0x320
    u8 pad324[0x4e88];
} WORLDINFO;

extern struct WORLDINFO_s *WORLD;
#pragma pack(push, 1)
#pragma pack(pop)
struct PLAYERPACKET;
#define CHARACTER_RUNTIME_GHOST 0x8000

typedef struct PLAYERCHARACTERCONFIG {
    u8 pad00[0x204];
    u32 flags_090; // 0x204
} PLAYERCHARACTERCONFIG;

extern "C" i32 ZapTarget(struct gameobject_s *);
struct animpacket_s;
#define CHARACTER_MODEL_UNTARGETABLE 0x80000

typedef struct characterdata_s {
    u8 pad00[0xc];
    u32 model_flags; // 0xc
    u8 pad10[0x1c];
    PLAYERCHARACTERCONFIG *game_character; // 0x2c
    u8 pad30[0x14];
    u8 flags; // 0x44
    u8 pad45[0x7];
} CHARACTERDATA;

extern "C" i16 id_JAWA;
extern "C" i16 id_ATAT;
extern "C" i16 id_DRAGBOMB;
extern "C" i16 id_UGNAUGHT;

extern f32 FRAMETIME;
extern struct GameObject_s *player;
extern struct GameObject_s *player2;
int FUN_00497ac0(struct Unk443cf0Obj *, struct Unk443cf0Obj *, float, u64, float, float);
typedef i32 (*FUN_00497ac0_fn)(APIOBJECT *observer, APIOBJECT *target, f32 distance, u64 awareness, f32 dx, f32 dz);

void GameCreatureOpponentSelection(AISYS *systemTcs, i32 count, APIOBJECT **objects, i32 goody_count, APIOBJECT **goodies, i32 baddy_count,
                                   APIOBJECT **baddies, u64 awareness, f32 unused) {
    static f32 OpponentSelectionHysteresis = 0.5f;
    i32 i;
    i32 j;
    f32 distance;
    i32 complete;
    APIOBJECT *object;
    i32 budget;
    APIOBJECT *goody;
    f32 best_distance;
    APIOBJECT *best_baddy;
    APIOBJECT *baddy;
    i32 have_distance;
    GAMEOBJECT *baddy_object;
    i16 baddy_id;
    AIPACKET *packet;
    f32 metric;
    u64 bit;
    u64 goody_knows;
    u64 baddy_knows;
    GAMEOBJECT *owner;
    NUVEC difference = {0.0f, 0.0f, 0.0f};
    distance = 0.0f;
    budget = 32;
    complete = 0;
    if (systemTcs == NULL || goody_count == 0) {
        return;
    }
    if (baddy_count == 0) {
        complete = 1;
    }
    if ((*(struct gameobject_s **)&g_alertObjA) != NULL && (*(struct gameobject_s **)&g_alertObjA)->character &&
        ((*(struct gameobject_s **)&g_alertObjA)->flags_1f8 & (APIOBJECT_SIDE_BADDIE | APIOBJECT_SIDE_NEUTRAL)) == 0 &&
        ((*(struct gameobject_s **)&g_alertObjA)->character_data->game_character->flags_090 & CHARACTER_RUNTIME_GHOST) == 0) {
        for (i = 0; i < baddy_count; ++i) {
            baddy = baddies[i];
            if ((baddy->awareness & ((u64)1 << (*(struct gameobject_s **)&g_alertObjA)->object_id)) != 0) {
                baddy->owner->alert_target = (*(struct gameobject_s **)&g_alertObjA);
                baddy->owner->g_unk009c5ffc = 5.0f;
            } else if ((*(WORLDINFO **)&WORLD)->rooms_visible_ptr[baddy->owner->portal_room] != 0) {
                difference.x = g_unk009c5fc8.x - baddy->collision_position.x;
                if (difference.x < baddy->hear_distance) {
                    difference.z = g_unk009c5fc8.z - baddy->collision_position.z;
                    if (difference.z < baddy->hear_distance) {
                        difference.y = g_unk009c5fc8.y - baddy->collision_position.y;
                        if (difference.y < baddy->max_view_height && difference.y > baddy->min_view_height) {
                            distance = difference.x * difference.x + difference.z * difference.z;
                            if (!(distance < baddy->hear_distance * baddy->hear_distance)) {
                                continue;
                            }
                            if ((((u64)1 << (*(struct gameobject_s **)&g_alertObjA)->object_id) &
                                 (*(WORLDINFO **)&WORLD)->object_sys->line_of_sight[baddy->object_id]) != 0 ||
                                ((*(struct gameobject_s **)&g_alertObjA)->collision_position.x - baddy->collision_position.x) *
                                            ((*(struct gameobject_s **)&g_alertObjA)->collision_position.x - baddy->collision_position.x) +
                                        ((*(struct gameobject_s **)&g_alertObjA)->collision_position.z - baddy->collision_position.z) *
                                            ((*(struct gameobject_s **)&g_alertObjA)->collision_position.z - baddy->collision_position.z) >
                                    baddy->view_distance * baddy->view_distance) {
                                baddy->owner->alert_target = (*(struct gameobject_s **)&g_alertObjA);
                                baddy->awareness |= (u64)1 << (*(struct gameobject_s **)&g_alertObjA)->object_id;
                                awareness |= baddy->awareness;
                                baddy->owner->g_unk009c5ffc = 5.0f;
                            }
                        }
                    }
                }
            }
        }
        g_unk009c5ffc -= FRAMETIME;
        if (g_unk009c5ffc <= 0.0f) {
            (*(struct gameobject_s **)&g_alertObjA) = NULL;
        }
    }
    if (systemTcs->goody_idx >= goody_count) {
        systemTcs->goody_idx = 0;
    }
    // Pending choices survive budget exhaustion. Publish only after a pass
    // finishes without changing the baddies' assignments.
    while (budget > 0 && !complete) {
        while (systemTcs->goody_idx < goody_count && budget > 0) {
            best_distance = 1.0e9f;
            goody = goodies[systemTcs->goody_idx];
            best_baddy = NULL;
            i = 0;
            if (baddy_count > 0) {
                budget -= baddy_count;
                do {
                    baddy = baddies[i];
                    have_distance = 0;
                    if (baddy == goody || baddy->ai->pending_opponent == goody) {
                        continue;
                    }
                    if (baddy->owner->flags_ef0 & APIOBJECT_CANNOT_BE_SEEN) {
                        goody->awareness &= ~((u64)1 << baddy->object_id);
                    } else if (goody->awareness & ((u64)1 << baddy->object_id)) {
                        distance = NuVecDist(&baddy->position, &goody->position, &difference);
                        have_distance = 1;
                        if (distance >= goody->view_distance + baddy->ai_visibility_extension) {
                            goody->awareness &= ~((u64)1 << baddy->object_id);
                        }
                    } else if ((*(WORLDINFO **)&WORLD)->object_sys->line_of_sight[goody->object_id] & ((u64)1 << baddy->object_id)) {
                        distance = NuVecDist(&baddy->position, &goody->position, &difference);
                        have_distance = 1;
                        if (((FUN_00497ac0_fn)FUN_00497ac0)(goody, baddy, distance, awareness, difference.x, difference.z)) {
                            goody->awareness |= (u64)1 << baddy->object_id;
                            awareness |= goody->awareness;
                        }
                    }
                    if (goody->owner->flags_ef0 & APIOBJECT_CANNOT_BE_SEEN) {
                        baddy->awareness &= ~((u64)1 << goody->object_id);
                    } else if ((APIOBJECT *)baddy->owner->alert_target == goody) {
                        baddy->awareness |= (u64)1 << goody->object_id;
                        awareness |= baddy->awareness;
                    } else if (baddy->awareness & ((u64)1 << goody->object_id)) {
                        if (!have_distance) {
                            distance = NuVecDist(&baddy->position, &goody->position, &difference);
                        }
                        have_distance = 1;
                        if (distance >= baddy->view_distance + goody->ai_visibility_extension) {
                            baddy->awareness &= ~((u64)1 << goody->object_id);
                        }
                    } else if ((*(WORLDINFO **)&WORLD)->object_sys->line_of_sight[baddy->object_id] & ((u64)1 << goody->object_id)) {
                        if (!have_distance) {
                            distance = NuVecDist(&baddy->position, &goody->position, &difference);
                        }
                        have_distance = 1;
                        if (((FUN_00497ac0_fn)FUN_00497ac0)(baddy, goody, distance, awareness, -difference.x, -difference.z)) {
                            baddy->awareness |= (u64)1 << goody->object_id;
                            awareness |= baddy->awareness;
                        }
                    }
                    if (!(goody->awareness & ((u64)1 << baddy->object_id)) && !(baddy->awareness & ((u64)1 << goody->object_id))) {
                        continue;
                    }
                    if (!have_distance) {
                        distance = NuVecDist(&baddy->position, &goody->position, &difference);
                    }
                    baddy_object = baddy->owner;
                    baddy_id = baddy_object->id;
                    if (baddy_id == id_JAWA || baddy_id == id_UGNAUGHT) {
                        if (!ZapTarget(goody->owner)) {
                            baddy->owner->excluded_opponents |= (u64)1 << goody->object_id;
                        }
                    } else if ((goody->character_data->model_flags & CHARACTER_MODEL_UNTARGETABLE) ||
                               (baddy_object->targets_players_only && goody->owner != (*(GAMEOBJECT **)&player) &&
                                goody->owner != (*(GAMEOBJECT **)&player2)) ||
                               (goody->owner->id == id_DRAGBOMB && baddy_id != id_ATAT)) {
                        baddy_object->excluded_opponents |= (u64)1 << goody->object_id;
                    }
                    if (!(baddy->owner->excluded_opponents & ((u64)1 << goody->object_id))) {
                        if (baddy->ai->pending_nearest_metric > distance) {
                            baddy->ai->pending_nearest_opponent = goody;
                            baddy->ai->pending_nearest_metric = distance;
                        }
                        if (baddy->ai->opponent == goody) {
                            metric = distance - OpponentSelectionHysteresis;
                        } else {
                            metric = distance;
                        }
                        if (baddy->awareness & ((u64)1 << goody->object_id)) {
                            if (baddy->ai->pending_opponent != NULL) {
                                if ((goody->flags_low & 0x80) && (baddy->owner->portal_flags & APIOBJECT_PREFERS_PLAYERS)) {
                                    if (!(baddy->ai->pending_opponent->flags_low & 0x80) || metric < baddy->ai->pending_opponent_metric) {
                                        best_distance = distance;
                                        best_baddy = baddy;
                                    }
                                }
                            } else if (!(baddy->ai->flags & AIPACKET_NEEDS_LINE_OF_SIGHT) ||
                                       ((*(WORLDINFO **)&WORLD)->object_sys->line_of_sight[baddy->object_id] &
                                        ((u64)1 << goody->object_id)) ||
                                       (APIOBJECT *)baddy->owner->alert_target == goody) {
                                if (metric < best_distance) {
                                    best_distance = distance;
                                    best_baddy = baddy;
                                }
                            }
                        }
                    }
                    if (baddy->owner->id == id_JAWA || baddy->owner->id == id_UGNAUGHT) {
                        goody->owner->excluded_opponents |= (u64)1 << baddy->object_id;
                    } else if (baddy->character_data->model_flags & CHARACTER_MODEL_UNTARGETABLE) {
                        goody->owner->excluded_opponents |= (u64)1 << baddy->object_id;
                    }
                    if (!(goody->owner->excluded_opponents & ((u64)1 << baddy->object_id))) {
                        if (goody->ai->pending_nearest_metric > distance) {
                            goody->ai->pending_nearest_opponent = baddy;
                            goody->ai->pending_nearest_metric = distance;
                        }
                        if (goody->ai->opponent == baddy) {
                            metric = distance - OpponentSelectionHysteresis;
                        } else {
                            metric = distance;
                        }
                        if ((goody->awareness & ((u64)1 << baddy->object_id)) &&
                            (!(goody->ai->flags & AIPACKET_NEEDS_LINE_OF_SIGHT) ||
                             ((*(WORLDINFO **)&WORLD)->object_sys->line_of_sight[goody->object_id] & ((u64)1 << baddy->object_id)))) {
                            if (metric < goody->ai->pending_opponent_metric) {
                                goody->ai->pending_opponent = baddy;
                                goody->ai->pending_opponent_metric = distance;
                            } else if (goody->ai->pending_opponent != NULL && goody->ai->pending_opponent->owner != NULL &&
                                       goody->ai->pending_opponent->owner->player.character_context == CHARACTER_CONTEXT_STUNNED &&
                                       baddy->owner->player.character_context != CHARACTER_CONTEXT_STUNNED) {
                                goody->ai->pending_opponent = baddy;
                                goody->ai->pending_opponent_metric = distance;
                            }
                        }
                    }
                } while (++i < baddy_count);
                if (best_baddy != NULL && best_baddy->ai->pending_opponent != goody) {
                    best_baddy->ai->pending_opponent = goody;
                    best_baddy->ai->pending_opponent_metric = best_distance;
                    systemTcs->reset_flags |= 2;
                    if (!(goody->owner->excluded_opponents & ((u64)1 << best_baddy->object_id)) &&
                        (goody->awareness & ((u64)1 << best_baddy->object_id))) {
                        if (!(goody->ai->flags & AIPACKET_PENDING_OPPONENT_IS_A_THREAT) ||
                            goody->ai->pending_opponent_metric > best_distance) {
                            goody->ai->pending_opponent = best_baddy;
                            goody->ai->pending_opponent_metric = best_distance;
                            goody->ai->flags |= AIPACKET_PENDING_OPPONENT_IS_A_THREAT;
                        }
                    }
                }
            }
            ++systemTcs->goody_idx;
            if (systemTcs->goody_idx >= goody_count) {
                systemTcs->goody_idx = 0;
                if (systemTcs->reset_flags & 2) {
                    systemTcs->reset_flags &= ~2u;
                    complete = 0;
                } else {
                    complete = 1;
                }
            }
        }
    }
    if (!complete) {
        return;
    }
    systemTcs->goody_idx = 0;
    nbaddies_can_see_players = 0;
    // Losing LOS alone does not erase the seen history; losing awareness does.
    for (j = 0; j < goody_count; ++j) {
        object = goodies[j];
        for (i = 0; i < baddy_count; ++i) {
            baddy = baddies[i];
            bit = (u64)1 << baddy->object_id;
            goody_knows = bit & object->awareness;
            if (goody_knows != 0 && ((*(WORLDINFO **)&WORLD)->object_sys->line_of_sight[object->object_id] & bit) != 0) {
                object->owner->seen_opponents |= bit;
            } else {
                owner = object->owner;
                if ((owner->seen_opponents & bit) != 0 && goody_knows == 0) {
                    owner->seen_opponents &= ~bit;
                }
            }
            bit = (u64)1 << object->object_id;
            baddy_knows = baddy->awareness & bit;
            if (baddy_knows != 0 && ((*(WORLDINFO **)&WORLD)->object_sys->line_of_sight[baddy->object_id] & bit) != 0) {
                baddy->owner->seen_opponents |= bit;
            } else {
                owner = baddy->owner;
                if ((owner->seen_opponents & bit) != 0 && baddy_knows == 0) {
                    owner->seen_opponents &= ~bit;
                }
            }
        }
    }
    for (i = 0; i < count; ++i) {
        object = objects[i];
        object->ai->opponent = object->ai->pending_opponent;
        object->ai->opponent_metric = object->ai->pending_opponent_metric;
        object->ai->flags = ((object->ai->flags >> 1 ^ object->ai->flags) & 0x800) ^ object->ai->flags;
        object->ai->nearest_opponent = object->ai->pending_nearest_opponent;
        object->ai->nearest_opponent_metric = object->ai->pending_nearest_metric;
        object->ai->pending_nearest_opponent = NULL;
        object->ai->pending_nearest_metric = 1.0e9f;
        object->ai->pending_opponent = NULL;
        object->ai->pending_opponent_metric = 1.0e9f;
        object->ai->flags &= ~AIPACKET_PENDING_OPPONENT_IS_A_THREAT;
        if (awareness & ((u64)1 << object->object_id)) {
            object->ai->flags |= AIPACKET_DRAWS_ATTENTION;
        } else {
            object->ai->flags &= ~AIPACKET_DRAWS_ATTENTION;
        }
        object->owner->portal_flags &= ~APIOBJECT_MADE_NOISE;
        object->owner->excluded_opponents = 0;
        if (((*(GAMEOBJECT **)&player) != NULL && (object->owner->seen_opponents & ((u64)1 << (*(GAMEOBJECT **)&player)->object_id))) ||
            ((*(GAMEOBJECT **)&player2) != NULL && (object->owner->seen_opponents & ((u64)1 << (*(GAMEOBJECT **)&player2)->object_id)))) {
            ++nbaddies_can_see_players;
        }
        if (object->owner->opponent != NULL) {
            object->ai->opponent = (APIOBJECT *)object->owner->opponent;
            object->ai->opponent_metric = NuVecDist(&object->ai->opponent->position, &object->position, &difference);
            if (object->ai->opponent->ai->opponent == object) {
                object->ai->flags |= AIPACKET_OPPONENT_IS_A_THREAT;
            } else {
                object->ai->flags &= ~AIPACKET_OPPONENT_IS_A_THREAT;
            }
        }
    }
}

extern i32 nbaddies_can_see_players;

void FUN_00498f50(i32 check_hostility) {
    i32 counts[2];
#define baddie_count counts[0]
#define player_count counts[1]
    baddie_count = 0;
    player_count = 0;
    Ai445230Obj *baddies[64];
    Ai445230Obj *party[64];
    Ai445230Obj **baddie_cursor = baddies;
    Ai445230Obj **party_cursor = party;
    Ai445230Obj *object = (Ai445230Obj *)(struct Unk449f70Obj *)Obj;
    i32 count = HIGHGAMEOBJECT;
    i32 i;
    i32 j;
    for (i = 0; i < count; ++i, ++object) {
        if ((object->flags1fc & 1) == 0 || (object->flags1fc & 0x2000) == 0 || object->dead != 0) {
            continue;
        }
        if ((object->flags1f8 & 1) != 0) {
            ++player_count;
            *party_cursor++ = object;
        } else if ((object->flags1f8 & 4) == 0) {
            ++baddie_count;
            *baddie_cursor++ = object;
        }
    }
    if (check_hostility != 0) {
        for (i = 0; i < baddie_count; ++i) {
            for (j = 0; j < player_count; ++j) {
                if ((party[j]->awareness & ((u64)1 << baddies[i]->object_id)) != 0 &&
                    (((u64 *)((Unk443cf0World *)WORLD)->f29d0)[party[j]->object_id + 1] & ((u64)1 << baddies[i]->object_id)) != 0) {
                    return;
                }
            }
        }
    }
    for (i = 0; i < baddie_count; ++i) {
        for (j = 0; j < player_count; ++j) {
            party[j]->awareness &= ~((u64)1 << baddies[i]->object_id);
            baddies[i]->awareness &= ~((u64)1 << party[j]->object_id);
        }
    }
    object = (Ai445230Obj *)(struct Unk449f70Obj *)Obj;
    for (i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
        if ((object->flags1fc & 1) == 0 || (object->flags1fc & 0x2000) == 0 || object->dead != 0) {
            continue;
        }
        object->pending_nearest = NULL;
        object->pending_nearest_metric = 1000000000.0f;
        object->ai_flags &= ~0x5800;
        object->opponent = NULL;
        object->opponent_metric = 1000000000.0f;
        object->nearest_opponent = NULL;
        object->nearest_opponent_metric = 1000000000.0f;
        object->pending_opponent = NULL;
        object->pending_opponent_metric = 1000000000.0f;
        object->awareness = 0;
        object->seen_opponents = 0;
        object->alert_target = NULL;
    }
    party_under_cover = 0;
    g_alertObjA = NULL;
    g_unk009c5ffc = 0.0f;
    if (party_cant_be_under_cover != 0) {
        return;
    }
    if (lb1_var_00936e34 != 0) {
        party_under_cover = 1;
        for (GameObject_s **pp = Player; (i32)pp < (i32)(Player + 8); pp++) {
            Ai445230Obj *player = (Ai445230Obj *)*pp;
            if (player == NULL || (player->flags1fc & 1) == 0 || (player->flags1fc & 0x2000) == 0 || player->dead != 0 ||
                (player->flags1410 & 0x10000000) != 0) {
                continue;
            }
            Ai445230Data *disguise = player->disguise;
            if (disguise != NULL &&
                ((WORLD->area != NULL && !(*(u32 *)((u8 *)WORLD->area + 0x7c) & 0x4000)) ? (~(disguise->f4 >> 2) & 1)
                                                                                         : (disguise->f4 & 0x204)) != 0) {
                continue;
            }
            if ((FreePlay != 0 || (*(u32 *)((u8 *)WORLD->current_level + 0x64) & 0x1000000)) &&
                ((WORLD->area != NULL && !(*(u32 *)((u8 *)WORLD->area + 0x7c) & 0x4000)) ? (~(player->data->f4 >> 2) & 1)
                                                                                         : (player->data->f4 & 0x204)) != 0 &&
                player->takeover_source == NULL) {
                continue;
            }
            if ((player->data->f4 & 0x80000) == 0) {
                party_under_cover = 0;
            }
        }
        return;
    }
    i32 all_under_cover = 1;
    for (GameObject_s **pp = Player; (i32)pp < (i32)(Player + 8); pp++) {
        Ai445230Obj *player = (Ai445230Obj *)*pp;
        if (player == NULL || (player->flags1fc & 1) == 0 || (player->flags1fc & 0x2000) == 0 || player->dead != 0 ||
            (player->flags1410 & 0x10000000) != 0) {
            continue;
        }
        if ((player->disguise != NULL && AiBaddieFlags(player->disguise) != 0) ||
            ((FreePlay != 0 || (*(u32 *)((u8 *)WORLD->current_level + 0x64) & 0x1000000)) && AiObjBaddieFlags(player) != 0 &&
             player->takeover_source == NULL)) {
            party_under_cover = 1;
        }
        if ((player->data->f4 & 0x80000) == 0) {
            all_under_cover = 0;
        }
    }
    if (all_under_cover != 0) {
        party_under_cover = 1;
    }
}

void GameObjectSetCanUse(GameObject_s *object, void *target, u8 action, u8 action2, f32 parameter);

struct WallShuffleConn {
    u8 pad00[0x10];
    u8 node_indices[2]; // 0x10
};

struct climb_slot_s *FindClimbObject(struct climb_system_s *, struct AIPATHCNX *);
typedef CLIMB_SLOT *(*FindClimbObject_fn)(CLIMB_SYSTEM *system, AIPATHCNX_s *connection);

f32 FUN_008eec60(void *surf, nuvec_s *pos, nuvec_s *out, i32 *a, i32 *b, f32 *c, f32 *d, f32 *e);

extern i32 g_unk00ec6e30;

struct Ai446470Node {
    u8 pad00[0x4];
    nuvec_s pos; // 0x4
    u8 pad10[0x4c];
};

struct Ai446470Conn {
    u8 pad00[0x7c];
    Ai446470Node *nodes; // 0x7c
};

struct Ai446470Surf {
    i16 count; // 0x0
    u8 pad02[0x6];
    nuvec_s *verts; // 0x8
};

struct Ai446470Obj {
    u8 pad00[0x1b4];
    f32 f394, f398, f39c, f3a0; // 0x1b4
    nuvec_s pos3a4;             // 0x1c4
    u8 pad1d0[0x38];
    Ai446470Conn *conn; // 0x208
    AIPATHCNX_s *f3ec;  // 0x20c
    u8 f3f0;            // 0x210
    u8 pad211[0x5bf];
    nuvec_s pos958; // 0x7d0
    u8 pad7dc[0x77];
    i8 b9db; // 0x853
    u8 pad854[0x1638];
    Ai446470Surf **surf; // 0x1e8c
    u8 pad1e90[0x9c];
    CLIMB_SLOT *climb; // 0x1f2c
    u8 pad1f30[0xa0];
    f32 f60; // 0x1fd0
    u8 pad1fd4[0x1c];
    nuvec_s pos; // 0x1ff0
};

struct Ai446470World {
    u8 pad00[0x1fd4];
    CLIMB_SYSTEM *climb; // 0x1fd4
    u8 pad1fd8[0x27b8];
};

void FUN_00499590(Ai446470Obj *o) {
    nuvec_s *from;
    i32 near_a;
    i32 near_b;
    i32 near_from;
    nuvec_s *a;
    nuvec_s *p;
    if (o->climb == NULL || o->climb->connection != o->f3ec) {
        o->climb = ((FindClimbObject_fn)FindClimbObject)(((Ai446470World *)WORLD)->climb, o->f3ec);
        return;
    }
    if (g_unk00ec6e30 != -1 && o->b9db == g_unk00ec6e30) {
        from = &o->pos958;
        GameObjectSetCanUse((GameObject_s *)o, NULL, 0xb, 0, 5.0f);
    } else {
        from = &o->pos;
    }
    if (o->surf != NULL) {
        u8 *an = (u8 *)o->conn->nodes + ((WallShuffleConn *)o->f3ec)->node_indices[o->f3f0 == 0] * 0x5c;
        u8 *bn = (u8 *)o->conn->nodes + ((WallShuffleConn *)o->f3ec)->node_indices[o->f3f0] * 0x5c;
        a = (nuvec_s *)(an + 4);
        FUN_008eec60(*o->surf, (nuvec_s *)(an + 4), NULL, &near_a, NULL, NULL, NULL, NULL);
        FUN_008eec60(*o->surf, (nuvec_s *)(bn + 4), NULL, &near_b, NULL, NULL, NULL, NULL);
        FUN_008eec60(*o->surf, from, NULL, &near_from, NULL, NULL, NULL, NULL);
        p = NULL;
        if (near_a > near_b) {
            if (near_from < (*o->surf)->count - 1) {
                p = &(*o->surf)->verts[near_from + 1];
            }
        } else if (near_a < near_b) {
            if (near_from > 0) {
                p = &(*o->surf)->verts[near_from - 1];
            }
        }
        if (p != NULL) {
            nuvec_s *d = &o->pos3a4;
            d->x = p->x;
            d->y = p->y;
            d->z = p->z;
            o->f3a0 = 0.0f;
        } else {
            nuvec_s *d = &o->pos3a4;
            *d = *a;
            o->f3a0 = 0.0f;
        }
    } else {
        nuvec_s *d = (nuvec_s *)&o->f394;
        d->x = o->climb->impact_x + o->climb->normal.x;
        d->y = o->f60;
        d->z = o->climb->impact_z + o->climb->normal.z;
        o->f3a0 = 0.0f;
    }
}

struct Unk449f70Obj;
struct WORLDINFO_s;

struct Unk449f70Obj {
    u8 pad00[0x1f8];
    u32 f1f8; // 0x1f8
    u8 f1fc;  // 0x1fc
    u8 pad1fd[0x144b];
};
