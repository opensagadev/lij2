// from lb1 batman/move_unk.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>
struct Deflector00435ea0;
struct GIZMOBLOWUP_s;
struct JHeld;
struct JNearest;
struct Obj005dfb50;
struct Unk426f80Obj;
struct Unk5d7ee0Node;
struct Unk_GameObject54;
struct bolt_s;
struct nupad_s;
struct Deflector00435ea0;
struct GIZMOBLOWUP_s;
struct Obj005dfb50;
struct Unk426f80Obj;
struct Unk5d7ee0Node;
struct bolt_s;
struct nupad_s;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

typedef struct numtx_s {
    f32 m00;
    f32 m01;
    f32 m02;
    f32 m03;
    f32 m10;
    f32 m11;
    f32 m12;
    f32 m13;
    f32 m20;
    f32 m21;
    f32 m22;
    f32 m23;
    f32 m30;
    f32 m31;
    f32 m32;
    f32 m33;
} NUMTX;

struct GameObject_s;
struct PART_s;

typedef struct AIPATHINFO_s {
    u8 pad00[0x8];
    u8 direction; // 0x8
    u8 pad09[0x5];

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

struct BlowupTarget_s {
    u8 pad0[0x58]; // 0x0
    u8 pad58[0x4c];
};

struct GameObject_s {
    u8 pad00[0x8];

    union {
        char anim_packet[0x39 - 8]; // 0x08, ANIMPACKET_s

        struct {
            f32 anim_time;         // 0x08
            f32 anim_time_b;       // 0x0c
            f32 blend_elapsed;     // 0x10
            f32 blend_duration;    // 0x14
            f32 blend_source_time; // 0x18
            f32 blend_target_time; // 0x1c
            u8 pad20[0x28 - 0x20];
            f32 anim_time_secondary; // 0x28
            u8 pad2c[0x38 - 0x2c];
            u8 anim_flags;              // 0x38
            u8 anim_blending;           // 0x39
            i16 blend_source_animation; // 0x3a
        };
    };

    u8 pad3c[0x4];
    i16 previous_animation; // 0x40
    u8 pad42[0x12];
    Unk_GameObject54 *p54;     // 0x54
    u16 facing_angle;          // 0x58
    u16 movement_facing_angle; // 0x5a
    nuvec_s position;          // 0x5c
    nuvec_s velocity;          // 0x68
    u8 pad74[0xc];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0xec];
    // GameObjectOrigin: collision_position -/+ radius and height, then the three
    nuvec_s collision_min;
    nuvec_s collision_max;  // 0x184
    nuvec_s upper_position; // 0x190
    nuvec_s lower_position; // 0x19c
    u8 pad1a8[0x50];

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

    u8 pad200[0x46];
    u16 movement_angle; // 0x246
    u8 pad248[0x5];
    i8 ground_flags; // 0x24d
    u8 pad24e[0x42];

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
            unsigned __int64 route_mask; // 0x3c0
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

    u8 pad484[0x508];
    f32 context_timer; // 0x98c
    u8 pad990[0x18];
    GameObject_s *force_target;    // 0x9a8
    BlowupTarget_s *blowup_target; // 0x9ac
    u8 pad9b0[0x20];
    i16 context_animation; // 0x9d0
    u8 pad9d2[0x5];
    u8 landing_followup; // 0x9d7
    u8 pad9d8;
    u8 context_phase; // 0x9d9
    u8 pad9da;
    char character_context; // 0x9db
    u8 pad9dc[0x3];
    u8 action_movement_state; // 0x9df
    u8 pad9e0[0x4];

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

    u8 pad9e8[0x1b0];
    numtx_s locator_matrices[20]; // 0xb98
    u8 pad1098[0xa0];
    void *incoming_part; // 0x1138
    u8 pad113c[0xc];
    void *p1148; // 0x1148
    u8 pad114c[0x30];
    void *streaks[4][2];            // 0x117c
    GameObject_s *block_attacker;   // 0x119c
    GameObject_s *incoming_melee;   // 0x11a0
    GameObject_s *incoming_special; // 0x11a4
    void *incoming_bolt;            // 0x11a8
    u8 pad11ac[0x2c];
    f32 weapon_scale; // 0x11d8
    u8 pad11dc[0x4];
    f32 sabre_collision_radius; // 0x11e0
    u8 pad11e4[0x10];

    union {
        f32 hit_cooldown[5]; // 0x11f4

        struct {
            f32 f11f4;             // 0x11f4
            f32 f11f8;             // 0x11f8
            f32 f11fc;             // 0x11fc
            f32 f1200;             // 0x1200
            f32 quick_shoot_timer; // 0x1204
        };
    };

    u8 pad1208[0xf0];
    u16 current_input_angle; // 0x12f8
    u8 pad12fa[0x4];
    i16 alternate_animation; // 0x12fe
    u8 pad1300[0xc];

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

    u8 pad1314[0x4];
    u8 blocked_attack_stage; // 0x1318
    u8 block_latch;          // 0x1319
    u8 b131a;                // 0x131a
    u8 pad131b[0x3];
    u8 sabre_flags;  // 0x131e
    u8 sabre_damage; // 0x131f
    u8 pad1320[0x8];
    u8 b1328; // 0x1328
    u8 b1329; // 0x1329
    u8 pad132a[0xa];
    i8 blade; // 0x1334
    u8 pad1335[0xd7];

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

    u8 pad141c[0x4];

    union {
        u32 u1420; // 0x1420, ResetPlayerAI: 0

        struct {
            u8 use_action;  // 0x1420, GameObjectSetCanUse
            u8 use_action2; // 0x1421, GameObjectSetCanUse 4th argument
        };
    };

    u8 pad1424[0x19d];
    u8 b15c1; // 0x15c1
    u8 pad15c2;
    u8 reflection_enabled; // 0x15c3
    u8 pad15c4[0x5];
    u8 attack_override; // 0x15c9
    u8 pad15ca[0x1e];
    GameObject_s *opponent; // 0x15e8
    u8 pad15ec[0x5c];
};

struct PART_s {
    union {
        numtx_s transform; // 0x00

        struct {
            u8 pad0[0x30];
            nuvec_s position; // 0x30
        };
    };

    u8 pad40[0x40];
    nuvec_s velocity;      // 0x80
    nuvec_s collision_min; // 0x8c
    nuvec_s collision_max; // 0x98
    u8 pada4[0x30];
    GameObject_s *owner; // 0xd4
    u8 padd8[0x6a];
    i16 type; // 0x142
    u8 pad144[0x4];

    union {
        u32 flags148; // 0x148
        u8 b148;      // 0x148 low byte
    };

    u8 pad14c[0x4];

    struct {
        void *scene; // 0x150
        u32 pad[2];
    } special; // 0x150

    u8 pad15c[0xb8];
    u16 damage; // 0x214
    u8 pad216[0x16];

    union {
        f32 reflection_height; // 0x22c
        f32 f22c;              // 0x22c, PartImpact_Brick counts up to a limit
    };

    u8 pad230[0x20];
};

extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;

struct ANIMPACKET_s {
    u8 pad00[0x10];

    union {
        f32 blend_source_time;
        f32 time;
    };

    u8 pad14[0x1c];

    union {
        u8 flags;
        u8 field_0x30;
    };

    u8 pad31[0x7];

    union {
        i16 previous_animation;
        i16 field_0x38;
    };

    u8 pad3a[0x8];

    union {
        i16 overlay_animation; // -1 when no overlay is active
        u16 frame;
    }; // 0x42

    u8 pad44[0x4];
};

f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);

typedef struct CHEAT_s {
    u8 pad00[0x8];
    unsigned __int64 flags; // 0x8
} CHEAT_s;

enum CheatIndex {
    CHEAT_EXTRATOGGLE,
    CHEAT_POO,
    CHEAT_DISGUISES,
    CHEAT_DAISYCHAINS,
    CHEAT_C3POBITS,
    CHEAT_TOWDEATHSTAR,
    CHEAT_SILHOUETTES,
    CHEAT_BEEPBEEP,
    CHEAT_HITBUBBLES,
    CHEAT_ICERINK,
    CHEAT_SUPERGONK,
    CHEAT_POOMONEY,
    CHEAT_WALKIETALKIEDISABLE,
    CHEAT_POWERBRICKDETECTOR,
    CHEAT_SUPERSLAP,
    CHEAT_FORCEZIPUP,
    CHEAT_COINMAGNET,
    CHEAT_DISARMTROOPERS,
    CHEAT_CHARACTERSTUDS,
    CHEAT_PERFECTDEFLECT,
    CHEAT_EXPLODINGBLASTERBOLTS,
    CHEAT_FORCEPULL,
    CHEAT_VEHICLESMARTBOMB,
    CHEAT_SUPERASTROMECH,
    CHEAT_SUPERJEDISLAM,
    CHEAT_SUPERTHERMALDETONATOR,
    CHEAT_DEFLECTBOLTS,
    CHEAT_DARKSIDE,
    CHEAT_SUPERBLASTERS,
    CHEAT_FASTFORCE,
    CHEAT_SUPERSABRES,
    CHEAT_TRACTORBEAM,
    CHEAT_INVINCIBILITY,
    CHEAT_SCOREX2,
    CHEAT_SELFDESTRUCT,
    CHEAT_FASTBUILD,
    CHEAT_SCOREX4,
    CHEAT_REGENERATE,
    CHEAT_MINIKITDETECTOR,
    CHEAT_SCOREX6,
    CHEAT_SUPERZAPPER,
    CHEAT_ROCKETS,
    CHEAT_SCOREX8,
    CHEAT_SUPEREWOKCATAPULT,
    CHEAT_INFINITETORPEDOS,
    CHEAT_SCOREX10,
    CHEAT_FASTDIG,
    CHEAT_FASTMECHANIC,
    CHEAT_INSTANTCABLEZAP,
    CHEAT_SUPERFREEZE,
    CHEAT_IMMUNETOFREEZE,
    CHEAT_EXTRAHEARTS,
    CHEAT_ALWAYSSCOREMULTIPLY,
    CHEAT_ADAPTIVEDIFFICULTY,
    CHEAT_SONARDISABLE,
    CHEAT_SONAR360,
    CHEAT_SONARBATS,
    CHEAT_MOREDETONATORS,
    CHEAT_GLIDESLAM,
    CHEAT_MAGNETMOVE,
    CHEAT_ATTRACTOSPEED,
    CHEAT_TECHNODECOY,
    CHEAT_HEATAURA,
    CHEAT_MOREBATARANGTARGETS,
    CHEAT_BATARANGMAXDMG,
    CHEAT_FASTBATARANGS,
    CHEAT_SHARDDETECTOR,
    CHEAT_FASTGRAPPLE,
    CHEAT_FLAMINGBATARANGS,
    CHEAT_FREEZINGBATARANGS,
    CHEAT_ARMOURPLATING,
};

struct numtx_s;
typedef struct numtx_s NUMTX;
struct nuvec_s;

struct APIDEBRISSYS_s {
    u8 pad00[0xc];
};

extern i32 g_unk00962144;

typedef struct CHARCONTEXTINFO_s {
    u8 pad0[8];             // 0x0
    unsigned __int64 flags; // 0x8
} CHARCONTEXTINFO;

typedef struct numtx_s NUMTX;
typedef struct nuvec_s NUVEC;
extern "C" f32 FUN_00574e30(f32 f);

extern "C" f32 NuVecNorm(struct nuvec_s *out, struct nuvec_s *v);

f32 NuVecDist(NUVEC *v0, NUVEC *v1, NUVEC *d);
void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecScale(NUVEC *out, NUVEC *v, float s);
extern "C" float NuVecNorm(NUVEC *out, NUVEC *v);
float NuVecDistSqr(NUVEC *a, NUVEC *b, NUVEC *d);
extern "C" void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);
int qrand(void);
extern CHEAT_s g_unk00dfb180[71];

struct WORLDINFO_s {
    u8 pad0[0x80]; // 0x0
    u8 pad80[0x5348];
};

extern WORLDINFO_s *WORLD;

void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags, i32 volume);

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

struct CInfoEntry {
    char pad0[8]; // 0x0
    u64 flags;    // 0x8
};

extern f32 g_unk00ec7580;
extern f32 g_unk00ec757c;
extern CHARCONTEXTINFO *CInfo;
extern i16 g_unk00941770[4][8];
extern f32 g_unk00f107d8;
extern i32 g_unk00f107fc;
struct ANIMPACKET_s;
struct WORLDINFO_s;
struct JPad;
struct JModelData;
struct JModel;
struct JGameChar;
struct JCharData;
struct JBolt;
struct JObj;

struct JPad {
    u32 pad0[1]; // 0x0
    u8 pad04[0x24];
    f32 input_magnitude; // 0x28
    u8 pad2c[0x2c];
};

struct JModelData {
    u32 pad0[26]; // 0x0
    void *anim68; // 0x68
    void *anim6c; // 0x6c
    void *anim70; // 0x70
    u8 pad74[0xb4];
};

struct JModel {
    u32 pad0[3];              // 0x0
    JModelData *model_data_b; // 0xc
    u8 pad10[0x4];
    void *poi[0x40]; // 0x14
};

struct JGameChar {
    u32 pad0[41]; // 0x0
    u8 pada4[0x8];
    f32 walk_speed; // 0xac
    f32 run_speed;  // 0xb0
    u8 padb4[0x18];
    f32 second_jump_speed; // 0xcc
    u8 padd0[0x6c];
    u32 flags_13c; // 0x13c
    u8 pad140[0x8];
    u32 flags_148; // 0x148
    u8 pad14c[0xac];
    i8 streak_joints[0x20][2]; // 0x1f8
};

struct JCharData {
    u32 pad0[1];     // 0x0
    u32 model_flags; // 0x4
    u8 pad08[0x1c];
    JGameChar *game_character; // 0x24
    u8 pad28[0x18];
};

struct JBolt {
    u32 pad0[1]; // 0x0
    void *owner; // 0x4
    u8 pad08[0x80];
    nuvec_s position; // 0x88
    u8 pad94[0x18];
    nuvec_s direction; // 0xac
};

struct JObj {
    u8 pad00[0x12];
    u16 facing_angle; // 0x12
    nuvec_s position; // 0x14
    u8 pad20[0x4];
    f32 velocity_y; // 0x24
    u8 pad28[0x3c];
    u16 movement_angle; // 0x64
    u8 pad66[0x4];
    u8 player_index; // 0x6a
    u8 b24d;         // 0x6b
    u8 pad6c[0x9];
    u8 dead;               // 0x75
    u8 origin_joint_ready; // 0x76
    u8 pad77[0x10b];
    JNearest *nearest_opponent;  // 0x182
    f32 nearest_opponent_metric; // 0x186
    u8 pad18a[0x666];
    f32 f978; // 0x7f0
    u8 pad7f4[0x10];
    f32 context_timer; // 0x804
    u8 pad808[0x18];
    JObj *force_target; // 0x820
    u32 blowup_target;  // 0x824
    u32 b9b0;           // 0x828
    u8 pad82c[0x1c];
    i16 context_animation; // 0x848
    u8 pad84a[0x5];
    u8 landing_followup; // 0x84f
    u8 combo_stage;      // 0x850
    u8 context_phase;    // 0x851
    u8 pad852;
    u8 character_context; // 0x853
    u8 pad854[0x4];
    u8 b9df; // 0x858
    u8 pad859[0x3];
    u32 context_flags; // 0x85c
    u8 pad860[0xed0];
    JPad *pad; // 0x1730
    u8 pad1734[0x8];
    void *incoming_part; // 0x173c
    u8 pad1740[0xc];
    struct JHeld *held; // 0x174c
    u8 pad1750[0x70];
    JObj *block_attacker;   // 0x17c0
    JObj *incoming_melee;   // 0x17c4
    JObj *incoming_special; // 0x17c8
    JBolt *incoming_bolt;   // 0x17cc
    u8 pad17d0[0xc];
    u32 p11b8; // 0x17dc
    u8 pad17e0[0xc];
    f32 f11c8; // 0x17ec
    u8 pad17f0[0x18];
    f32 f11e4; // 0x1808
    u8 pad180c[0x21c];
    u16 current_input_angle; // 0x1a28
    u8 pad1a2a[0x4];
    u16 alternate_animation; // 0x1a2e
    u8 pad1a30[0xc];
    u32 flags_130c; // 0x1a3c
    u8 pad1a40[0xc];
    u8 blocked_attack_stage; // 0x1a4c
    u8 block_latch;          // 0x1a4d
    u8 b131a;                // 0x1a4e
    u8 pad1a4f[0x2];
    u8 pad131d; // 0x1a51
    u8 pad1a52[0xa];
    u8 b1328; // 0x1a5c
    u8 b1329; // 0x1a5d
    u8 pad1a5e[0x2b2];
    u32 flags_140c; // 0x1d10
    u8 pad1d14[0x4];
    u32 flags_1414; // 0x1d18
    u8 pad1d1c[0x8];
    u8 use_action; // 0x1d24
    u8 pad1d25[0x197];
    u16 w159c; // 0x1ebc
    u8 pad1ebe[0x12];
    i16 id; // 0x1ed0
    u8 pad1ed2[0xaa];
    u32 pad0[1]; // 0x1f7c
    u8 pad1f80[0x4];
    u32 anim_packet[1]; // 0x1f84
    u8 pad1f88[0x44];
    JModel *character_model;   // 0x1fcc
    JCharData *character_data; // 0x1fd0
    u16 movement_facing_angle; // 0x1fd4
    u8 pad1fd6[0x1a];
    nuvec_s collision_position; // 0x1ff0
    u8 pad1ffc[0x14c];
    u32 flags_1f8;            // 0x2148
    u32 flags_1fc;            // 0x214c
    f32 movement_direction_x; // 0x2150
    u8 pad2154[0x4];
    f32 movement_direction_z; // 0x2158
};

extern nuvec_s v001;
void SetWeaponIn(GameObject_s *object);
void PlayerItems_Consume(struct JObj *object, u8 amount);
extern i32 g_unk00ecf584;

struct Unk4c3920World {
    u8 pad00[0x4];
    char pad0[0x12c]; // 0x4
    char *p12c;       // 0x130
    u8 pad134[0x8];
    void *p138; // 0x13c
};

extern f32 FRAMETIME;
i32 qrand(void);
i32 Cheat_IsOn(CHEAT_s *cheat);
i32 FUN_00465310(Unk426f80Obj *obj);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32);
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
void NewRumble(struct nupad_s *pad, f32 strength, i32 frames);
#define OF(T, off) (*(T *)(o + (off)))
f32 FUN_007aef20(i32, i32, f32, f32, i32);
extern i32 Cheat_IsOn(CHEAT_s *cheat);

struct ItemLinkIndy *FUN_007a3500(struct GameObject_s *, unsigned __int64, unsigned __int64, int, int);
typedef int (*FUN_007a3500_fn)(GameObject_s *p, nuvec_s *pos, i32 a, f32 r, nuvec_s *lo, nuvec_s *hi, bolt_s *b, i32 c, unsigned char *d);

i32 lb1_fn_CannotKill(struct Obj005dfb50 *obj);

void FUN_008eb690(int, struct nuvec_s *, int);
typedef i32 (*FUN_008eb690_fn)(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);

i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage, i32 b, i32 c, i32 d);

static void lb1_fn_FUN_004c0be0(JObj *object, JBolt *bolt, i32 bolt_id, i32 flags) {
    if ((object->flags_1f8 & 0x40000) != 0 && object->player_index != 0xff) {
        return;
    }
    if ((object->character_data->model_flags & 0x2000) != 0) {
        NewBuzzFrames((nupad_s *)object->pad->pad0[0], 1, 0);
    } else {
        NewBuzzFrames((nupad_s *)object->pad->pad0[0], 2, 0);
    }
    object->b1328 = (u8)bolt_id;
    object->b131a = (u8)flags;
    object->flags_140c |= 0x8000;
    if (bolt != NULL) {
        object->b1329 = ((u8 *)bolt)[0xfe];
    }
    if (object->character_data->game_character->flags_148 & 0x4000) {
        SetWeaponIn((GameObject_s *)object);
    }
    PlayerItems_Consume(object, 1);
}

i32 ObjHitObj_Flags(GameObject_s *object);

void FUN_007afbd0(void *, int);
typedef void (*FUN_007afbd0_fn)(ANIMPACKET_s *packet, i32 animation);

struct bolt_s *FindIncomingBolt(struct BoltObj_s *, int, int);
typedef bolt_s *(*FindIncomingBolt_fn)(struct GameObject_s *object, i32 check_owner, i32 mark_hit);

u32 ObjBlocking(GameObject_s *object);

void FUN_008cb290(struct GameObject_s *, struct nuvec_s *);
typedef i32 (*FUN_008cb290_fn)(GameObject_s *object, nuvec_s *position);

static void FUN_00582fb0(JObj *object) {
    i32 previous_animation = object->context_animation;
    JBolt *bolt = object->incoming_bolt;
    nuvec_s perpendicular = bolt->direction;
    f32 side;
    f32 duration;
    NuVecRotateY(&perpendicular, &perpendicular, 0x4000);
    if ((object->flags_130c & 0x4000) != 0) {
        object->context_animation = object->alternate_animation == 0x26 ? 0x4f : 0x26;
    } else {
        side = (object->collision_position.x - bolt->position.x) * perpendicular.x +
               (object->collision_position.z - bolt->position.z) * perpendicular.z;
        if (side < 0.0f) {
            object->context_animation = 0x4f;
        } else {
            object->context_animation = 0x26;
        }
    }
    object->alternate_animation = object->context_animation;
    if (((void **)object->character_model->model_data_b)[object->context_animation] != 0) {
        duration = FUN_007aef20((i16)object->id, object->context_animation, 0.0f, 0.0f, 0);
        object->context_timer = duration;
        if (duration > 0.0f) {
            object->character_context = 0x25;
            object->blowup_target = 0;
            object->b9b0 = 0;
            object->landing_followup = 0;
            ((FUN_007afbd0_fn)FUN_007afbd0)((ANIMPACKET_s *)((u8 *)object + 8), -1);
            if (object->context_animation == 0x58 && object->pad->input_magnitude > 0.0f) {
                object->force_target = 0;
            } else {
                object->force_target = (JObj *)bolt->owner;
                if (((FUN_008cb290_fn)FUN_008cb290)((GameObject_s *)object, 0)) {
                    object->movement_angle = object->facing_angle;
                    object->movement_facing_angle = object->facing_angle;
                }
            }
        }
    }
    if (object->character_context != 0x25) {
        object->context_animation = previous_animation;
    }
}

void SetWeaponOut(GameObject_s *object);

static i32 GetBladeJoints(JObj *object, i32 joints[2], i32 blade, i32 *streak_blade) {
    i32 local_blade;
    if (object->origin_joint_ready == 0 || (object->flags_130c & 0x20000000) == 0) {
        return 0;
    }
    i32 *out = streak_blade ? streak_blade : &local_blade;
    streak_blade = out;
    *streak_blade = blade;
    joints[0] = object->character_data->game_character->streak_joints[*out][0];
    if (joints[0] == -1 || object->character_model->poi[joints[0]] == NULL) {
        return 0;
    }
    joints[1] = object->character_data->game_character->streak_joints[*streak_blade][1];
    if (joints[1] == -1 || object->character_model->poi[joints[1]] == NULL) {
        return 0;
    }
    return 1;
}

struct StreakModel {
    u32 pad0[5];
    void *poi[0x40]; // 0x14
};

struct StreakData {
    u8 pad0[0xac];  // 0x0
    f32 walk_speed; // 0xac
    f32 run_speed;  // 0xb0
    u8 padb4[0x88];
    u32 flags_13c; // 0x13c
    u8 pad140[0xc0];
    u8 streak_time[0x2b]; // 0x200
    u8 variant;           // 0x22b
};

struct StreakCharData {
    u8 pad00[0x8];
    u32 pad0[9];                // 0x8
    StreakData *game_character; // 0x2c
};

struct StreakMatrix {
    u8 pad00[0x30];
    nuvec_s translation; // 0x30
    f32 w;               // 0x3c
};

struct StreakPad {
    struct nupad_s *bound_pad;
};

struct StreakObj {
    u8 pad0[0x39];    // 0x0
    u8 anim_blending; // 0x39
    u8 pad3a[0x16];
    StreakModel *character_model;   // 0x50
    StreakCharData *character_data; // 0x54
    u8 pad58[0x10];
    nuvec_s velocity; // 0x68
    u8 pad74[0xc];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0xec];
    nuvec_s collision_min; // 0x178
    nuvec_s collision_max; // 0x184
    u8 pad190[0x4];
    nuvec_s upper_position; // 0x194
    nuvec_s lower_position; // 0x1a0
    u8 pad1ac[0x30];
    f32 bounds_radius;      // 0x1dc
    f32 bounds_half_height; // 0x1e0
    u8 pad1e4[0x18];
    u32 in_use : 1;           // 0x1fc
    u32 push_immune : 1;      // 0x1fc
    u32 flag_bits_2 : 5;      // 0x1fc
    u32 player_active : 1;    // 0x1fc
    u32 flag_bits_8 : 4;      // 0x1fc
    u32 on_screen : 1;        // 0x1fc
    u32 flag_bits_13 : 19;    // 0x1fc
    f32 movement_direction_x; // 0x200
    u8 pad204[0x4];
    f32 movement_direction_z; // 0x208
    u8 pad20c[0x3a];
    u16 movement_angle; // 0x246
    u8 pad248[0x4];
    i8 player_index; // 0x24c
    u8 pad24d[0x7];
    u8 model_draw_result; // 0x254
    u8 pad255[0x2];
    u8 dead; // 0x257
    u8 pad258[0x754];
    void *blowup_target; // 0x9ac
    u8 pad9b0[0x20];
    i16 context_animation; // 0x9d0
    u8 pad9d2[0x6];
    u8 combo_stage;   // 0x9d8
    u8 context_phase; // 0x9d9
    u8 pad9da;
    i8 character_context; // 0x9db
    u8 pad9dc[0x3];
    u8 action_movement_state; // 0x9df
    u8 pad9e0[0x1b8];
    StreakMatrix locator_matrices[0x15]; // 0xb98
    u8 pad10d8[0x54];
    StreakPad *pad; // 0x112c
    u8 pad1130[0x4c];
    struct Unk5d7ee0Node *streaks[4][2]; // 0x117c
    u8 pad119c[0x3c];
    f32 weapon_scale; // 0x11d8
    u8 pad11dc[0x4];
    f32 sabre_collision_radius; // 0x11e0
    u8 pad11e4[0x13a];
    u8 sabre_flags;  // 0x131e
    u8 sabre_damage; // 0x131f
    u8 pad1320[0x10];
    i8 blade_states[4]; // 0x1330
    u8 pad1334[0xd8];
    u32 flags_140c; // 0x140c
    u8 pad1410[0x4];
    u32 flags_1414; // 0x1414
    u8 pad1418[0x8];
    u8 use_action; // 0x1420
    u8 pad1421[0x127];
    f32 reflection_height; // 0x1548
    u8 pad154c[0x64];
    i16 id; // 0x15b0
    u8 pad15b2[0xf];
    u8 use_model_origin; // 0x15c1
    u8 pad15c2;
    u8 reflection_enabled; // 0x15c3
    u8 pad15c4[0x84];
};

struct StreakClass {
    u8 pad00[0x8];
    u8 pad0[0x1f4];     // 0x8
    i8 blade_colour[4]; // 0x1fc
    u8 pad200[0x48];
};

struct BladeInfo {
    u8 pad0[4];     // 0x0
    i16 hit_effect; // 0x4
    u8 pad06[0x4];
    u8 colour[3]; // 0xa
    u8 pad0d[0x3];
};

struct SoundOwnerInfo {
    u8 pad0[0xf4]; // 0x0
    i16 sfx;       // 0xf4
};

struct APIDEBRISSYS_s;
struct GAMECHARACTERDATA_s;
extern GAMECHARACTERDATA_s *GCDataList;
extern "C" i32 Cheat_PowerUpActive(i32 index);
f32 StreakTimeFloatFromChar(u8 time);

void FUN_0091a450(nuvec_s *points, f32 duration, u32 colour, Unk5d7ee0Node **handle, i32 mode, void *owner);

i32 SphereSphereOverlapScaleY(nuvec_s *position_a, float radius_a, float y_radius_a, nuvec_s *position_b, float radius_b, float y_radius_b);

i32 FUN_008eb780(APIDEBRISSYS_s *system, i32 type, nuvec_s *position, i32 count, u16 z_rotation, u16 y_rotation);

void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags, i32 d);
i32 Player_HasDoubleWeaponDamage(GameObject_s *object);

i32 lb1_fn_GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type, i32 damage, GameObject_s *object, i32 hit_context);

PART_s *HitParts(GameObject_s *excluded_owner, nuvec_s *points, i32 point_count, f32 radius, nuvec_s *minimum, nuvec_s *maximum, u32 flags);

void KillPart(PART_s *part, i32 reason);

void DeflectPart(struct PART_s *, struct GameObject_s *, float, float, int, int);
typedef void (*DeflectPart_fn)(PART_s *part, Deflector00435ea0 *object, f32 speed, f32 gravity, i32 deflect, i32 debris);

void AlertSurroundingCreatures(GameObject_s *obj, nuvec_s *pos, int flag);
u8 *lb1_fn_Unk_005f40d0(u8 *obj, u64 need, u64 excl, i32 c, i32 b);

void FUN_00584ab0(StreakObj *object, i32 blade, i32 effect) {
    i32 joints[2];
    i32 streak_blade;
    StreakData *data;
    i32 joint_a;
    i32 joint_b;
    nuvec_s points[3];
    nuvec_s difference;
    nuvec_s minimum;
    nuvec_s maximum;
    nuvec_s direction;
    f32 length;
    f32 extent;
    StreakObj *nearest;
    i32 nearest_point;
    f32 nearest_distance;
    i32 i;
    if (object->weapon_scale < 1.0f) {
        return;
    }
    if ((object->character_context == 0 && (object->action_movement_state == 2 || object->action_movement_state == 4)) ||
        object->character_context == 4 || object->character_context == 0x10 || object->character_context == 0xd ||
        object->character_context == 0xe || (object->character_context == 0x1f && object->context_phase == 1) ||
        (object->player_active && Cheat_PowerUpActive(object->player_index))) {
        object->sabre_flags |= 2;
    }
    if (object->sabre_flags == 0) {
        return;
    }
    if (!GetBladeJoints((JObj *)object, joints, blade, &streak_blade)) {
        if (g_unk00962144 == 0) {
            return;
        }
        joint_a = 0;
        joint_b = 1;
    } else {
        joint_b = joints[1];
        joint_a = joints[0];
    }
    object->blade_states[blade] = -1;
    nuvec_s *source = &object->locator_matrices[joint_a].translation;
    points[0] = *source;
    source = &object->locator_matrices[joint_b].translation;
    points[1] = *source;
    if (g_unk00f107fc != 0 && (object->sabre_flags & 2) != 0) {
        BladeInfo *info;
        u32 packed;
        if (object->player_index != -1 && Cheat_IsOn(&g_unk00dfb180[CHEAT_DARKSIDE])) {
            object->blade_states[blade] = 0;
        } else if (object->player_index != -1 && FUN_00465310((Unk426f80Obj *)object)) {
            object->blade_states[blade] = 3;
        } else {
            object->blade_states[blade] = ((StreakClass *)GCDataList)[object->id].blade_colour[blade];
        }
        info = &((BladeInfo *)g_unk00941770)[object->blade_states[blade]];
        packed = 0xff000000u | info->colour[0] | (info->colour[1] << 8) | (info->colour[2] << 16);
        if (object->model_draw_result != 0) {
            length = StreakTimeFloatFromChar(object->character_data->game_character->streak_time[streak_blade]);
            FUN_0091a450(points, length, packed, &object->streaks[streak_blade][0], 0, object);
            if (object->reflection_enabled != 0 && object->reflection_height != 2000000.0f) {
                f32 plane = *(f32 *)(((Unk4c3920World *)WORLD)->p12c + 0xd0) != 2000000.0f
                                ? *(f32 *)(((Unk4c3920World *)WORLD)->p12c + 0xd0)
                                : object->reflection_height;
                nuvec_s reflected[2] = {{points[0].x, plane - (points[0].y - plane), points[0].z},
                                        {points[1].x, plane - (points[1].y - plane), points[1].z}};
                FUN_0091a450(reflected, length, packed, &object->streaks[streak_blade][1], 1, object);
            }
        }
    }
    if (g_unk00f107fc == 0) {
        object->sabre_flags &= ~1;
    }
    if ((object->sabre_flags & 7) == 0) {
        return;
    }
    if (object->player_index != -1 && Cheat_IsOn(&g_unk00dfb180[CHEAT_DARKSIDE])) {
        effect = ((BladeInfo *)g_unk00941770)[0].hit_effect;
    } else if (object->player_index != -1 && FUN_00465310((Unk426f80Obj *)object)) {
        effect = ((BladeInfo *)g_unk00941770)[3].hit_effect;
    }
    data = object->character_data->game_character;
    if (data->variant == 6 && object->character_context == 5 && object->combo_stage == 2 && object->context_animation == 0x34 &&
        object->character_model->poi[4] != NULL) {
        points[0] = object->locator_matrices[4].translation;
        NuVecAdd(&points[1], &points[0], &object->collision_position);
        NuVecScale(&points[1], &points[1], 0.5f);
    }
    length = NuVecDist(&points[0], &points[1], &difference);
    points[2].x = difference.x * 0.5f + points[1].x;
    points[2].y = difference.y * 0.5f + points[1].y;
    points[2].z = difference.z * 0.5f + points[1].z;
    object->sabre_collision_radius = length * 0.25f;
    extent = length * 1.5f;
    minimum.x = points[2].x - extent;
    minimum.y = points[2].y - extent;
    minimum.z = points[2].z - extent;
    maximum.x = points[2].x + extent;
    maximum.y = points[2].y + extent;
    maximum.z = points[2].z + extent;
    if ((object->sabre_flags & 4) != 0) {
        NuVecRotateY(&direction, &v001,
                     (u16)(object->character_context == 0x10 ? (u16)(object->movement_angle + 0x8000) : object->movement_angle));
        NuVecScale(&difference, &direction, 0.2f);
        NuVecAdd(&points[0], &object->collision_position, &difference);
        NuVecScale(&difference, &direction, 0.5f);
        NuVecAdd(&points[1], &object->collision_position, &difference);
        NuVecScale(&difference, &direction, 0.35f);
        NuVecAdd(&points[2], &object->collision_position, &difference);
        if (object->character_context == 0xd) {
            points[0].y = points[1].y = points[2].y =
                (object->upper_position.x - object->lower_position.x) * 0.333f + object->lower_position.x;
        }
        length = NuVecDist(&points[0], &points[1], &difference);
        points[2].x = difference.x * 0.5f + points[1].x;
        points[2].y = difference.y * 0.5f + points[1].y;
        points[2].z = difference.z * 0.5f + points[1].z;
        object->sabre_collision_radius = length * 0.25f;
        extent = length * 1.5f;
        minimum.x = points[2].x - extent;
        minimum.y = points[2].y - extent;
        minimum.z = points[2].z - extent;
        maximum.x = points[2].x + extent;
        maximum.y = points[2].y + extent;
        maximum.z = points[2].z + extent;
    }
    if ((object->sabre_flags & 5) != 0) {
        StreakObj *target;
        nearest = NULL;
        nearest_point = 0;
        nearest_distance = 1000000.0f;
        if (object->player_index != -1 && Cheat_IsOn(&g_unk00dfb180[CHEAT_DARKSIDE])) {
            effect = ((BladeInfo *)g_unk00941770)[0].hit_effect;
        } else if (object->player_index != -1 && FUN_00465310((Unk426f80Obj *)object)) {
            effect = ((BladeInfo *)g_unk00941770)[3].hit_effect;
        }
        target = (StreakObj *)Obj;
        for (i = 0; i < HIGHGAMEOBJECT; ++i, ++target) {
            i32 point;
            if (target == object || !target->in_use || !target->on_screen || target->use_model_origin < 2 || target->dead != 0 ||
                target->character_context == 0x3b || target->character_context == 0x1fbd || target->character_context == 0x3c ||
                (((CInfoEntry *)CInfo)[target->character_context].flags & 0x8000) != 0) {
                continue;
            }
            if ((target->character_data->game_character->flags_13c & 0x8000) != 0) {
                continue;
            }
            if (g_unk00ecf584 == 0 && (object->flags_1414 & 0x4000) == 0 && (target->flags_1414 & 0x4000) != 0 &&
                object->player_index >= 0 && target->player_index >= 0) {
                continue;
            }
            if (maximum.x < target->collision_min.x || minimum.x > target->collision_max.x || maximum.z < target->collision_min.z ||
                minimum.z > target->collision_max.z || maximum.y < target->collision_min.y || minimum.y > target->collision_max.y) {
                continue;
            }
            for (point = 2; point >= 0; --point) {
                f32 distance;
                if (!SphereSphereOverlapScaleY(&target->collision_position, target->bounds_radius, target->bounds_half_height,
                                               &points[point], object->sabre_collision_radius, object->sabre_collision_radius)) {
                    continue;
                }
                if ((object->sabre_flags & 1) != 0) {
                    if (!target->push_immune && (target->character_data->game_character->flags_13c & 0x1040) == 0) {
                        f32 maximum_speed;
                        f32 magnitude_squared;
                        NuVecSub((nuvec_s *)&difference, (nuvec_s *)&target->collision_position, (nuvec_s *)&object->collision_position);
                        if (difference.x == 0.0f && difference.z == 0.0f) {
                            difference.x = (f32)(qrand() * (f64)(1.0f / 65535.0f) - 0.5);
                            difference.z = (f32)(qrand() * (f64)(1.0f / 65535.0f) - 0.5);
                        }
                        NuVecNorm(&difference, &difference);
                        target->movement_direction_x =
                            target->character_data->game_character->walk_speed * difference.x + target->velocity.x;
                        target->movement_direction_z =
                            target->velocity.z + (target->character_data->game_character->walk_speed * difference.z);
                        maximum_speed = target->character_data->game_character->run_speed;
                        magnitude_squared = target->movement_direction_x * target->movement_direction_x +
                                            target->movement_direction_z * target->movement_direction_z;
                        if (magnitude_squared > maximum_speed * maximum_speed) {
                            length = maximum_speed / FUN_00574e30(magnitude_squared);
                            target->movement_direction_x = length * target->movement_direction_x;
                            target->movement_direction_z = length * target->movement_direction_z;
                        }
                    }
                    FUN_008eb780((APIDEBRISSYS_s *)((Unk4c3920World *)WORLD)->p138, effect, &points[point],
                                 ParticlesPerSecond(10.0f, FRAMETIME), 0, 0);
                    if (g_unk00f107d8 <= 0.0f && object->anim_blending == 0 && object->character_context != 5 &&
                        object->character_context != 0x10 && object->character_context != 0xd && object->character_context != 0xe &&
                        !ObjBlocking((GameObject_s *)object) && target->character_context != 5 && target->character_context != 0x10 &&
                        target->character_context != 0xd && target->character_context != 0xe && !ObjBlocking((GameObject_s *)target)) {
                        GameAudio_PlaySfx(0x57, &points[point], 0, 0);
                        g_unk00f107d8 = (f32)((qrand() * (f64)(1.0f / 65535.0f)) * 0.3f + 0.3f);
                        NewRumble(object->pad->bound_pad, (f32)(qrand() * (f64)(1.0f / 65535.0f) * 0.2f + 0.2f), 0);
                        NewRumble(target->pad->bound_pad, (f32)(qrand() * (f64)(1.0f / 65535.0f) * 0.2f + 0.2f), 0);
                    }
                }
                distance = NuVecDistSqr(&object->collision_position, &target->collision_position, NULL);
                if (distance < nearest_distance) {
                    nearest_distance = distance;
                    nearest = target;
                    nearest_point = point;
                }
            }
        }
        if (nearest != NULL && (object->sabre_flags & 4) != 0) {
            ((FUN_008eb690_fn)FUN_008eb690)((APIDEBRISSYS_s *)(((Unk4c3920World *)WORLD)->p138), effect, &points[nearest_point]);
            if (!lb1_fn_CannotKill((Obj005dfb50 *)nearest) && !ObjBlocking((GameObject_s *)nearest)) {
                i32 damage = object->sabre_damage;
                if (damage > 0 && nearest->player_active) {
                    damage = 1;
                    if (object->player_active && Player_HasDoubleWeaponDamage((GameObject_s *)object)) {
                        damage = 2;
                    }
                }
                ObjHitObj((GameObject_s *)object, (GameObject_s *)nearest, damage, ObjHitObj_Flags((GameObject_s *)object) | 0x100, 0, 1);
            } else {
                NewRumble(object->pad->bound_pad, 0.5f, 0);
                NewRumble(nearest->pad->bound_pad, 0.5f, 0);
            }
            return;
        }
        if ((object->player_active || (object->flags_140c & 0x400) != 0 || object->use_action == 5) && (object->sabre_flags & 4) != 0) {
            if (!object->player_active && object->model_draw_result == 0) {
                if (object->blowup_target != NULL) {
                    if (lb1_fn_GizmoBlowupBlowup((GIZMOBLOWUP_s *)object->blowup_target, 1, -1, 1, NULL, 1) && g_unk00962144 != 0) {
                        u8 *found = lb1_fn_Unk_005f40d0((u8 *)object, 0x100000000ULL, 0, 1, 0);
                        if (found != NULL) {
                            i16 sfx = (*(SoundOwnerInfo **)(found + 8))->sfx;
                            if (sfx != -1) {
                                GameAudio_PlaySfxById(sfx, &object->collision_position, 0, 0);
                            }
                        }
                    }
                    AlertSurroundingCreatures((GameObject_s *)object, &points[0], 1);
                }
                return;
            }
            if (((FUN_007a3500_fn)FUN_007a3500)((GameObject_s *)object, points, 3, object->sabre_collision_radius, &minimum, &maximum, NULL,
                                                0, NULL)) {
                for (i = 0; i < 3; ++i) {
                    ((FUN_008eb690_fn)FUN_008eb690)((APIDEBRISSYS_s *)(((Unk4c3920World *)WORLD)->p138), effect, &points[i]);
                }
                NewRumble(object->pad->bound_pad, 0.75f, 0);
                if (g_unk00962144 != 0) {
                    u8 *found = lb1_fn_Unk_005f40d0((u8 *)object, 0x100000000ULL, 0, 1, 0);
                    if (found != NULL) {
                        i16 sfx = (*(SoundOwnerInfo **)(found + 8))->sfx;
                        if (sfx != -1) {
                            GameAudio_PlaySfxById(sfx, &object->collision_position, 0, 0);
                        }
                    }
                }
                return;
            }
        }
    }
    if ((object->sabre_flags & 6) != 0) {
        PART_s *part = HitParts((GameObject_s *)object, points, 3, object->sabre_collision_radius, &minimum, &maximum, 0x8000008);
        if (part != NULL) {
            if ((*(u32 *)((u8 *)part + 0x10c) & 8) == 0) {
                KillPart(part, 0);
            } else {
                ((DeflectPart_fn)DeflectPart)(part, (Deflector00435ea0 *)object, g_unk00ec757c, g_unk00ec7580, 0, effect);
            }
            AlertSurroundingCreatures((GameObject_s *)object, &points[0], 0);
        }
    }
}

#undef OF
#define OF(T, off) (*(T *)((char *)object + (off)))

void AlertSurroundingCreatures(GameObject_s *obj, struct nuvec_s *pos, i32 flag);

void NewRumble(nupad_s *pad, f32 strength, i32 a);
void AlertSurroundingCreatures(GameObject_s *obj, nuvec_s *pos, i32 a);

i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage, i32 flags, i32 probe, i32 ignored);

int FUN_00860c20(struct GameObject_s *);
typedef i32 (*FUN_00860c20_fn)(GameObject_s *obj_, i32 fallback);

extern i32 FireBoltCreatureDefault;
int ObjHitObj(GameObject_s *a, GameObject_s *b, i32 c, i32 d, i32 e, i32 f);
void NewRumble(nupad_s *pad, float strength, i32 a);

f32 *AnimPlaying(struct ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);

void SetWeaponIn(GameObject_s *o);
i32 FUN_00799c40(GameObject_s *o);
void FUN_00852750(char *o, i32 type, i32 sfx);
#undef OF
#define OF(T, off) (*(T *)(object + (off)))
void FUN_0085d820(GameObject_s *o, i32 action);

void DodgeCode(char *object, i32 action_pressed, i32 jump_pressed) {
    if (OF(u8, 0x9db) == 0x25) {
        if (action_pressed != 0) {
            OF(u8, 0x84f) = 2;
        } else if (jump_pressed != 0 && OF(i16, 0x848) == 0x58) {
            OF(u8, 0x84f) = 1;
        }
        if (AnimPlaying((ANIMPACKET_s *)(object + 8), OF(i16, 0x848), 1, 0) == NULL) {
            return;
        }
        f32 remaining = OF(f32, 0x804) - FRAMETIME;
        OF(f32, 0x804) = remaining;
        if (!(remaining <= 0.0f)) {
            return;
        }
        OF(u8, 0x9db) = 0xff;
        ((FUN_007afbd0_fn)FUN_007afbd0)((ANIMPACKET_s *)(object + 8), -1);
        OF(f32, 0x1fe0) = 0.0f;
        OF(f32, 0x1fd8) = 0.0f;
        if (((FUN_008cb290_fn)FUN_008cb290)((GameObject_s *)object, NULL) != 0) {
            OF(u16, 0x64) = OF(u16, 0x90);
            OF(u16, 0x58) = OF(u16, 0x90);
        }
        if (OF(u8, 0x84f) == 2 && FUN_00799c40((GameObject_s *)object) != 0) {
            if (OF(i16, 0x848) == 0x58 && *(f32 *)(OF(char *, 0x1730) + 0x28) > 0.0f) {
                SetWeaponOut((GameObject_s *)object);
                lb1_fn_FUN_004c0be0((JObj *)object, (JBolt *)NULL,
                                    ((FUN_00860c20_fn)FUN_00860c20)((GameObject_s *)object, FireBoltCreatureDefault), 3);
            } else {
                FUN_0085d820((GameObject_s *)object, OF(i16, 0x1f74));
            }
            OF(f32, 0x1204) = FUN_007aef20(OF(i16, 0x1ec8), OF(i16, 0x848), 0.0f, 0.0f, 1);
            return;
        }
        if (OF(u8, 0x84f) == 1 && OF(u8, 0x6d) != 0) {
            FUN_00852750(object, 0, -1);
        }
        return;
    }
    if ((OF(u8, 0x4c) & 0x80) == 0 || OF(u8, 0x6d) == 0 || (OF(u8, 0x9db) != 0xff && (OF(u8, 0x9db) != 0xa || OF(i16, 0x848) == 0x57))) {
        return;
    }
    char *data = *(char **)(OF(char *, 0x1fd0) + 0x2c);
    if (!((f64) * (f32 *)(OF(char *, 0x1730) + 0x28) <= ((f64) * (f32 *)(data + 0xb0) + *(f32 *)(data + 0xac)) * 0.5)) {
        return;
    }
    void *bolt = ((FindIncomingBolt_fn)FindIncomingBolt)((struct GameObject_s *)object, 1, 1);
    OF(void *, 0x17a4) = bolt;
    if (bolt != NULL && action_pressed != 0) {
        FUN_00582fb0((JObj *)object);
    }
}

void NewRumble(nupad_s *pad, f32 strength, i32 frames);
struct StreakObj;
void FUN_00584ab0(StreakObj *object, i32 blade, i32 effect);
void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags, i32);
