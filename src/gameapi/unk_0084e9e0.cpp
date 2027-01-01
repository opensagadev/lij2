// from lij1 legoapi/hits.cpp

#include "../nu2api/nucore/common.h"
struct gameobject_s;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct PLAYERCHARACTERCONFIG;
struct characterdata_s;
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERPACKET {
    u8 pad00[0xfd];
    i8 character_context; // 0xfd
    u8 padfe[0x906];
} PLAYERPACKET;

typedef struct gameobject_s {
    u8 pad00[0x6c];

    union { // size 0x1
        u8 player_slot;
        i8 player_index; /* -1 when no player controls the object */
    }; // 0x024c

    u8 pad6d;
    u8 dead; // 0x6e
    u8 pad6f[0x1c85];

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

    u8 pad1cf8[0x1ef];
    i8 current_hp; // 0x1ee7
    u8 pad1ee8[0xe8];
    struct characterdata_s *character_data; // 0x1fd0
    u8 pad1fd4[0x828];
    PLAYERPACKET player; // 0x27fc
} GAMEOBJECT;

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
#define CHARACTER_OPTION_CANNOT_KILL 0x2000

typedef struct PLAYERCHARACTERCONFIG {
    u8 pad00[0xf8];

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

    u8 padfc[0xd0];
} PLAYERCHARACTERCONFIG;

typedef struct characterdata_s {
    u8 pad00[0x2c];
    PLAYERCHARACTERCONFIG *game_character; // 0x2c
    u8 pad30[0xd0];
    u8 flags; // 0x100
    u8 pad101[0x3];
} CHARACTERDATA;

extern "C" i32 CannotKill(GAMEOBJECT *object) {
    if (((*(CHARACTER_CONTEXT_INFO **)&CInfo)[object->player.character_context].flags & 0x02000000) != 0) {
        return 1;
    }
    return (object->character_data->game_character->flags_094 & CHARACTER_OPTION_CANNOT_KILL) != 0 && object->player_index == -1;
}
