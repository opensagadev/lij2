// from lb1 batman/move_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>
struct JBolt;
struct JCharData;
struct JCreature;
struct JPull;
struct JTube;
struct Unk0063a5a0View;
struct nupad_s;
struct Unk0063a5a0View;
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
    u8 pad42[0x16];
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
    u8 pad248[0x48];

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
    u8 pad113c[0x40];
    void *streaks[4][2]; // 0x117c
    u8 pad119c[0x4];
    GameObject_s *incoming_melee;   // 0x11a0
    GameObject_s *incoming_special; // 0x11a4
    void *incoming_bolt;            // 0x11a8
    u8 pad11ac[0x2c];
    f32 weapon_scale; // 0x11d8
    u8 pad11dc[0x4];
    f32 sabre_collision_radius; // 0x11e0
    u8 pad11e4[0x114];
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

    u8 pad1314[0x6];
    u8 b131a; // 0x131a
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

    u8 pad1424[0x19f];
    u8 reflection_enabled; // 0x15c3
    u8 pad15c4[0x84];
};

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

struct CHARACTERMODEL_s {
    u8 pad00[0x2];
    u8 flags; // 0x2
    u8 pad03[0x9];
    void **model_data_b; // 0xc
    u8 pad10[0x5c];
};

f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
struct numtx_s;
typedef struct numtx_s NUMTX;
struct nuvec_s;
typedef struct numtx_s NUMTX;
typedef struct nuvec_s NUVEC;

static f32 NuFabs(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
}

void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);
extern "C" void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);
extern f32 lb1_var_009cb060;
extern f32 g_unk00f107cc;
struct ANIMPACKET_s;
struct JPad;
struct JModelData;
struct JModel;
struct JNearest;
struct JObj;

struct JPad {
    u32 pad0[1]; // 0x0
    u8 pad04[0x24];
    f32 input_magnitude; // 0x28
    u8 pad2c[0x2c];
};

struct JModelData {
    u32 pad0[26]; // 0x0
    u8 pad68[0xc0];
};

struct JModel {
    u32 pad0[3];              // 0x0
    JModelData *model_data_b; // 0xc
    u8 pad10[0x4];
    void *poi[0x40]; // 0x14
};

struct JNearest {
    JObj *owner; // 0x0
};

struct JObj {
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
    JObj *force_target; // 0x9a8
    u32 blowup_target;  // 0x9ac
    u32 b9b0;           // 0x9b0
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
    JObj *takeover_source; // 0x1158
    u32 pad115c[16];
    JObj *block_attacker;   // 0x119c
    JObj *incoming_melee;   // 0x11a0
    JObj *incoming_special; // 0x11a4
    JBolt *incoming_bolt;   // 0x11a8
    void *blocked_bolt;     // 0x11ac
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

static f32 NuFabs(f32 f);

JObj *ObjOpponent(JObj *object, f32 range, f32 extra_radius, i32 allow_untargeted, i32 mode, i32 player_filter);

JObj *lb1_fn_004c0630(JObj *object, f32 range, i32 arc);

BlowupTarget_s *GizmoBlowUpOpponent(GameObject_s *game_object, f32 range, f32 extra_radius, f32 minimum_radius, i32 mode, i32 mask,
                                    i32 value, i32 require, i32 exclude, i32 no_sa8, i32 only);

extern i32 lb1_var_00aca8f8;
extern f32 lb1_var_00ac7384;
extern f32 FRAMETIME;
void NewRumble(struct nupad_s *pad, f32 strength, i32 frames);

struct JHeld {
    u32 pad0[5]; // 0x0
    u8 pad14[0x4];
};

f32 FUN_007aef20(i32, i32, f32, f32, i32);

static i32 FUN_00582590(JObj *object, f32 range, i32 update_heading, i32 mode) {
    i32 searched = 0;
    i32 result = 0;
    object->force_target = NULL;
    object->blowup_target = 0;
    object->b9b0 = 0;
    if ((object->flags_1fc & 0x1ff0) != 0 && mode == 0 && object->pad->input_magnitude > 0.0f) {
        object->force_target = ObjOpponent(object, range, 0.0f, 0, 0, 1);
        if (object->force_target != NULL) {
            result = 1;
        }
        searched = 1;
    }
    if (lb1_var_00aca8f8 == 0 && object->force_target == NULL && object->nearest_opponent != NULL &&
        object->nearest_opponent_metric < range) {
        object->force_target = object->nearest_opponent->owner;
        g_unk00f107cc = object->nearest_opponent_metric;
        result = 1;
        goto finished;
    }
    if ((object->flags_1fc & 0x1ff0) != 0) {
        if (!searched) {
            object->force_target = ObjOpponent(object, range, 0.0f, 0, 0, 1);
            if (object->force_target != NULL) {
                result = 1;
            }
        }
        if (object->force_target == NULL) {
            object->blowup_target = (u32)GizmoBlowUpOpponent((GameObject_s *)object, range, 0.0f, 0.0f, mode, 0, 0, 0, 0x1fc6, 1, 0);
            if (object->blowup_target != 0) {
                g_unk00f107cc = lb1_var_00ac7384;
                result = 4;
                goto finished;
            }
            object->force_target = lb1_fn_004c0630(object, range, 0x2000);
            if (object->force_target != NULL) {
                g_unk00f107cc = lb1_var_009cb060;
                result = 2;
                goto finished;
            }
        }
        if (!result && !searched) {
            object->force_target = ObjOpponent(object, range, 0.0f, 0, 0, 1);
            if (object->force_target != NULL) {
                result = 1;
            }
        }
    } else if ((object->flags_140c & 0x400) != 0 || object->use_action == 5) {
        object->blowup_target = (u32)GizmoBlowUpOpponent((GameObject_s *)object, range, 0.0f, 0.0f, mode, 0, 0, 0, 0x1fc6, 1, 0);
        if (object->blowup_target != 0) {
            g_unk00f107cc = lb1_var_00ac7384;
            result = 4;
        }
    }
finished:
    if (update_heading != 0 && object->force_target == NULL && object->pad->input_magnitude > 0.0f &&
        (object->flags_130c & 0x800000) != 0) {
        object->facing_angle = object->current_input_angle;
    }
    return result;
}

void FUN_008ca350(char *obj);
void FUN_00786030(i32 sfx_id, char *obj, nuvec_s *position, i32 unused);
void FUN_008ca2f0(Unk0063a5a0View *o, u8 v);

void FUN_005874a0(JObj *object, i32 pressed, i32 held) {
    char *o = (char *)object;
    if (object->character_context == 0x10) {
        f32 *frame = AnimPlaying((ANIMPACKET_s *)(o + 8), object->context_animation, 1, 0);
        if (frame == NULL) {
            return;
        }
        if ((object->context_flags & 0x40) == 0) {
            f32 hit = AnimListFrame((CHARACTERMODEL_s *)object->character_model, object->context_animation, 0);
            if (hit >= 1.0f && hit <= *frame) {
                FUN_008ca2f0((Unk0063a5a0View *)object, 1);
            }
        }
        object->context_timer -= FRAMETIME;
        if (object->context_timer <= 0.0f) {
            object->flags_130c |= 4;
            object->character_context = 0xff;
            if (object->context_animation == 0x29) {
                if ((object->context_flags & 0x40) == 0) {
                    FUN_008ca2f0((Unk0063a5a0View *)object, 1);
                    object->context_timer = 0.001f;
                    object->character_context = 0x10;
                } else if (held) {
                    FUN_008ca350(o);
                }
            }
        }
    } else if ((object->flags_130c & 0x80000) != 0 && object->pad131d == 0 && pressed && object->b24d != 0 &&
               object->character_model != NULL &&
               (object->character_context == 0xff || object->character_context == 1 || object->character_context == 2 ||
                object->character_context == 4 || object->character_context == 3) &&
               FUN_00582590(object, 0.6f, 0, 2) == 1) {
        nuvec_s *position = NULL;
        nuvec_s delta;
        if (object->force_target != NULL) {
            position = &object->force_target->position;
        } else if (object->blowup_target != 0) {
            position = (nuvec_s *)(object->blowup_target + 0x58);
        }
        if (position == NULL) {
            return;
        }
        NuVecSub((nuvec_s *)&delta, (nuvec_s *)position, (nuvec_s *)&object->position);
        NuVecRotateY(&delta, &delta, -object->facing_angle);
        if (!(object->pad->input_magnitude > 0.0f && NuFabs(delta.x) > NuFabs(delta.z)) && delta.z < 0.0f &&
            g_unk00f107cc < (f64)0.48999998f) {
            object->context_animation = 0x29;
            if (((void **)object->character_model->model_data_b)[0x29] != NULL) {
                object->context_timer = FUN_007aef20(object->id, 0x29, 0.0f, 0.0f, 1);
                if (object->context_timer > 0.0f) {
                    object->context_flags &= ~0x40;
                    object->character_context = 0x10;
                    FUN_00786030(-1, o, 0, 1);
                    NewRumble(*(struct nupad_s **)object->pad, 0.4f, 0);
                }
            }
        }
    }
}

void NewRumble(nupad_s *pad, f32 strength, i32 a);
void NewRumble(nupad_s *pad, float strength, i32 a);

f32 *AnimPlaying(struct ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);

struct CHARACTERMODEL_s;
void NewRumble(nupad_s *pad, f32 strength, i32 frames);
