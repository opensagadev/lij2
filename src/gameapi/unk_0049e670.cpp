// from lb1 batman/gameai_unk.cpp

#include "../nu2api/nucore/common.h"
#include <stdio.h>
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
struct AICREATURE_s;
struct AIGROUP_s;
struct AIPATHCNX_s;
struct AIPATHNODE_s;
struct CharModelView;
struct CharRangeView;
struct GAMEPAD_s;
struct Unk_GameObject54;
struct nugspline_s;
struct PLAYERITEMTYPE_s;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

typedef struct nulisthdr_s {
    u8 pad00[0x8];
} NULISTHDR;

typedef struct SOCKROT_s {
    u16 x; // 0x0
    u16 y; // 0x2
} SOCKROT;

typedef struct SOCKPOSITION_s {
    u8 pad00;
    i8 sock_index; // 0x1
    i16 segment;   // 0x2
    u8 pad04[0x27];
    u8 flags;     // 0x2b
    f32 distance; // 0x2c
    u8 pad30[0x8];
} SOCKPOSITION;

struct AIPATH_s;

typedef struct AIPATHINFO_s {
    AIPATH_s *path;          // 0x0
    AIPATHCNX_s *connection; // 0x4
    u8 direction;            // 0x8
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

struct SPLINEPOS_s {
    u8 pad00[0x1f84];
    // size 0x20
    struct nugspline_s *spline;
    i16 segment; // 0x1f88
    i8 looping;  // 0x1f8a
    u8 pad1f8b;
    f32 distance; // 0x1f8c
    u8 pad1f90[0x4];
    nuvec_s position; // 0x1f94
    f32 along;        // 0x1fa0
};

struct GameObject_s {
    u8 pad00[0x14];
    nuvec_s position; // 0x14
    u8 pad20[0x28];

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

    u8 pad4c[0x8];
    Unk_GameObject54 *p54;     // 0x54
    u16 facing_angle;          // 0x58
    u16 movement_facing_angle; // 0x5a
    u8 pad5c[0xc];
    nuvec_s velocity; // 0x68
    u8 pad74[0x38];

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

    u8 pad1e4[0x1e0c];
    nuvec_s collision_position; // 0x1ff0
    nuvec_s start_position;     // 0x1ffc
    nuvec_s v98;                // 0x2008
    u8 pad2014[0x4];
    f32 scale; // 0x2018
    u8 pad201c[0x108];
    nuvec_s last_safe_position; // 0x2124
    u8 pad2130[0x39];
    u8 group_column; // 0x2169
    u8 pad216a[0x2];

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

    u8 pad2170[0x18];
    f32 previous_floor_height; // 0x2188
    u8 pad218c[0x14];
    f32 view_distance;   // 0x21a0
    f32 hear_distance;   // 0x21a4
    f32 max_view_height; // 0x21a8
    f32 min_view_height; // 0x21ac
    u8 pad21b0[0x4];
    u16 pitch_angle;    // 0x21b4
    u16 movement_angle; // 0x21b6
    u8 pad21b8[0x5];
    i8 ground_flags; // 0x21bd
    u8 pad21be[0x6];
    u8 b254;         // 0x21c4
    u8 effect_flags; // 0x21c5
    u8 pad21c6;
    char b257; // 0x21c7
    u8 b258;   // 0x21c8
    u8 pad21c9[0x17];

    union {
        u64 mask270; // 0x270, bit per object (RemoveGameObject)

        struct {
            i32 awareness;      // 0x270
            i32 seen_opponents; // 0x274
        };
    };

    u8 pad21e8[0x150];
    u8 b3c8; // 0x2338
    u8 pad2339[0x3];
    u8 b3cc; // 0x233c
    u8 b3cd; // 0x233d
    u8 pad233e;
    u8 goal_speed_mode; // 0x233f
    u8 pad2340[0x4];
    struct AIGROUP_s *group; // 0x2344
    u8 group_member_index;   // 0x2348
    u8 pad2349;
    u8 group_row; // 0x234a
    u8 pad234b[0xd];

    union {
        struct {
            struct AIPATH_s *path;               // 0x3e8
            struct AIPATHCNX_s *path_connection; // 0x3ec
            u8 path_direction;                   // 0x3f0
            u8 pad3f1[0x3f6 - 0x3f1];
            u16 path_flags3f6; // 0x3f6, bit 0: on path (SnapToOrigin clears)
        };

        AIPATHINFO path_info; // 0x3e8
    };

    nuvec_s last_path_position; // 0x2374
    u8 pad2380[0x10];
    f32 antinode_timer; // 0x2390
    u8 pad2394[0x5c];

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

    u8 pad23f4[0xac];
    u8 lighting_packet; // 0x24a0
    u8 pad24a1[0x33f];
    SOCKPOSITION_s sock_position; // 0x27e0
    u8 pad2818[0x122];
    u16 start_angle; // 0x293a
    u8 pad293c[0xf];
    char character_context; // 0x294b
    u8 pad294c[0x8];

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

    u8 pad2958[0xc];
    SOCKROT_s sock_angles; // 0x2964
    u8 pad2968[0x120];
    nulisthdr_s items; // 0x2a88
    u8 pad2a90[0x60c];
    GAMEPAD_s *p112c; // 0x309c
    u8 pad30a0[0x168];
    i32 dynamic_light_id; // 0x3208
    u8 pad320c[0x70];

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

    u8 pad3284[0xd];
    u8 shield_hitpoints; // 0x3291
    u8 shield_state;     // 0x3292
    u8 pad3293[0x59];

    union {
        struct {
            void *movement_spline; // 0x137c
            u8 pad1380[0x1383 - 0x1380];
            u8 movement_spline_finished; // 0x1383
        };

        SPLINEPOS_s movement_spline_position; // 0x137c
    };

    nuvec_s movement_spline_offset; // 0x330c
    u8 pad3318[0x20];

    union {
        u64 mask13c8; // 0x13c8, bit per object (RemoveGameObject)

        struct {
            u32 mask13c8_lo; // 0x13c8
            u32 mask13c8_hi; // 0x13cc
        };
    };

    u8 pad3340[0x8];
    GameObject_s *alert_target; // 0x3348
    f32 alert_target_timer;     // 0x334c
    u8 pad3350[0x4];
    f32 f13e4; // 0x3354
    u8 pad3358[0x24];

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

    u8 pad338c[0x48];
    nuvec_s facing_direction; // 0x33d4
    u8 pad33e0[0xbc];
    f32 f152c; // 0x349c
    u8 pad34a0[0x50];

    union {
        u32 flags1580; // 0x1580, 4 = can shoot off screen
        u8 b1580;      // 0x1580 low byte
    };

    u8 pad34f4[0x3d];
    u8 b15c1; // 0x3531
    u8 pad3532[0x4];
    u8 hitpoints;  // 0x3536
    i8 current_hp; // 0x3537
    u8 pad3538[0x40];
    nuvec_s saved_position; // 0x3578
    u8 pad3584[0x34];
};

struct AISYS_s;
struct Unk_AIPacketObj;
typedef Unk_AIPacketObj APIOBJECT_s;

struct AIPATH_s {
    // size 0xa8
    char name[0x10];
    u8 pad10;
    u8 flags; // 0x11
    u8 pad12[0x3];
    u8 index; // 0x15
    u8 pad16[0x66];
    AIPATHNODE_s *nodes; // 0x7c
    u8 pad80[0x28];
};

struct AIPACKET_s;

struct Unk_AIPacketObj {
    // size 0x270
    GameObject_s *obj;
    struct AIPACKET_s *ai; // 0x4
    u8 pad08[0x54];
    nuvec_s position; // 0x5c
    u8 pad68[0x18];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0x128];
    nuvec_s last_safe_position; // 0x1b4
    u8 pad1c0[0x3c];

    union {
        u32 flags; // 0x1fc, bit 0: in use

        struct {
            u32 : 7;
            u32 player_controlled : 1; // 0x80
        };
    };

    u8 pad200[0x30];
    f32 view_distance;   // 0x230
    f32 hear_distance;   // 0x234
    f32 max_view_height; // 0x238
    f32 min_view_height; // 0x23c
    u8 pad240[0x30];
};

struct AISYS_s {
    u8 pad00[0x224];
    AICREATURE_s *creatures; // 0x224
    u8 pad228[0x147c];
};

struct AIPACKET_s {
    u8 pad00[0xd4];
    APIOBJECT_s *nearest_opponent; // 0xd4
    u8 padd8[0x3c];
    nuvec_s movement_position; // 0x114
    u8 pad120[0x1f];
    u8 goal_speed_mode; // 0x13f
    u8 pad140[0x4];
    AIGROUP_s *group;      // 0x144
    u8 group_member_index; // 0x148
    u8 group_column;       // 0x149
    u8 group_row;          // 0x14a
    u8 pad14b;
    nuvec_s terrain_origin;     // 0x14c
    AIPATHINFO path_info;       // 0x158
    nuvec_s last_path_position; // 0x174
    u8 pad180[0x10];
    f32 antinode_timer; // 0x190
    u8 pad194[0x5c];

    union {
        u32 flags; // 0x1f0

        struct {
            u32 movement_mode : 3; // bits 0-2, AIMoveInstruction
            u32 : 6;
            u32 circle_clockwise : 1; // bit 9, Action_CircleLocator
            u32 : 1;
            u32 opponent_is_a_threat : 1; // bit 11
            u32 : 3;
            u32 antinode_clockwise : 1; // bit 15
        };
    };

    u8 pad1f4[0xa8];
};

struct nuvec_s;
typedef struct nuvec_s NUVEC;
extern i32 CHARCOUNT;

struct GameObject_s;
i32 NuStrICmp(const char *a, const char *b);

struct APICHARSYS_s;
extern APICHARSYS_s *apicharsys;
extern "C++" void AISysCharacterSetPath(AIPACKET_s *packet, AIPATH_s *path);

void AISysGetCharacterPathPos(AISYS_s *system, GameObject_s *obj, AIPACKET_s *packet, i32 checks, i32 ground);

struct CharNameView {
    u8 pad00[0xc];
    char *name; // 0xc
    u8 pad10[0x14];
    CharRangeView *range; // 0x24
    u8 pad28[0x20];
};

struct CharSysNameView {
    i32 count; // 0x0
    u8 pad04[0x14];
    CharModelView *models; // 0x18
    i16 *model_index;      // 0x1c
    CharNameView *chars;   // 0x20
};

struct CharItemsView {
    u8 pad00[0x1cc];
    i16 items[5]; // 0x1cc
};

struct CharItemsEntry {
    u8 pad00[0x24];
    CharItemsView *data; // 0x24
    u8 pad28[0x20];
};

struct CharItemsSys {
    u8 pad00[0x18];
    CharItemsEntry *chars; // 0x18
};

char *FUN_0079d900(struct WORLDINFO_s *, int);
typedef PLAYERITEMTYPE_s *(*FUN_0079d900_fn)(i32 ix);

const char *FUN_0049e670(i32 charidx, i16 item) {
    if (item == -1) {
        return "NONE";
    }
    if (charidx < CHARCOUNT && item < 5) {
        const char *name = (const char *)((FUN_0079d900_fn)FUN_0079d900)(
            ((CharItemsSys *)(CharSysNameView *)apicharsys)->chars[charidx].data->items[item]);
        if (name != NULL) {
            return name;
        }
    }
    return NULL;
}

i16 FindCharItemByName(i32 charidx, const char *name) {
    if (NuStrICmp("NONE", name) == 0) {
        return -1;
    }
    if (charidx < CHARCOUNT && name != NULL) {
        i16 i = 0;
        do {
            const char *temp4 = (const char *)((FUN_0079d900_fn)FUN_0079d900)(
                ((CharItemsSys *)(CharSysNameView *)apicharsys)->chars[charidx].data->items[i]);
            if (NuStrICmp(name, temp4) == 0) {
                return i;
            }
            i++;
        } while (i < 5);
    }
    return 0;
}

struct PathPosObject {
    u8 pad00[0x4];
    void *ai; // 0x4
    u8 pad08[0x54];
    nuvec_s position; // 0x5c
    u8 pad68[0x218];
};

struct PathPosPacket {
    u8 pad00[0x1e0];
    nuvec_s terrain_origin;     // 0x1e0
    u8 path_info[0x1c];         // 0x1ec
    nuvec_s last_path_position; // 0x208
    u8 pad214[0x8c];
    u8 pad_2a0[0x50];
};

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
struct AIPACKET;
typedef struct NUGSCN_s NUGSCN;
typedef union variptr_uTcs VARIPTRTcs;
struct nuhspecial_s;
struct AIACTIONDEF;
struct AICONDITIONDEF;
struct AISYS;
struct APIOBJECT;
extern "C" void GameAISysSetGame(void);
extern "C" void GameAISysInit(void);
typedef i32 (*AI_PARSE_SPEED)(char *, u8 *);
typedef f32 (*AI_CHARACTER_DISTANCE)(i32);
typedef u8 (*AI_LEVEL_CHARACTER_TYPE_ID)(char *);
typedef i32 (*AI_LEVEL_CHARACTER_GLOBAL_ID)(u8);
typedef char *(*AI_CHARACTER_NAME)(u8);
typedef char *(*AI_GLOBAL_CHARACTER_NAME)(i32);
typedef void *(*AI_GLOBAL_CHARACTER_HGOBJ)(i32);
typedef void (*AI_GLOBAL_CHARACTER_RENDER)(NUVEC *, i16, i32, i32, void *);
typedef void (*AI_CLEAR_CREATURES)(void);
typedef struct APIOBJECT *(*AI_GET_NAMED_OBJECT)(void *, char *);
typedef NUVEC *(*AI_GET_CREATURE_ORIGIN)(struct AISYS *, struct AIPACKET *);
extern "C" void InitFn_LevelCharacterName(AI_CHARACTER_NAME);
extern "C" void InitFn_SpecialRouteCharacterName(AI_CHARACTER_NAME);
extern "C" void InitFn_GlobalCharacterName(AI_GLOBAL_CHARACTER_NAME);
extern "C" void InitFn_GlobalCharacterRender(AI_GLOBAL_CHARACTER_RENDER);
extern "C" void InitFn_GlobalCharacterHGobj(AI_GLOBAL_CHARACTER_HGOBJ);
extern "C" void InitFn_ClearAICreatures(AI_CLEAR_CREATURES);
void FUN_009787e0(void *);
typedef void (*FUN_009787e0_fn)(AI_GET_NAMED_OBJECT);
void FUN_009787f0(void *);
typedef void (*FUN_009787f0_fn)(AI_GET_CREATURE_ORIGIN);
extern f32 default_path_heighttol;
typedef i32 (*AI_BIG_JUMP_TO_DESTINATION)(struct APIOBJECT *, NUVEC *);
extern "C" struct APIOBJECT *GameAPIOBJECTFromObjID(u8);
extern "C" f32 GetCharacterGoalSpeed(struct APIOBJECT *);
typedef i32 (*AI_RESPAWN_ON_PATH)(struct APIOBJECT *);
extern "C" struct APIOBJECT *FUN_0049a4f0(void *, char *);
void FUN_00462840(void);
typedef NUVEC *(*FUN_00462840_fn)(struct AISYS *, struct AIPACKET *);
typedef struct AISYS AISYS;
extern "C" u8 AiLoadActivationDifficulty;
extern "C" i8 AiLoadMinimumRespawnCount;
extern "C" i8 AiLoadMaximumRespawnCount;
extern "C" f32 AiLoadMinimumRespawnTime;
extern "C" f32 AiLoadMaximumRespawnTime;

typedef struct AICONDITIONDEF {
    u8 pad00[0xc];
} AICONDITIONDEF;

typedef struct AIACTIONDEF {
    u8 pad00[0xc];
} AIACTIONDEF;

typedef struct APIOBJECT *(*APIOBJECT_FROM_ID)(u8);

struct AISYS {
    u8 pad00[0x1398];
};

typedef f32 (*AI_CHARACTER_GOAL_SPEED)(struct APIOBJECT *);
extern "C" void InitFn_APIOBJECTFromObjIDFn(APIOBJECT_FROM_ID);
typedef i32 AIFINDALTERNATIVESPECIALOBJECT(AISYS *system, struct nuhspecial_s *special);
extern "C" AIACTIONDEF lego_aiactiondefs[];
extern "C" AICONDITIONDEF lego_aiconditiondefs[];
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)

typedef struct APIOBJECT {
    u8 pad00[0x2b8];
} APIOBJECT;

#pragma pack(push, 1)
#pragma pack(pop)
extern "C" void InitFn_AIActionParseSpeed(AI_PARSE_SPEED);
extern "C" void InitFn_AIBigJumpToDestination(AI_BIG_JUMP_TO_DESTINATION);
extern "C" void InitFn_AIRespawnOnPath(AI_RESPAWN_ON_PATH);
extern "C" void InitFn_FindAlternativeSpecialObjectFn(AIFINDALTERNATIVESPECIALOBJECT *);
void FUN_00978750(void *);
typedef void (*FUN_00978750_fn)(void (*)(AISYS *, i32, NUGSCN *, VARIPTRTcs *, VARIPTRTcs *));
extern "C" void InitFn_GetHearDistance(AI_CHARACTER_DISTANCE);
void Unk_00978800(int);
typedef void (*Unk_00978800_fn)(AI_CHARACTER_DISTANCE);
extern "C" void InitFn_GlobalCharacterTypeID(i32 (*)(char *));
void FUN_00978730(unsigned char(__cdecl *)(char *));
typedef void (*FUN_00978730_fn)(AI_CHARACTER_DISTANCE);
void FUN_00978740(void *);
typedef void (*FUN_00978740_fn)(AI_CHARACTER_DISTANCE);
extern "C" void InitFn_LevelCharacterGlobalID(AI_LEVEL_CHARACTER_GLOBAL_ID);
extern "C" void InitFn_LevelCharacterTypeID(AI_LEVEL_CHARACTER_TYPE_ID);
extern "C" void InitFn_SpecialRouteCharacterTypeID(AI_LEVEL_CHARACTER_TYPE_ID);
void RegisterAIScriptActions(struct AIACTIONENTRY_s *);
typedef void (*RegisterAIScriptActions_fn)(AIACTIONDEF *);
void FUN_00974c60(struct AICONDITIONENTRY_s *);
typedef void (*FUN_00974c60_fn)(AICONDITIONDEF *);
extern "C" void FUN_0049b010(i32);
#pragma pack(push, 1)
#pragma pack(pop)
void FUN_009787c0(void *);
typedef void (*FUN_009787c0_fn)(AI_CHARACTER_GOAL_SPEED);
extern "C" void ClearAICreatures(void);
extern "C" u8 LevelCharacterTypeID(char *name);
extern "C" u8 SpecialRouteCharacterTypeID(char *name);
extern "C" char *LevelCharacterName(u8 index);
extern "C" char *SpecialRouteCharacterName(u8 id);
extern "C" i32 FUN_0049e810(u8 index);
extern "C" i32 FUN_0049b1f0(char *name);
extern "C" char *GlobalCharacterName(i32 id);
extern "C" void GlobalCharacterRender(NUVEC *position, i16 angle, i32 character, i32 unused, void *creature);
extern "C" void *GlobalCharacterHGobj(i32 id);
extern "C" i32 FUN_0049a310(char *name, u8 *speed);
f32 GetCharacterGoalSpeed(APIOBJECT *object);
extern "C" f32 GetViewRange(i32 id);
extern "C" f32 GetHearDistance(i32 id);
extern "C" f32 GetMaxViewHeight(i32 id);
extern "C" f32 GetMinViewHeight(i32 id);
extern "C" void GameAILoad(AISYS *system, i32 version, NUGSCN *unused2, VARIPTRTcs *buffer, VARIPTRTcs *buffer_end);
extern "C" i32 LevelCharacterGlobalID(APIOBJECT *apiobject);
extern "C" i32 GlobalCharacterTypeID(APIOBJECT *apiobject, NUVEC *destination);
char *FUN_0049a4c0(int);
typedef i32 (*FUN_0049a4c0_fn)(AISYS *system, nuhspecial_s *special);
APIOBJECT *GameAPIOBJECTFromObjID(u8 object_id);
void GameAISysSetGame(void);

void GameAISysInit(void) {
    ((RegisterAIScriptActions_fn)RegisterAIScriptActions)(lego_aiactiondefs);
    ((FUN_00974c60_fn)FUN_00974c60)(lego_aiconditiondefs);
    InitFn_LevelCharacterTypeID(LevelCharacterTypeID);
    InitFn_SpecialRouteCharacterTypeID(SpecialRouteCharacterTypeID);
    InitFn_LevelCharacterName(LevelCharacterName);
    InitFn_SpecialRouteCharacterName(SpecialRouteCharacterName);
    InitFn_LevelCharacterGlobalID(FUN_0049e810);
    InitFn_GlobalCharacterTypeID(FUN_0049b1f0);
    InitFn_GlobalCharacterName(GlobalCharacterName);
    InitFn_GlobalCharacterRender(GlobalCharacterRender);
    InitFn_GlobalCharacterHGobj(GlobalCharacterHGobj);
    InitFn_ClearAICreatures(ClearAICreatures);
    ((FUN_009787c0_fn)FUN_009787c0)(GetCharacterGoalSpeed);
    ((Unk_00978800_fn)Unk_00978800)(GetViewRange);
    InitFn_GetHearDistance(GetHearDistance);
    ((FUN_00978730_fn)FUN_00978730)(GetMaxViewHeight);
    ((FUN_00978740_fn)FUN_00978740)(GetMinViewHeight);
    ((FUN_00978750_fn)FUN_00978750)(GameAILoad);
    InitFn_AIActionParseSpeed(FUN_0049a310);
    InitFn_AIRespawnOnPath(LevelCharacterGlobalID);
    InitFn_AIBigJumpToDestination(GlobalCharacterTypeID);
    InitFn_FindAlternativeSpecialObjectFn(((FUN_0049a4c0_fn)FUN_0049a4c0));
    InitFn_APIOBJECTFromObjIDFn(GameAPIOBJECTFromObjID);
    ((FUN_009787e0_fn)FUN_009787e0)(FUN_0049a4f0);
    ((FUN_009787f0_fn)FUN_009787f0)(((FUN_00462840_fn)FUN_00462840));
    default_path_heighttol = 0.2f;
    AiLoadActivationDifficulty = 1;
    AiLoadMinimumRespawnTime = 0.0f;
    AiLoadMaximumRespawnTime = 0.0f;
    AiLoadMinimumRespawnCount = 0;
    AiLoadMaximumRespawnCount = 0;
    FUN_0049b010(1);
    GameAISysSetGame();
}

void AISysGetPathPos2(AISYS_s *system, nuvec_s *position, AIPATHINFO_s *info, nuvec_s *path_position, AIPATH_s *path, i32 a) {
    void *path_info = (void *)info;
    if (system != NULL && position != NULL && path_info != NULL) {
        PathPosPacket packet;
        PathPosObject object;
        memset(&object, 0, sizeof(object));
        memset(&packet, 0, sizeof(packet));
        object.ai = &packet;
        object.position = *position;
        packet.terrain_origin = *position;
        if (path != NULL) {
            AISysCharacterSetPath((AIPACKET_s *)&packet, path);
        }
        AISysGetCharacterPathPos(system, (GameObject_s *)&object, (AIPACKET_s *)&packet, 0xff, 1);
        memcpy(path_info, packet.path_info, 0x1c);
        if (path_position != NULL) {
            *path_position = packet.last_path_position;
        }
    }
}
