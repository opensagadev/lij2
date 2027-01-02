// from saga-pc legogame/hub.cpp

#include "../nu2api/nucore/common.h"
#include <new>

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

struct gameobject_s;
void GameAudio_PlaySfx(i32, NUVEC *, i32, i32);

typedef struct ARCADE_MODE_s {
    // size 0xc
    i16 *text;
    i32 target; // 0x4
    u32 flags;  // 0x8
} ARCADE_MODE;

typedef struct ARCADE_MENU_ENTRY_s {
    // size 0x8
    i16 *text;
    u8 pad04[0x4];
} ARCADE_MENU_ENTRY;

typedef struct ARCADE_ITEM_s {
    // size 0x28

    union { // size 0x28

        struct {                                  // size 0x28
            i16 *level_text;                      // 0x00
            i8 level;                             // 0x04
            u8 level_count;                       // 0x05
            u16 unknown_06;                       // 0x06
            i16 *mode_text;                       // 0x08
            i8 mode;                              // 0x0c
            u8 mode_count;                        // 0x0d
            u16 unknown_0e;                       // 0x0e
            i16 *play_text;                       // 0x10
            i8 play;                              // 0x14
            u8 play_count;                        // 0x15
            u16 unknown_16;                       // 0x16
            ARCADE_MENU_ENTRY reset_points_entry; // 0x18
            ARCADE_MENU_ENTRY launch_entry;       // 0x20
        };

        ARCADE_MENU_ENTRY entries[5];
    }; // 0x00
} ARCADE_ITEM;

extern "C" ARCADE_MODE Arcade_Mode[7];
extern "C" ARCADE_ITEM ArcadeItem;
extern "C" void saga_fn_PlaySfx(char *, NUVEC *);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERPACKET {
    u8 pad00[0xf8];

    union { // size 0x4
        u32 context_variant_flags;

        struct {                     // size 0x4
            u8 context_flags;        // 0x0f8
            i8 context_variant_bits; // 0x0f9
            u8 jump_flags;           // 0x0fa
            u8 unknown_7bf[0x1];     // 0x0fb
        };

        struct {                          // size 0x4
            u32 : 8;                      // 0x0f8:0
            u32 r2q5_zapped : 1;          // 0x0f8:8 (zapped by R2-Q5 rather than another droid)
            u32 : 1;                      // 0x0f8:9
            u32 teleport_reverse : 1;     // 0x0f8:10 (APIOBJECT_TELEPORT_REVERSE)
            u32 : 6;                      // 0x0f8:11
            u32 context_invulnerable : 1; // 0x0f8:17 (APIOBJECT_CONTEXT_INVULNERABLE)
            u32 : 14;                     // 0x0f8:18
        };
    }; // 0x0f8

    u8 padfc[0x3c];
    struct player_coin_packet_s *coin_packet; // 0x138
    u8 pad13c[0x620];

    union { // size 0x4
        u32 flags_e20;

        struct {               // size 0x4
            u8 ai_state_flags; // 0x75c
            u8 unknown_e21;    // 0x75d
            /* bit 0 the weapon is out (weapon_animation) */
            u8 weapon_flags; // 0x75e
            /* bit 0 is APIOBJECT_FORCE_BLOCKED, read as a byte */
            u8 force_flags; // 0x75f
        };

        struct {                      // size 0x4
            u32 : 5;                  // 0x75c:0
            u32 update_skipped : 1;   // 0x75c:5 (APIOBJECT_UPDATE_SKIPPED)
            u32 : 10;                 // 0x75c:6
            u32 weapon_animation : 1; // 0x75c:16
            u32 : 3;                  // 0x75c:17
            /* set when a jump starts, cleared once the jump button is released (BackFlipCode) */
            u32 jump_press_held : 1;        // 0x75c:20
            u32 : 6;                        // 0x75c:21
            u32 origin_joint_was_ready : 1; // 0x75c:27
        };
    }; // 0x75c

    union { // size 0x4
        u32 flags_e24;

        struct {                                                                            // size 0x4
            u32 : 3;                                                                        // 0x760:0
            u32 origin_hold : 1; /* tightrope: hold position taken from the model origin */ // 0x760:3
            u32 : 12;                                                                       // 0x760:4
            u32 hit_side : 3; /* 3 = hit from behind, 4 = from the front */                 // 0x760:16
            u32 : 13;                                                                       // 0x760:19
        };

        struct {                      // size 0x4
            u32 : 3;                  // 0x760:0
            u32 locators_updated : 1; // 0x760:3 (DrawGameObjects: the drawn model's locators are current)
        };
    }; // 0x760

    u8 pad764[0x24];
} PLAYERPACKET;

typedef struct gameobject_s {
    u8 pad00[0x5c];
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

    u8 pad200[0x80];

    union { // size 0x1
        u8 player_slot;
        i8 player_index; /* -1 when no player controls the object */
    }; // 0x0280

    u8 pad281[0x443];
    PLAYERPACKET player; // 0x6c4
    u8 pade4c[0xa0];

    union { // size 0x4
        u32 portal_flags;

        struct {                           // size 0x4
            u32 : 6;                       // 0x0eec:0
            u32 can_hit_force_objects : 1; // 0x0eec:6 (APIOBJECT_CAN_HIT_FORCE_OBJECTS)
            u32 : 13;                      // 0x0eec:7
            u32 respawnable : 1;           // 0x0eec:20
            u32 respawn_at_origin : 1;     // 0x0eec:21
            u32 portal : 1;                // 0x0eec:22
            u32 portal_update_room : 1;    // 0x0eec:23
            u32 targets_players_only : 1;  // 0x0eec:24
        };

        struct {              // size 0x4
            u8 combat_flags;  // 0x0eec
            u8 combat_flags2; // 0x0eed
            u8 combat_flags3; // 0x0eee
            u8 combat_flags4; // 0x0eef
        };
    }; // 0x0eec

    union { // size 0x4
        u32 flags_ef0;

        struct {              // size 0x4
            u8 bolt_flags;    // 0x0ef0
            u8 unknown_ef1;   // 0x0ef1
            u8 turning_flags; // 0x0ef2
            u8 flags_ef3;     // 0x0ef3
        };

        struct {                               // size 0x4
            u32 : 9;                           // 0x0ef0:0
            u32 alternate_variant : 1;         // 0x0ef0:9 (a coin toss at spawn: bob, geonosian look)
            u32 : 1;                           // 0x0ef0:10
            u32 doomed_escape_take_damage : 1; // 0x0ef0:11
            u32 still_take_hit : 1;            // 0x0ef0:12
            u32 : 8;                           // 0x0ef0:13
            u32 character_toggled : 1;         // 0x0ef0:21
            u32 invulnerable : 1;              // 0x0ef0:22
            u32 : 5;                           // 0x0ef0:23
            u32 cannot_be_forced_back : 1;     // 0x0ef0:28 (APIOBJECT_CANNOT_BE_FORCED_BACK)
        };
    }; // 0x0ef0

    union { // size 0x4
        u32 flags_ef4;
        u8 ai_update_flags;

        struct {                                // size 0x4
            u32 : 8;                            // 0x0ef4:0
            u32 previous_model_draw_result : 1; // 0x0ef4:8
            u32 : 7;                            // 0x0ef4:9
            u32 ignore_wall_impacts : 1;        // 0x0ef4:16 (set by GameAIWallShuffle)
        };
    }; // 0x0ef4

    u8 padef8[0x16c];
    i16 id; // 0x1064
    u8 pad1066[0x72];
} GAMEOBJECT;

typedef struct player_coin_packet_s {
    u8 pad00[0x4];
    f32 scale; // 0x4
    u8 pad08[0x8];
} PLAYER_COIN_PACKET;

extern struct GameObject_s *Player[];
#pragma pack(push, 1)
#pragma pack(pop)
struct PLAYERPACKET;

struct player_coin_packet_s;
extern "C" void Arcade_AIKilled(i32);
extern "C" void Arcade_AwardPoint(i32 player_index, i32 reset_scores, i32 argument);
i32 Players_BothActive(void);
struct nuvec_s;

typedef struct area_globals_s {
    u8 pad00[0x2c];
    u32 arcade_ai_kills[2]; // 0x2c
} AREA_GLOBALS;

extern "C" AREA_GLOBALS AreaGlobals;
extern "C" GAMEOBJECT *player;
extern f32 Arcade_NeedTwoPlayers_Scale;
extern "C" void Arcade_AwardPoint(i32 player_index, i32 reset_score, i32 unused);

extern "C" void Arcade_AIKilled(i32 player_index) {
    GAMEOBJECT *object;
    if ((player_index != 0 && player_index != 1) || (Arcade_Mode[ArcadeItem.mode].flags & 2) == 0) {
        return;
    }
    if (Players_BothActive()) {
        ++AreaGlobals.arcade_ai_kills[player_index];
        saga_fn_PlaySfx("env_padLight_on", NULL);
        object = ((struct gameobject_s **)&Player)[player_index];
        if (object != NULL && object->player.coin_packet != NULL) {
            object->player.coin_packet->scale = 1.5f;
        }
        if (AreaGlobals.arcade_ai_kills[player_index] >= (u32)Arcade_Mode[ArcadeItem.mode].target) {
            Arcade_AwardPoint(player_index, 0, 0);
            AreaGlobals.arcade_ai_kills[0] = 0;
            AreaGlobals.arcade_ai_kills[1] = 0;
            object = ((struct gameobject_s **)&Player)[player_index == 0 ? 1 : 0];
            if (object != NULL && object->player.coin_packet != NULL) {
                object->player.coin_packet->scale = 1.5f;
            }
        }
    } else {
        GameAudio_PlaySfx(0x32, NULL, 0, 0);
        object = ((struct gameobject_s **)&Player)[player_index];
        if (object != NULL && object->player.coin_packet != NULL) {
            object->player.coin_packet->scale = 1.5f;
        }
        Arcade_NeedTwoPlayers_Scale = 1.5f;
    }
}
