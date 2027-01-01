// from lij1 legoapi/players.cpp

#include "../nu2api/nucore/common.h"
#include <new>

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

f32 NuVecDistSqr(NUVEC *v0, NUVEC *v1, NUVEC *delta);
struct gameobject_s;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct PLAYERCHARACTERCONFIG;
struct characterdata_s;
#define APIOBJECT_FLAG_PLAYER_ACTIVE 0x80 /* set when a player drops in, cleared when it drops out */
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct gameobject_s {
    u8 pad00[0x14];
    NUVEC position; // 0x14
    u8 pad20[0x2c];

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

    u8 pad50[0x1ca4];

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

    union { // size 0x4
        u32 flags_1f8;

        struct {                        // size 0x4
            u32 : 10;                   // 0x01f8:0
            u32 creature : 1;           // 0x01f8:10 (APIOBJECT_CREATURE)
            u32 : 7;                    // 0x01f8:11
            u32 network_controlled : 1; // 0x01f8:18 (moved by MovePlayer_NETWORK)
        };
    }; // 0x01f8

    u8 pad1d08[0x2c8];
    struct characterdata_s *character_data; // 0x1fd0
} GAMEOBJECT;

extern struct GameObject_s *g_unk01056a98[];

extern "C" u8 FindNearestPlayerToVec(NUVEC *position, GAMEOBJECT **nearest_player, f32 *distance_squared, u8 require_character_flags,
                                     u32 character_flags);

#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERCHARACTERCONFIG {
    u8 pad00[0x204];
    u32 flags_090; // 0x204
} PLAYERCHARACTERCONFIG;

typedef struct characterdata_s {
    u8 pad00[0x2c];
    PLAYERCHARACTERCONFIG *game_character; // 0x2c
    u8 pad30[0xd4];
} CHARACTERDATA;

u8 FindNearestPlayerToVec(NUVEC *position, GAMEOBJECT **nearest_player, f32 *distance_squared, u8 require_character_flags,
                          u32 character_flags) {
    i32 index;
    *nearest_player = NULL;
    *distance_squared = 0.0f;
    for (index = 0; index < 8; ++index) {
        GAMEOBJECT *candidate = ((struct gameobject_s **)&g_unk01056a98)[index];
        if (candidate != NULL && (candidate->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
            f32 candidate_distance = NuVecDistSqr(&candidate->position, position, NULL);
            if (candidate_distance < *distance_squared || *nearest_player == NULL) {
                if (require_character_flags == 0 ||
                    (((struct gameobject_s **)&g_unk01056a98)[index]->character_data->game_character->flags_090 & character_flags) != 0) {
                    *distance_squared = candidate_distance;
                    *nearest_player = ((struct gameobject_s **)&g_unk01056a98)[index];
                }
            }
        }
    }
    if (*nearest_player != NULL) {
        return 1;
    }
    return 0;
}
