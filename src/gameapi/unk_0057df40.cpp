// from lb1 batman/move_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>
struct FRAME_PAD;
struct JHeld;
struct JNearest;
struct Obj0065c530;
struct Obj631c70;
struct Unk5e5a20Obj;
struct Unk631c30Obj;
struct gameobject_s;
struct nupad_s;
struct Obj0065c530;
struct Obj631c70;
struct Unk5e5a20Obj;
struct Unk631c30Obj;
struct gameobject_s;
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

struct nugspline_s {
    u8 pad00[0xc];
};

struct GameObject_s;

typedef struct SOCKROT_s {
    u16 x; // 0x0
    u16 y; // 0x2
} SOCKROT;

typedef struct SOCKPOSITION_s {
    u8 pad00;
    i8 sock_index; // 0x1
    u8 pad02[0x22];
    SOCKROT midpoint_rotation; // 0x24
    u8 pad28[0x3];
    u8 flags;     // 0x2b
    f32 distance; // 0x2c
    u8 pad30[0x8];
} SOCKPOSITION;

typedef struct AIPATHINFO_s {
    u8 pad00[0xe];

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

struct GAMEPAD_s;

struct Unk_GameObject54_24 {
    u8 pad00[0x160];
    f32 idle_speed; // 0x160
    u8 pad164[0x8];
    f32 run_speed; // 0x16c
    u8 pad170[0x58];
    f32 turn_rate; // 0x1c8
    u8 pad1cc[0x38];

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

    u8 pad21c[0x116];

    union {
        u8 hover_fall_mode; // 0x22b
        i8 b22b;
    };

    u8 pad333;
};

struct Unk_GameObject54 {
    u8 pad00[0xc];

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

    u8 pad10[0x1c];
    Unk_GameObject54_24 *p24; // 0x2c
    u8 pad30[0x10];
};

struct GameObject_s {
    u8 pad00[0x4];
    struct Unk_GameObject4 *p4; // 0x4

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
    Unk_GameObject54 *p54; // 0x1fd0
    u16 facing_angle;      // 0x1fd4
    u8 pad1fd6[0x2];
    nuvec_s position; // 0x1fd8
    nuvec_s velocity; // 0x1fe4
    u8 pad1ff0[0xc];
    nuvec_s collision_position; // 0x1ffc
    u8 pad2008[0x1c];
    f32 scale; // 0x2024
    u8 pad2028[0x130];
    f32 radius; // 0x2158
    f32 height; // 0x215c
    u8 pad2160[0x14];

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

    u8 pad217c[0x1c];
    f32 f21c; // 0x2198
    u8 pad219c[0x26];
    u16 movement_angle; // 0x21c2
    u8 pad21c4[0x4];
    char b24c;       // 0x21c8
    i8 ground_flags; // 0x21c9
    u8 pad21ca[0x9];
    char b257; // 0x21d3
    u8 pad21d4[0x38];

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

    u8 pad2344[0xb8];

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

    u8 pad2400[0x3ec];
    SOCKPOSITION_s sock_position; // 0x27ec
    nuvec_s contact_position;     // 0x2824
    nuvec_s contact_normal;       // 0x2830
    u8 pad283c[0xcc];
    f32 context_timer; // 0x2908
    f32 f990;          // 0x290c
    u8 pad2910[0x4];
    f32 context_duration; // 0x2914
    u8 pad2918[0xc];
    GameObject_s *force_target; // 0x2924
    u8 pad2928[0x24];
    i16 context_animation; // 0x294c
    u8 pad294e[0x7];
    u8 context_phase; // 0x2955
    u8 pad2956;
    char character_context; // 0x2957
    u8 pad2958[0x3];
    u8 action_movement_state; // 0x295b
    u8 pad295c[0x2];
    u8 hit_variant; // 0x295e
    u8 pad295f;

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

    u8 pad2964[0x19b];
    u8 glow_pending_kind; // 0x2aff
    u8 pad2b00[0x554];
    f32 f10d8; // 0x3054
    u8 pad3058[0x4];
    f32 f10e0; // 0x305c
    u8 pad3060[0x48];
    GAMEPAD_s *p112c; // 0x30a8
    u8 pad30ac[0x10c];
    f32 fall_animation_timer; // 0x31b8
    u8 pad31bc[0x4c];
    nuvec_s reset_velocity; // 0x3208
    u8 pad3214[0x74];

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

    u8 pad3290[0x11];
    u8 in_narrow_socket; // 0x32a1
    u8 pad32a2[0xba];
    f32 current_speed_mul; // 0x335c
    u8 pad3360[0x28];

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

    u8 pad3398[0x24];
    nuvec_s target_velocity; // 0x33bc
    u8 pad33c8[0x164];
    i16 character_id; // 0x352c
    u8 pad352e[0xe];
    u8 contact_count; // 0x353c
    u8 pad353d[0x2];
    u8 reflection_enabled; // 0x353f
    u8 reflection_active;  // 0x3540
    u8 pad3541[0x2];
    i8 current_hp; // 0x3543
    u8 pad3544[0x20];
    GameObject_s *opponent; // 0x3564
    u8 pad3568[0x40];
    i16 s162c; // 0x35a8
    u8 pad35aa[0x1a];
};

extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;
struct numtx_s;
typedef struct numtx_s NUMTX;
struct nuvec_s;

typedef struct CHARCONTEXTINFO_s {
    u8 pad00[0x8];
    unsigned __int64 flags; // 0x8
} CHARCONTEXTINFO;

typedef struct numtx_s NUMTX;
typedef struct nuvec_s NUVEC;

struct GAMEPAD_s {
    // size 0x60
    union {
        struct FRAME_PAD *bound_pad; // 0x00
        struct nupad_s *pad;         // 0x00, the same pad: what NewRumble takes
    };

    u8 pad04[0x22];
    u16 input_angle;     // 0x26
    f32 input_magnitude; // 0x28
    u8 pad2c[0x10];
    f32 waggle_magnitude; // 0x3c
    u8 pad40[0x1a];

    union { // size 0x2
        u16 runtime_flags;
        u8 b5a; // 0x5a low byte

        struct {                       // size 0x2
            u16 allocated : 1;         // 0x5a:0 (GamePad_Allocate)
            u16 : 2;                   // 0x5a:1
            u16 waggle : 1;            // 0x5a:3 (GAMEPAD_WAGGLE)
            u16 : 2;                   // 0x5a:4
            u16 magnitude_changed : 1; // 0x5a:6
            u16 : 9;                   // 0x5a:7
        };
    }; // 0x5a

    u8 pad5c[0x4];
};

struct TIMER_s {
    // size 0x10
    union {
        struct {
            f32 time_elapsed;             // 0x00
            f32 last_time_elapsed;        // 0x04
            f32 time_elapsed_mod_seconds; // 0x08
        };

        nuvec_s elapsed_components; // 0x00
    };

    u8 pad0c[0x4];
};

typedef struct TIMER_s TIMER;
struct nugspline_s;

static f32 NuFabs(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
}

static f32 NuSinApprox(i32 angle) {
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
    return NuSinApprox(angle + 0x4000);
}

extern "C" f32 NuVecNorm(struct nuvec_s *out, struct nuvec_s *v);

static void FUN_005764e0(f32 *m, i32 a) {
    f32 cosx = NuCosApprox(a);
    f32 sinx = NuSinApprox(a);
    f32 m01 = m[1];
    f32 m11 = m[5];
    f32 m21 = m[9];
    f32 m31 = m[13];

    m[1] = -(m[2] * sinx) + m01 * cosx;
    m[2] = m01 * sinx + m[2] * cosx;
    m[5] = m11 * cosx - m[6] * sinx;
    m[6] = m11 * sinx + m[6] * cosx;
    m[9] = m21 * cosx - m[10] * sinx;
    m[10] = m21 * sinx + m[10] * cosx;
    m[13] = m31 * cosx - m[14] * sinx;
    m[14] = m31 * sinx + m[14] * cosx;
}

static void FUN_005765e0(f32 *m, i32 a) {
    f32 cosx = NuCosApprox(a);
    f32 sinx = NuSinApprox(a);
    f32 m00 = m[0];
    f32 m10 = m[4];
    f32 m20 = m[8];
    f32 m30 = m[12];

    m[0] = m00 * cosx + m[2] * sinx;
    m[2] = m[2] * cosx - m00 * sinx;
    m[4] = m10 * cosx + m[6] * sinx;
    m[6] = m[6] * cosx - m10 * sinx;
    m[8] = m20 * cosx + m[10] * sinx;
    m[10] = m[10] * cosx - m20 * sinx;
    m[12] = m30 * cosx + m[14] * sinx;
    m[14] = m[14] * cosx - m30 * sinx;
}

extern "C" float NuVecNorm(NUVEC *out, NUVEC *v);
float NuVecDistSqr(NUVEC *a, NUVEC *b, NUVEC *d);
void NuVecRotateX(NUVEC *v, NUVEC *v0, i32 a);
extern "C" void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);
int qrand(void);
i32 FUN_00575260(f32 dx, f32 dy);

typedef struct LEVELDATA_s {
    char dir[0x40]; // 0x0
    u8 pad40[0x22];
    i16 index; // 0x62
    u32 flags; // 0x64
    u8 pad68[0x68];
    f32 reflect_y; // 0xd0
    u8 padd4[0x7c];
} LEVELDATA;

struct WORLDINFO_s {
    u8 pad00[0x12c];
    struct LEVELDATA_s *current_level; // 0x12c
    u8 pad130[0x46ec];
    struct SpecialObj0065e720 *splines; // 0x481c
    u8 pad4820[0xb94];
    void *lightning; // 0x53b4
    u8 pad53b8[0x10];
};

extern WORLDINFO_s *WORLD;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

struct CInfoEntry {
    u8 pad00[0x8];
    u64 flags; // 0x8
};

extern CHARCONTEXTINFO *CInfo;
extern f32 lb1_var_942e40;
extern f32 g_unk00f107c4;
struct WORLDINFO_s;
struct JPad;
struct JGameChar;
struct JCharData;
struct JObj;

struct JPad {
    u8 pad00[0x28];
    f32 input_magnitude; // 0x28
    u8 pad2c[0x10];
    f32 waggle_magnitude; // 0x3c
    u8 pad40[0x18];
};

struct JGameChar {
    u8 pad00[0x164];
    f32 idle_speed; // 0x164
    u8 pad168[0x4];
    f32 run_speed; // 0x16c
    u8 pad170[0x8];
    f32 unknown_bc; // 0x178
    u8 pad17c[0x48];
    f32 turn_rate; // 0x1c4
    u8 pad1c8[0x30];
    u32 flags_13c; // 0x1f8
    u8 pad1fc[0x38];
};

struct JCharData {
    u8 pad00[0x4];
    u32 model_flags; // 0x4
    u8 pad_pad08[0x1fb8];
    u8 pad08[0x24];
    JGameChar *game_character; // 0x2c
    u8 pad30[0x18];
};

struct JObj {
    u8 pad00[0x12];
    u16 facing_angle; // 0x12
    nuvec_s position; // 0x14
    f32 velocity_x;   // 0x20
    f32 velocity_y;   // 0x24
    u8 pad28[0x6b9];
    i8 sock_index; // 0x6e1
    u8 pad6e2[0x24];
    u16 sock_heading; // 0x706
    u8 pad708[0xc8];
    nuvec_s ai_update_position; // 0x7d0
    u8 pad7dc[0x28];
    f32 context_timer; // 0x804
    u8 pad808[0x8];
    f32 context_duration; // 0x810
    u8 pad814[0xc];
    JObj *force_target; // 0x820
    u8 pad824[0x25];
    i16 context_animation; // 0x849
    u8 pad84b[0x5];
    u8 context_phase; // 0x852
    u8 pad853;
    u8 character_context; // 0x854
    u8 pad855[0x18d];
    u32 glow_pending; // 0x9e0
    u8 pad9e4[0xc];
    f32 glow_radius; // 0x9f0
    u8 pad9f4[0x7];
    u8 glow_pending_kind; // 0x9fb
    u8 pad9fc[0xcd8];
    f32 current_speed_mul; // 0x16d4
    u8 pad16d8[0x54];
    JPad *pad; // 0x1734
    u8 pad1738[0x1c];
    struct JHeld *held; // 0x174c
    u8 pad1750[0x18];
    JObj *takeover_source; // 0x1768
    u8 pad176c[0x9c];
    f32 f11e4; // 0x1808
    u8 pad180c[0x22a];
    i16 lean_angle_1306; // 0x1a36
    u8 pad1a38[0x8];
    u32 flags_1310; // 0x1a40
    u8 pad1a44[0x11];
    u8 in_narrow_socket; // 0x1a55
    u8 pad1a56[0x2a2];
    u32 flags_1414; // 0x1d18
    u8 pad1d1c[0x48];
    nuvec_s target_velocity; // 0x1d44
    u8 pad1d50[0x18e];
    u8 movement_mode; // 0x1ee2
    u8 pad1ee3[0xa5];
    u32 anim_packet[1]; // 0x1f84
    u8 pad1f88[0x44];
    JCharData *character_data; // 0x1fd0
    u8 pad1fd4[0xc];
    f32 velocity_z; // 0x1fe0
    u8 pad1fe4[0x10];
    nuvec_s collision_position; // 0x1ff0
    u8 pad1ffc[0x150];
    u32 flags_1fc; // 0x214c
    u8 pad2150[0x2c];
    u8 pad244; // 0x2194
    u8 pad2195;
    u16 movement_angle; // 0x2196
    u32 pad248[1];      // 0x2198
    u8 pad_player_index[0x18];
    u8 player_index; // 0x219c
    u8 pad219d[0xa];
    u8 dead; // 0x21a7
    u8 pad21a8[0x11c];
    JNearest *ai_opponent; // 0x22c4
};

static f32 NuFabs(f32 f);
static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);
static void FUN_005764e0(f32 *m, i32 a);
static void FUN_005765e0(f32 *m, i32 a);
extern GameObject_s *Player[8];
extern nuvec_s v001;
JObj *FUN_00582280(JObj *object, f32 range, i32 arc);

int FUN_007901c0(struct GameObject_s *, int);
typedef u16 (*FUN_007901c0_fn)(GameObject_s *object, GAMEPAD_s *pad);

i32 RotDiff(u16 current, u16 target);
extern i32 lb1_var_00965618;
extern "C" f32 GetHoverPosY(GameObject_s *object);
extern f32 FRAMETIME;
i32 qrand(void);
extern TIMER g_unk0105857c;
void GameAudio_PlaySfxAndSetVolume(i32 sfx, nuvec_s *position, f32 volume);

void FUN_0078ed40(int *, int, int);
typedef void (*FUN_0078ed40_fn)(nupad_s *pad, i32 frames, i32);

void FUN_0057df40(GameObject_s *p) {
    if ((u8)p->character_context != 0xff && (u8)p->character_context != 0x3a) {
        return;
    }
    if (g_unk0105857c.time_elapsed < 1.0f) {
        return;
    }
    if ((u8)p->b24c == 0xff) {
        return;
    }
    if ((p->b1fc & 0x1ff0) == 0) {
        return;
    }
    if (p->contact_count == 0) {
        return;
    }
    nuvec_s *v = &p->contact_normal;
    nuvec_s pos = p->contact_position;
    f32 r = (f32)qrand() * (p->height / 65535.0);
    pos.y = (p->contact_position.y - p->height * 0.5) + r;
    if (v->y <= 0.574f && v->y >= -0.574f) {
        nuvec_s n;
        NuVecNorm(&n, v);
        f32 a = NuFabs(p->reset_velocity.x * n.x + p->reset_velocity.z * n.z);
        f32 lim = p->p54->p24->run_speed * 0.125;
        if (a > lim) {
            f32 t = (a - lim) / (p->p54->p24->run_speed - lim);
            if (t > 1.0f) {
                t = 1.0f;
            }
            GameAudio_PlaySfxAndSetVolume(0xbc, &pos, t);
        }
        if (p->p54->p24->run_speed * 0.666f < a) {
            ((FUN_0078ed40_fn)FUN_0078ed40)((nupad_s *)(p->p112c->pad), 2, 0);
        } else if (p->p54->p24->run_speed * 0.333f < a) {
            ((FUN_0078ed40_fn)FUN_0078ed40)((nupad_s *)(p->p112c->pad), 1, 0);
        }
    }
}

i32 FUN_00791e10(Unk631c30Obj *o);
u16 TurnRot(u16 current, u16 target, i32 rate, i32 *out);
u16 SeekRot(u16 current, u16 target, f32 rate);
f32 SeekValF(f32 current, f32 target, f32 rate);
i32 Unk_00920770(char *obj);
int FUN_009546e0(Unk5e5a20Obj *o);
i32 FUN_007fa8e0(WORLDINFO_s *w, GameObject_s *o);
i32 FUN_0045a160(GameObject_s *object);
struct gameobject_s *GetOtherActivePlayer(struct gameobject_s *object);

i32 OutSideSplineArea(nuvec_s *position, nugspline_s *spline, nuvec_s *edge_end, nuvec_s *edge_start, i32 inside);

struct Unk4bc530Ent {
    char pad0[0x70];
    f32 f70;
    char pad74[0x184 - 0x74];
    u8 pad_184[0x24];
};

struct Unk4bc530Tab {
    Unk4bc530Ent *ents;
};

struct Unk4bc530World {
    u8 pad00[0x214];
    Unk4bc530Tab *p29cc; // 0x214
    u8 pad218[0x27b8];
};

void CurrentStart(GameObject_s *o_, i32 a, i32 b) {
    GameObject_s *o = (GameObject_s *)o_;
    void *w = (void *)WorldInfo_CurrentlyActive();
    f32 zero = 0.0f;
    o->f10e0 = zero;
    i32 idx = o->sock_position.sock_index;
    if (idx != -1) {
        Unk4bc530Tab *tab = (reinterpret_cast<Unk4bc530World *>(w))->p29cc;
        if (tab != 0) {
            if (tab->ents[idx].f70 != zero && a != 0) {
                nuvec_s v;
                o->f10e0 = tab->ents[o->sock_position.sock_index].f70;
                v.y = zero;
                v.x = zero;
                v.z = (f32)((o->flags1414 & 0x800000 ? (f64)o->current_speed_mul : (f64)o->f10d8) * o->f10e0);
                if (b != 0) {
                    NuVecRotateX(&o->velocity, &v, o->sock_position.midpoint_rotation.x);
                    NuVecRotateY(&o->velocity, &o->velocity, o->sock_position.midpoint_rotation.y);
                } else {
                    NuVecRotateY(&o->velocity, &o->velocity, o->movement_angle);
                }
                o->flags480 &= 0xfffbffff;
                o->target_velocity = o->velocity;
            }
        }
    }
}

i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);

void AddVariableShotDebrisEffect(i32 effect, nuvec_s *position, i32 count, i16 z_rotation, i16 y_rotation);

void NuMtxGetEulerXYZ(numtx_s *matrix, i32 *x, i32 *y, i32 *z);
void NewRumble(struct nupad_s *pad, f32 strength, i32 frames);
extern i16 id_DRAGBOMBGROUND;
extern i16 id_DRAGBOMBAIR;
extern i16 id_DRAGBOMBWATER;
extern i16 id_DRAGBOMBBONUS;
extern i16 id_DRAGBOMBBONUS2;

void FUN_0057e6b0(GameObject_s *go) {
    char *o = (char *)go;
    nuvec_s position;
    nuvec_s local_velocity;
    numtx_s matrix;
    i32 pitch;
    i32 yaw;
    i32 roll;
    nuvec_s seek_rates;
    *(u32 *)(o + 0x1a3c) &= 0xbfffffff;
    if (FUN_009546e0((Unk5e5a20Obj *)o)) {
        *(f32 *)(o + 0x1d48) = 1.25f;
    } else {
        *(f32 *)(o + 0x1d48) = 0.0f;
    }
    seek_rates.x = *(f32 *)(*(char **)(*(char **)(o + 0x1fd0) + 0x2c) + 0xd8);
    *(f32 *)(o + 0x1d4c) = *(f32 *)(o + 0x1d44) = 0.0f;
    if (*(u8 *)(o + 0x9db) == 0x2b) {
        if (*(f32 *)(o + 0x804) < 1.0f) {
            f32 displacement = 1.0f - *(f32 *)(o + 0x804);
            *(f32 *)(o + 0x1d4c) = *(f32 *)(o + 0x1d44) = (f32)(displacement * 0.0);
            if (*(u8 *)(o + 0x858) == 2) {
                *(f32 *)(o + 0x1d4c) = *(f32 *)(o + 0x1d44) = (f32)(*(f32 *)(o + 0x1d44) * 0.5);
            }
        } else {
            *(f32 *)(o + 0x1d44) = *(f32 *)(o + 0x1d4c) = 0.0f;
        }
        if (*(u8 *)(o + 0x858) == 2) {
            NewRumble(*(struct nupad_s **)*(char **)(o + 0x1730), (f32)(qrand() * (f64)(1.0f / 65535.0f) * 0.5), 0);
            i32 effect = *(i32 *)(*(char **)(*(char **)((char *)WORLD + 0x138) + 8) + 0x2130);
            if (effect != -1) {
                i32 count = ParticlesPerSecond(60.0f, FRAMETIME);
                if (count > 0) {
                    position.x = *(f32 *)(o + 0x1ff0);
                    position.y = *(f32 *)(o + 0x220);
                    position.z = *(f32 *)(o + 0x1ff8);
                    AddVariableShotDebrisEffect(effect, &position, count, 0, 0);
                }
            }
        }
    }
    *(f32 *)(o + 0x1fd8) = SeekValF(*(f32 *)(o + 0x1fd8), *(f32 *)(o + 0x1d44), seek_rates.x);
    *(f32 *)(o + 0x1fe0) = SeekValF(*(f32 *)(o + 0x1fe0), *(f32 *)(o + 0x1d4c), seek_rates.x);
    if (*(i16 *)(o + 0x15b0) != id_DRAGBOMBWATER) {
        *(u8 *)(o + 0x1ee2) = 0;
    }
    matrix = *(numtx_s *)(o + 0xb8);
    matrix.m30 = matrix.m31 = matrix.m32 = 0.0f;
    yaw = FUN_00575260(*(f32 *)(o + 0x1fd8), *(f32 *)(o + 0x1fe0));
    NuVecRotateY(&local_velocity, (nuvec_s *)(o + 0x1fd8), -yaw);
    if (*(i16 *)(o + 0x15b0) == id_DRAGBOMBGROUND || *(i16 *)(o + 0x15b0) == id_DRAGBOMBBONUS ||
        *(i16 *)(o + 0x15b0) == id_DRAGBOMBBONUS2) {
        FUN_005765e0((f32 *)&matrix, -yaw);
        f32 displacement = FRAMETIME * local_velocity.z / *(f32 *)(o + 0x10);
        FUN_005764e0((f32 *)&matrix, (i32)(displacement * 10430.3779296875));
        FUN_005765e0((f32 *)&matrix, yaw);
    }
    if (*(i16 *)(o + 0x15b0) == id_DRAGBOMBAIR) {
        FUN_005765e0((f32 *)&matrix, 0x190);
    }
    if (*(i16 *)(o + 0x15b0) == id_DRAGBOMBWATER) {
        *(u16 *)(o + 0x90) = (u16)(FUN_00575260(*(f32 *)(o + 0x1fd8), *(f32 *)(o + 0x1fe0)) + 0x8000);
        *(u16 *)(o + 0x58) = TurnRot(*(u16 *)(o + 0x58), *(u16 *)(o + 0x90), 0x8000, 0);
        *(u16 *)(o + 0x64) = SeekRot(*(u16 *)(o + 0x64), *(u16 *)(o + 0x58), 1000.0f);
    }
    NuMtxGetEulerXYZ(&matrix, &pitch, &yaw, &roll);
    if (*(i16 *)(o + 0x15b0) != id_DRAGBOMBWATER) {
        *(u16 *)(o + 0x2180) = (u16)pitch;
        *(u16 *)(o + 0x64) = (u16)yaw;
        *(u16 *)(o + 0x2182) = (u16)roll;
    }
    FUN_007fa8e0(WORLD, go);
}

void HitRumble(GameObject_s *object);

static void Jump_StartSfx(GameObject_s *o) {
    i16 anim = o->s162c;
    o->character_context = 0x2a;
    o->context_animation = anim;
    o->context_duration = lb1_var_942e40;
    o->context_timer = lb1_var_942e40;
    o->f990 = o->context_timer;
    GameAudio_PlaySfx(0xbb, &o->collision_position, 0, 0);
    HitRumble((GameObject_s *)o);
}

static void IsTurnRequested(JObj *object, u16 input_angle, i32 *turn, i32 finish_turn) {
    if (object == (JObj *)Player[0] || object == (JObj *)Player[1]) {
        f32 waggle = object->pad->waggle_magnitude;
        f32 magnitude;
        *(u32 *)&magnitude = *(u32 *)&waggle & 0x7fffffff;
        if (magnitude > 0.25f) {
            return;
        }
    }
    if (abs(RotDiff(object->movement_angle, input_angle)) < 0x71c7) {
        return;
    }
    *turn = 1;
    if (object->character_context == 0x36) {
        if (finish_turn == 0) {
            *turn = 0;
        }
        object->flags_1310 |= 0x10;
    }
}

i32 FUN_00786bb0(GameObject_s *object);

struct TurnAreaSplines {
    u8 pad00[0x40];
    nugspline_s *outside; // 0x40
    nugspline_s *inside;  // 0x44
};

struct TurnWorldView {
    u8 pad00[0x2b08];
    TurnAreaSplines *splines; // 0x2b08
};

void FUN_007927a0(Obj631c70 *obj);

void FUN_009207a0(struct Obj009207a0 *);
typedef void (*FUN_009207a0_fn)(Obj0065c530 *obj);

extern i32 g_unk01056c60;

void FUN_0057fca0(JObj *object, i32 mode, JPad *pad) {
    if (object->character_context == 0x2a) {
        f32 half = object->context_duration * 0.5f;
        f32 quarter = half * 0.5f;
        f32 three_quarter = half + quarter;
        if (object->flags_1310 & 0x10) {
            f32 lean = object->lean_angle_1306 * (1.0 / 16384.0);
            object->context_timer = object->context_duration - lean * quarter;
            object->flags_1310 &= ~0x10;
        }
        object->context_timer -= FRAMETIME;
        if (object->context_timer <= 0.0f) {
            i32 outside = OutSideSplineArea(&object->collision_position, ((TurnWorldView *)WORLD)->splines->outside, 0, 0, 0);
            i32 inside = OutSideSplineArea(&object->collision_position, ((TurnWorldView *)WORLD)->splines->inside, 0, 0, 1);
            if (outside != 0 || inside != 0) {
                object->context_timer = FRAMETIME;
                return;
            }
            object->character_context = 0xff;
            FUN_007927a0((Obj631c70 *)object);
            return;
        }
        if (!(object->character_data->game_character->unknown_bc > 0.0f)) {
            return;
        }
        if (object->context_timer >= three_quarter) {
            f32 phase = object->context_timer - three_quarter;
            object->lean_angle_1306 = (i32)((1.0f - (1.0f / quarter) * phase) * 16384.0);
            return;
        }
        if (object->context_timer >= half) {
            f32 phase = object->context_timer - half;
            object->lean_angle_1306 = (i32)(NuCosApprox((i32)((1.0f - (1.0f / quarter) * phase) * 16384.0 + 49152.0)) * 20024.0 + 16384.0);
        }
    } else {
        if (object->character_context != 0xff && Unk_00920770((char *)object) == 0 && object->character_context != 0x36) {
            return;
        }
        JObj *other;
        if (object->flags_1fc & 0x1ff0) {
            other = (JObj *)GetOtherActivePlayer((struct gameobject_s *)object);
        } else {
            other = 0;
        }
        i32 finish_turn = object->character_context == 0x36 && object->lean_angle_1306 >= 0 && object->lean_angle_1306 <= 0x4000;
        if ((object->flags_1fc & 0x1ff0) && object->f11e4 <= 0.0f && object->in_narrow_socket) {
            if ((object->character_context != 0x36 || finish_turn) && other != 0 && other->in_narrow_socket) {
                if (FUN_0045a160((GameObject_s *)object) != FUN_0045a160((GameObject_s *)other)) {
                    if (other->character_context == 0x2a && other->context_timer >= other->context_duration * 0.75f) {
                        return;
                    }
                    Jump_StartSfx((GameObject_s *)object);
                    return;
                }
            }
        }
        if (object->in_narrow_socket && other != 0 &&
            (FUN_00791e10((Unk631c30Obj *)other) != 0 || other->character_context == 0x36 || other->character_context == 0x3a)) {
            return;
        }
        i32 turn = 0;
        if ((object->flags_1310 & 8) == 0 && (mode == 0 || object->character_context != 0xff)) {
            if ((object->flags_1414 & 2) == 0 && FUN_00786bb0((GameObject_s *)object) == 0) {
                return;
            }
            if (!(pad->input_magnitude > 0.0f)) {
                return;
            }
            u16 input_angle = ((FUN_007901c0_fn)FUN_007901c0)((GameObject_s *)object, (GAMEPAD_s *)pad);
            if (object->in_narrow_socket) {
                if (object->f11e4 <= 0.0f) {
                    u16 heading = object->sock_heading;
                    if (abs(RotDiff(heading, object->facing_angle)) <= 0x4000) {
                        if (abs(RotDiff(heading, input_angle)) > 0x6000) {
                            turn = 1;
                        }
                    } else if (abs(RotDiff(heading, input_angle)) < 0x2000) {
                        turn = 1;
                    }
                }
                IsTurnRequested(object, input_angle, &turn, finish_turn);
            } else {
                IsTurnRequested(object, input_angle, &turn, finish_turn);
            }
            if (turn == 0) {
                return;
            }
            if (object->character_context != 0x36 && g_unk01056c60 == 0) {
                return;
            }
        }
        if (object->character_context == 0x4b) {
            if (Unk_00920770((char *)object) != 0) {
                ((FUN_009207a0_fn)FUN_009207a0)((Obj0065c530 *)object);
            }
        } else {
            Jump_StartSfx((GameObject_s *)object);
        }
    }
}

// from lb1 batman/move_unk.cpp
struct JBolt;
struct JCharData;
struct JCreature;
struct JHeld;
struct JModel;
struct JNearest;
struct JPull;
struct JTube;
struct Unk_GameObject50;
struct Unk_GameObject54;

struct GameObject_sLb1;

struct GameObject_sLb1 {
    u8 pad00[0x4];
    struct Unk_GameObject4 *p4; // 0x4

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

    u8 pad3c[0x10];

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

    Unk_GameObject50 *p50; // 0x50
    u8 pad54[0x4];
    u16 facing_angle; // 0x58
    u8 pad5a[0x2];
    nuvec_s position; // 0x5c
    u8 pad68[0x18];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0x1c];
    f32 scale; // 0xa8
    u8 padac[0x130];
    f32 radius; // 0x1dc
    f32 height; // 0x1e0
    u8 pad1e4[0x14];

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

    u8 pad1fc[0x20];
    f32 f21c; // 0x21c
    u8 pad220[0x2c];
    char b24c;       // 0x24c
    i8 ground_flags; // 0x24d
    u8 pad24e[0x9];
    char b257; // 0x257
    u8 pad258[0x38];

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
            void *takeover_script_link;            // 0x358
            void *alternate_processor;             // 0x35c
            GameObject_sLb1 *ai_owner;             // 0x360 (process290 + 0xd0), AddGameObject
            void *nearest_opponent;                // 0x364
            f32 nearest_opponent_metric;           // 0x368
            void *pending_nearest_opponent;        // 0x36c
            f32 pending_nearest_metric;            // 0x370
            void *ai_opponent;                     // 0x374
            f32 ai_opponent_metric;                // 0x378
            void *pending_opponent;                // 0x37c
            f32 pending_opponent_metric;           // 0x380
            GameObject_sLb1 *dont_avoid_character; // 0x384
            nuvec_s creature_origin;               // 0x388
            nuvec_s movement_destination;          // 0x394
            f32 movement_stopping_distance;        // 0x3a0
            nuvec_s movement_position;             // 0x3a4
            f32 mover_height;                      // 0x3b0
            i16 s3b4;                              // 0x3b4, ResetPlayerAI: -1
            i16 s3b6;                              // 0x3b6, ResetPlayerAI: -1
            i16 s3b8;                              // 0x3b8, ResetPlayerAI: -1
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

    u8 pad484[0x380];
    f32 context_timer; // 0x804
    u8 pad808[0x8];
    f32 context_duration; // 0x810
    u8 pad814[0xc];
    GameObject_sLb1 *force_target; // 0x820
    u8 pad824[0x24];
    i16 context_animation; // 0x848
    u8 pad84a[0x7];
    u8 context_phase; // 0x851
    u8 pad852;
    char character_context; // 0x853
    u8 pad854[0x3];
    u8 action_movement_state; // 0x857
    u8 pad858[0x2];
    u8 hit_variant; // 0x85a
    u8 pad85b;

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

    u8 pad860[0x128];
    f32 f988; // 0x988
    u8 pad98c[0x6f];
    u8 glow_pending_kind; // 0x9fb
    u8 pad9fc[0x6b8];
    f32 fall_animation_timer; // 0x10b4
    u8 pad10b8[0x14];
    f32 f1254;               // 0x10cc
    f32 thrust_effect_scale; // 0x10d0
    u8 pad10d4[0x30];
    nuvec_s reset_velocity; // 0x1104
    u8 pad1110[0x74];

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

    u8 pad118c[0x11];
    u8 in_narrow_socket; // 0x119d
    u8 pad119e[0xe6];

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

    u8 pad1294[0x148];
    f32 terrain_impact_speed; // 0x13dc
    u8 pad13e0[0x48];
    i16 character_id; // 0x1428
    u8 pad142a[0xe];
    u8 contact_count; // 0x1438
    u8 pad1439[0x2];
    u8 reflection_enabled; // 0x143b
    u8 reflection_active;  // 0x143c
    u8 pad143d[0x2];
    i8 current_hp; // 0x143f
    u8 pad1440[0x20];
    GameObject_sLb1 *opponent; // 0x1460
    u8 pad1464[0x40];
    i16 s162c; // 0x14a4
    u8 pad14a6[0xb2a];
    Unk_GameObject54 *p54; // 0x1fd0
};

struct numtx_s;
struct nuvec_s;

extern "C" f32 NuVecNorm(struct nuvec_s *out, struct nuvec_s *v);

extern "C" float NuVecNorm(NUVEC *out, NUVEC *v);
int qrand(void);
struct JPadLb1;
struct JObjLb1;

struct JPadLb1 {
    u8 pad00[0x28];
    f32 input_magnitude; // 0x28
    u8 pad2c[0x2c];
};

struct JObjLb1 {
    u32 pad0[1];
    JCreature *creature; // 0x4
    u32 anim_packet[1];  // 0x8
    u32 padc[17];
    JModel *character_model;   // 0x50
    JCharData *character_data; // 0x54
    u16 movement_facing_angle; // 0x58
    u16 facing_angle;          // 0x5a
    nuvec_s position;          // 0x5c
    f32 velocity_x;            // 0x68
    f32 velocity_y;            // 0x6c
    f32 velocity_z;            // 0x70
    u32 pad74[3];
    nuvec_s collision_position; // 0x80
    nuvec_s start_position;     // 0x8c
    nuvec_s initial_position;   // 0x98
    u32 pada4[54];
    f32 unknown_17c; // 0x17c
    u32 pad180[2];
    f32 collision_max_y; // 0x188
    u32 pad18c[20];
    f32 unknown_1dc; // 0x1dc
    f32 unknown_1e0; // 0x1e0
    u32 pad1e4[5];
    u32 flags_1f8;            // 0x1f8
    u32 flags_1fc;            // 0x1fc
    f32 movement_direction_x; // 0x200
    u32 pad204[1];
    f32 movement_direction_z; // 0x208
    u32 pad20c[4];
    f32 unknown_21c;  // 0x21c
    f32 water_height; // 0x220
    u32 pad224[8];
    u8 pad244;
    u8 pad245;
    u16 movement_angle; // 0x246
    u32 pad248[1];
    u8 player_index; // 0x24c
    u8 b24d;         // 0x24d
    u8 pad24e;
    u8 floor_surface; // 0x24f
    u8 pad250;
    u8 pad251;
    u8 pad252;
    u8 water_intersects; // 0x253
    u8 pad254;
    u8 pad255;
    u8 pad256;
    u8 dead;               // 0x257
    u8 origin_joint_ready; // 0x258
    u8 pad259;
    u8 pad25a;
    u8 pad25b;
    u32 pad25c[66];
    JNearest *nearest_opponent;  // 0x364
    f32 nearest_opponent_metric; // 0x368
    u32 pad36c[2];
    JNearest *ai_opponent; // 0x374
    u32 pad378[318];
    u8 pad870;
    i8 sock_index; // 0x871
    u8 pad872;
    u8 pad873;
    u32 pad874[1];
    nuvec_s sock_midpoint; // 0x878
    u32 pad884[4];
    u16 sock_pitch;   // 0x894
    u16 sock_heading; // 0x896
    u8 pad898;
    u8 pad899;
    u8 candidate_count; // 0x89a
    u8 pad89b;
    u32 pad89c[3];
    f32 unknown_8a8; // 0x8a8
    u32 pad8ac[1];
    f32 unknown_8b0;      // 0x8b0
    f32 contact_normal_x; // 0x8b4
    f32 unknown_8b8;      // 0x8b8
    f32 contact_normal_z; // 0x8bc
    u32 pad8c0[38];
    nuvec_s ai_update_position; // 0x958
    u32 pad964[1];
    f32 f968; // 0x968
    u32 pad96c[3];
    f32 f978; // 0x978
    u32 pad97c[3];
    f32 f988;          // 0x988
    f32 context_timer; // 0x98c
    u32 pad990[2];
    f32 context_duration; // 0x998
    u32 pad99c[3];
    JObjLb1 *force_target; // 0x9a8
    u32 blowup_target;     // 0x9ac
    u32 b9b0;              // 0x9b0
    u32 pad9b4[2];
    JTube *attached_tube; // 0x9bc
    u32 pad9c0[2];
    u8 pad9c8;
    u8 pad9c9;
    u16 start_angle; // 0x9ca
    u16 w9cc;        // 0x9cc
    u8 pad9ce;
    u8 pad9cf;
    i16 context_animation; // 0x9d0
    u8 pad9d2;
    u8 pad9d3;
    u8 pad9d4;
    u8 turn_direction; // 0x9d5
    u8 pad9d6;
    u8 landing_followup; // 0x9d7
    u8 combo_stage;      // 0x9d8
    u8 context_phase;    // 0x9d9
    u8 pad9da;
    u8 character_context; // 0x9db
    u8 pad9dc;
    u8 b9dd; // 0x9dd
    u8 pad9de;
    u8 b9df; // 0x9df
    u8 b9e0; // 0x9e0
    u8 pad9e1;
    u8 pad9e2;
    u8 pad9e3;
    u32 context_flags; // 0x9e4
    u32 pad9e8[96];
    u32 glow_pending; // 0xb68
    u32 padb6c[3];
    f32 glow_radius; // 0xb78
    u32 padb7c[1];
    u8 padb80;
    u8 padb81;
    u8 padb82;
    u8 glow_pending_kind; // 0xb83
    u32 padb84[325];
    u8 vehicle_orientation[0x40]; // 0x1098
    f32 current_speed_mul;        // 0x10d8
    f32 current_speed_bias;       // 0x10dc
    u32 pad10e0[19];
    JPadLb1 *pad; // 0x112c
    u32 pad1130[2];
    void *incoming_part; // 0x1138
    void *blocked_part;  // 0x113c
    u32 pad1140[1];
    struct JHeld *held; // 0x1144
    u32 pad1148[4];
    JObjLb1 *takeover_source; // 0x1158
    u32 pad115c[16];
    JObjLb1 *block_attacker;   // 0x119c
    JObjLb1 *incoming_melee;   // 0x11a0
    JObjLb1 *incoming_special; // 0x11a4
    JBolt *incoming_bolt;      // 0x11a8
    void *blocked_bolt;        // 0x11ac
    u32 pad11b0[2];
    u32 p11b8; // 0x11b8
    u32 pad11bc[3];
    f32 f11c8; // 0x11c8
    u32 pad11cc[6];
    f32 f11e4; // 0x11e4
    u32 pad11e8[27];
    f32 speed_boost;         // 0x1254
    f32 thrust_effect_scale; // 0x1258
    u32 pad125c[3];
    f32 boundary_turn_timer; // 0x1268
    u32 pad126c[35];
    u16 current_input_angle;     // 0x12f8
    u16 previous_boundary_angle; // 0x12fa
    u16 w12fc;                   // 0x12fc
    u16 alternate_animation;     // 0x12fe
    u32 pad1300[1];
    u16 lean_angle_1304; // 0x1304
    i16 lean_angle_1306; // 0x1306
    u16 lean_angle_1308; // 0x1308
    u8 pad130a;
    u8 pad130b;
    u32 flags_130c;          // 0x130c
    u32 flags_1310;          // 0x1310
    u8 effect_noise[4];      // 0x1314
    u8 blocked_attack_stage; // 0x1318
    u8 block_latch;          // 0x1319
    u8 b131a;                // 0x131a
    u8 pad131b;
    u8 b131c; // 0x131c
    u8 pad131d;
    u8 pad131e;
    u8 pad131f;
    u32 pad1320[1];
    u8 pad1324;
    u8 in_narrow_socket; // 0x1325
    u8 pad1326;
    u8 pad1327;
    u8 b1328; // 0x1328
    u8 b1329; // 0x1329
    u8 pad132a;
    u8 pad132b;
    u8 pad132c;
    u8 pad132d;
    u16 lean_angle_132e; // 0x132e
    u32 pad1330[4];
    f32 turn_seek; // 0x1340
    u32 pad1344[42];
    f32 run_speed_override; // 0x13ec
    u32 pad13f0[7];
    u32 flags_140c; // 0x140c
    u32 flags_1410; // 0x1410
    u32 flags_1414; // 0x1414
    u32 flags_1418; // 0x1418
    u32 pad141c[1];
    u8 use_action; // 0x1420
    u8 pad1421;
    u8 pad1422;
    u8 pad1423;
    u32 pad1424[7];
    nuvec_s target_velocity; // 0x1440
    u32 pad144c[68];
    f32 hover_height_override; // 0x155c
    u32 pad1560[15];
    u16 w159c; // 0x159c
    u8 pad159e;
    u8 pad159f;
    u32 pad15a0[2];
    u8 pad15a8;
    u8 pad15a9;
    u16 previous_movement_angle; // 0x15aa
    u32 pad15ac[1];
    i16 id; // 0x15b0
    u8 pad15b2;
    u8 pad15b3;
    u32 pad15b4[3];
    u8 unknown_15c0; // 0x15c0
    u8 pad15c1;
    u8 movement_mode; // 0x15c2
    u8 pad15c3;
    u32 pad15c4[14];
    JPull *pull; // 0x15fc
    u32 pad1600[2];
    nuvec_s launch_origin; // 0x1608
    u32 pad1614[11];
    u16 jump_anim; // 0x1640
    u8 pad1642;
    u8 pad1643;
    u8 pad1644;
    u8 pad1645;
};

i32 qrand(void);
f32 FUN_0057e380(GameObject_sLb1 *go, f32 x);
f32 SeekValF(f32 current, f32 target, f32 rate);

void FUN_005801f0(GameObject_sLb1 *go) {
    JObjLb1 *object = (JObjLb1 *)go;
    JPadLb1 *pad = object->pad;
    f32 speed;
    i32 i;
    if (object->character_context == 0x1fe0) {
        speed = 1.0f;
    } else {
        speed = FUN_0057e380(go, pad->input_magnitude);
        if (speed > 1.0f) {
            speed = 1.0f;
        }
    }
    speed = speed * 0.75 + 0.75;
    if (object->character_context == 0x1fe0) {
        speed = speed * 1.75;
    }
    object->thrust_effect_scale = SeekValF(object->thrust_effect_scale, speed, object->thrust_effect_scale < speed ? 8.0f : 3.0f);
    for (i = 0; i < 4; ++i) {
        object->effect_noise[i] = (u8)(qrand() >> 8);
    }
}

void FUN_00580300(GameObject_s *go) {
    JObj *object = (JObj *)go;
    f32 hover;
    if (object->character_context != 0x2c) {
        return;
    }
    hover = GetHoverPosY((GameObject_s *)go);
    if (hover == 2000000.0) {
        hover = 0.0f;
    }
    object->movement_mode = 0;
    switch (object->context_phase) {
        case 0:
            if (object->position.y >= hover) {
                object->context_phase = 1;
            } else {
                *(u16 *)&object->pad244 = 0xc000;
                *(u16 *)&object->pad248[0] = 0;
                object->velocity_x = object->velocity_y = 0.0f;
                object->velocity_z = (f32)(object->character_data->game_character->run_speed * 0.5);
                break;
            }
        case 1:
            *(u16 *)&object->pad244 = TurnRot(*(u16 *)&object->pad244, 0, 0x10000, 0);
            *(u16 *)&object->pad248[0] = 0;
            object->velocity_x = object->velocity_y = 0.0f;
            object->velocity_z = (f32)(object->character_data->game_character->run_speed * 0.5);
            if (*(u16 *)&object->pad244 == 0) {
                object->context_phase = 2;
                object->ai_update_position.y = object->position.y;
                object->context_timer = 0.0f;
            }
            break;
        case 2: {
            f32 time;
            object->context_timer += FRAMETIME;
            time = object->context_timer;
            if (time >= 1.0f) {
                object->character_context = 0xff;
                time = 1.0f;
            }
            object->velocity_y = object->velocity_x = 0.0f;
            *(u16 *)&object->pad248[0] = *(u16 *)&object->pad244 = 0;
            object->velocity_z = (f32)((1.0 - time) * ((f64)object->character_data->game_character->run_speed * 0.5) +
                                       (f64)time * object->character_data->game_character->run_speed);
            time = (f32)(1.0 - (1.0 + (f64)NuSinApprox(0x4000 - (i32)(time * -32768.0))) * 0.5);
            object->position.y = (1.0f - time) * object->ai_update_position.y + time * hover;
            break;
        }
        default:
            object->character_context = 0xff;
            break;
    }
    NuVecRotateX((nuvec_s *)&object->velocity_x, (nuvec_s *)&object->velocity_x, *(u16 *)&object->pad244);
    NuVecRotateY((nuvec_s *)&object->velocity_x, (nuvec_s *)&object->velocity_x, object->movement_angle);
}

// from lb1 batman/move_unk.cpp
struct AISYS_s;
struct GIZAIMESSAGESYS_s;
struct GIZAIMESSAGE_s;
struct JBolt;
struct JCharData;
struct JCreature;
struct JHeld;
struct JModel;
struct JPad;
struct JPull;
struct JTube;
struct Unk_GameObject50;
struct GIZAIMESSAGESYS_s;
struct GIZAIMESSAGE_s;
struct GameObject_sLb1_580bf0;

struct Unk_GameObject54_24Lb1_580bf0 {
    u8 pad00[0x160];
    f32 idle_speed; // 0x160
    u8 pad164[0x8];
    f32 run_speed; // 0x16c
    u8 pad170[0x58];
    f32 turn_rate; // 0x1c8
    u8 pad1cc[0x38];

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

    u8 pad21c[0xaa];
    u16 coin_value; // 0x2c6
    u8 pad2c8[0x6a];

    union {
        u8 hover_fall_mode; // 0x22b
        i8 b22b;
    };

    u8 pad333;
};

struct Unk_GameObject54Lb1_580bf0 {
    u8 pad00[0xc];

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

    u8 pad10[0x1c];
    Unk_GameObject54_24Lb1_580bf0 *p24; // 0x2c
    u8 pad30[0x10];
};

struct GameObject_sLb1_580bf0 {
    u8 pad00[0x4];
    struct Unk_GameObject4 *p4; // 0x4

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

    u8 pad3c[0x10];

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

    Unk_GameObject50 *p50; // 0x50
    u8 pad54[0x4];
    u16 facing_angle; // 0x58
    u8 pad5a[0x2];
    nuvec_s position; // 0x5c
    u8 pad68[0x18];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0x1c];
    f32 scale; // 0xa8
    u8 padac[0x130];
    f32 radius; // 0x1dc
    f32 height; // 0x1e0
    u8 pad1e4[0x14];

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

    u8 pad1fc[0x20];
    f32 f21c; // 0x21c
    u8 pad220[0x2c];
    char b24c;       // 0x24c
    i8 ground_flags; // 0x24d
    u8 pad24e[0x9];
    char b257; // 0x257
    u8 pad258[0x38];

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
            void *takeover_script_link;                   // 0x358
            void *alternate_processor;                    // 0x35c
            GameObject_sLb1_580bf0 *ai_owner;             // 0x360 (process290 + 0xd0), AddGameObject
            void *nearest_opponent;                       // 0x364
            f32 nearest_opponent_metric;                  // 0x368
            void *pending_nearest_opponent;               // 0x36c
            f32 pending_nearest_metric;                   // 0x370
            void *ai_opponent;                            // 0x374
            f32 ai_opponent_metric;                       // 0x378
            void *pending_opponent;                       // 0x37c
            f32 pending_opponent_metric;                  // 0x380
            GameObject_sLb1_580bf0 *dont_avoid_character; // 0x384
            nuvec_s creature_origin;                      // 0x388
            nuvec_s movement_destination;                 // 0x394
            f32 movement_stopping_distance;               // 0x3a0
            nuvec_s movement_position;                    // 0x3a4
            f32 mover_height;                             // 0x3b0
            i16 s3b4;                                     // 0x3b4, ResetPlayerAI: -1
            i16 s3b6;                                     // 0x3b6, ResetPlayerAI: -1
            i16 s3b8;                                     // 0x3b8, ResetPlayerAI: -1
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

    u8 pad484[0x380];
    f32 context_timer; // 0x804
    u8 pad808[0x8];
    f32 context_duration; // 0x810
    u8 pad814[0xc];
    GameObject_sLb1_580bf0 *force_target; // 0x820
    u8 pad824[0x24];
    i16 context_animation; // 0x848
    u8 pad84a[0x7];
    u8 context_phase; // 0x851
    u8 pad852;
    char character_context; // 0x853
    u8 pad854[0x3];
    u8 action_movement_state; // 0x857
    u8 pad858[0x2];
    u8 hit_variant; // 0x85a
    u8 pad85b;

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

    u8 pad860[0x128];
    f32 f988; // 0x988
    u8 pad98c[0x6f];
    u8 glow_pending_kind; // 0x9fb
    u8 pad9fc[0x6b8];
    f32 fall_animation_timer; // 0x10b4
    u8 pad10b8[0x14];
    f32 f1254;               // 0x10cc
    f32 thrust_effect_scale; // 0x10d0
    u8 pad10d4[0x30];
    nuvec_s reset_velocity; // 0x1104
    u8 pad1110[0x74];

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

    u8 pad118c[0x11];
    u8 in_narrow_socket; // 0x119d
    u8 pad119e[0xe6];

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

    u8 pad1294[0x148];
    f32 terrain_impact_speed; // 0x13dc
    u8 pad13e0[0x48];
    i16 character_id; // 0x1428
    u8 pad142a[0xe];
    u8 contact_count; // 0x1438
    u8 pad1439[0x2];
    u8 reflection_enabled; // 0x143b
    u8 reflection_active;  // 0x143c
    u8 pad143d[0x2];
    i8 current_hp; // 0x143f
    u8 pad1440[0x20];
    GameObject_sLb1_580bf0 *opponent; // 0x1460
    u8 pad1464[0x40];
    i16 s162c; // 0x14a4
    u8 pad14a6[0xb2a];
    Unk_GameObject54Lb1_580bf0 *p54; // 0x1fd0
};

struct Unk_AIPacketObj;
typedef Unk_AIPacketObj APIOBJECT_s;
struct AIPACKET_s;

struct Unk_AIPacketObj {
    // size 0x270
    GameObject_sLb1_580bf0 *obj;
    u8 pad04[0x4c];
    struct AICHARMODEL_s *character_model;        // 0x50
    struct Unk_GameObject54Lb1_580bf0 *character; // 0x54
    u8 pad58[0x4];
    nuvec_s position; // 0x5c
    u8 pad68[0x18];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0x150];
    f32 bounds_radius;      // 0x1dc
    f32 bounds_half_height; // 0x1e0
    u8 pad1e4[0x18];

    union {
        u32 flags; // 0x1fc, bit 0: in use

        struct {
            u32 : 7;
            u32 player_controlled : 1; // 0x80
        };
    };

    u8 pad200[0x57];
    u8 dead; // 0x257
    u8 pad258[0x18];
};

struct AIPACKET_s {
    u8 pad00[0xd0];
    APIOBJECT_s *owner; // 0xd0
    u8 padd4[0x10];
    APIOBJECT_s *opponent; // 0xe4
    u8 pade8[0x108];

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

typedef APIOBJECT_s *AIGETNAMEDAPIOBJECT(AISYS_s *sys, char *name);
struct numtx_s;
struct nuvec_s;

extern "C" f32 NuVecNorm(struct nuvec_s *out, struct nuvec_s *v);

extern "C" float NuVecNorm(NUVEC *out, NUVEC *v);

extern "C" GIZAIMESSAGE_s *CheckGizAIMessage(GIZAIMESSAGESYS_s *sys, char const *name, GIZAIMESSAGE_s *out);

struct JNearest;
struct JObjLb1_580bf0;

struct JNearest {
    JObjLb1_580bf0 *owner; // 0x0
};

struct JObjLb1_580bf0 {
    u32 pad0[1];
    JCreature *creature; // 0x4
    u32 anim_packet[1];  // 0x8
    u32 padc[17];
    JModel *character_model;   // 0x50
    JCharData *character_data; // 0x54
    u16 movement_facing_angle; // 0x58
    u16 facing_angle;          // 0x5a
    nuvec_s position;          // 0x5c
    f32 velocity_x;            // 0x68
    f32 velocity_y;            // 0x6c
    f32 velocity_z;            // 0x70
    u32 pad74[3];
    nuvec_s collision_position; // 0x80
    nuvec_s start_position;     // 0x8c
    nuvec_s initial_position;   // 0x98
    u32 pada4[54];
    f32 unknown_17c; // 0x17c
    u32 pad180[2];
    f32 collision_max_y; // 0x188
    u32 pad18c[20];
    f32 unknown_1dc; // 0x1dc
    f32 unknown_1e0; // 0x1e0
    u32 pad1e4[5];
    u32 flags_1f8;            // 0x1f8
    u32 flags_1fc;            // 0x1fc
    f32 movement_direction_x; // 0x200
    u32 pad204[1];
    f32 movement_direction_z; // 0x208
    u32 pad20c[4];
    f32 unknown_21c;  // 0x21c
    f32 water_height; // 0x220
    u32 pad224[8];
    u8 pad244;
    u8 pad245;
    u16 movement_angle; // 0x246
    u32 pad248[1];
    u8 player_index; // 0x24c
    u8 b24d;         // 0x24d
    u8 pad24e;
    u8 floor_surface; // 0x24f
    u8 pad250;
    u8 pad251;
    u8 pad252;
    u8 water_intersects; // 0x253
    u8 pad254;
    u8 pad255;
    u8 pad256;
    u8 dead;               // 0x257
    u8 origin_joint_ready; // 0x258
    u8 pad259;
    u8 pad25a;
    u8 pad25b;
    u32 pad25c[66];
    JNearest *nearest_opponent;  // 0x364
    f32 nearest_opponent_metric; // 0x368
    u32 pad36c[2];
    JNearest *ai_opponent; // 0x374
    u32 pad378[318];
    u8 pad870;
    i8 sock_index; // 0x871
    u8 pad872;
    u8 pad873;
    u32 pad874[1];
    nuvec_s sock_midpoint; // 0x878
    u32 pad884[4];
    u16 sock_pitch;   // 0x894
    u16 sock_heading; // 0x896
    u8 pad898;
    u8 pad899;
    u8 candidate_count; // 0x89a
    u8 pad89b;
    u32 pad89c[3];
    f32 unknown_8a8; // 0x8a8
    u32 pad8ac[1];
    f32 unknown_8b0;      // 0x8b0
    f32 contact_normal_x; // 0x8b4
    f32 unknown_8b8;      // 0x8b8
    f32 contact_normal_z; // 0x8bc
    u32 pad8c0[38];
    nuvec_s ai_update_position; // 0x958
    u32 pad964[1];
    f32 f968; // 0x968
    u32 pad96c[3];
    f32 f978; // 0x978
    u32 pad97c[3];
    f32 f988;          // 0x988
    f32 context_timer; // 0x98c
    u32 pad990[2];
    f32 context_duration; // 0x998
    u32 pad99c[3];
    JObjLb1_580bf0 *force_target; // 0x9a8
    u32 blowup_target;            // 0x9ac
    u32 b9b0;                     // 0x9b0
    u32 pad9b4[2];
    JTube *attached_tube; // 0x9bc
    u32 pad9c0[2];
    u8 pad9c8;
    u8 pad9c9;
    u16 start_angle; // 0x9ca
    u16 w9cc;        // 0x9cc
    u8 pad9ce;
    u8 pad9cf;
    i16 context_animation; // 0x9d0
    u8 pad9d2;
    u8 pad9d3;
    u8 pad9d4;
    u8 turn_direction; // 0x9d5
    u8 pad9d6;
    u8 landing_followup; // 0x9d7
    u8 combo_stage;      // 0x9d8
    u8 context_phase;    // 0x9d9
    u8 pad9da;
    u8 character_context; // 0x9db
    u8 pad9dc;
    u8 b9dd; // 0x9dd
    u8 pad9de;
    u8 b9df; // 0x9df
    u8 b9e0; // 0x9e0
    u8 pad9e1;
    u8 pad9e2;
    u8 pad9e3;
    u32 context_flags; // 0x9e4
    u32 pad9e8[96];
    u32 glow_pending; // 0xb68
    u32 padb6c[3];
    f32 glow_radius; // 0xb78
    u32 padb7c[1];
    u8 padb80;
    u8 padb81;
    u8 padb82;
    u8 glow_pending_kind; // 0xb83
    u32 padb84[325];
    u8 vehicle_orientation[0x40]; // 0x1098
    f32 current_speed_mul;        // 0x10d8
    f32 current_speed_bias;       // 0x10dc
    u32 pad10e0[19];
    JPad *pad; // 0x112c
    u32 pad1130[2];
    void *incoming_part; // 0x1138
    void *blocked_part;  // 0x113c
    u32 pad1140[1];
    struct JHeld *held; // 0x1144
    u32 pad1148[4];
    JObjLb1_580bf0 *takeover_source; // 0x1158
    u32 pad115c[16];
    JObjLb1_580bf0 *block_attacker;   // 0x119c
    JObjLb1_580bf0 *incoming_melee;   // 0x11a0
    JObjLb1_580bf0 *incoming_special; // 0x11a4
    JBolt *incoming_bolt;             // 0x11a8
    void *blocked_bolt;               // 0x11ac
    u32 pad11b0[2];
    u32 p11b8; // 0x11b8
    u32 pad11bc[3];
    f32 f11c8; // 0x11c8
    u32 pad11cc[6];
    f32 f11e4; // 0x11e4
    u32 pad11e8[27];
    f32 speed_boost;         // 0x1254
    f32 thrust_effect_scale; // 0x1258
    u32 pad125c[3];
    f32 boundary_turn_timer; // 0x1268
    u32 pad126c[35];
    u16 current_input_angle;     // 0x12f8
    u16 previous_boundary_angle; // 0x12fa
    u16 w12fc;                   // 0x12fc
    u16 alternate_animation;     // 0x12fe
    u32 pad1300[1];
    u16 lean_angle_1304; // 0x1304
    i16 lean_angle_1306; // 0x1306
    u16 lean_angle_1308; // 0x1308
    u8 pad130a;
    u8 pad130b;
    u32 flags_130c;          // 0x130c
    u32 flags_1310;          // 0x1310
    u8 effect_noise[4];      // 0x1314
    u8 blocked_attack_stage; // 0x1318
    u8 block_latch;          // 0x1319
    u8 b131a;                // 0x131a
    u8 pad131b;
    u8 b131c; // 0x131c
    u8 pad131d;
    u8 pad131e;
    u8 pad131f;
    u32 pad1320[1];
    u8 pad1324;
    u8 in_narrow_socket; // 0x1325
    u8 pad1326;
    u8 pad1327;
    u8 b1328; // 0x1328
    u8 b1329; // 0x1329
    u8 pad132a;
    u8 pad132b;
    u8 pad132c;
    u8 pad132d;
    u16 lean_angle_132e; // 0x132e
    u32 pad1330[4];
    f32 turn_seek; // 0x1340
    u32 pad1344[42];
    f32 run_speed_override; // 0x13ec
    u32 pad13f0[7];
    u32 flags_140c; // 0x140c
    u32 flags_1410; // 0x1410
    u32 flags_1414; // 0x1414
    u32 flags_1418; // 0x1418
    u32 pad141c[1];
    u8 use_action; // 0x1420
    u8 pad1421;
    u8 pad1422;
    u8 pad1423;
    u32 pad1424[7];
    nuvec_s target_velocity; // 0x1440
    u32 pad144c[68];
    f32 hover_height_override; // 0x155c
    u32 pad1560[15];
    u16 w159c; // 0x159c
    u8 pad159e;
    u8 pad159f;
    u32 pad15a0[2];
    u8 pad15a8;
    u8 pad15a9;
    u16 previous_movement_angle; // 0x15aa
    u32 pad15ac[1];
    i16 id; // 0x15b0
    u8 pad15b2;
    u8 pad15b3;
    u32 pad15b4[3];
    u8 unknown_15c0; // 0x15c0
    u8 pad15c1;
    u8 movement_mode; // 0x15c2
    u8 pad15c3;
    u32 pad15c4[14];
    JPull *pull; // 0x15fc
    u32 pad1600[2];
    nuvec_s launch_origin; // 0x1608
    u32 pad1614[11];
    u16 jump_anim; // 0x1640
    u8 pad1642;
    u8 pad1643;
    u8 pad1644;
    u8 pad1645;
};

extern struct GameObject_s *Player[];
extern i32 VehicleArea;
struct HINT_s;

struct Unk4bee60Msg {
    u8 pad00[0x28];
    f32 value; // 0x28
};

extern "C" GIZAIMESSAGE_s *CheckGizAIMessage(GIZAIMESSAGESYS_s *sys, char const *name, GIZAIMESSAGE_s *message);

extern GIZAIMESSAGESYS_s *gizaimessagesys;
extern i16 id_MRFREEZE;
extern u32 g_unk010586a4;
extern i32 g_unk0105d104;

i32 Fire_UpdateHint(HINT_s *hint) {
    GameObject_sLb1_580bf0 *p;
    switch (*(i16 *)hint) {
        case 0x1b6:
            p = ((JObjLb1_580bf0 *)((GameObject_sLb1_580bf0 **)&Player)[0] != 0 &&
                 ((GameObject_sLb1_580bf0 *)(JObjLb1_580bf0 *)((GameObject_sLb1_580bf0 **)&Player)[0])->character_id == id_MRFREEZE)
                    ? ((GameObject_sLb1_580bf0 *)(JObjLb1_580bf0 *)((GameObject_sLb1_580bf0 **)&Player)[0])
                    : ((((GameObject_sLb1_580bf0 **)&Player)[1] != 0 &&
                        ((GameObject_sLb1_580bf0 *)((GameObject_sLb1_580bf0 **)&Player)[1])->character_id == id_MRFREEZE)
                           ? ((GameObject_sLb1_580bf0 *)((GameObject_sLb1_580bf0 **)&Player)[1])
                           : 0);
            return p != 0 && ((AIPACKET_s *)p->p4)->opponent != 0 && (p->flags1fc & 0x1ff0) &&
                   ((GameObject_sLb1_580bf0 *)((AIPACKET_s *)p->p4)->opponent)->b257 == 0;
        case 0x1b8: {
            Unk4bee60Msg *msg = (Unk4bee60Msg *)CheckGizAIMessage(gizaimessagesys, "PlaySpecialThrowHint", 0);
            return msg != 0 && msg->value != 0.0f;
        }
        case 0x19c:
            if (VehicleArea == 0 && g_unk0105d104 != 0) {
                p = (GameObject_sLb1_580bf0 *)(JObjLb1_580bf0 *)((GameObject_sLb1_580bf0 **)&Player)[0];
                if (p != 0 && (p->flags1fc & 0x1ff0) && p->ai_opponent != 0 && !(p->p54->p24->flags148 & 0x200000)) {
                    return 1;
                }
                p = (GameObject_sLb1_580bf0 *)((GameObject_sLb1_580bf0 **)&Player)[1];
                return p != 0 && (p->flags1fc & 0x1ff0) && p->ai_opponent != 0 && !(p->p54->p24->flags148 & 0x200000);
            }
            break;
        case 0x1b2:
            p = ((JObjLb1_580bf0 *)((GameObject_sLb1_580bf0 **)&Player)[0] != 0 &&
                 (((GameObject_sLb1_580bf0 *)(JObjLb1_580bf0 *)((GameObject_sLb1_580bf0 **)&Player)[0])->p54->p24->flags148 & 0x4000000))
                    ? ((GameObject_sLb1_580bf0 *)(JObjLb1_580bf0 *)((GameObject_sLb1_580bf0 **)&Player)[0])
                    : ((((GameObject_sLb1_580bf0 **)&Player)[1] != 0 &&
                        (((GameObject_sLb1_580bf0 *)((GameObject_sLb1_580bf0 **)&Player)[1])->p54->p24->flags148 & 0x4000000))
                           ? ((GameObject_sLb1_580bf0 *)((GameObject_sLb1_580bf0 **)&Player)[1])
                           : 0);
            if (p != 0 && (p->flags1fc & 0x1ff0) && (g_unk010586a4 & 1)) {
                g_unk010586a4 &= ~1;
                return 1;
            }
            break;
        case 0x1c0: {
            Unk4bee60Msg *msg = (Unk4bee60Msg *)CheckGizAIMessage(gizaimessagesys, "PlayJokerZapHint", 0);
            if (msg != 0 && msg->value != 0.0f) {
                p = (GameObject_sLb1_580bf0 *)(JObjLb1_580bf0 *)((GameObject_sLb1_580bf0 **)&Player)[0];
                if (p != 0 && p->p54->p24->hover_fall_mode == 0xb) {
                    return 1;
                }
                p = (GameObject_sLb1_580bf0 *)((GameObject_sLb1_580bf0 **)&Player)[1];
                return p != 0 && p->p54->p24->hover_fall_mode == 0xb;
            }
            break;
        }
    }
    return 0;
}

JObj *FUN_00582280(JObj *object, f32 range, i32 arc) {
    f32 range2 = range * range;
    nuvec_s forward;
    nuvec_s delta;
    f32 nearest_distance;
    JObj *nearest;
    JObj *target;
    i32 i;
    if (object->pad->input_magnitude > 0.0f) {
        NuVecRotateY(&forward, &v001, ((FUN_007901c0_fn)FUN_007901c0)((GameObject_s *)object, (GAMEPAD_s *)object->pad));
    }
    nearest_distance = 1.0e8f;
    nearest = NULL;
    target = (JObj *)Obj;
    for (i = 0; i < HIGHGAMEOBJECT; ++i, ++target) {
        f32 distance;
        if (target == object || (target->flags_1fc & 1) == 0 || (target->flags_1fc & 0x2000) == 0 || target->dead != 0 ||
            (((u8 *)target)[0x48] & 1) != 0 || target->character_context == 0x3b || target->character_context == 0x39 ||
            target->character_context == 0x3c || (target->character_data->game_character->flags_13c & 0x8000) != 0 ||
            (((CInfoEntry *)CInfo)[(i8)target->character_context].flags & 0x8000) != 0 ||
            (object->takeover_source != NULL && target == object->takeover_source)) {
            continue;
        }
        if (lb1_var_00965618 == 0 && (object->flags_1414 & 0x4000) == 0 && (target->flags_1414 & 0x4000) != 0) {
            continue;
        }
        distance = NuVecDistSqr(&target->position, &object->position, &delta);
        if (distance < range2 && !(object->pad->input_magnitude > 0.0f && forward.x * delta.x + forward.z * delta.z < 0.0f)) {
            if (arc != 0) {
                u16 angle = FUN_00575260(target->position.x - object->position.x, target->position.z - object->position.z);
                i32 difference = RotDiff(object->facing_angle, angle);
                if (difference < -arc || difference > arc) {
                    continue;
                }
            }
            if (distance < nearest_distance) {
                nearest = target;
                nearest_distance = distance;
            }
        }
    }
    g_unk00f107c4 = nearest_distance;
    return nearest;
}

void NewRumble(nupad_s *pad, f32 strength, i32 a);
extern "C" int abs(int);

void AddVariableShotDebrisEffect(i32 effect, nuvec_s *pos, i32 a, short b, short c);

void NewRumble(nupad_s *pad, float strength, i32 a);
f32 NuSinApprox(i32 angle);
u16 TurnRot(u16 current, u16 target, i32 rate, i32 *difference);
void FUN_0057e6b0(GameObject_s *o);
void NewRumble(nupad_s *pad, f32 strength, i32 frames);
struct LEVELDATA_s;
