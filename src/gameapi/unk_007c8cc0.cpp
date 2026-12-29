// from lij1 legogame/move.cpp

#include "../nu2api/nucore/common.h"
#include <new>
#include <stddef.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
#include <string.h>
#include <stdio.h>
#include <float.h>
#include <stdlib.h>
typedef struct nuvec_s NUVEC;
struct gameobject_s;
struct CHARACTER_MODEL_LAYERS;
struct bolt_s;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct PLAYERCHARACTERCONFIG;
struct characterdata_s;
#define APIOBJECT_FLAG_IN_USE 0x1 /* the object slot is live */
#define APIOBJECT_FLAG_CHARACTER 0x1000
#define APIOBJECT_BOSS 0x20000000 /* SetBoss */
#define CHARACTER_CONTEXT_TELEPORT 15
#define CHARACTER_CONTEXT_DEACTIVATED 23
#define CHARACTER_CONTEXT_EATEN 57
#define CHARACTER_CONTEXT_BEEN_TAKEN_OVER 59
#define CHARACTER_CONTEXT_GET_IN 60
#define CHARACTER_CONTEXT_ACTIVATE 65
#define CHARACTER_CONTEXT_GRAPPLE 70
#define CHARACTER_CONTEXT_ZIP_UP 71

typedef struct CHARACTER_MODEL_LAYERS {
    u8 pad00[0xc];

    union { // size 0x4
        void **action_animations;
        void **model_data_b;
    }; // 0x0c

    u8 pad10[0x5c];
} CHARACTER_MODEL_LAYERS;

#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERPACKET {
    u8 pad00[0xfd];
    i8 character_context; // 0xfd
    u8 padfe[0x90a];
} PLAYERPACKET;

typedef struct gameobject_s {
    u8 pad00[0x4c];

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

    CHARACTER_MODEL_LAYERS *character_model; // 0x50
    struct characterdata_s *character_data;  // 0x54
    u8 pad58[0x14];

    union { // size 0x1
        u8 player_slot;
        i8 player_index; /* -1 when no player controls the object */
    }; // 0x024c

    u8 ground_flags; // 0x6d
    u8 dead;         // 0x6e
    u8 pad6f[0x610];
    PLAYERPACKET player; // 0x67f
    u8 pad1087[0xa0];

    union { // size 0x4
        u32 portal_flags;

        struct {                           // size 0x4
            u32 : 6;                       // 0x1370:0
            u32 can_hit_force_objects : 1; // 0x1370:6 (APIOBJECT_CAN_HIT_FORCE_OBJECTS)
            u32 : 13;                      // 0x1370:7
            u32 respawnable : 1;           // 0x1370:20
            u32 respawn_at_origin : 1;     // 0x1370:21
            u32 portal : 1;                // 0x1370:22
            u32 portal_update_room : 1;    // 0x1370:23
            u32 targets_players_only : 1;  // 0x1370:24
        };

        struct {              // size 0x4
            u8 combat_flags;  // 0x1370
            u8 combat_flags2; // 0x1371
            u8 combat_flags3; // 0x1372
            u8 combat_flags4; // 0x1373
        };
    }; // 0x1370

    u8 pad112b[0x23d];
} GAMEOBJECT;

extern "C" i32 CannotKill(GAMEOBJECT *);

typedef struct CHARACTER_CONTEXT_INFO_s {
    u8 pad00[0x8];

    union { // size 0x8
        u64 flags;

        struct {                          // size 0x8
            u64 : 15;                     // 0x8:0
            u64 cannot_be_targeted : 1;   // 0x8:15
            u64 : 10;                     // 0x8:16
            u64 always_invulnerable : 1;  // 0x8:26
            u64 variant_invulnerable : 1; // 0x8:27
            u64 : 36;                     // 0x8:28
        };
    }; // 0x8
} CHARACTER_CONTEXT_INFO;

extern struct CHARCONTEXTINFO_s *CInfo;
#pragma pack(push, 1)
#pragma pack(pop)
struct PLAYERPACKET;
#define CHARACTER_RUNTIME_GHOST 0x8000 /* ghost */
#define CHARACTER_OPTION_IMMUNE_TO_FORCEPUSH 0x800

typedef struct PLAYERCHARACTERCONFIG {
    u8 pad00[0x204];
    u32 flags_090; // 0x204
    u8 pad208[0x8];

    union { // size 0x4
        u32 flags_094;

        struct {                                    // size 0x4
            u32 minikit_with_scene : 1;             // 0x0f8:0
            u32 dont_turn : 1;                      // 0x0f8:1
            u32 no_jump : 1;                        // 0x0f8:2
            u32 no_shoot : 1;                       // 0x0f8:3
            u32 fixed_layers : 1;                   // 0x0f8:4
            u32 lift_hover : 1;                     // 0x0f8:5
            u32 glide_anytime : 1;                  // 0x0f8:6
            u32 can_communicate : 1;                // 0x0f8:7
            u32 immune_to_magnets : 1;              // 0x0f8:8
            u32 immune_to_forcepush : 1;            // 0x0f8:9
            u32 minikit_noscenewhenplayable : 1;    // 0x0f8:10
            u32 cannot_kill : 1;                    // 0x0f8:11
            u32 wait_for_weapon_in_out : 1;         // 0x0f8:12
            u32 double_jump_hover : 1;              // 0x0f8:13
            u32 no_category : 1;                    // 0x0f8:14
            u32 no_force : 1;                       // 0x0f8:15
            u32 white_lightning : 1;                // 0x0f8:16
            u32 buck_rider : 1;                     // 0x0f8:17
            u32 die_usecurrentlayers : 1;           // 0x0f8:18
            u32 combat_roll_can_get_up : 1;         // 0x0f8:19
            u32 combat_roll_can_direct_land : 1;    // 0x0f8:20
            u32 no_weapon_draw : 1;                 // 0x0f8:21
            u32 no_jump_fire : 1;                   // 0x0f8:22
            u32 hover_over_mud : 1;                 // 0x0f8:23
            u32 toggle_if_not_in_collection : 1;    // 0x0f8:24
            u32 toggle_if_in_minikit_bonus : 1;     // 0x0f8:25
            u32 deflect_bolts_in_minikit_bonus : 1; // 0x0f8:26
            u32 has_grapple : 1;                    // 0x0f8:27
            u32 hover_wings : 1;                    // 0x0f8:28
            u32 has_whip : 1;                       // 0x0f8:29
            u32 atatheadmovement : 1;               // 0x0f8:30
            u32 can_poo : 1;                        // 0x0f8:31
        };
    }; // 0x0f8

    u8 pad214[0xd0];
} PLAYERCHARACTERCONFIG;

#define CHARACTER_MODEL_DROID 0x10 /* droid */

typedef struct characterdata_s {
    u8 pad00[0x10];
    u32 model_flags; // 0x10
    u8 pad14[0x18];
    PLAYERCHARACTERCONFIG *game_character; // 0x2c
    u8 pad30[0xd0];
    u8 flags; // 0x100
    u8 pad101[0xb];
} CHARACTERDATA;

typedef i32 (*GIZMO_BOLT_HIT_PLAT_FN)(void *world, void *data, struct bolt_s *bolt, u8 *hit_flags);

typedef i32 (*GIZMO_BOLT_HIT_FN)(void *world, void *data, struct gameobject_s *owner, NUVEC *points, i32 mode, f32 radius, NUVEC *minimum,
                                 NUVEC *maximum, struct bolt_s *bolt, i32 hit_type, u8 *hit_flags);

typedef struct bolt_s {
    u8 pad00[0x4];
    struct gameobject_s *owner; // 0x4
    u8 pad08[0xe8];

    union { // size 0x4
        u32 flags;

        struct {                    // size 0x4
            u32 : 9;                // 0x0f0:0
            u32 single_point : 1;   // 0x0f0:9 the collision points are the position alone, not a line along the bolt
            u32 : 2;                // 0x0f0:10
            u32 faces_velocity : 1; // 0x0f0:12 turned along the velocity whenever it changes
        };
    }; // 0x0f0

    u8 padf4[0x4c];
} BOLT;

extern "C" GAMEOBJECT *player;

i32 DeactivatedMindTrickFilter(GAMEOBJECT *target, GAMEOBJECT *owner) {
    i8 context;
    PLAYERCHARACTERCONFIG *data;
    if ((target->flags_1fc_word & APIOBJECT_FLAG_IN_USE) == 0 || (target->flags_1fc_word & APIOBJECT_FLAG_CHARACTER) == 0 ||
        target->dead != 0 || target->ground_flags == 0 || (owner != NULL && target == owner) || target->player_index != -1 ||
        (target->portal_flags & APIOBJECT_BOSS) != 0 || CannotKill(target) || target->character_model->model_data_b[0x41] == NULL) {
        return 0;
    }
    context = target->player.character_context;
    if (context == CHARACTER_CONTEXT_EATEN || context == CHARACTER_CONTEXT_GET_IN || context == CHARACTER_CONTEXT_BEEN_TAKEN_OVER ||
        context == CHARACTER_CONTEXT_DEACTIVATED || context == CHARACTER_CONTEXT_ACTIVATE || context == CHARACTER_CONTEXT_TELEPORT ||
        context == CHARACTER_CONTEXT_ZIP_UP || context == CHARACTER_CONTEXT_GRAPPLE ||
        (target->character_data->model_flags & CHARACTER_MODEL_DROID) != 0) {
        return 0;
    }
    data = target->character_data->game_character;
    if ((data->flags_090 & CHARACTER_RUNTIME_GHOST) != 0 || ((*(CHARACTER_CONTEXT_INFO **)&CInfo)[context].flags & 0x8000) != 0) {
        return 0;
    }
    return (data->flags_094 & CHARACTER_OPTION_IMMUNE_TO_FORCEPUSH) == 0;
}
