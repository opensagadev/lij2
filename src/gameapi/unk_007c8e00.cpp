// from lij1 legogame/move_004c54c0.cpp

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
struct gameobject_s;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct PLAYERCHARACTERCONFIG;
struct characterdata_s;
#define APIOBJECT_FLAG_IN_USE 0x1 /* the object slot is live */
#define APIOBJECT_FLAG_CHARACTER 0x1000
#define APIOBJECT_BOSS 0x20000000 /* SetBoss */
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERPACKET {
    u8 pad00[0xcc];
    struct gameobject_s *force_target; // 0xcc
    u8 padd0[0x2d];
    i8 character_context; // 0xfd
    u8 padfe[0x2];
    u8 action_movement_state; // 0x100
    u8 pad101[0x8bf];

    union { // size 0x4
        u32 flags_e20;

        struct {               // size 0x4
            u8 ai_state_flags; // 0x9c0
            u8 unknown_e21;    // 0x9c1
            /* bit 0 the weapon is out (weapon_animation) */
            u8 weapon_flags; // 0x9c2
            /* bit 0 is APIOBJECT_FORCE_BLOCKED, read as a byte */
            u8 force_flags; // 0x9c3
        };

        struct {                      // size 0x4
            u32 : 5;                  // 0x9c0:0
            u32 update_skipped : 1;   // 0x9c0:5 (APIOBJECT_UPDATE_SKIPPED)
            u32 : 10;                 // 0x9c0:6
            u32 weapon_animation : 1; // 0x9c0:16
            u32 : 3;                  // 0x9c0:17
            /* set when a jump starts, cleared once the jump button is released (BackFlipCode) */
            u32 jump_press_held : 1;        // 0x9c0:20
            u32 : 6;                        // 0x9c0:21
            u32 origin_joint_was_ready : 1; // 0x9c0:27
        };
    }; // 0x9c0

    u8 pad9c4[0x44];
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

    u8 pad50[0x4];
    struct characterdata_s *character_data; // 0x54
    u8 pad58[0x14];

    union { // size 0x1
        u8 player_slot;
        i8 player_index; /* -1 when no player controls the object */
    }; // 0x024c

    u8 pad6d;
    u8 dead; // 0x6e
    u8 pad6f[0x6e8];
    PLAYERPACKET player; // 0x757
    u8 pad115f[0xa0];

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

    u8 pad1203[0x198];
    i16 id; // 0x139b
    u8 pad139d[0xa3];
} GAMEOBJECT;

extern "C" i32 CannotKill(GAMEOBJECT *);
#pragma pack(push, 1)
#pragma pack(pop)
struct PLAYERPACKET;
#define CHARACTER_RUNTIME_CAN_TAKE_OVER 0x40 /* can_take_over */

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

#define CHARACTER_MODEL_DROID 0x10        /* droid */
#define CHARACTER_MODEL_VEHICLE 0x2000    /* vehicle */
#define CHARACTER_MODEL_MINIKIT 0x4000000 /* minikit, minikit_with_scene */

typedef struct characterdata_s {
    u8 pad00[0x1fd0];
    u32 model_flags; // 0x1fd0
    u8 pad1fd4[0x1c];
    PLAYERCHARACTERCONFIG *game_character; // 0x1ff0
    u8 pad1ff4[0xdc];
} CHARACTERDATA;

extern "C" GAMEOBJECT *player;

i32 FUN_007c8e00(struct GameObject_s *candidate_, struct GameObject_s *object_, struct GameObject_s *source_) {
    GAMEOBJECT *candidate = (GAMEOBJECT *)candidate_;
    GAMEOBJECT *object = (GAMEOBJECT *)object_;
    GAMEOBJECT *source = (GAMEOBJECT *)source_;
    PLAYERCHARACTERCONFIG *character;
    if ((candidate->flags_1fc_word & APIOBJECT_FLAG_IN_USE) == 0 || (candidate->flags_1fc_word & APIOBJECT_FLAG_CHARACTER) == 0 ||
        candidate->dead != 0 || candidate == object || candidate == source || candidate->player_index != -1 ||
        (candidate->portal_flags & APIOBJECT_BOSS) != 0 || CannotKill(candidate) != 0 ||
        (candidate->character_data->model_flags & (CHARACTER_MODEL_DROID | CHARACTER_MODEL_VEHICLE | CHARACTER_MODEL_MINIKIT)) != 0x10) {
        return 0;
    }
    character = candidate->character_data->game_character;
    if ((character->flags_090 & CHARACTER_RUNTIME_CAN_TAKE_OVER) != 0) {
        return 0;
    }
    return ((character->flags_094 >> 11) & 1) == 0;
}
