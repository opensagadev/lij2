// gameapi/, file unknown: shooting, and the context ShootTargetting.

#include "itemobj_unk.h"

#define OBJ(o) ((ItemObjIndy *)(o))

struct CHARCONTEXTINFO_s { // size 0x10
    char *name;
    void *unk4;
    u64 flags; // 0x8
};

extern CHARCONTEXTINFO_s *CInfo;
extern i32 g_unk00ec6eb0;
extern i32 g_unk00ec6e40;
extern i32 VehicleArea;
extern i32 Arcade;
extern nuvec_s v000;

// Standing still enough to start something with the item in the hand.
i32 FUN_00852af0(GameObject_s *object) {
    i32 context = OBJ(object)->context;
    if ((CInfo[context].flags & 0x1004) != 0 && !(g_unk00ec6eb0 != -1 && context == g_unk00ec6eb0 && OBJ(object)->phase < 1) &&
        !(g_unk00ec6e40 != -1 && context == g_unk00ec6e40)) {
        return 1;
    }
    return 0;
}

struct ShootPartIndy {
    u8 pad00[0x30];
    nuvec_s position; // 0x30
    u8 pad3c[0x80 - 0x3c];
    nuvec_s velocity; // 0x80
};

// from lb1 gameapi/unk_005cf5c0.cpp
#include <xmmintrin.h>

struct nuvec_sLb1;

typedef struct nuvec_sLb1 {
    f32 x;
    f32 y;
    f32 z;
} NUVECLb1;

typedef struct nuvec_sLb1 NUVECLb1;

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

    u8 pad14[0x38];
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

    u8 pad3c[0x788];

    union {
        struct {
            // 0x94c; y is the terrain origin's in GameObjectOrigin, for one context
            nuvec_sLb1 external_force;
            // 0x958; the terrain origin in GameObjectOrigin, for one context
            nuvec_sLb1 launch_origin;
            nuvec_sLb1 v964; // 0x964
        };

        nuvec_sLb1 carry_basis[3]; // 0x94c, the held character's axes
    };

    u8 pad7e8[0x28];
    f32 context_duration; // 0x810
    u8 pad814[0x34];
    i16 context_animation; // 0x848
    u8 pad84a[0x12];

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

    u8 pad860[0x14d8];
    f32 big_jump_height; // 0x1d38
    u8 pad1d3c[0x294];
    Unk_GameObject54 *p54;     // 0x1fd0
    u16 facing_angle;          // 0x1fd4
    u16 movement_facing_angle; // 0x1fd6
    nuvec_sLb1 position;       // 0x1fd8
    u8 pad1fe4[0x40];
    f32 scale; // 0x2024
    u8 pad2028[0x134];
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

    u8 pad217c[0x46];
    u16 movement_angle; // 0x21c2
    u8 pad21c4[0x1d0];
    u32 path_target; // 0x2394
    u8 pad2398[0x64];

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

    u8 pad2400[0x508];
    f32 context_timer; // 0x2908
    u8 pad290c[0x2c];

    union {
        void *context_object;             // 0x9bc, what the context is about
        struct ATTRACTO_s *attracto;      // 0x9bc
        struct GIZPANEL_s *gizpanel;      // 0x9bc
        struct GRAPPLE_s *grapple;        // 0x9bc
        struct LEDGE_s *ledge;            // 0x9bc
        struct LEVER_s *lever;            // 0x9bc
        struct SIGNAL_s *signal;          // 0x9bc
        struct TECHNO_s *techno;          // 0x9bc
        struct TIGHTROPE_s *tightrope;    // 0x9bc
        struct TUBE_s *tube;              // 0x9bc
        struct ZIPUP_s *zipup;            // 0x9bc
        nuvec_sLb1 *big_jump_destination; // 0x9bc, StartBigJump
    };

    u8 pad293c[0x19];
    u8 context_phase;       // 0x2955
    u8 big_jump_animation;  // 0x2956
    char character_context; // 0x2957
    u8 pad2958[0x930];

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

    u8 pad3290[0xf8];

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

    u8 pad3398[0x108];
    f32 bottom1524; // 0x34a0
    u8 pad34a4[0x88];
    i16 character_id; // 0x352c
    u8 pad352e[0x96];
};

struct GameObject_s;
extern GameObject_s *Player[8];

#define HASFLAGS005D0A60(obj, flags) ((obj) && (*(u32 *)(*(char **)((char *)(obj)->p54 + 0x24) + 0x13c) & (flags)))

// from lij1 legoapi/jumping.cpp
#include <new>
struct nupad_s;
struct nupad_s;
struct gameobject_s;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct gameobject_s {
    u8 pad00[0x1f8];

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

    u8 pad200[0x1170];

    union { // size 0x4
        u32 portal_flags;

        struct {                           // size 0x4
            u32 : 6;                       // 0x1370:0
            u32 keep_weapon_out : 1;       // 0x1370:6
            u32 : 1;                       // 0x1370:7
            u32 can_hit_force_objects : 1; // 0x1370:8
            u32 : 2;                       // 0x1370:9
            u32 can_attack : 1;            // 0x1370:11
            u32 : 7;                       // 0x1370:12
            u32 predictive_aim : 1;        // 0x1370:19 (EngageBlowup "predictive")
            u32 : 2;                       // 0x1370:20
            u32 respawnable : 1;           // 0x1370:22
            u32 respawn_at_origin : 1;     // 0x1370:23
            u32 portal : 1;                // 0x1370:24
            u32 portal_update_room : 1;    // 0x1370:25 (PortalGameObject)
            u32 targets_players_only : 1;  // 0x1370:26
            u32 catch_up_forbidden : 1;    // 0x1370:27
            u32 cannot_drop_in : 1;        // 0x1370:28
        };

        struct {              // size 0x4
            u8 combat_flags;  // 0x1370
            u8 combat_flags2; // 0x1371
            u8 combat_flags3; // 0x1372
            u8 combat_flags4; // 0x1373
        };
    }; // 0x1370

    union { // size 0x4
        u32 flags_ef0;

        struct {              // size 0x4
            u8 bolt_flags;    // 0x1374
            u8 unknown_ef1;   // 0x1375
            u8 turning_flags; // 0x1376
            u8 flags_ef3;     // 0x1377
        };

        struct {                               // size 0x4
            u32 : 6;                           // 0x1374:0
            u32 dont_move : 1;                 // 0x1374:6
            u32 dont_set_stopped : 1;          // 0x1374:7
            u32 : 3;                           // 0x1374:8
            u32 alternate_variant : 1;         // 0x1374:11 (a coin toss at spawn: bob, geonosian look)
            u32 : 1;                           // 0x1374:12
            u32 doomed_escape_take_damage : 1; // 0x1374:13
            u32 still_take_hit : 1;            // 0x1374:14
            u32 : 8;                           // 0x1374:15
            u32 character_toggled : 1;         // 0x1374:23
            u32 invulnerable : 1;              // 0x1374:24
            u32 : 1;                           // 0x1374:25
            u32 not_with_party : 1;            // 0x1374:26
            u32 : 3;                           // 0x1374:27
            u32 cannot_be_forced_back : 1;     // 0x1374:30
        };
    }; // 0x1374

    union { // size 0x4
        u32 flags_ef4;
        u8 ai_update_flags;

        struct {                                // size 0x4
            u32 : 2;                            // 0x1378:0
            u32 can_be_carried : 1;             // 0x1378:2
            u32 : 3;                            // 0x1378:3
            u32 no_time_based_update : 1;       // 0x1378:6
            u32 : 1;                            // 0x1378:7
            u32 awkward_shape_override : 1;     // 0x1378:8
            u32 : 1;                            // 0x1378:9
            u32 previous_model_draw_result : 1; // 0x1378:10
            u32 ignore_slide_terrain : 1;       // 0x1378:11
            u32 : 1;                            // 0x1378:12
            u32 spline_follow_terrain : 1;      // 0x1378:13
            u32 use_one_at_once : 1;            // 0x1378:14
            u32 : 3;                            // 0x1378:15
            u32 ignore_wall_impacts : 1;        // 0x1378:18 (set by GameAIWallShuffle)
            u32 : 4;                            // 0x1378:19
            u32 item_ignore_los : 1;            // 0x1378:23
            u32 ignore_last_safe_path_pos : 1;  // 0x1378:24
            u32 no_idle_speed : 1;              // 0x1378:25
        };
    }; // 0x1378

    union { // size 0x4
        u32 flags_ef8_word;

        struct {                                 // size 0x4
            u32 : 1;                             // 0x137c:0
            u32 process_when_deactivated : 1;    // 0x137c:1
            u32 : 3;                             // 0x137c:2
            u32 dont_target_others_opponent : 1; // 0x137c:5
            u32 ignore_phobia : 1;               // 0x137c:6
            u32 can_be_targetted_by_cable : 1;   // 0x137c:7
            u32 deflect_bolts : 1;               // 0x137c:8
            u32 : 2;                             // 0x137c:9
            u32 can_be_mind_controlled : 1;      // 0x137c:11
            u32 : 3;                             // 0x137c:12
            u32 woozy : 1;                       // 0x137c:15
            u32 : 4;                             // 0x137c:16
            u32 whip_disabled : 1;               // 0x137c:20
        };

        struct {            // size 0x4
            u8 ai_flags;    // 0x137c
            u8 unknown_ef9; // 0x137d
            u8 field_efa;   // 0x137e
            u8 field_efb;   // 0x137f
        };
    }; // 0x137c

    u8 pad1380[0x230];
} GAMEOBJECT;

void Player_ClearContext(struct GameObject_s *, int);
typedef void (*Player_ClearContext_fn)(GAMEOBJECT *, i32);
void PlayJumpSfx(struct GameObject_s *, int);
typedef void (*PlayJumpSfx_fn)(struct gameobject_s *, i32);
void GameAudio_PlaySfx(i32, NUVEC *, i32, i32);
#pragma pack(push, 1)
#pragma pack(pop)
extern i32 g_unk0096049c;
void MakeJumpReachHeight(GAMEOBJECT *object, f32 height, i32 force);
void FUN_00852750(char *obj, i32 type, i32 sfx);
extern u32 g_unk00ec63c0;
void NewRumble(struct nupad_s *pad, f32 strength, i32 a);
extern i16 lij1_var_00934aac;

// from lij1 legoapi/jumping.cpp
#include <stddef.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <d3d9types.h>
#include <string.h>
struct AIPACKET;
struct DETONATOR_s;
struct GIZBUILDIT;
struct GIZMOBLOWUP;
struct GIZSPINNER_s;
struct PART;
struct SIGNAL_s;
struct TUBE;
struct gameobject_sLb1_852eb0;

typedef struct animpacket_s {
    u8 pad00[0x44];
} ANIMPACKET;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct techno_s;
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERPACKET {
    u8 pad00[0x84];

    union { // size 0x30

        struct {                           // size 0x30
            NUVEC external_force;          // 0x084
            NUVEC launch_origin;           // 0x090
            NUVEC context_position_offset; // 0x09c
            f32 context_animation_timer;   // 0x0a8
            f32 unknown_770;               // 0x0ac
            u8 unknown_774[0x4];           // 0x0b0
        };

        struct {           // size 0x30
            NUVEC entry;   // 0x084
            NUVEC start;   // 0x090
            NUVEC swing;   // 0x09c
            NUVEC landing; // 0x0a8
        } zipup;           /* the zip-up context: the path from where the player grabbed on to the landing */

        struct {                 // size 0x30
            NUVEC basis[3];      // 0x084
            NUVEC drop_position; // 0x0a8
        } supercarry;            /* the super carry context: the carried blowup's offset basis and where it is put down */

        struct {                // size 0x24
            u8 pad_84[0x20];    // 0x084
            f32 obstacle_timer; // 0x0a4
        } push;                 /* the push context: the time left before the push may restart */
    }; // 0x084

    u8 padb4[0x2c];

    union { // size 0x4
        void *grapple;
        struct GRAPPLE_MOTION *grapple_motion;
        struct GIZBUILDIT *buildit;
        struct GIZMOBLOWUP *carried_blowup;
        struct GIZSPINNER_s *pushed_spinner;
        struct PART *force_throw_part;
        struct techno_s *techno;
        struct gizobstacle_s *push_obstacle;
        struct zipup_s *attached_zipup;
        struct TUBE *attached_tube;
        struct GIZMO_LEVER *lever;
        struct panel_movement_s *panel;
        struct security_door_record_s *security_door;
        struct attracto_s *attracto;
        struct SIGNAL_s *signal;
        struct TELEPORT_CONFIG *teleport;
        struct TIGHTROPE_s *tightrope;
        struct HATMACHINE *hat_machine;
        struct DETONATOR_s *detonator;
    }; // 0x0e0

    u8 pade4[0x20];

    union { // size 0x4
        u32 context_variant_flags;

        struct {                     // size 0x4
            u8 context_flags;        // 0x104
            i8 context_variant_bits; // 0x105
            u8 jump_flags;           // 0x106
            u8 unknown_7bf[0x1];     // 0x107
        };

        struct {                          // size 0x4
            u32 : 8;                      // 0x104:0
            u32 r2q5_zapped : 1;          // 0x104:8 (zapped by R2-Q5 rather than another droid)
            u32 : 1;                      // 0x104:9
            u32 teleport_reverse : 1;     // 0x104:10 (APIOBJECT_TELEPORT_REVERSE)
            u32 : 6;                      // 0x104:11
            u32 context_invulnerable : 1; // 0x104:17 (APIOBJECT_CONTEXT_INVULNERABLE)
            u32 : 14;                     // 0x104:18
        };
    }; // 0x104

    u8 pad108[0x8b8];

    union { // size 0x4
        u32 flags_e20;

        struct {               // size 0x4
            u8 ai_state_flags; // 0x9c0
            u8 unknown_e21;    // 0x9c1
            u8 weapon_flags;   // 0x9c2 (bit 2: weapon_animation)
            /* bit 0 is APIOBJECT_FORCE_BLOCKED, read as a byte */
            u8 force_flags; // 0x9c3
        };

        struct {                      // size 0x4
            u32 : 5;                  // 0x9c0:0
            u32 update_skipped : 1;   // 0x9c0:5 (APIOBJECT_UPDATE_SKIPPED)
            u32 : 12;                 // 0x9c0:6
            u32 weapon_animation : 1; // 0x9c0:18 (APIOBJECT_WEAPON_OUT)
            u32 : 1;                  // 0x9c0:19
            /* set when a jump starts, cleared once the jump button is released (BackFlipCode) */
            u32 jump_press_held : 1;        // 0x9c0:20
            u32 : 6;                        // 0x9c0:21
            u32 origin_joint_was_ready : 1; // 0x9c0:27
        };
    }; // 0x9c0

    union { // size 0x4
        u32 flags_e24;

        struct {                                                                            // size 0x4
            u32 : 3;                                                                        // 0x9c4:0
            u32 origin_hold : 1; /* tightrope: hold position taken from the model origin */ // 0x9c4:3
            u32 : 12;                                                                       // 0x9c4:4
            u32 hit_side : 3; /* 3 = hit from behind, 4 = from the front */                 // 0x9c4:16
            u32 : 13;                                                                       // 0x9c4:19
        };

        struct {                      // size 0x4
            u32 : 3;                  // 0x9c4:0
            u32 locators_updated : 1; // 0x9c4:3 (DrawGameObjects: the drawn model's locators are current)
        };
    }; // 0x9c4

    u8 pad9c8[0x3c];
} PLAYERPACKET;

typedef struct gameobject_sLb1_852eb0 {
    // size 0x15b0

    union { // size 0x4c

        struct {                                   // size 0x4c
            struct gameobject_sLb1_852eb0 *objptr; // 0x0000
            AIPACKET *ai;                          // 0x0004
            ANIMPACKET anim_packet;                // 0x0008
        };

        struct {                             // size 0x40
            u8 unknown_0000_animation[0x39]; // 0x0000
            u8 anim_blending;                // 0x0039
            u8 unknown_003a[4];              // 0x003a
            i16 animation_index;             // 0x003e
        };
    }; // 0x0000

    u8 pad4c[0x10];
    NUVEC position; // 0x5c
    u8 pad68[0x190];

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

    u8 pad200[0x1170];

    union { // size 0x4
        u32 portal_flags;

        struct {                           // size 0x4
            u32 : 6;                       // 0x1370:0
            u32 keep_weapon_out : 1;       // 0x1370:6
            u32 : 1;                       // 0x1370:7
            u32 can_hit_force_objects : 1; // 0x1370:8
            u32 : 2;                       // 0x1370:9
            u32 can_attack : 1;            // 0x1370:11
            u32 : 7;                       // 0x1370:12
            u32 predictive_aim : 1;        // 0x1370:19 (EngageBlowup "predictive")
            u32 : 2;                       // 0x1370:20
            u32 respawnable : 1;           // 0x1370:22
            u32 respawn_at_origin : 1;     // 0x1370:23
            u32 portal : 1;                // 0x1370:24
            u32 portal_update_room : 1;    // 0x1370:25 (PortalGameObject)
            u32 targets_players_only : 1;  // 0x1370:26
            u32 catch_up_forbidden : 1;    // 0x1370:27
            u32 cannot_drop_in : 1;        // 0x1370:28
        };

        struct {              // size 0x4
            u8 combat_flags;  // 0x1370
            u8 combat_flags2; // 0x1371
            u8 combat_flags3; // 0x1372
            u8 combat_flags4; // 0x1373
        };
    }; // 0x1370

    union { // size 0x4
        u32 flags_ef0;

        struct {              // size 0x4
            u8 bolt_flags;    // 0x1374
            u8 unknown_ef1;   // 0x1375
            u8 turning_flags; // 0x1376
            u8 flags_ef3;     // 0x1377
        };

        struct {                               // size 0x4
            u32 : 6;                           // 0x1374:0
            u32 dont_move : 1;                 // 0x1374:6
            u32 dont_set_stopped : 1;          // 0x1374:7
            u32 : 3;                           // 0x1374:8
            u32 alternate_variant : 1;         // 0x1374:11 (a coin toss at spawn: bob, geonosian look)
            u32 : 1;                           // 0x1374:12
            u32 doomed_escape_take_damage : 1; // 0x1374:13
            u32 still_take_hit : 1;            // 0x1374:14
            u32 : 8;                           // 0x1374:15
            u32 character_toggled : 1;         // 0x1374:23
            u32 invulnerable : 1;              // 0x1374:24
            u32 : 1;                           // 0x1374:25
            u32 not_with_party : 1;            // 0x1374:26
            u32 : 3;                           // 0x1374:27
            u32 cannot_be_forced_back : 1;     // 0x1374:30
        };
    }; // 0x1374

    union { // size 0x4
        u32 flags_ef4;
        u8 ai_update_flags;

        struct {                                // size 0x4
            u32 : 2;                            // 0x1378:0
            u32 can_be_carried : 1;             // 0x1378:2
            u32 : 3;                            // 0x1378:3
            u32 no_time_based_update : 1;       // 0x1378:6
            u32 : 1;                            // 0x1378:7
            u32 awkward_shape_override : 1;     // 0x1378:8
            u32 : 1;                            // 0x1378:9
            u32 previous_model_draw_result : 1; // 0x1378:10
            u32 ignore_slide_terrain : 1;       // 0x1378:11
            u32 : 1;                            // 0x1378:12
            u32 spline_follow_terrain : 1;      // 0x1378:13
            u32 use_one_at_once : 1;            // 0x1378:14
            u32 : 3;                            // 0x1378:15
            u32 ignore_wall_impacts : 1;        // 0x1378:18 (set by GameAIWallShuffle)
            u32 : 4;                            // 0x1378:19
            u32 item_ignore_los : 1;            // 0x1378:23
            u32 ignore_last_safe_path_pos : 1;  // 0x1378:24
            u32 no_idle_speed : 1;              // 0x1378:25
        };
    }; // 0x1378

    union { // size 0x4
        u32 flags_ef8_word;

        struct {                                 // size 0x4
            u32 : 1;                             // 0x137c:0
            u32 process_when_deactivated : 1;    // 0x137c:1
            u32 : 3;                             // 0x137c:2
            u32 dont_target_others_opponent : 1; // 0x137c:5
            u32 ignore_phobia : 1;               // 0x137c:6
            u32 can_be_targetted_by_cable : 1;   // 0x137c:7
            u32 deflect_bolts : 1;               // 0x137c:8
            u32 : 2;                             // 0x137c:9
            u32 can_be_mind_controlled : 1;      // 0x137c:11
            u32 : 3;                             // 0x137c:12
            u32 woozy : 1;                       // 0x137c:15
            u32 : 4;                             // 0x137c:16
            u32 whip_disabled : 1;               // 0x137c:20
        };

        struct {            // size 0x4
            u8 ai_flags;    // 0x137c
            u8 unknown_ef9; // 0x137d
            u8 field_efa;   // 0x137e
            u8 field_efb;   // 0x137f
        };
    }; // 0x137c

    u8 pad1380[0x230];
} GAMEOBJECTLb1_852eb0;

void Player_ClearContext(struct GameObject_s *, int);
typedef void (*Player_ClearContext_fn_852eb0)(GAMEOBJECTLb1_852eb0 *, i32);
void FUN_0078af90(struct GameObject_s *);
typedef void (*FUN_0078af90_fn)(PLAYERPACKET *);
void PlayJumpSfx(struct GameObject_s *, int);
typedef void (*PlayJumpSfx_fn_852eb0)(struct gameobject_sLb1_852eb0 *, i32);
struct gizobstacle_s;

typedef struct gizobstacle_s {
    u8 pad00[0x10];
    NUVEC position; // 0x10
    u8 pad1c[0xa5];
    u8 mode; // 0xc1
    u8 padc2[0x2];

    union { // size 0x4
        u32 runtime_flags;

        struct {                         // size 0x4
            u32 : 11;                    // 0xc4:0
            u32 pickups_spawned : 1;     // 0xc4:11
            u32 pending_blowup_type : 1; // 0xc4:12
            u32 locked_open : 1;         // 0xc4:13
            u32 locked_shut : 1;         // 0xc4:14
            u32 has_platform : 1;        // 0xc4:15
            u32 : 1;                     // 0xc4:16
            u32 trigger_latched : 1;     // 0xc4:17
            u32 destroyed : 1;           // 0xc4:18
        } runtime_bits;
    }; // 0xc4

    u8 padc8[0x4];
} GIZOBSTACLE;

#pragma pack(push, 1)
#pragma pack(pop)
struct PLAYERPACKET;
struct animpacket_s;
extern "C" i32 FUN_00853c90(f32 dx, f32 dy);

struct GameObject_sLb1_852eb0 {
    u8 pad00[0x8];
    char anim_packet[0x39 - 8]; // 0x8
    u8 pad39[0x1b];
    struct Unk_GameObject54Lb1_852eb0 *p54; // 0x54
    u16 yaw58;                              // 0x58
    u8 pad5a[0x2];
    nuvec_s position; // 0x5c
    u8 pad68[0x40];
    f32 scale; // 0xa8
    u8 padac[0x19a];
    u16 u246; // 0x246
    u8 pad248[0x1d0];
    u32 u418; // 0x418
    u8 pad41c[0x64];
    u32 flags480; // 0x480
    u8 pad484[0x4c8];
    nuvec_s external_force; // 0x94c
    nuvec_s v958;           // 0x958
    u8 pad964[0x1c];
    f32 f98c; // 0x980
    u8 pad984[0x4];
    f32 f998; // 0x988
    u8 pad98c[0x1c];
    struct TECHNO_s *techno; // 0x9a8
    u8 pad9ac[0xe];
    i16 s9d0; // 0x9ba
    u8 pad9bc[0x7];
    u8 b9d9;   // 0x9c3
    u8 b9da;   // 0x9c4
    char b9db; // 0x9c5
    u8 pad9c6[0x6];
    u32 flags9e4; // 0x9cc
    u8 pad9d0[0x9a4];
    u32 flags1410; // 0x1374
    u8 pad1378[0x110];
    f32 bottom1524; // 0x1488
    u8 pad148c[0x80];
    i16 type15b0; // 0x150c
    u8 pad150e[0xa2];
};

struct ANIMPACKET_s {
    u8 pad00[0x48];
};

void FUN_007a9e50(void *, int);
typedef void (*FUN_007a9e50_fn)(struct ANIMPACKET_s *packet, i32 animation);
extern i32 g_unk00ec6e3c;
extern i16 (*g_unk00ecac64)(GameObject_sLb1_852eb0 *);
f32 FUN_007aef20(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 subtract_blend_out);
extern i16 g_unk00ec7b0c;

struct Unk_GameObject54Lb1_852eb0 {
    u8 pad00[0x4];
    u32 model_flags; // 0x4
    u8 pad08[0x34];
};

i32 StartBigJump(struct GameObject_s *object_, nuvec_s *destination, i32 mode, f32 height, f32 duration_scale, i32 animation,
                 i32 use_dest) {
    GameObject_sLb1_852eb0 *object = (GameObject_sLb1_852eb0 *)object_;
    if (g_unk00ec6e3c == -1) {
        return 0;
    }
    if ((object->p54->model_flags & 0x200000) != 0) {
        return 0;
    }
    ((Player_ClearContext_fn_852eb0)Player_ClearContext)((GAMEOBJECTLb1_852eb0 *)object, 0);
    ((FUN_0078af90_fn)FUN_0078af90)((PLAYERPACKET *)object);
    object->b9da = (u8)animation;
    object->b9db = (i8)g_unk00ec6e3c;
    object->b9d9 = 1;
    object->s9d0 = (i16)g_unk00ecac64(object);
    object->f998 = FUN_007aef20((i16)object->type15b0, object->s9d0, 0.0f, 0.0f, 0);
    if (object->f998 == 0.0f) {
        object->f998 = 1.0f;
        object->s9d0 = g_unk00ec7b0c;
    } else {
        ((FUN_007a9e50_fn)FUN_007a9e50)((ANIMPACKET_s *)&object->anim_packet, -1);
    }
    object->f998 *= duration_scale;
    object->external_force = object->position;
    object->f98c = 0.0f;
    object->v958 = *destination;
    object->techno = (TECHNO_s *)(use_dest ? destination : 0);
    object->v958.y -= object->bottom1524 * object->scale;
    object->u246 = object->yaw58 = *(u16 *)((u8 *)object + 0x5a) =
        FUN_00853c90(destination->x - object->external_force.x, destination->z - object->external_force.z);
    object->flags1410 = (object->flags1410 & ~0x8000) | ((mode & 1) << 15);
    ((PlayJumpSfx_fn_852eb0)PlayJumpSfx)((gameobject_sLb1_852eb0 *)object, 2);
    object->flags480 |= 0x2000000;
    object->u418 = 0;
    (*(f32 *)((u8 *)(object) + 0x1398)) = height;
    if (height < 0.0f) {
        (*(f32 *)((u8 *)(object) + 0x1398)) = 0.0f;
    }
    object->flags9e4 &= ~0x200;
    return 1;
}

extern i32 lij1_var_00933c54;
extern i16 lij1_var_00934a44;

i32 FUN_00852eb0(char *obj) {
    if (lij1_var_00933c54 == -1 || lij1_var_00934a44 == -1 || (*(i32 **)(*(char **)(obj + 0x50) + 0xc))[lij1_var_00934a44] == 0) {
        return 0;
    }
    *(i8 *)(obj + 0x9c5) = (i8)lij1_var_00933c54;
    ((FUN_007a9e50_fn)FUN_007a9e50)((ANIMPACKET_s *)(obj + 8), -1);
    *(i16 *)(obj + 0x848) = lij1_var_00934a44;
    *(f32 *)(obj + 0x804) = FUN_007aef20(*(i16 *)(obj + 0x150c), *(i16 *)(obj + 0x848), 0.0f, 0.0f, 1);
    if (*(f32 *)(obj + 0x804) <= 0.0f) {
        *(f32 *)(obj + 0x804) = 1.0f;
    }
    *(u32 *)(obj + 0x1a3c) |= 0x200000;
    *(f32 *)(obj + 0x11b0) = 0.0f;
    *(u32 *)(obj + 0x9cc) &= ~0x10000;
    *(f32 *)(obj + 0x1194) = 0.0f;
    ((PlayJumpSfx_fn_852eb0)PlayJumpSfx)((gameobject_sLb1_852eb0 *)obj, 2);
    return 1;
}

i32 FUN_00852eb0(char *obj);

i32 FUN_008530e0(char *obj, f32 a) {
    if (g_unk0096049c != -1) {
        u32 v;
        *(u8 *)(obj + 0x9c5) = (u8)g_unk0096049c;
        *(u8 *)(obj + 0x858) = 4;
        *(i16 *)(obj + 0x848) = lij1_var_00934aac;
        *(f32 *)(obj + 0x804) = 0.0f;
        if (*(u8 *)(obj + 0x1fc) & 0x80) {
            *(u32 *)(obj + 0x1cf4) |= 0x2000;
        }
        *(f32 *)(obj + 0x1fdc) = a;
        *(u8 *)(obj + 0x859) = 0;
        ((PlayJumpSfx_fn)PlayJumpSfx)((gameobject_s *)obj, 4);
        NewRumble((nupad_s *)(**(void ***)(obj + 0x1114)), 0.5f, 0);
        v = *(u32 *)(obj + 0x9cc);
        *(f32 *)(obj + 0x7f0) = 0.0f;
        v &= 0xffefffff;
        v |= 0xa0000;
        *(u32 *)(obj + 0x9cc) = v;
        return 1;
    }
    return 0;
}

struct ClimbTypeEnt {
    u32 flags; // 0x0
    u8 pad04[0x18];
};

struct ClimbType_s;

struct TERRSURFACE_s {
    u8 pad00[0x4];
    u32 flags; // 0x4
    u8 pad08[0x14];
};

extern struct TERRSURFACE_s TerSurface[32];
#define ClimbTypes ((struct ClimbType_s *)&TerSurface[0].flags)
extern i16 lij1_var_00934b30;
void MakeJumpReachHeight(char *obj, f32 a, i32 b);
extern f32 g_unk00ecac5c;
extern f32 g_unk00ecac58;

i32 FUN_008547c0(char *obj) {
    i32 g = g_unk0096049c;
    if (g == -1) {
        return 0;
    }
    if ((*(u8 *)(obj + 0x24d) & 2) && *(i8 *)(obj + 0x251) >= 0 && *(i8 *)(obj + 0x251) < 0x20 &&
        (((ClimbTypeEnt *)ClimbTypes)[*(i8 *)(obj + 0x251)].flags & 0x40000)) {
        i32 r;
        if (*(i8 *)(obj + 0x9c5) == g && *(f32 *)(obj + 0x7f0) > 0.0f) {
            r = 1;
        } else {
            r = 0;
        }
        ((Player_ClearContext_fn)Player_ClearContext)((GAMEOBJECT *)obj, 0);
        FUN_00852750(obj, 0, -1);
        *(u32 *)(obj + 0x9cc) |= 0x80000;
        if (lij1_var_00934b30 != -1 && (*(i32 **)(*(char **)(obj + 0x50) + 0xc))[lij1_var_00934b30] != 0) {
            *(i16 *)(obj + 0x848) = lij1_var_00934b30;
        }
        if ((*(u8 *)(obj + 0x1fc) & 0x80) && !(*(u32 *)(*(char **)(obj + 0x1730) + 4) & g_unk00ec63c0) && !r) {
            MakeJumpReachHeight(obj, g_unk00ecac5c, 1);
            GameAudio_PlaySfx(0x9e, (nuvec_s *)(obj + 0x20f0), r, r);
            return r + 1;
        }
        MakeJumpReachHeight(obj, g_unk00ecac58, 1);
        GameAudio_PlaySfx(0x7e, (nuvec_s *)(obj + 0x20f0), 0, 0);
        return 1;
    }
    return 0;
}

i32 FUN_00853900(void) {
    GameObject_s *obj = HASFLAGS005D0A60(Player[0], 0x800000) ? Player[0] : HASFLAGS005D0A60(Player[1], 0x800000) ? Player[1] : 0;
    if (obj && (*(u8 *)((char *)obj + 0x4c) & 0x1ff0)) {
        return 1;
    }
    return 0;
}

// from lb1 gameapi/unk_005cf5c0.cpp
struct AIPACKET_s;
struct AISYS_s;
struct Unk_GameObject54;
struct AIPACKET_s;
struct AISYS_s;

static f32 FUN_00853dd0(i32 angle) {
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

struct nuvec_sLb1_8541a0;

typedef struct nuvec_sLb1_8541a0 {
    f32 x;
    f32 y;
    f32 z;
} NUVECLb1_8541a0;

void lb1_fn_NuVecSub(NUVECLb1_8541a0 *out, NUVECLb1_8541a0 *a, NUVECLb1_8541a0 *b);
void NuVecScale(struct nuvec_s *, struct nuvec_s *, float);
typedef void (*NuVecScale_fn)(NUVECLb1_8541a0 *out, NUVECLb1_8541a0 *v, float s);

extern i16 g_unk00ec7b0c;

typedef struct GAMECAMERA_s {
    u8 pad00[0x11c];
    NUVECLb1_8541a0 position; // 0x11c
    u8 pad128[0xec];
    i8 mode; // 0x214
    u8 pad215[0x2b];
} GAMECAMERA;

extern GAMECAMERA_s *GameCam;
typedef struct nuvec_sLb1_8541a0 NUVECLb1_8541a0;

struct GameObject_sLb1_8541a0 {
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

    u8 pad3c[0x788];

    union {
        struct {
            // 0x94c; y is the terrain origin's in GameObjectOrigin, for one context
            nuvec_sLb1_8541a0 external_force;
            // 0x958; the terrain origin in GameObjectOrigin, for one context
            nuvec_sLb1_8541a0 launch_origin;
            nuvec_sLb1_8541a0 v964; // 0x964
        };

        nuvec_sLb1_8541a0 carry_basis[3]; // 0x94c, the held character's axes
    };

    u8 pad7e8[0x28];
    f32 context_duration; // 0x810
    u8 pad814[0x34];
    i16 context_animation; // 0x848
    u8 pad84a[0x12];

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

    u8 pad860[0x14d8];
    f32 big_jump_height; // 0x1d38
    u8 pad1d3c[0x294];
    Unk_GameObject54 *p54;      // 0x1fd0
    u16 facing_angle;           // 0x1fd4
    u16 movement_facing_angle;  // 0x1fd6
    nuvec_sLb1_8541a0 position; // 0x1fd8
    u8 pad1fe4[0x40];
    f32 scale; // 0x2024
    u8 pad2028[0x134];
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

    u8 pad217c[0x46];
    u16 movement_angle; // 0x21c2
    u8 pad21c4[0x1d0];
    u32 path_target; // 0x2394
    u8 pad2398[0x64];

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

    u8 pad2400[0x508];
    f32 context_timer; // 0x2908
    u8 pad290c[0x2c];

    union {
        void *context_object;                    // 0x9bc, what the context is about
        struct ATTRACTO_s *attracto;             // 0x9bc
        struct GIZPANEL_s *gizpanel;             // 0x9bc
        struct GRAPPLE_s *grapple;               // 0x9bc
        struct LEDGE_s *ledge;                   // 0x9bc
        struct LEVER_s *lever;                   // 0x9bc
        struct SIGNAL_s *signal;                 // 0x9bc
        struct TECHNO_s *techno;                 // 0x9bc
        struct TIGHTROPE_s *tightrope;           // 0x9bc
        struct TUBE_s *tube;                     // 0x9bc
        struct ZIPUP_s *zipup;                   // 0x9bc
        nuvec_sLb1_8541a0 *big_jump_destination; // 0x9bc, StartBigJump
    };

    u8 pad293c[0x19];
    u8 context_phase;       // 0x2955
    u8 big_jump_animation;  // 0x2956
    char character_context; // 0x2957
    u8 pad2958[0x930];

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

    u8 pad3290[0xf8];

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

    u8 pad3398[0x108];
    f32 bottom1524; // 0x34a0
    u8 pad34a4[0x88];
    i16 character_id; // 0x352c
    u8 pad352e[0x96];
};

extern i16 (*g_unk00ecac68)(char *);
extern void *g_unk0105d150;
static f32 FUN_00853dd0(i32 angle);
extern i16 g_unk00ec7b00;
void FUN_007a9e50(void *, int);
typedef void (*FUN_007a9e50_fn)(struct ANIMPACKET_s *packet, i32 animation);
void FUN_008528a0(char *obj);

f32 FUN_007aef20(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 subtract_blend_out);

extern i32 g_unk00ec6e3c;
void FUN_005cfc30(struct Unk5cfc30Obj *, struct nuvec_s *, struct nuvec_s *);
typedef void (*FUN_005cfc30_fn)(GameObject_sLb1_8541a0 *obj, nuvec_sLb1_8541a0 *start, nuvec_sLb1_8541a0 *end);
struct GameObject_sLb1_8541a0;
void PlayLandSfx(GameObject_sLb1_8541a0 *object, i32 type, i32 unk);
struct GAMECAMERA_s;
void GameCam_Judder(struct GAMECAMERA_s *, float, int, struct nuvec_s *);
typedef void (*GameCam_Judder_fn)(GAMECAMERA_s *camera, f32 amount, i32 axis, nuvec_sLb1_8541a0 *source);
extern f32 FRAMETIME;

struct V3_5d0400 {
    u8 pad00[0x1f84];
    f32 x; // 0x1f84
    f32 y; // 0x1f88
    f32 z; // 0x1f8c
};

struct WORLDINFO_s;
struct EXPLOSION;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
void FUN_0078ed80(float strength, float duration, i32 frames, i32);
float GameShadow(struct GameObject_s *, struct nuvec_s *, float, int);
typedef f32 (*GameShadow_fn)(GameObject_sLb1_8541a0 *object, nuvec_sLb1_8541a0 *position, f32 probe_height, i32 terrain_mask);
struct EXPLOSION *AddExplosion(struct nuvec_s *, float, float, struct GameObject_s *, int, int, int);
typedef EXPLOSION *(*AddExplosion_fn)(nuvec_sLb1_8541a0 *position, float radius, float strength, GameObject_sLb1_8541a0 *object, i32 effect,
                                      i32 flags, i32 b);
void AISysGetCharacterPathPos(struct AISYS_s *, struct GameObject_s *, struct AIPACKET_s *, int, int);
typedef void (*AISysGetCharacterPathPos_fn)(AISYS_s *system, GameObject_sLb1_8541a0 *obj, AIPACKET_s *packet, i32 checks, i32 ground);
extern f32 g_unk009ca98c;

void FUN_008541a0(char *obj) {
    WORLDINFO_s *world;
    f32 fraction;
    f32 height;
    f32 origin[3];
    if (g_unk00ec6e3c == -1 || *(i8 *)(obj + 0x852) != g_unk00ec6e3c) {
        return;
    }
    if (*(V3_5d0400 **)(obj + 0x830) != 0) {
        char *height;
        *(V3_5d0400 *)(obj + 0x7d0) = **(V3_5d0400 **)(obj + 0x830);
        height = obj + 0x7d4;
        *(f32 *)height = *(f32 *)(obj + 0x7d4) - *(f32 *)(obj + 0x2018) * *(f32 *)(obj + 0xa8);
    }
    *(f32 *)(obj + 0x1d8) = 0.0f;
    if (*(u8 *)(obj + 0x852) != 0 && *(u8 *)(obj + 0x1ee0) != 0) {
        *(i8 *)(obj + 0x852) = -1;
        return;
    }
    if (*(u8 *)(obj + 0x851) == 2) {
        *(f32 *)(obj + 0x804) += FRAMETIME;
        if (*(f32 *)(obj + 0x804) >= *(f32 *)(obj + 0x810)) {
            *(i8 *)(obj + 0x852) = -1;
            if ((*(void (*(*))(char *)) & g_unk0105d150) != 0) {
                (*(void (*(*))(char *)) & g_unk0105d150)(obj);
            }
        }
    } else if (*(u8 *)(obj + 0x851) == 1) {
        *(f32 *)(obj + 0x804) += FRAMETIME;
        if (*(f32 *)(obj + 0x804) >= *(f32 *)(obj + 0x810)) {
            if (g_unk00ec7b0c != -1 && *(i16 *)(obj + 0x848) == g_unk00ec7b0c) {
                *(i8 *)(obj + 0x852) = -1;
            } else {
                world = WorldInfo_CurrentlyActive();
                if (g_unk00ec7b00 != -1 && *(i16 *)(obj + 0x848) == g_unk00ec7b00) {
                    *(u16 *)(obj + 0x1fd4) += 0x8000;
                    *(u16 *)(obj + 0x90) += 0x8000;
                    *(u16 *)(obj + 0x64) += 0x8000;
                    ((FUN_007a9e50_fn)FUN_007a9e50)((ANIMPACKET_s *)(obj + 8), -1);
                }
                if ((*(u32 *)(obj + 0x85c) & 0x200) && *(u8 *)(obj + 0x6d) == 0) {
                    height = ((GameShadow_fn)GameShadow)(0, (nuvec_sLb1_8541a0 *)(obj + 0x7d0), g_unk009ca98c, -1);
                    if (height != 2000000.0f && *(f32 *)(obj + 0x7d4) - height >= 0.1f) {
                        FUN_008528a0(obj);
                        return;
                    }
                }
                ((FUN_007a9e50_fn)FUN_007a9e50)((ANIMPACKET_s *)(obj + 8), -1);
                *(u8 *)(obj + 0x851) = 2;
                *(i16 *)(obj + 0x848) = g_unk00ecac68(obj);
                *(f32 *)(obj + 0x810) = FUN_007aef20(*(i16 *)(obj + 0x15b0), *(i16 *)(obj + 0x848), 0.0f, 0.0f, 1);
                if (*(f32 *)(obj + 0x810) == 0.0f) {
                    *(f32 *)(obj + 0x810) = 1.0f;
                }
                *(f32 *)(obj + 0x804) = 0.0f;
                if ((*(u32 *)(obj + 0x1cf4) & 0x80000000) || (*(u32 *)(obj + 0x1410) & 0x20000)) {
                    ((GameCam_Judder_fn)GameCam_Judder)(GameCam, -0.3f, 0, (nuvec_sLb1_8541a0 *)(obj + 0x1ff0));
                    PlayLandSfx((GameObject_sLb1_8541a0 *)obj, 3, 0);
                    FUN_0078ed80(0.6f, 0.0f, 0, 0);
                } else if (*(u8 *)(obj + 0x4c) & 0x1ff0) {
                    ((GameCam_Judder_fn)GameCam_Judder)(GameCam, -0.2f, 0, (nuvec_sLb1_8541a0 *)(obj + 0x1ff0));
                    PlayLandSfx((GameObject_sLb1_8541a0 *)obj, 3, 0);
                } else {
                    PlayLandSfx((GameObject_sLb1_8541a0 *)obj, 0, 0);
                }
                *(V3_5d0400 *)(obj + 0x7c4) = *(V3_5d0400 *)(obj + 0x5c);
                *(f32 *)(obj + 0x1fd8) = *(f32 *)(obj + 0x1fdc) = *(f32 *)(obj + 0x1fe0) = 0.0f;
                if (*(u32 *)(obj + 0x1410) & 0x20000) {
                    ((FUN_005cfc30_fn)FUN_005cfc30)((GameObject_sLb1_8541a0 *)obj, (nuvec_sLb1_8541a0 *)origin, 0);
                    ((AddExplosion_fn)AddExplosion)((nuvec_sLb1_8541a0 *)origin, 2.0f, 0.4f, (GameObject_sLb1_8541a0 *)obj,
                                                    *(i8 *)(obj + 0x1a5f), 0x19, -1);
                }
                ((AISysGetCharacterPathPos_fn)AISysGetCharacterPathPos)(*(AISYS_s **)((char *)world + 0x2bf8),
                                                                        (GameObject_sLb1_8541a0 *)obj, (AIPACKET_s *)(obj + 0xb0), 0xff, 1);
            }
        } else {
            fraction = *(f32 *)(obj + 0x804) / *(f32 *)(obj + 0x810);
            *(f32 *)(obj + 0x5c) = *(f32 *)(obj + 0x7c4) + (*(f32 *)(obj + 0x7d0) - *(f32 *)(obj + 0x7c4)) * fraction;
            *(f32 *)(obj + 0x18) = *(f32 *)(obj + 0x7c8) + (*(f32 *)(obj + 0x7d4) - *(f32 *)(obj + 0x7c8)) * fraction;
            *(f32 *)(obj + 0x64) = *(f32 *)(obj + 0x7cc) + (*(f32 *)(obj + 0x960) - *(f32 *)(obj + 0x7cc)) * fraction;
            *(f32 *)(obj + 0x18) += FUN_00853dd0((i32)(fraction * 32768.0)) * *(f32 *)(*(char **)(*(char **)(obj + 0x1fd0) + 0x24) + 0xd4) *
                                    2.0f * *(f32 *)(obj + 0x1d38);
            lb1_fn_NuVecSub((nuvec_sLb1_8541a0 *)(obj + 0x1fd8), (nuvec_sLb1_8541a0 *)(obj + 0x5c), (nuvec_sLb1_8541a0 *)(obj + 0x8c));
            ((NuVecScale_fn)NuVecScale)((nuvec_sLb1_8541a0 *)(obj + 0x1fd8), (nuvec_sLb1_8541a0 *)(obj + 0x1fd8), 1.0f / FRAMETIME);
        }
    }
    if (*(i8 *)(obj + 0x852) != -1) {
        *(u32 *)(obj + 0x2b4) |= 0x2000000;
    }
}

// from lb1 gameapi/unk_005cf5c0.cpp
struct CHARACTERMODEL_s;
struct CHARACTERMODEL_s;

static f32 NuCosApproxLb1_854650(i32 angle) {
    return FUN_00853dd0(angle + 0x4000);
}

extern f32 g_unk0105d160;
static f32 FUN_00853dd0(i32 angle);
static f32 NuCosApproxLb1_854650(i32 angle);
extern f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);

i32 FUN_00854650(struct JObj *object) {
    char *obj = (char *)object;
    i32 anim = *(i16 *)(obj + 0x848);
    f32 speed;
    if (*(i32 *)(*(char **)(*(char **)(obj + 0x1fcc) + 0xc) + anim * 4) != 0) {
        speed = AnimSpeedZ((CHARACTERMODEL_s *)(*(void **)(obj + 0x1fcc)), anim);
    } else if (*(u32 *)(*(char **)(obj + 0x1fd0) + 16) & 0x2000) {
        speed = *(f32 *)(*(char **)(*(char **)(obj + 0x1730) + 0x2c) + 0x168);
    } else {
        speed = *(f32 *)(*(char **)(*(char **)(obj + 0x1fd0) + 0x2c) + 0x16c);
    }
    u32 bit = (*(u32 *)(obj + 0x4c) >> 8) & 1;
    if (bit == 0) {
        f32 r = *(f32 *)(*(char **)(obj + 0x1730) + 0x28) / *(f32 *)(*(char **)(*(char **)(obj + 0x1fd0) + 0x2c) + 0x16c);
        speed = r * speed;
    }
    i32 held = *(i32 *)(obj + 0x830);
    if (held != 0) {
        speed = (f32)(speed * 0.25);
    }
    u16 angle;
    if (g_unk0105d160 != 0.0f) {
        angle = *(u16 *)(obj + 0x1fd4);
    } else {
        angle = *(u16 *)(obj + 0x90);
    }
    *(f32 *)(obj + 0x1d44) = FUN_00853dd0(angle) * speed;
    *(f32 *)(obj + 0x1d4c) = NuCosApproxLb1_854650(angle) * speed;
    if (held == 0) {
        if (bit != 0) {
            *(f32 *)(obj + 0x1d48) = -0.5f;
        } else if (*(u32 *)(*(char **)(obj + 0x1fd0) + 16) & 0x2000) {
            *(f32 *)(obj + 0x1d48) = -2.0f;
        } else {
            *(f32 *)(obj + 0x1d48) = -0.375f;
        }
        if (*(f32 *)(obj + 0x804) < 0.5f) {
            *(f32 *)(obj + 0x1d48) = *(f32 *)(obj + 0x804) * 2.0f * *(f32 *)(obj + 0x1d48);
        }
    }
    return 1;
}

i32 FUN_0085c5d0(GameObject_s *object, ShootPartIndy *part) {
    OBJ(object)->shoot_position = part->position;
    OBJ(object)->shoot_velocity = part->velocity;
    OBJ(object)->flags1a3c |= 0x1000;
    OBJ(object)->shoot_target = VehicleArea ? NULL : part;
    return 1;
}

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 unk, i32 unk2);
extern i16 g_unk00ec7b48;
extern i16 g_unk00ec7fa4;

struct CameraIndy {
    void FUN_00671ab0(nuvec_s *screen, nuvec_s *position, i32 unk, i32 unk2);
};

extern "C" CameraIndy global_camera;

// Starts aiming a gun: the cursor begins on the character.
i32 FUN_0085cab0(GameObject_s *object_) {
    ItemObjIndy *object = OBJ(object_);
    if ((FUN_0079a270(object_) & 1) == 0) {
        ItemLinkIndy *link = FUN_007a3500(object_, 1, 0, 1, 1);
        if (link == NULL) {
            return 0;
        }
        if (FUN_007ad700(object->model, link->item->type->shoot_animation)) {
            object->shoot_animation = link->item->type->shoot_animation;
        }
    }
    void *context = &object->cursor;
    FUN_007afbd0(context, g_unk00ec6f7c);
    if (FUN_007ad700(object->model, g_unk00ec7b48)) {
        object->animation = g_unk00ec7b48;
    } else if (FUN_007ad700(object->model, g_unk00ec7fa4)) {
        object->animation = g_unk00ec7fa4;
    } else {
        object->animation = object->shoot_animation;
    }
    object->timer = 0.0f;
    object->aim_flags &= ~0x200;
    global_camera.FUN_00671ab0((nuvec_s *)context, &object->centre, 0, 1);
    object->cursor.z = 1.0f;
    object->cursor_velocity = v000;
    GameAudio_PlaySfx(0xb5, &object->centre, 0, 0);
    return 1;
}

struct BoltTypeIndy { // size 0xc8
    u8 pad00[0x10];
    f32 speed; // 0x10
    f32 time;  // 0x14
    u8 pad18[0x58 - 0x18];
    u64 flags; // 0x58
    u8 pad60[0x166 - 0x60];
    u8 category; // 0x166
};

void FUN_0078ed40(i32 *rumble, i32 a, i32 b);
void FUN_007a2fb0(GameObject_s *object, i32 unk);
void SetWeaponIn(GameObject_s *object);

// Queues a shot.
void FUN_0085d680(GameObject_s *object_, i32 type, i32 shots, BoltTypeIndy *bolt) {
    ItemObjIndy *object = OBJ(object_);
    if ((object->flags48 & 0x40000) != 0 && object->player != 0xff) {
        return;
    }
    if ((object->character_data->flags10 & 0x2000) != 0) {
        FUN_0078ed40(object->pad->rumble, 1, 0);
    } else {
        FUN_0078ed40(object->pad->rumble, 2, 0);
    }
    object->shoot_type = type;
    object->flags1cf4 |= 0x20000;
    object->shots = shots;
    if (bolt != NULL) {
        object->shoot_category = bolt->category;
        FUN_007a2fb0(object_, 1);
    }
    if ((object->character_data->config->flags214 & 0x4000) != 0) {
        SetWeaponIn(object_);
    }
}

f32 FUN_00860720(GameObject_s *object);

i32 FUN_0085d730(GameObject_s *object_, GameObject_s *enemy_) {
    ItemObjIndy *object = OBJ(object_);
    ItemObjIndy *enemy = OBJ(enemy_);
    object->shoot_position = enemy->centre;
    if ((object->character_data->flags10 & 0x2000) == 0 && (object->flags48 & 1) != 0) {
        object->shoot_position.y += FUN_00860720(enemy_);
    }
    if ((u8)enemy->use_head) {
        object->shoot_position = enemy->head;
    }
    object->shoot_velocity = v000;
    object->flags1a3c |= 0x1000;
    object->shoot_target = VehicleArea ? NULL : enemy;
    object->shoot_enemy = enemy;
    if (*(u8 *)&Arcade != 0) {
        object->flags1cf4 |= 0x800000;
        object->unk1c9c = enemy;
    }
    return 1;
}

struct WORLDINFO_s;
struct GAMESYS_s;
struct Part8380;

struct BoltSysIndy {
    u8 pad00[0x18];
    void (*aim)(GameObject_s *object, nuvec_s *direction, BoltTypeIndy *bolt); // 0x18
};

struct ShootWorldIndy {
    u8 pad000[0x354];
    void *gizmos; // 0x354
};

extern WORLDINFO_s *WORLD;
extern BoltSysIndy *g_unk00ecb160;
extern i32 g_unk00ec6f78;
extern i16 g_unk00ec7c4c;
i32 FUN_00860c20(GameObject_s *object);
BoltTypeIndy *FUN_00860550(i32 type, WORLDINFO_s *world);
GameObject_s *FUN_00789ea0(GameObject_s *object, nuvec_s *position, nuvec_s *direction, f32 range, f32 range2, i32 unk, i32 unk2, i32 unk3,
                           i32 bolt, f32 unk4, i32 unk5, i32 unk6, f32 unk7);
i32 FUN_004f9080(void *gizmos, WORLDINFO_s *world, GameObject_s *object, nuvec_s *position, nuvec_s *direction, f32 range, f32 range2,
                 i32 unk, i32 unk2, i32 bolt);
Part8380 *FUN_008fafb0(GameObject_s *object, nuvec_s *position, nuvec_s *direction, f32 range, f32 range2, i32 unk, i32 bolt);
f32 FUN_007aef20(i32 character, i32 animation, f32 start, f32 end, i32 unk);
void FUN_007a9e50(void *packet, i32 animation);
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 which);
void SetWeaponOut(GameObject_s *object);

// Starts a shot: looks for something in front of the character, then plays
// the animation.
void FUN_0085d820(GameObject_s *object_, i32 animation) {
    ItemObjIndy *object = OBJ(object_);
    object->flags1a3c &= ~0x1000;
    i32 bolt = FUN_00860c20(object_);
    nuvec_s direction;
    BoltTypeIndy *type = FUN_00860550(bolt, WORLD);
    g_unk00ecb160->aim(object_, &direction, type);
    f32 range = FUN_00860550(bolt, WORLD)->time * FUN_00860550(bolt, WORLD)->speed;
    f32 range_squared = range * range;
    GameObject_s *enemy = FUN_00789ea0(object_, &object->centre, &direction, range, range_squared, 0, 1, 0, bolt, 0.0f, 0, 0, 10922.0f);
    if (enemy != NULL) {
        FUN_0085d730(object_, enemy);
    } else if ((object->flags4c & 0x100) != 0) {
        if (FUN_004f9080(((ShootWorldIndy *)WORLD)->gizmos, WORLD, object_, &object->centre, &direction, range, range_squared, 1, 0,
                         bolt) == 0) {
            Part8380 *part = FUN_008fafb0(object_, &object->centre, &direction, range, range_squared, 1, bolt);
            if (part != NULL) {
                FUN_0085c5d0(object_, (ShootPartIndy *)part);
            } else {
                enemy = FUN_00789ea0(object_, &object->centre, &direction, range, range_squared, 0x200, 1, 0, bolt, 0.0f, 0, 0, 10922.0f);
                if (enemy != NULL) {
                    FUN_0085d730(object_, enemy);
                }
            }
        }
    }
    FUN_007afbd0(&object->cursor, g_unk00ec6f78);
    object->animation = animation;
    object->lock_timer = object->timer =
        FUN_007aef20(*(i16 *)((u8 *)object + 0x1ec8), object->animation, 0.0f, 0.0f, animation == -1 || animation != g_unk00ec7c4c);
    FUN_007a9e50(object->anim_packet, -1);
    ((u8 *)object)[0x1fbc] |= 0x10;
    FUN_0085d680(object_, FUN_00860c20(object_), AnimListFrame(object->model, object->animation, 1) > 1.0f ? 1 : 3, NULL);
    object->fired++;
    object->unk1838 = 0.0f;
    SetWeaponOut(object_);
}

// What the gun's cursor is on.
struct GunTargetIndy {
    void *target;
    nuvec_s position; // 0x04
    i32 kind;         // 0x10: 1 a thing to blow up, 3 an obstacle, 4 a character, 5 an item
    u8 blocked;       // 0x14: 2 when something is in the way
    i32 part;         // 0x18
};

struct ScreensIndy {
    bool FUN_005bef40();
    void FUN_005bf890(i32 screen, nuvec_s *position, nuvec_s *out);
};

struct GunManagerIndy {
    u8 pad00[0x14];
    u8 *first; // 0x14
};

struct GunObstacleKindIndy {
    u8 pad00[0x14];
    i32 state; // 0x14
};

struct GunObstacleIndy {
    u8 pad00[0xc];
    u8 *next; // 0x0c
    u8 pad10[0x4e - 0x10];
    u16 active : 1;  // 0x4e:0
    u16 visible : 1; // 0x4e:1
    u16 unk4e : 14;
    u8 pad50[0x94 - 0x50];
    nuvec_s position;          // 0x94
    GunObstacleKindIndy *kind; // 0xa0
    u8 pada4[0x118 - 0xa4];
    u32 flags118; // 0x118
    u8 pad11c[0x170 - 0x11c];
    i32 flags170; // 0x170
};

struct GunBlowupTypeIndy {
    u8 pad00[0x38];
    u64 flags; // 0x38
};

struct GunBlowupPartsIndy {
    i32 FUN_008062d0();
};

struct GunBlowupIndy {
    u8 pad00[0xc];
    u8 *next; // 0x0c
    u8 pad10[0x18 - 0x10];
    void *unk18; // 0x18
    u8 pad1c[0x4e - 0x1c];
    u16 active : 1;  // 0x4e:0
    u16 visible : 1; // 0x4e:1
    u16 unk4e : 14;
    u8 pad50[0x88 - 0x50];
    GunBlowupTypeIndy *type;   // 0x88
    GunBlowupPartsIndy *parts; // 0x8c
    nuvec_s position;          // 0x90
    u8 pad9c[0xd4 - 0x9c];
    u8 flagsd4; // 0xd4
};

struct GunItemIndy {
    u8 pad00[0xc];
    u8 *next; // 0x0c
    u8 pad10[0x4e - 0x10];
    u16 active : 1;  // 0x4e:0
    u16 visible : 1; // 0x4e:1
    u16 unk4e : 14;
    u8 pad50[0x94 - 0x50];
    nuvec_s position; // 0x94
    u8 pada0[0xa8 - 0xa0];
    ItemTypeIndy *type; // 0xa8
    u8 padac[0xda - 0xac];
    u8 flagsda; // 0xda
    u8 paddb;
    u8 flagsdc; // 0xdc
};

struct GunBoltIndy {
    u8 pad00[0x5c];
    u32 flags; // 0x5c
};

#define GIZMO(type, p) ((p) != NULL ? (type *)((p) - 0xc) : NULL)

extern i32 g_unk00ec6e5c;
extern i32 g_unk00ec6eb8;
extern i32 g_unk00ec6e60;
extern ScreensIndy g_unk00f144d0;
extern u8 g_unk0105d198; // set to leave the characters out once
extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;
extern i32 obstacle_gizmotype_id;
extern i32 blowup_gizmotype_id;
extern i32 g_unk00ec6520; // the gizmo type of the items
extern u8 g_unk00f08094;
extern i32 (*g_unk01058620)(GameObject_s *object, void *blowup);
extern i32 g_unk010585f0;
extern i32 (*g_unk0105d188)(i32 unk);
extern i32 (*g_unk0106017c)(GameObject_s *object, i32 unk);
extern i32 g_unk00ec7a2c;
extern i32 g_unk00ec7a30;
i32 FUN_00462570(GameObject_s *object);
void *FUN_007ddc00(void *gizmos, i32 type);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern "C" i32 NewRayCastScaleYMask(nuvec_s *from, nuvec_s *delta, f32 radius, f32 scale, i32 unk, i32 unk2, i32 mask);
i32 FUN_0099e7b0(void);
i32 FUN_007d5c20(void *obstacle, nuvec_s *from, nuvec_s *delta, nuvec_s *aim, i32 surface);
i32 FUN_007f8580(void *blowup, nuvec_s *from, nuvec_s *delta, nuvec_s *aim, i32 surface);

static f32 FUN_0085c670(f32 value) {
    return value >= 0.0f ? value : -value;
}

static __forceinline void GunScreenPoint(i32 screen, nuvec_s *position, nuvec_s *out) {
    if (g_unk00f144d0.FUN_005bef40()) {
        g_unk00f144d0.FUN_005bf890(screen, position, out);
    } else {
        global_camera.FUN_00671ab0(out, position, 0, 1);
    }
}

// Finds what is nearest to the cursor on the screen: first the characters,
// then obstacles, things to blow up and items. A target must be within 0.1 of
// the screen's width and 0.2 of its height.
void *FUN_0085cc00(WORLDINFO_s *world, GameObject_s *object_, GunBoltIndy *bolt, GunTargetIndy *out) {
    ItemObjIndy *object = OBJ(object_);
    GunObstacleIndy *obstacle = NULL;
    GunBlowupIndy *blowup = NULL;
    GunItemIndy *item = NULL;
    ItemObjIndy *enemy = NULL;
    i32 look = 1;
    i32 screen = FUN_00462570(object_);
    out->target = NULL;
    out->kind = 0;
    out->part = -1;
    if (bolt == NULL) {
        return 0;
    }
    f32 best = 10000.0f;
    f32 dx;
    f32 dy;
    f32 distance;
    nuvec_s point;
    nuvec_s position;
    nuvec_s found = v000;
    out->target = NULL;
    if (g_unk0105d198) {
        g_unk0105d198 = 0;
    } else {
        ItemObjIndy *other = OBJ(Obj);
        for (i32 i = 0; i < HIGHGAMEOBJECT; i++, other = (ItemObjIndy *)((u8 *)other + 0x22d0)) {
            if ((other->flags4c & 1) == 0 || (other->flags4c & 0x2000) == 0 || other->dead != 0 || other == object ||
                ((u8 *)other)[0x218b] == 0) {
                continue;
            }
            if ((CInfo[other->context].flags & 0x8000) != 0 || (*(u32 *)((u8 *)other + 0x1d04) & 0x400) != 0) {
                continue;
            }
            CharConfigIndy *config = other->character_data->config;
            if ((*(u32 *)((u8 *)config + 0x220) & 0x800) == 0) {
                if (other->player == 0xff || (object->flags48 & 0x10004) != 0 || ((other->flags48 ^ object->flags48) & 0x10001) == 0) {
                    continue;
                }
            }
            if (other->context != -1 &&
                (other->context == g_unk00ec6e5c || other->context == g_unk00ec6eb8 || other->context == g_unk00ec6e60)) {
                continue;
            }
            i32 joint = ((i8 *)config)[0x321];
            if ((joint == 0 || ((((u8 *)other)[0x1a40] & 0x80) != 0 && (u8)FUN_007adb60(other->model, joint))) && joint != -1) {
                position = *(nuvec_s *)&other->joints[joint].m30;
            } else {
                position = other->centre;
            }
            GunScreenPoint(screen, &position, &point);
            dx = point.x - object->cursor.x;
            if (FUN_0085c670(dx) < 0.1f) {
                dy = point.y - object->cursor.y;
                if (FUN_0085c670(dy) < 0.2f) {
                    distance = dx * dx + dy * dy;
                    if (distance < best) {
                        best = distance;
                        enemy = other;
                        found = position;
                    }
                }
            }
        }
        if (enemy != NULL) {
            out->target = enemy;
            out->position = found;
            out->kind = 4;
            out->part = -1;
        }
    }

    GunManagerIndy *manager = (GunManagerIndy *)FUN_007ddc00(((ShootWorldIndy *)world)->gizmos, obstacle_gizmotype_id);
    if (manager != NULL) {
        for (GunObstacleIndy *gizmo = GIZMO(GunObstacleIndy, manager->first); gizmo != NULL; gizmo = GIZMO(GunObstacleIndy, gizmo->next)) {
            if (gizmo->active && gizmo->visible && (gizmo->flags170 & 1) == 0 && (gizmo->flags118 & 0x1800) != 0 &&
                (gizmo->kind == NULL || gizmo->kind->state != 2)) {
                GunScreenPoint(screen, &gizmo->position, &point);
                if (point.z > 0.0f) {
                    dx = point.x - object->cursor.x;
                    if (FUN_0085c670(dx) < 0.1f) {
                        dy = point.y - object->cursor.y;
                        if (FUN_0085c670(dy) < 0.2f) {
                            distance = dx * dx + dy * dy;
                            if (distance < best) {
                                best = distance;
                                obstacle = gizmo;
                            }
                        }
                    }
                }
            }
        }
        if (obstacle != NULL) {
            out->target = obstacle;
            out->position = obstacle->position;
            out->kind = 3;
            out->part = ((u32)obstacle->flags170 >> 10) | ~1;
        }
    }

    manager = (GunManagerIndy *)FUN_007ddc00(((ShootWorldIndy *)world)->gizmos, blowup_gizmotype_id);
    if (manager != NULL) {
        for (GunBlowupIndy *gizmo = GIZMO(GunBlowupIndy, manager->first); gizmo != NULL; gizmo = GIZMO(GunBlowupIndy, gizmo->next)) {
            if ((gizmo->flagsd4 & 2) != 0 || !gizmo->active || !gizmo->visible) {
                continue;
            }
            if (gizmo->unk18 == NULL && g_unk00f08094 == 0) {
                continue;
            }
            if (g_unk01058620 != NULL && g_unk01058620(object_, gizmo)) {
                continue;
            }
            u64 flags = gizmo->type->flags;
            if ((flags & 0x10100) != 0) {
                u64 has = g_unk010585f0 != 0 ? FUN_0079a270(object_) : PlayerItems_GetAllCarriedItemFlags(object_);
                if ((has & 0x400000000) == 0) {
                    continue;
                }
                if (g_unk0105d188 != NULL && g_unk0105d188(g_unk00ec7a2c) == 0) {
                    continue;
                }
            } else if ((flags & 0x100000) != 0) {
                if ((bolt->flags & 2) == 0) {
                    continue;
                }
            } else if ((flags & 0x840) == 0) {
                continue;
            }
            GunScreenPoint(screen, &gizmo->position, &point);
            if (point.z > 0.0f) {
                dx = point.x - object->cursor.x;
                if (FUN_0085c670(dx) < 0.1f) {
                    dy = point.y - object->cursor.y;
                    if (FUN_0085c670(dy) < 0.2f) {
                        distance = dx * dx + dy * dy;
                        if (distance < best) {
                            best = distance;
                            blowup = gizmo;
                        }
                    }
                }
            }
        }
        if (blowup != NULL) {
            out->target = blowup;
            out->position = blowup->position;
            out->kind = 1;
            if ((blowup->type->flags & 0x40000) != 0) {
                look = 0;
            } else {
                look = 1;
                out->part = blowup->parts != NULL ? blowup->parts->FUN_008062d0() : -1;
            }
        }
    }

    if (g_unk0106017c != NULL && g_unk0106017c(object_, g_unk00ec7a30) && g_unk00f08094 != 0) {
        manager = (GunManagerIndy *)FUN_007ddc00(((ShootWorldIndy *)world)->gizmos, g_unk00ec6520);
        if (manager != NULL) {
            for (GunItemIndy *gizmo = GIZMO(GunItemIndy, manager->first); gizmo != NULL; gizmo = GIZMO(GunItemIndy, gizmo->next)) {
                if (gizmo->visible && gizmo->active && (gizmo->flagsdc & 1) == 0 && (gizmo->flagsda & 0x20) == 0 &&
                    (gizmo->type->flags & 0x10c000000) == 0) {
                    GunScreenPoint(screen, &gizmo->position, &point);
                    if (point.z > 0.0f) {
                        dx = point.x - object->cursor.x;
                        if (FUN_0085c670(dx) < 0.1f) {
                            dy = point.y - object->cursor.y;
                            if (FUN_0085c670(dy) < 0.2f) {
                                distance = dx * dx + dy * dy;
                                if (distance < best) {
                                    best = distance;
                                    item = gizmo;
                                }
                            }
                        }
                    }
                }
            }
            if (item != NULL) {
                out->target = item;
                out->position = item->position;
                out->kind = 5;
                out->part = -1;
                look = 1;
            }
        }
    }

    // Is there a wall in the way?
    if (out->target != NULL) {
        out->blocked = 0;
        if (look) {
            nuvec_s from;
            nuvec_s to;
            nuvec_s delta;
            from.x = object->centre.x;
            from.y = (*(f32 *)((u8 *)object + 0x20e8) + object->centre.y) * 0.5;
            from.z = object->centre.z;
            NuVecSub(&to, &out->position, &from);
            delta = to;
            if (NewRayCastScaleYMask(&from, &delta, 0.0f, 1.0f, 0, 0x1f, 0xffff)) {
                if (!(out->kind == 3 && FUN_007d5c20(out->target, &from, &delta, &to, FUN_0099e7b0())) &&
                    !(out->kind == 1 && FUN_007f8580(out->target, &from, &delta, &to, FUN_0099e7b0()))) {
                    out->blocked = 2;
                }
            }
        }
    }
    return out->target;
}

struct SGO_Action_s { // size 0x8
    char *name;
    u32 flags; // 0x04
};

struct ACTIONINFO_s { // size 0x8
    char *name;
    u32 flags; // 0x04
};

struct CHEAT_s { // size 0x10
    u8 pad00[0x10];
};

struct GAMECAMERA_s;

extern SGO_Action_s *g_unk00e098fc;
extern ACTIONINFO_s *APIActionInfo;
extern CHEAT_s g_unk00dfb180[];
extern i32 g_unk00962144; // items in the hands
extern i32 g_unk0096049c; // Jump
extern i32 g_unk00ec6e58;
extern i32 g_unk00ec6e70;
extern i32 g_unk00ec6e74;
extern i32 g_unk00ec6e80;
extern i32 g_unk00ec6e84;
extern i32 g_unk00ec6e88;
extern i32 g_unk00ec6e94;
extern i32 g_unk00ec6ef0;
extern i32 g_unk00ec6ef8;
extern i32 g_unk00ec6f10;
extern i32 g_unk00ec6f18;
extern i32 g_unk00ec6f88;
extern i32 g_unk00ec6f90;
extern i32 g_unk00ec6f98;
extern i32 g_unk00ec6ff8;
extern i16 g_unk00ec7b10;
extern i16 g_unk00ec7b14;
extern i16 g_unk00ec7b34;
extern i16 g_unk00ec7b38;
extern i16 g_unk00ec7b4c;
extern i16 g_unk00ec7db8;
extern f32 g_unk00ec7044; // how long a lost target stays locked
extern f32 g_unk00ecadd8;
extern i32 g_unk00ecaddc;
extern f32 g_unk00ecade4;
extern i32 g_unk00ecb494; // the cheat that disarms the enemies
extern i32 g_unk01059bc0;
extern i32 g_unk0105d184; // the button is held to aim
extern i32 (*g_unk0105d18c)(void *target, GameObject_s *object, i32 bolt, f32 unk);
extern void (*g_unk0105d194)(GameObject_s *object);
extern i32 (*g_unk00ed1624)(GameObject_s *object);
extern i32 BonusWinner;
extern i32 Paused;
extern GameObject_s *player;

f32 FUN_0085c960(f32 x, f32 z);
i32 FUN_00799c40(GameObject_s *object);
ItemLinkIndy *FUN_0079a320(GameObject_s *object, u64 flags);
u64 FUN_0079a2b0(GameObject_s *object);
i32 FUN_00786bb0(GameObject_s *object);
i32 FUN_007901c0(GameObject_s *object, i32 pad);
f32 FUN_007ad070(CHARACTERMODEL_s *model, i32 animation);
void FUN_007f0eb0(char *object, i32 unk);
void FUN_008c4f90(GameObject_s *object, i32 *a, i32 *b, i32 *c, i32 unk);
void FUN_008c9910(GameObject_s *object, i32 unk);
void FastWeaponOut(GameObject_s *object, i32 unk);
void SlowWeaponOut(GameObject_s *object);
void SlowWeaponIn(GameObject_s *object);
void KeepPointOnScreen(nuvec_s *position, nuvec_s *velocity);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 unk, i32 unk2);
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 unk, i32 unk2);
i32 Cheat_IsOn(CHEAT_s *cheat);
i32 qrand(void);

#define AT(T, off) (*(T *)((u8 *)object + (off)))
#define CONFIG(T, off) (*(T *)((u8 *)object->character_data->config + (off)))
#define ITEM_LEFT_HAND 0x800000000000ULL

// Whether the character may shoot in the state that it is in.
static i32 FUN_0085c4f0(ItemObjIndy *object, ItemTypeIndy *item, i32 allow_airborne, i32 fire_mode) {
    i32 ground_only = (object->character_data->config->flags214 >> 2) & 1;
    if (g_unk00962144 != 0 && item != NULL && (item->flags & 0x20000000000ULL) != 0) {
        ground_only = 1;
    }
    if ((fire_mode != 0 || object->on_ground != 0 || AT(i32, 0x17c0) == 2 ||
         (object->context != -1 && object->context == g_unk0096049c && allow_airborne != 0 && ground_only == 0)) &&
        !(object->context != -1 && object->context == g_unk00ec6ff8) &&
        !(object->context != -1 && object->context == g_unk0096049c && (AT(u8, 0x859) > 1 || object->unk0858 != 0))) {
        return 1;
    }
    return 0;
}

// The gun: aims while the button is held, then shoots. LEGO Batman has no aiming.
i32 ShootCode(GameObject_s *object_, i32 pressed, i32 held, i32 special_pressed, i32 weapon_mode, i32 allow_airborne, i32 fire_mode) {
    ItemObjIndy *object = OBJ(object_);
    WORLDINFO_s *world = WORLD;
    ItemLinkIndy *item;
    ItemTypeIndy *item_type;
    i32 mask;
    i32 can_shoot = 0;
    i32 bolt;
    BoltTypeIndy *type;
    nuvec_s position;
    nuvec_s direction;
    nuvec_s forward;
    f32 time;
    i32 previous_animation;

    if (g_unk00ec6f78 == -1) {
        return 0;
    }
    if (object->context != -1 && object->context == g_unk00ec6f18) {
        return 0;
    }
    bolt = FUN_00860c20(object_);
    type = FUN_00860550(bolt, world);
    item = NULL;
    item_type = NULL;
    if (g_unk00962144 != 0) {
        mask = 1;
        item = FUN_00799c20(object_);
        item_type = item != NULL ? item->item->type : NULL;
    }

    if (object->context != -1 && object->context != g_unk00ec6f78) {
        AT(f32, 0x1840) = 0.0f;
    } else if (AT(f32, 0x1840) > 0.0f) {
        if (held != 0) {
            AT(f32, 0x1840) = FRAMETIME + AT(f32, 0x1840);
            return 0;
        }
        if (AT(f32, 0x1840) >= 1.0f) {
            FUN_0085d680(object_, bolt, 3, (BoltTypeIndy *)item_type);
            AT(f32, 0x1840) = 0.0f;
            return 1;
        }
        AT(f32, 0x1840) = 0.0f;
        return 0;
    }

    if (g_unk01059bc0 != 1 && (object->flags1cf4 & 0x200) == 0 && (CONFIG(u32, 0x210) & 0x4000) == 0 &&
        (CInfo[object->context].flags & 0x20) == 0 && ((CONFIG(u32, 0x218) & 0x10000000) == 0 || (object->flags4c & 0x100) != 0) &&
        (((object->flags4c >> 8) & 1) == 0 || object->context == -1 || object->context != g_unk00ec6ef0) &&
        (((object->flags4c >> 8) & 1) != 0 || object->context == -1 ||
         (object->context != g_unk00ec6e70 && object->context != g_unk00ec6e74)) &&
        (((object->flags4c >> 8) & 1) != 0 || object->context == -1 || object->context != g_unk00ec6e94 || object->animation == -1 ||
         (object->animation != g_unk00ec7b10 && object->animation != g_unk00ec7b14))) {
        if ((object->character_data->config->flags214 & 0x80000000) != 0 ||
            (g_unk010585f0 == 0 && (PlayerItems_GetAllCarriedItemFlags(object_) & 1) != 0) ||
            (g_unk010585f0 != 0 &&
             ((FUN_0079a2e0(object_) != 0 ? FUN_0079a270(object_) : PlayerItems_GetAllCarriedItemFlags(object_)) & 1) != 0)) {
            can_shoot = 1;
        }
    } else {
        can_shoot = 0;
    }
    if (object->unk1838 > 0.0f) {
        object->unk1838 -= FRAMETIME;
    }

    // Aiming: the cursor looks for a target until the button is let go.
    if (g_unk00ec6f7c != -1 && object->context == g_unk00ec6f7c) {
        i32 phase_now;
        i32 unk30;
        i32 unk2c;
        u8 phase;
        if ((object->flags4c & 0x100) == 0) {
            FUN_007afbd0(&object->cursor, -1);
            return 0;
        }
        if (Paused != 0) {
            return 0;
        }
        FUN_008c4f90(object_, &phase_now, &unk30, &unk2c, 0);
        if (g_unk00f08094 != 0 && object->current != NULL) {
            *(f32 *)((u8 *)object->current + 0x10) += FRAMETIME;
            object->phase = (i32)object->timer / 2;
            if (object->phase > 2) {
                object->phase = 2;
            }
            phase = object->phase;
            if (g_unk0105d194 != NULL) {
                g_unk0105d194(object_);
            }
        } else {
            phase = phase_now;
        }
        if ((held != 0 || object->timer < 0.25f) && *(i32 *)((u8 *)player + 0x1844) == 0) {
            nuvec_s *locked = NULL;
            i32 part = 0;
            if (!FUN_007ad700(object->model, object->animation) ||
                AnimPlaying((ANIMPACKET_s *)object->anim_packet, object->animation, 1, 0) != NULL) {
                GunTargetIndy target;
                object->timer += FRAMETIME;
                FUN_007afc00(object_, &object->cursor, &object->cursor_velocity);
                if (FUN_0085cc00(WORLD, object_, (GunBoltIndy *)type, &target) != NULL) {
                    if ((object->flags48 & 0x40000) == 0) {
                        object->angle = (i32)(FUN_0085c960(target.position.x - object->centre.x, target.position.z - object->centre.z) *
                                              (65536.0f / (2.0f * 3.1415927f)));
                    }
                    if ((object->flags4c & 0x100) != 0) {
                        if (target.target != AT(void *, 0x834)) {
                            FUN_0078ed40(object->pad->rumble, 1, 0);
                            GameAudio_PlaySfx(object->player != 1 ? 0x82 : 0x83, &object->centre, 0, 0);
                        }
                        object->lock_timer = g_unk00ec7044;
                    }
                    AT(nuvec_s, 0x7dc) = target.position;
                    AT(nuvec_s, 0x7e8) = v000;
                    if (target.kind == 4) {
                        locked = &((ItemObjIndy *)target.target)->centre;
                    } else {
                        locked = &target.position;
                    }
                } else if (AT(void *, 0x834) != NULL && object->lock_kind != -1 && object->lock_timer > 0.0f) {
                    f32 left = object->lock_timer - FRAMETIME;
                    object->lock_timer = left;
                    if (left <= 0.0f) {
                        AT(void *, 0x834) = NULL;
                        object->lock_kind = -1;
                    } else {
                        target.target = AT(void *, 0x834);
                        target.kind = object->lock_kind;
                        target.position = AT(nuvec_s, 0x7dc);
                        *(u8 *)&target.part = object->lock_type;
                        locked = &target.position;
                    }
                }
                AT(void *, 0x834) = target.target;
                object->lock_kind = target.kind;
                object->lock_type = target.part;
                part = object->lock_type;
            }
            KeepPointOnScreen(&object->cursor, &object->cursor_velocity);
            FUN_007b02b0(object_, locked, part);
            GameAudio_PlaySfx(0x6f, &object->centre, 0, 0);
            return 0;
        }
        AT(i32, 0x1844) = 0;
        g_unk00ecaddc = -1;
        FUN_007b02c0(object_);
        if (AT(void *, 0x834) != NULL && bolt <= 0x20) {
            object->flags1a3c |= 0x1000;
            object->shoot_position = AT(nuvec_s, 0x7dc);
            AT(void *, 0x16e0) = AT(void *, 0x834);
            AT(i32, 0x1720) = object->lock_kind;
            object->shoot_velocity = AT(nuvec_s, 0x7e8);
            object->animation = AT(i16, 0x1f74);
            FUN_0085d680(object_, bolt, 3, (BoltTypeIndy *)item_type);
            i32 animation = g_unk00ec7b4c;
            if (g_unk00962144 != 0) {
                animation = AT(i16, 0x1f74);
            }
            if (animation == -1) {
                animation = g_unk00ec7b34;
            }
            if (animation != -1 && FUN_007ad700(object->model, animation)) {
                FUN_007afbd0(&object->cursor, g_unk00ec6f78);
                FUN_007a9e50(object->anim_packet, -1);
                object->animation = animation;
                object->unk1838 = object->lock_timer = object->timer = FUN_007aef20(AT(i16, 0x1ec8), animation, 0.0f, 0.0f, 1);
                if (g_unk00f08094 != 0) {
                    object->phase = phase;
                }
                return 0;
            }
        } else if (AT(void *, 0x834) != NULL && bolt > 0x20 && g_unk0105d18c != NULL) {
            g_unk0105d18c(AT(void *, 0x834), object_, bolt, 0.0f);
            return 0;
        }
        FUN_007afbd0(&object->cursor, -1);
        return 0;
    }

    // Shooting: the shots leave at the frames of the animation.
    if (object->context == g_unk00ec6f78) {
        i32 ammunition;
        g_unk00ecaddc = -1;
        if (g_unk00962144 != 0 && (object->character_data->config->flags214 & 0x80000000) == 0) {
            if (weapon_mode != 0) {
                if ((mask & (FUN_0079a270(object_) == 0)) != 0 && (PlayerItems_GetAllCarriedItemFlags(object_) & (i64)mask) != 0) {
                    item = FUN_007a3500(object_, (i64)mask, 0, 2, 1);
                    if (item != NULL) {
                        item_type = item->item->type;
                        bolt = FUN_0079a1c0(object_);
                        type = FUN_00860550(bolt, world);
                    }
                }
                if (item == NULL) {
                    FUN_007afbd0(&object->cursor, -1);
                    return 0;
                }
            }
        } else if ((*(u8 *)&object->character_data->flags10 & 0x80) == 0 &&
                   (object->character_data->config->flags214 & 0x80000000) != 0x80000000) {
            FUN_007afbd0(&object->cursor, -1);
            return 0;
        }
        if (AnimPlaying((ANIMPACKET_s *)object->anim_packet, object->animation, 1, 0) == NULL) {
            return 0;
        }
        ammunition = 1;
        if (g_unk00962144 != 0 && (object->character_data->config->flags214 & 0x80000000) == 0) {
            ammunition = FUN_00799c40(object_);
        }
        if (pressed != 0 && ammunition != 0) {
            if (object->unk1838 <= 0.0f && object->animation != -1 && object->animation == g_unk00ec7c4c && object->fired < 3) {
                if (*(f32 *)((u8 *)object->pad + 0x28) > 0.0f) {
                    AT(u16, 0x64) = FUN_007901c0(object_, (i32)object->pad);
                    if ((object->flags48 & 0x40000) == 0) {
                        AT(u16, 0x90) = AT(u16, 0x64);
                    }
                    AT(u16, 0x1fd4) = AT(u16, 0x90);
                }
                FUN_0085d820(object_, g_unk00ec7c4c);
                if (object->fired == 3) {
                    object->unk1838 = 0.5f;
                }
                return 0;
            }
            if ((type->flags & 0x80000000) != 0) {
                if (object->unk1838 <= 0.0f) {
                    object->unk1838 = 0.5f;
                    FUN_0085d680(object_, bolt, 3, (BoltTypeIndy *)item_type);
                }
                return 0;
            }
            if ((type->flags & 0x40000000000ULL) != 0 && (object->flags4c & 0x100) != 0) {
                if (object->unk1838 <= 0.0f) {
                    object->unk1838 = 0.5f;
                    FUN_0085d680(object_, bolt, 3, (BoltTypeIndy *)item_type);
                }
                return 0;
            }
        }
        if ((g_unk00e098fc[object->animation].flags & 0xf000) != 0) {
            for (i32 i = 0; i < 4; i++) {
                if ((AT(u8, 0x1a4f) & (1 << i)) == 0) {
                    f32 frame = AnimListFrame(object->model, object->animation, i);
                    if (frame > 1.0f) {
                        time = AT(u8, 0x1fbd) != 0 ? AT(f32, 0x1fb8) : AT(f32, 0x1fac);
                        if (time >= frame) {
                            if (ammunition != 0) {
                                FUN_0085d680(object_, bolt, i != 0 ? 2 : 1, (BoltTypeIndy *)item_type);
                                if ((g_unk00e098fc[object->animation].flags & 0xe000) != 0) {
                                    object->flags1a3c |= 0x1000;
                                }
                            }
                            AT(u8, 0x1a4f) |= 1 << i;
                            break;
                        }
                    }
                }
            }
        } else {
            for (i32 i = 1; i < 4; i++) {
                if ((AT(u8, 0x1a4f) & (1 << i)) == 0) {
                    f32 frame = AnimListFrame(object->model, object->animation, i);
                    if (frame > 1.0f) {
                        time = AT(u8, 0x1fbd) != 0 ? AT(f32, 0x1fb8) : AT(f32, 0x1fac);
                        if (time >= frame) {
                            if (ammunition != 0) {
                                FUN_0085d680(object_, bolt, 2, (BoltTypeIndy *)item_type);
                            }
                            AT(u8, 0x1a4f) |= 1 << i;
                            break;
                        }
                    }
                }
            }
        }
        f32 remaining = object->timer - FRAMETIME;
        object->timer = remaining;
        if (!(remaining <= 0.0f)) {
            return 0;
        }
        if ((g_unk00e098fc[object->animation].flags & 0xe000) != 0 && (AT(u8, 0x1a4f) & 1) == 0 && ammunition != 0) {
            FUN_0085d680(object_, bolt, 1, (BoltTypeIndy *)item_type);
        }
        FUN_007afbd0(&object->cursor, -1);
        object->flags1a3c &= ~0x1000;
        return 0;
    }

    if (g_unk0105d184 != 0) {
        if (can_shoot != 0 && object->on_ground != 0 && FUN_00852af0(object_) != 0 && object->button_time >= g_unk00ecadd8) {
            if (!(object->button_time - FRAMETIME < g_unk00ecadd8) && g_unk00f08094 == 0) {
                return 0;
            }
            FUN_0085cab0(object_);
            g_unk00ecaddc = -1;
            return 0;
        }
    }
    if (can_shoot != 0) {
        if ((object->flags4c & 0x100) != 0 && item != NULL && (item->item->type->flags & ITEM_LEFT_HAND) != 0) {
            return 0;
        }
        if (object->context == -1 && AT(u8, 0x1a50) == 1) {
            fire_mode = 2;
        }
        {
            i32 shoot;
            if ((g_unk0096049c == -1 || object->context != g_unk0096049c) && g_unk0105d184 != 0) {
                shoot = (AT(u32, 0x1a40) >> 11) & 1;
            } else {
                shoot = pressed;
            }
            if (g_unk00962144 != 0) {
                if (!((object->character_data->config->flags214 & 0x80000000) != 0 ||
                      (g_unk010585f0 == 0 && (PlayerItems_GetAllCarriedItemFlags(object_) & 1) != 0) ||
                      (g_unk010585f0 != 0 &&
                       ((FUN_0079a2e0(object_) != 0 ? FUN_0079a270(object_) : PlayerItems_GetAllCarriedItemFlags(object_)) & 1) != 0))) {
                    return 0;
                }
                if ((g_unk0105d184 != 0 && weapon_mode != 0 && (FUN_0079a270(object_) & (i64)mask) != (i64)mask) ||
                    (object->flags4c & 0x100) == 0) {
                    shoot = pressed;
                }
                if (shoot == 0) {
                    return 0;
                }
                if (weapon_mode != 0) {
                    if (FUN_0085c4f0(object, item_type, allow_airborne, fire_mode) != 0 &&
                        (PlayerItems_GetAllCarriedItemFlags(object_) & (i64)mask) != 0 &&
                        ((FUN_0079a270(object_) & 0x8000) == 0 || ((FUN_0079a270(object_) & 0x8000) | ITEM_LEFT_HAND) == 0)) {
                        if (g_unk010585f0 == 0) {
                            if (object->on_ground != 0 && FUN_00852af0(object_) != 0 && *(f32 *)((u8 *)object->pad + 0x28) == 0.0f) {
                                item = FUN_007a3500(object_, (i64)mask, 0, 2, 1);
                            } else {
                                ItemLinkIndy *current = object->current;
                                item = FUN_007a3500(object_, (i64)mask, 0, 1, 1);
                                if (item == NULL) {
                                    return 0;
                                }
                                if (g_unk00ed1624(object_) != 0) {
                                    if (item->place != NULL) {
                                        *(f32 *)((u8 *)item + 0x14) = *(f32 *)item->place->unk1c;
                                    }
                                    FUN_007f0eb0((char *)object_, 0);
                                } else if (item == current) {
                                    if (item->place != NULL) {
                                        *(f32 *)((u8 *)item + 0x14) = *(f32 *)item->place->unk1c;
                                    }
                                }
                            }
                        } else {
                            item = FUN_0079a320(object_, (i64)mask);
                        }
                        if (item == NULL) {
                            return 0;
                        }
                        item_type = item->item->type;
                        bolt = FUN_0079a1c0(object_);
                        type = FUN_00860550(bolt, world);
                    } else {
                        if ((object->character_data->config->flags214 & 0x80000000) != 0x80000000) {
                            return 0;
                        }
                        bolt = FUN_00860c20(object_);
                        type = FUN_00860550(bolt, world);
                    }
                }
            } else if ((*(u8 *)&object->character_data->flags10 & 0x80) == 0) {
                return 0;
            }
        }
        if (type == NULL) {
            return 0;
        }
        if (object->context != -1 && (object->context == g_unk00ec6e70 || object->context == g_unk00ec6e74) &&
            (CONFIG(u8, 0x213) & 1) != 0) {
            return 0;
        }
        if (BonusWinner != -1) {
            return 0;
        }
        if ((object->character_data->config->flags214 & 0x4000) != 0 && object->context == g_unk00ec6f78) {
            goto set_weapon_in;
        }
        if (g_unk00962144 == 0 && weapon_mode != 0 && (object->flags1a3c & 0x200000) == 0) {
            if (weapon_mode == 2) {
                SetWeaponOut(object_);
            } else {
                if (object->weapon_phase == 0 && object->on_ground != 0 && *(f32 *)((u8 *)object->pad + 0x28) == 0.0f &&
                    FUN_007ad700(object->model, AT(i16, 0x1f72)) && (object->context == -1 || (CInfo[object->context].flags & 4) != 0)) {
                    SlowWeaponOut(object_);
                    return 0;
                }
                FastWeaponOut(object_, 1);
                return 0;
            }
        }
        if (g_unk00962144 != 0 && (object->character_data->config->flags214 & 0x80000000) == 0 &&
            (g_unk00962144 == 0 || FUN_00799c40(object_) == 0)) {
            return 0;
        }
        if (!(object->unk1838 <= 0.0f) || object->dead != 0) {
            return 0;
        }
        if (FUN_0085c4f0(object, item_type, allow_airborne, fire_mode) == 0) {
            return 0;
        }
        if ((CONFIG(u32, 0x210) & 0x4000) != 0) {
            return 0;
        }
        if (g_unk00ecb494 != -1 && Cheat_IsOn(&g_unk00dfb180[g_unk00ecb494]) != 0 && (object->flags48 & 1) != 0) {
            if ((object->flags4c & 0x100) != 0) {
                GameAudio_PlaySfx(0x47, &object->centre, 0, 0);
            }
            return 0;
        }

        previous_animation = object->animation;
        object->animation = AT(i16, 0x1f74);
        if (fire_mode == 2 && FUN_007ad700(object->model, g_unk00ec7b38)) {
            object->animation = g_unk00ec7b38;
        }
        if (FUN_00786bb0(object_) != 0) {
            f32 range;
            f32 range_squared;
            GameObject_s *enemy;
            position = object->centre;
            g_unk00ecb160->aim(object_, &direction, type);
            forward = direction;
            range = type->time * type->speed;
            range_squared = range * range;
            enemy = FUN_00789ea0(object_, &position, &direction, range, range_squared, 0, 1, 0, bolt, 0.0f, 0, 0, 8192.0f);
            if (enemy == NULL && (object->flags4c & 0x100) != 0 && *(f32 *)((u8 *)object->pad + 0x28) == 0.0f && object->on_ground != 0 &&
                (object->context == -1 || object->context != g_unk0096049c)) {
                if (AT(i16, 0x1f7a) != -1 && FUN_007ad700(object->model, AT(i16, 0x1f7a)) &&
                    AnimPlaying((ANIMPACKET_s *)object->anim_packet, AT(i16, 0x1f7a), 1, 1) == NULL) {
                    direction.x = forward.z;
                    direction.z = -forward.x;
                    enemy = FUN_00789ea0(object_, &position, &direction, range, range_squared, 0, 1, 1, bolt, 0.0f, 0, 0, 10922.0f);
                    if (enemy != NULL) {
                        object->animation = AT(i16, 0x1f7a);
                    }
                }
                if (AT(i16, 0x1f78) != -1 && enemy == NULL && FUN_007ad700(object->model, AT(i16, 0x1f78)) &&
                    AnimPlaying((ANIMPACKET_s *)object->anim_packet, AT(i16, 0x1f78), 1, 1) == NULL) {
                    direction.x = -forward.z;
                    direction.z = forward.x;
                    enemy = FUN_00789ea0(object_, &position, &direction, range, range_squared, 0, 1, 1, bolt, 0.0f, 0, 0, 10922.0f);
                    if (enemy != NULL) {
                        object->animation = AT(i16, 0x1f78);
                    }
                }
                if (AT(i16, 0x1f76) != -1 && enemy == NULL && FUN_007ad700(object->model, AT(i16, 0x1f76)) &&
                    AnimPlaying((ANIMPACKET_s *)object->anim_packet, AT(i16, 0x1f76), 1, 1) == NULL) {
                    direction.x = -forward.x;
                    direction.z = -forward.z;
                    enemy = FUN_00789ea0(object_, &position, &direction, range, range_squared, 0, 1, 1, bolt, 0.0f, 0, 0, 10922.0f);
                    if (enemy != NULL) {
                        object->animation = AT(i16, 0x1f76);
                    }
                }
            }
            if (enemy != NULL) {
                FUN_0085d730(object_, enemy);
            } else if (FUN_004f9080(((ShootWorldIndy *)world)->gizmos, WORLD, object_, &position, &forward, range, range_squared, 1, 0,
                                    bolt) == 0) {
                Part8380 *part = FUN_008fafb0(object_, &position, &forward, range, range_squared, 1, bolt);
                if (part != NULL) {
                    FUN_0085c5d0(object_, (ShootPartIndy *)part);
                } else {
                    enemy = FUN_00789ea0(object_, &position, &forward, range, range_squared, 0x200, 1, 0, bolt, 0.0f, 0, 0, 10922.0f);
                    if (enemy != NULL) {
                        FUN_0085d730(object_, enemy);
                    }
                }
            }
        }
        object->unk1838 = *(u8 *)&Arcade != 0 ? 0.25f : FUN_007aef20(AT(i16, 0x1ec8), object->animation, 0.0f, 0.0f, 0);
        if ((type->flags & 0x80000000) != 0) {
            object->unk1838 = g_unk00ecade4;
        }
        AT(u8, 0x1a4f) = 0;
        if (object->unk1838 == 0.0f ||
            ((g_unk00e098fc[object->animation].flags & 0xe000) == 0 && (object->character_data->config->flags214 & 0x8000) == 0 &&
             ((AT(i16, 0x1fc2) != -1 && AT(i16, 0x1fc2) == g_unk00ec7db8 && FUN_007ad700(object->model, g_unk00ec7db8)) ||
              ((FUN_0079a2b0(object_) & 0x10000000000ULL) != 0 && (g_unk00e098fc[AT(i16, 0x1fc2)].flags & 4) != 0) ||
              ((APIActionInfo[AT(i16, 0x1fc2)].flags & 0x400) != 0 && FUN_007ad700(object->model, AT(i16, 0x1fc2)))))) {
            if (g_unk00ed1624(object_) == 0) {
                if ((CONFIG(u8, 0x216) & 1) == 0 || object->unk1838 == 0.0f) {
                    if (g_unk00962144 != 0 &&
                        ((item != NULL && (item->item->type->flags & ITEM_LEFT_HAND) != 0) || (object->flags4c & 0x100) == 0)) {
                        FUN_0085d680(object_, bolt, 3, (BoltTypeIndy *)item_type);
                    }
                    AT(f32, 0x1fd8) = AT(f32, 0x1fd8) * 0.5;
                    AT(f32, 0x1fe0) = 0.5 * AT(f32, 0x1fe0);
                    AT(f32, 0x1840) = FRAMETIME;
                }
                goto cooldown;
            }
        }
        if ((g_unk00e098fc[object->animation].flags & 0xf000) != 0 && AnimListFrame(object->model, object->animation, 0) > 1.0f) {
            time = (f64)object->unk1838 - FUN_007ad070(object->model, object->animation);
            if (time > 0.0f) {
                if (g_unk00ec6e58 != -1 && object->context == g_unk00ec6e58) {
                    GameCam_Blend(NULL, 0.5f, 0.0f, 1);
                }
                i16 animation = object->animation;
                FUN_007afbd0(&object->cursor, g_unk00ec6f78);
                object->animation = animation;
                object->lock_timer = object->timer = time;
                goto cooldown;
            }
            object->unk1838 = 0.0f;
            goto finish;
        }
        time = (f64)object->unk1838 - FUN_007ad070(object->model, object->animation);
        if (time > 0.0f) {
            if (g_unk00ec6e58 != -1 && object->context == g_unk00ec6e58) {
                GameCam_Blend(NULL, 0.5f, 0.0f, 1);
            }
            i16 animation = object->animation;
            FUN_007afbd0(&object->cursor, g_unk00ec6f78);
            object->animation = animation;
            object->lock_timer = object->timer = time;
            if ((CONFIG(u8, 0x218) & 0x40) == 0) {
                FUN_007a9e50(object->anim_packet, -1);
            }
            AT(u8, 0x1fbc) |= 0x10;
            SetWeaponOut(object_);
        }
        if ((CONFIG(u8, 0x216) & 1) == 0) {
            FUN_0085d680(object_, bolt, time > 0.0f && AnimListFrame(object->model, object->animation, 1) > 1.0f ? 1 : 3,
                         (BoltTypeIndy *)item_type);
            AT(f32, 0x1840) = FRAMETIME;
        }
    cooldown:
        if (object->unk1838 <= 0.0f) {
            object->unk1838 = qrand() * (f64)(1.0f / 65535.0f) * 0.2f + 0.2f;
        }
    finish:
        if (object->context != g_unk00ec6f78) {
            object->animation = previous_animation;
            return 1;
        }
        object->aim_flags &= ~0x40;
        if ((CONFIG(u32, 0x204) & 0x800) != 0) {
            AT(u16, 0x1fd4) = AT(u16, 0x64);
            if ((object->flags48 & 0x40000) == 0) {
                AT(u16, 0x90) = AT(u16, 0x64);
            }
        }
        return 1;
    }

    if (g_unk00962144 != 0 && FUN_00786bb0(object_) != 0 && (FUN_0079a270(object_) & 0x400000000ULL) != 0) {
        ItemLinkIndy *thrown = FUN_0079a320(object_, 0x400000000ULL);
        if (thrown == NULL) {
            return 0;
        }
        ItemTypeIndy *thrown_type = thrown->item->type;
        if (thrown_type == NULL) {
            return 0;
        }
        type = FUN_00860550(thrown_type->bolt_type, WORLD);
        position = object->centre;
        g_unk00ecb160->aim(object_, &direction, type);
        return 0;
    }
    if (g_unk00962144 != 0 || weapon_mode == 0 || ((*((u8 *)object->pad + 0x5a) & 4) == 0 && special_pressed == 0) ||
        (object->flags1a3c & 0x200000) == 0 || object->weapon_phase != 0) {
        return 0;
    }
    if (object->context != 1 && (object->context == g_unk00ec6e70 || object->context == g_unk00ec6e74 || object->context == g_unk00ec6ef8 ||
                                 object->context == g_unk00ec6f10 || object->context == g_unk00ec6e80 || object->context == g_unk00ec6e84 ||
                                 object->context == g_unk00ec6e88 || object->context == g_unk00ec6f88 || object->context == g_unk00ec6f90 ||
                                 object->context == g_unk00ec6f98)) {
        return 0;
    }
    g_unk00ecaddc = -1;
    if (weapon_mode == 2) {
    set_weapon_in:
        SetWeaponIn(object_);
        return 0;
    }
    if (object->on_ground != 0 && *(f32 *)((u8 *)object->pad + 0x28) == 0.0f && FUN_007ad700(object->model, AT(i16, 0x1f70)) &&
        (object->context == -1 || (CInfo[object->context].flags & 4) != 0)) {
        SlowWeaponIn(object_);
        return 0;
    }
    FUN_008c9910(object_, 1);
    return 0;
}
