// from lb1 batman/unk_005be5b0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
struct AIPATH_s;
struct Unk631040Obj;
struct Unk_WorldApiObjSys;
struct Unk631040Obj;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

typedef struct SOCKPOSITION_s {
    u8 pad00;
    i8 sock_index; // 0x1
    u8 pad02[0x29];
    u8 flags;     // 0x2b
    f32 distance; // 0x2c
    u8 pad30[0x8];
} SOCKPOSITION;

struct AIPATHCNX_s;

typedef struct AIPATHINFO_s {
    u8 pad00[0x4];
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
    f32 width;    // 0x14
    u8 pad18[0x4];
} AIPATHINFO;

struct Unk_GameObject54_24 {
    u8 pad00[0xdc];
    f32 min_x; // 0xdc
    f32 min_z; // 0xe0
    f32 max_x; // 0xe4
    f32 max_z; // 0xe8
    u8 padec[0x8c];
    f32 gravity; // 0x178
    f32 fbc;     // 0x17c
    u8 pad180[0x84];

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

    u8 pad208[0x8];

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

    u8 pad21c[0x1c];
};

struct Unk_GameObject54 {
    u8 pad00[0x10];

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

    u8 pad14[0x18];
    Unk_GameObject54_24 *p24; // 0x2c
    u8 pad30[0x10];
};

struct PLAYERSUSPENSION {
    f32 height;   // 0x0
    f32 velocity; // 0x4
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

    u8 pad3c[0x1f94];
    Unk_GameObject54 *p54;      // 0x1fd0
    u16 facing_angle;           // 0x1fd4
    u16 movement_facing_angle;  // 0x1fd6
    nuvec_s position;           // 0x1fd8
    nuvec_s velocity;           // 0x1fe4
    nuvec_s collision_position; // 0x1ff0
    nuvec_s start_position;     // 0x1ffc
    nuvec_s v98;                // 0x2008
    u8 pad2014[0x4];
    f32 scale; // 0x2018
    u8 pad201c[0xcc];
    // GameObjectOrigin: collision_position -/+ radius and height, then the three
    nuvec_s collision_min;
    u8 pad20f4[0x18];
    nuvec_s lower_position; // 0x210c
    u8 pad2118[0xc];
    nuvec_s last_safe_position; // 0x2124
    nuvec_s v1c0;               // 0x2130
    nuvec_s respawn_position;   // 0x213c
    u8 pad2148[0x4];
    f32 radius; // 0x214c
    f32 height; // 0x2150
    u8 pad2154[0x14];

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

    u8 pad2170[0x10];
    u16 pitch_angle;            // 0x2180
    u16 movement_angle;         // 0x2182
    u16 roll_angle;             // 0x2184
    i16 supporting_platform_id; // 0x2186
    char b24c;                  // 0x2188
    i8 ground_flags;            // 0x2189
    u8 pad218a;
    i8 ground_layer; // 0x218b
    u8 pad218c;
    i8 surface; // 0x218d
    u8 pad218e[0x2];
    u8 b254; // 0x2190
    u8 pad2191[0x2];
    char b257; // 0x2193
    u8 pad2194;
    u8 b259; // 0x2195
    u8 pad2196[0x2];
    f32 f21c; // 0x2198
    u8 pad219c[0x30];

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

    u8 pad2304[0x20];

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

    u8 pad2340[0x7c];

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

    u8 pad23c0[0x3ec];
    SOCKPOSITION_s sock_position; // 0x27ac
    u8 pad27e4[0x84];
    PLAYERSUSPENSION suspension[4]; // 0x2868
    u8 pad2888[0x70];

    union {
        void *context_object;          // 0x9bc, what the context is about
        struct ATTRACTO_s *attracto;   // 0x9bc
        struct GIZPANEL_s *gizpanel;   // 0x9bc
        struct GRAPPLE_s *grapple;     // 0x9bc
        struct LEDGE_s *ledge;         // 0x9bc
        struct LEVER_s *lever;         // 0x9bc
        struct SIGNAL_s *signal;       // 0x9bc
        struct TECHNO_s *techno;       // 0x9bc
        struct TIGHTROPE_s *tightrope; // 0x9bc
        struct TUBE_s *tube;           // 0x9bc
        struct ZIPUP_s *zipup;         // 0x9bc
        nuvec_s *big_jump_destination; // 0x9bc, StartBigJump
    };

    u8 pad28fc[0x8];
    u16 saved_pitch; // 0x2904
    u8 pad2906[0x2];
    u16 saved_roll; // 0x2908
    u8 pad290a[0x2];
    i16 context_animation; // 0x290c
    u8 pad290e[0x7];
    u8 context_phase; // 0x2915
    u8 pad2916;
    char character_context; // 0x2917
    u8 pad2918[0x8];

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

    u8 pad2924[0x714];
    nuvec_s last_safe_camera_position; // 0x3038
    u8 pad3044[0x18];
    nuvec_s suspension_normal; // 0x305c
    u8 pad3068[0x24];
    GameObject_s *target1150; // 0x308c
    u8 pad3090[0x4];
    GameObject_s *p1158;           // 0x3094
    GameObject_s *last_takeover;   // 0x3098
    GameObject_s *coupled_trailer; // 0x309c
    i32 i1164;                     // 0x30a0
    u8 pad30a4[0xc4];
    f32 fall_recovery_timer; // 0x3168
    u8 pad316c[0x8];
    f32 f1238; // 0x3174
    u8 pad3178[0x8];
    f32 fall_hover_height; // 0x3180
    u8 pad3184[0x44];
    nuvec_s reset_velocity; // 0x31c8
    u8 pad31d4[0x74];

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

    u8 pad3250[0x8];
    u8 jump_variant_state; // 0x3258
    u8 pad3259[0xef];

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

    u8 pad3358[0x30];
    nuvec_s surface_normal; // 0x3388
    u8 pad3394[0xcc];
    f32 bottom1524; // 0x3460
    u8 pad3464[0x28];
    f32 camera_distance; // 0x348c
    u8 pad3490[0x2c];

    union {
        u32 flags1580; // 0x1580, 4 = can shoot off screen
        u8 b1580;      // 0x1580 low byte
    };

    u8 pad34c0[0x1a];
    u16 shadow_pitch;      // 0x34da
    u16 shadow_roll;       // 0x34dc
    u16 surface_pitch;     // 0x34de
    u16 surface_roll;      // 0x34e0
    u16 tilt_target_pitch; // 0x34e2
    u16 tilt_target_roll;  // 0x34e4
    u8 pad34e6[0xe];
    i16 s15b8; // 0x34f4
    u8 pad34f6[0x8];
    u8 b15c2; // 0x34fe
    u8 pad34ff[0x45];
    nuvec_s saved_position; // 0x3544
    u8 pad3550[0x34];
};

struct AISYS_s;

struct AIPATHCNX_s {
    u8 pad00[0x18];
    f32 distance; // 0x18
    u8 pad1c[0xc];
};

struct AIPACKET_s;

struct AISYS_s {
    u8 pad00[0x16a4];
};

struct AIPACKET_s {
    u8 pad00[0x158];
    AIPATHINFO path_info; // 0x158
    u8 pad174[0x7c];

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

struct TERRSURFACE_s {
    u8 pad00[0x14];
    u32 flags; // 0x14
    u8 pad18[0x4];
};

#define ClimbTypes ((struct ClimbType_s *)&SurfaceTypes[0].flags)
extern i16 g_unk00ec7b0c;
extern i32 BonusArea;

typedef struct CHARCONTEXTINFO_s {
    u8 pad00[0x8];
    unsigned __int64 flags; // 0x8
} CHARCONTEXTINFO;

typedef struct GAMECAMERA_s {
    // size 0x240
    SOCKPOSITION sock_position;
    u8 pad38[0xe4];
    NUVEC position; // 0x11c
    NUVEC target;   // 0x128
    u8 pad134[0x88];
    f32 blend_time;     // 0x1bc
    f32 blend_duration; // 0x1c0
    u8 pad1c4[0x50];
    i8 mode; // 0x214
    u8 pad215[0x2b];
} GAMECAMERA;

extern GAMECAMERA_s *GameCam;

static f32 NuFabs(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
}

static f32 FUN_00787f00(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

static f32 NuCosApprox(i32 angle) {
    return FUN_00787f00(angle + 0x4000);
}

extern "C" f32 NuVecNorm(struct nuvec_s *out, struct nuvec_s *v);

extern "C" void NuVecCross(struct nuvec_s *out, const struct nuvec_s *left, const struct nuvec_s *right);

void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecScale(NUVEC *out, NUVEC *v, float s);
extern "C" void NuVecCross(NUVEC *out, const NUVEC *left, const NUVEC *right);
extern "C" float NuVecNorm(NUVEC *out, NUVEC *v);
extern "C" void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);

typedef struct LEVELDATA_s {
    u8 pad00[0x62];
    i16 index; // 0x62
    u32 flags; // 0x64
    u8 pad68[0xe8];
} LEVELDATA;

struct GAMECAMERA_s;

struct WORLDINFO_s {
    u8 pad00[0x130];
    struct LEVELDATA_s *current_level; // 0x130
    u8 pad134[0xe4];
    struct Unk_WorldApiObjSys *api_object_sys; // 0x218
    u8 pad21c[0x224];
    AISYS_s *aisys; // 0x440
    u8 pad444[0x4f84];
};

extern WORLDINFO_s *WORLD;
extern i32 (*LastSafePosExtraFn)(GameObject_s *object);
static f32 NuFabs(f32 f);
static f32 FUN_00787f00(i32 angle);
static f32 NuCosApprox(i32 angle);

f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 terrain_mask);

extern CHARCONTEXTINFO *CInfo;
extern "C" i32 GameObjectNearFloor(GameObject_s *object, f32 height, f32 *distance);
extern f32 FRAMETIME;
#define VOLATILE_FRAMETIME (*(volatile f32 *)&FRAMETIME)

void FUN_00791470(struct Unk636440Obj *, float *, struct nuvec_s *);
typedef void (*FUN_00791470_fn)(Unk631040Obj *obj, f32 *m, nuvec_s *out);

f32 FUN_00574310(GameObject_s *obj, f32 *out);
void FUN_007bb120(char *obj, f32 *out);
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);
i32 RotDiff(u16 current, u16 target);
u16 SeekRot(u16 current, u16 target, f32 rate);
extern i32 VehicleArea;
extern i32 lb1_var_00aca580;
extern i32 lb1_var_00aca588;
extern i32 g_unk00960574;
extern i32 g_unk00ec6f28;
extern i32 g_unk00ec6e80;
extern i32 g_unk00ec6e84;
extern i32 g_unk00ec6e88;
extern i32 g_unk00ec7038;
extern i32 g_unk00ec703c;
extern i32 g_unk00ec7040;
extern i32 g_unk00ec6e8c;
extern i16 g_unk00ec7d4c;
struct ClimbType_s;
extern struct TERRSURFACE_s SurfaceTypes[32];
extern u16 temp_xrot;
extern i16 temp_zrot;
extern nuvec_s v000;

void GameObjectRotation(GameObject_s *object, i32 mode) {
    Unk_GameObject54_24 *game;
    u16 x;
    u16 z;
    u16 target_x;
    u16 target_z;
    u32 flags;
    i32 vehicle;
    i32 magnet = 0;
    i32 surface_slide = 0;
    i32 sliding;
    i32 grapple;
    i32 alignment;
    i32 reflection;
    nuvec_s direction;

    if (object->p54->p24->four_point_suspension) {
        nuvec_s normal;
        nuvec_s corner[3];
        nuvec_s first_edge;
        nuvec_s second_edge;
        nuvec_s points[4];
        nuvec_s offsets[4];
        nuvec_s base;
        nuvec_s sample;
        PLAYERSUSPENSION *suspension = object->suspension;
        f32 drop = object->position.y - object->start_position.y;
        f32 rate = drop / (const f32 &)VOLATILE_FRAMETIME;
        f32 gravity = (VehicleArea != 0 ? -10.0f : -5.0f) * (const f32 &)VOLATILE_FRAMETIME;
        f32 height;
        f32 size;
        f32 width;
        i32 index;
        ((FUN_00791470_fn)FUN_00791470)((Unk631040Obj *)object, (f32 *)offsets, NULL);
        size = NuFabs(object->p54->p24->min_z - object->p54->p24->max_z);
        width = NuFabs(object->p54->p24->min_x - object->p54->p24->max_x);
        if (width > size) {
            size = width;
        }
        size *= 0.5;
        base.x = object->position.x;
        base.y = object->bottom1524 * object->scale + object->position.y;
        base.z = object->position.z;
        for (index = 0; index < 4; ++index, ++suspension) {
            NuVecRotateY(&points[index], &offsets[index], object->movement_angle);
            NuVecAdd(&points[index], &points[index], &base);
            sample.x = points[index].x;
            sample.y = base.y;
            sample.z = points[index].z;
            height = GameShadow((GameObject_s *)object, &sample, size, -1);
            if (height == 2000000.0f) {
                suspension->height = base.y;
                suspension->velocity = drop / (const f32 &)VOLATILE_FRAMETIME;
            } else {
                suspension->height = suspension->height + drop;
                suspension->velocity = suspension->velocity + gravity;
                suspension->height += suspension->velocity * (const f32 &)VOLATILE_FRAMETIME;
                if (suspension->height < height) {
                    suspension->height = height;
                    suspension->velocity = rate;
                }
                height = base.y - object->radius * 2.0f;
                if (suspension->height < height) {
                    suspension->height = height;
                    suspension->velocity = rate;
                } else {
                    height = object->radius * 3.0 + base.y;
                    if (suspension->height > height) {
                        suspension->height = height;
                        suspension->velocity = rate;
                    }
                }
            }
            corner[0].x = points[index].x;
            corner[0].y = suspension->height;
            corner[0].z = points[index].z;
        }
        normal = v000;
        for (index = 0; index < 4;) {
            i32 next_index = (index + 1) % 4;
            i32 after_index = (next_index + 1) % 4;
            corner[0].x = points[index].x;
            corner[0].y = object->suspension[index].height;
            corner[0].z = points[index].z;
            corner[1].x = points[next_index].x;
            corner[1].y = object->suspension[next_index].height;
            corner[1].z = points[next_index].z;
            corner[2].x = points[after_index].x;
            corner[2].y = object->suspension[after_index].height;
            corner[2].z = points[after_index].z;
            NuVecSub(&first_edge, &corner[1], &corner[0]);
            NuVecSub(&second_edge, &corner[2], &corner[0]);
            NuVecCross(&first_edge, &first_edge, &second_edge);
            NuVecAdd(&normal, &normal, &first_edge);
            index++;
        }
        NuVecScale(&normal, &normal, 0.25f);
        if (normal.y > 0.0f) {
            NuVecNorm(&object->suspension_normal, &normal);
        }
    }

    if (g_unk00960574 != -1 && object->character_context == g_unk00960574) {
        vehicle = 1;
    } else {
        vehicle = 0;
    }

    if (lb1_var_00aca588 != 0 && (object->p54->p24->flags14c & 0x2000) != 0 && !vehicle) {
        if (object->surface >= 0 && object->surface < 0x20 && (((u32(*)[7])ClimbTypes)[object->surface][0] & 0x200) != 0) {
            surface_slide = 1;
        } else if (g_unk00ec6e8c != -1 && object->character_context == g_unk00ec6e8c) {
            surface_slide = 1;
        } else {
            return;
        }
    } else if (lb1_var_00aca580 != 0 && g_unk00ec6f28 != -1 && object->character_context == g_unk00ec6f28 &&
               (object->context_variant_flags & 0x200) != 0 && (object->context_variant_flags & 0x40) != 0) {
        return;
    }

    if ((object->b1fc & 4) == 0) {
        if (object->p54->p24->four_point_suspension && !vehicle) {
            FindAnglesZX(&object->suspension_normal, &object->surface_pitch, &object->surface_roll);
        } else if (object->surface_normal.x != 0.0f || object->surface_normal.y != 1.0f || object->surface_normal.z != 0.0f) {
            FindAnglesZX(&object->surface_normal, &object->surface_pitch, &object->surface_roll);
        } else {
            object->surface_roll = 0;
            object->surface_pitch = 0;
        }
    }

    temp_xrot = object->surface_pitch;
    temp_zrot = object->surface_roll;
    x = temp_xrot;
    z = temp_zrot;
    game = object->p54->p24;
    flags = game->flags13c;
    sliding = (flags & 0x200) != 0 && g_unk00ec6e8c != -1 && object->character_context == g_unk00ec6e8c;
    grapple = g_unk00ec6e80 != -1 && object->character_context != -1 &&
              (object->character_context == g_unk00ec6e80 || object->character_context == g_unk00ec6e84 ||
               object->character_context == g_unk00ec6e88) &&
              object->context_phase == 0;
    if (object->character_context != -1 &&
        (object->character_context == g_unk00ec7038 || object->character_context == g_unk00ec703c ||
         object->character_context == g_unk00ec7040) &&
        (g_unk00ec7d4c == -1 || object->context_animation != g_unk00ec7d4c) &&
        (g_unk00ec7b0c == -1 || object->context_animation != g_unk00ec7b0c) && object->techno != NULL) {
        if ((((u8 *)object->context_object)[0x5e] & 4) != 0) {
            magnet = 1;
        } else if ((flags & 0x10000000) != 0) {
            magnet = 1;
        }
    }

    alignment = 0;
    if (object->b15c2 == 2 &&
        (((object->p54->model_flags & 0x100) != 0 && !vehicle) || ((flags & 0x200000) != 0 && !vehicle) || surface_slide || sliding)) {
        f32 hover = (object->p54->model_flags & 0x2000) != 0 ? FUN_00574310((GameObject_s *)object, NULL) : game->fbc;
        if (hover > 0.0f) {
            if (object->f21c != 2000000.0f) {
                f32 limit = 2.5 * hover;
                f32 fraction = object->collision_min.y - object->f21c;
                if (fraction < hover) {
                    fraction = 1.0f;
                } else if (limit > fraction) {
                    fraction = 1.0f - (fraction - hover) / (limit - hover);
                } else {
                    fraction = 0.0f;
                }
                x = (u16)((f32)RotDiff(0, temp_xrot) * fraction);
                z = (u16)((f32)RotDiff(0, temp_zrot) * fraction);
            } else {
                x = z = 0;
            }
            alignment = 2;
        } else if (object->ground_flags != 0 || (object->p54->p24->four_point_suspension && !vehicle) || surface_slide || sliding) {
            alignment = 1;
            if (object->p54->p24->four_point_suspension && GameObjectNearFloor((GameObject_s *)object, 3.0f, NULL)) {
                alignment = 2;
            }
        } else if ((object->p54->model_flags & 0x100) != 0 && (g_unk00960574 == 0 || object->character_context != g_unk00960574) &&
                   object->p54->p24->fbc == 0.0f && (object->p54->p24->flags13c & 0x100) != 0 && object->f21c != 2000000.0f) {
            f32 vertical_gap = object->collision_min.y - object->f21c;
            if (vertical_gap < object->height) {
                alignment = 1;
            }
        }
    }

    reflection = (object->p54->model_flags & 0x2000) != 0 && object->p54->p24->fbc > 0.0f &&
                 (object->ground_layer == 7 || object->ground_layer == 0x10) && object->b24c == -1;

    if (mode == 1) {
        object->shadow_pitch = x;
        object->shadow_roll = z;
        if (alignment != 0) {
            if (magnet) {
                if ((g_unk00ec7d4c != -1 && object->context_animation == g_unk00ec7d4c) ||
                    (g_unk00ec7b0c != -1 && object->context_animation == g_unk00ec7b0c)) {
                    object->pitch_angle = 0;
                    object->roll_angle = 0;
                } else {
                    object->pitch_angle = object->saved_pitch;
                    object->roll_angle = object->saved_roll;
                }
            } else if (grapple) {
                FUN_007bb120((char *)object, (f32 *)&direction);
                NuVecSub(&direction, &direction, &object->collision_position);
                FindAnglesZX(&direction, &object->pitch_angle, &object->roll_angle);
            } else if (reflection) {
                object->pitch_angle = object->tilt_target_pitch;
                object->roll_angle = object->tilt_target_roll;
            } else if (!(alignment == 2 || object->surface_normal.y > NuCosApprox(0x2000))) {
                object->pitch_angle = 0;
                object->roll_angle = 0;
            } else {
                object->pitch_angle = x;
                object->roll_angle = z;
            }
        } else {
            object->pitch_angle = object->roll_angle = 0;
        }
    } else if (mode == 2) {
        if (object->shadow_pitch != object->surface_pitch) {
            object->shadow_pitch = SeekRot(object->shadow_pitch, x, 8.0f);
        }
        if (object->shadow_roll != object->surface_roll) {
            object->shadow_roll = SeekRot(object->shadow_roll, z, 8.0f);
        }
        if (object->b15c2 == 2) {
            if (magnet) {
                if ((g_unk00ec7d4c != -1 && object->context_animation == g_unk00ec7d4c) ||
                    (g_unk00ec7b0c != -1 && object->context_animation == g_unk00ec7b0c)) {
                    object->pitch_angle = target_x = 0;
                    object->roll_angle = target_z = 0;
                } else {
                    target_x = object->saved_pitch;
                    target_z = object->saved_roll;
                }
            } else if (grapple) {
                FUN_007bb120((char *)object, (f32 *)&direction);
                NuVecSub(&direction, &direction, &object->collision_position);
                FindAnglesZX(&direction, &target_x, &target_z);
            } else if (reflection) {
                target_x = object->tilt_target_pitch;
                target_z = object->tilt_target_roll;
            } else if (alignment == 2 || (alignment != 0 && object->surface_normal.y > NuCosApprox(0x2000))) {
                target_x = x;
                target_z = z;
            } else {
                target_z = 0;
                target_x = 0;
            }

            if (object->pitch_angle != target_x) {
                object->pitch_angle = SeekRot(object->pitch_angle, target_x, 8.0f);
            }
            if (object->roll_angle != target_z) {
                object->roll_angle = SeekRot(object->roll_angle, target_z, 8.0f);
            }
        }
    }
}

extern nuvec_s plr_lastpos;
void InitSurfaceInfo(GameObject_s *object);
i32 SetObjOnSurface(GameObject_s *object, i32 a);

void AISysGetCharacterPathPos(AISYS_s *system, GameObject_s *obj, AIPACKET_s *packet, i32 checks, i32 ground);

void SnapCreaturePos(GameObject_s *object, nuvec_s *position, i32 angle, AIPATHINFO *path_info, i32 set_on_surface) {
    object->position = *position;
    object->movement_angle = angle;
    object->facing_angle = angle;
    object->movement_facing_angle = angle;
    object->collision_position = object->position;
    object->v98 = object->position;
    plr_lastpos = object->collision_position;
    object->start_position = object->collision_position;
    object->respawn_position = object->position;
    object->last_safe_position = object->position;
    object->saved_position = object->position;
    object->reset_velocity = v000;
    object->velocity = object->reset_velocity;
    InitSurfaceInfo(object);
    if (set_on_surface != 0) {
        SetObjOnSurface(object, 0);
    }
    if (path_info != NULL) {
        *(AIPATHINFO *)((u8 *)object + 0x3e8) = *path_info;
    } else {
        AISysGetCharacterPathPos(WORLD->aisys, (GameObject_s *)object, (AIPACKET_s *)object->process290, 0xff, 1);
    }
}

extern i32 g_unk00ec6e24;
extern i32 g_unk00ec6e5c;
extern i32 g_unk00ec6e60;
extern i32 g_unk00ec6eb8;
extern TERRSURFACE_s SurfaceTypes[32];
extern TERRSURFACE_s LayerTypes[17];
extern i32 LevSafePlatID[2];
i32 NoLayerKill(GameObject_s *object);

#define CLEARTAKEOVER005C04C0(object)                                                                                                      \
    {                                                                                                                                      \
        if ((object)->last_takeover != NULL && !((object)->flags1580 & 8) &&                                                               \
            (g_unk00ec6e60 == -1 || (object)->character_context != g_unk00ec6e60) &&                                                       \
            (g_unk00ec6e5c == -1 || (object)->character_context != g_unk00ec6e5c))                                                         \
            (object)->last_takeover = NULL;                                                                                                \
    }

void UpdateLastSafePosition(GameObject_s *object) {
    object->flags1414 &= ~0x1000000;
    if (object->b257 == 0 && (g_unk00ec6e24 == -1 || object->character_context != g_unk00ec6e24) && !(object->b1fc & 4)) {
        object->v1c0 = object->position;
        GameObject_s *terrain_object =
            object->p1158 != NULL && g_unk00ec6e5c != -1 && object->character_context == g_unk00ec6e5c ? object->p1158 : object;
        i8 surface = terrain_object->surface;
        i32 unsafe;
        if (surface != -1 && (SurfaceTypes[surface].flags & 0x8e041)) {
            unsafe = 1;
        } else {
            i8 layer = terrain_object->ground_layer;
            if (layer != -1 && ((LayerTypes[layer].flags & 1) || layer == 9)) {
                unsafe = 1;
            } else if (LayerTypes[layer].flags & 0x700000) {
                unsafe = 1;
            } else {
                unsafe = 0;
            }
        }
        if (unsafe && VehicleArea != 0 && BonusArea != 0 && terrain_object->p54->p24->fbc > 0.0f) {
            unsafe = 0;
        }
        {
            if (object->flags1414 & 0x20) {
                goto not_safe;
            }
            char context = object->character_context;
            if (CInfo[context].flags & 0x800000000) {
                goto not_safe;
            }
            if (object->ground_flags == 0 &&
                (context == -1 ||
                 (context != g_unk00ec6e5c && context != g_unk00ec6eb8 && context != g_unk00ec6e60 && context != g_unk00960574)) &&
                VehicleArea == 0) {
                u32 flags = object->p54->model_flags;
                if (((flags & 0x2000) == 0 || !(object->p54->p24->fbc > 0.0f)) &&
                    ((flags & 0x8000) == 0 || object->jump_variant_state != 1)) {
                    goto not_safe;
                }
            }
            if (object->f21c == 2000000.0f) {
                goto not_safe;
            }
            i16 platform = object->s15b8;
            i16 shadow_platform;
            if (!((platform == -1 || platform == LevSafePlatID[0] || platform == LevSafePlatID[1]) &&
                  ((shadow_platform = object->supporting_platform_id) == -1 || shadow_platform == LevSafePlatID[0] ||
                   shadow_platform == LevSafePlatID[1])) &&
                (LastSafePosExtraFn == NULL || !LastSafePosExtraFn(object))) {
                goto not_safe;
            }
            if (!(object->lower_position.y > object->f21c - 0.1f) || unsafe) {
                goto not_safe;
            }
            object->flags1414 |= 0x1000000;
            object->last_safe_position = object->position;
            object->fall_recovery_timer = 0.0f;
            if ((((AIPATHINFO *)((u8 *)object + 0x3e8))->flags & 1) &&
                (((u32 *)((AIPATHINFO *)((u8 *)object + 0x3e8))->connection)[1] |
                 ((u32 *)((AIPATHINFO *)((u8 *)object + 0x3e8))->connection)[0]) == 0) {
                CLEARTAKEOVER005C04C0(object);
                object->respawn_position = object->position;
                object->flags1fc |= 0x2000;
            }
            if ((object->b24c == 0 || object->b24c == 1) && object->f1238 <= 0.0f && GameCam->blend_time >= GameCam->blend_duration &&
                object->sock_position.sock_index != -1) {
                CLEARTAKEOVER005C04C0(object);
                object->last_safe_camera_position = object->position;
            }
            goto done;
        }
    not_safe: {
        i8 edge_layer;
        if ((object->b1fc & 0x84) && (edge_layer = object->ground_layer) != -1 && (LayerTypes[edge_layer].flags & 1) &&
            !NoLayerKill(object)) {
            if (object->fall_recovery_timer <= 0.0f) {
                object->fall_hover_height = object->position.y;
            }
            object->fall_recovery_timer += VOLATILE_FRAMETIME;
        } else {
            object->fall_recovery_timer = 0.0f;
        }
        if (WORLD->current_level->flags & 0x40000) {
            object->last_safe_position = object->position;
        }
    }
    }
done:
    if (!(object->flags1414 & 0x4000000) && !(object->flags1fc & 0x84) &&
        (g_unk00ec6eb8 == -1 || object->character_context != g_unk00ec6eb8) && (object->flags1fc & 0x2000)) {
        if (((AIPATHINFO *)((u8 *)object + 0x3e8))->flags & 1) {
            CLEARTAKEOVER005C04C0(object);
        }
        object->last_safe_position = object->respawn_position;
    }
    object->flags1414 &= ~0x20;
}
