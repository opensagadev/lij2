// from lij1 legoapi/gameobjects.cpp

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
struct CHARACTER_MODEL_LAYERS;
struct PLAYERCHARACTERCONFIG;
struct gameobject_s;
struct characterdata_s;
#define APIOBJECT_FLAG_IN_USE 0x1         /* the object slot is live */
#define APIOBJECT_FLAG_PLAYER_ACTIVE 0x80 /* set when a player drops in, cleared when it drops out */

typedef struct PLAYERPACKET {
    u8 pad00[0xfd];
    i8 character_context; // 0xfd
    u8 padfe[0x6];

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

    u8 pad108[0x770];

    union { // size 0x4
        struct gameobject_s *takeover_source;
        struct gameobject_s *rider;
    }; // 0x878

    u8 pad87c[0x54];
    /* the shield paraphernalia (1: fully up) */
    f32 shield_scale;
    u8 pad8d4[0xec];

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

    u8 pad9c8[0x40];
} PLAYERPACKET;

typedef struct gameobject_s {
    u8 pad00[0x48 - 0x0];

    union { // size 0x4
        u32 flags_1f8;

        struct {                        // size 0x4
            u32 : 10;                   // 0x01f8:0
            u32 creature : 1;           // 0x01f8:10 (APIOBJECT_CREATURE)
            u32 : 7;                    // 0x01f8:11
            u32 network_controlled : 1; // 0x01f8:18 (moved by MovePlayer_NETWORK)
        };
    };

    // 0x01f8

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
    };

    // 0x01fc

    CHARACTER_MODEL_LAYERS *character_model;
    u8 pad54[0x6e - 0x54];
    u8 dead;
    u8 pad6f[0xac - 0x6f];
    f32 collision_radius;
    // 0xac
    /* collision_radius scaled by collision_y_scale */
    f32 collision_half_height;
    u8 padb4[0x1dc - 0xb4];
    f32 bounds_radius;
    // 0x1dc
    f32 bounds_half_height;
    u8 pad1e4[0x258 - 0x1e4];
    u8 origin_joint_ready;
    u8 pad259[0xef0 - 0x259];
    PLAYERPACKET player;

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
    };

    // 0x1370

    union { // size 0x4
        u32 flags_ef0;

        struct {              // size 0x4
            u8 bolt_flags;    // 0x1374
            u8 unknown_ef1;   // 0x1375
            u8 turning_flags; // 0x1376
            u8 flags_ef3;     // 0x1377
        };

        struct {                               // size 0x4
            u32 : 9;                           // 0x1374:0
            u32 alternate_variant : 1;         // 0x1374:9 (a coin toss at spawn: bob, geonosian look)
            u32 : 1;                           // 0x1374:10
            u32 doomed_escape_take_damage : 1; // 0x1374:11
            u32 still_take_hit : 1;            // 0x1374:12
            u32 : 8;                           // 0x1374:13
            u32 character_toggled : 1;         // 0x1374:21
            u32 invulnerable : 1;              // 0x1374:22
            u32 : 5;                           // 0x1374:23
            u32 cannot_be_forced_back : 1;     // 0x1374:28 (APIOBJECT_CANNOT_BE_FORCED_BACK)
        };
    };

    // 0x1374

    union { // size 0x4
        u32 flags_ef4;
        u8 ai_update_flags;

        struct {                                // size 0x4
            u32 : 8;                            // 0x1378:0
            u32 previous_model_draw_result : 1; // 0x1378:8
            u32 : 7;                            // 0x1378:9
            u32 ignore_wall_impacts : 1;        // 0x1378:16 (set by GameAIWallShuffle)
        };
    };

    f32 collision_scale;
    i16 level_object_index;
    u8 use_model_origin;
    u8 pad190b[0x1e28 - 0x190b];
    f32 character_bottom;
    // 0x1e28
    f32 character_top;
    u8 pad1e30[0x1e34 - 0x1e30];
    f32 collision_radius_unscaled;
    u8 pad1e38[0x1e44 - 0x1e38];
    f32 collision_y_scale;
    u8 pad1e48[0x1ec8 - 0x1e48];
    i16 id;
    u8 pad1eca[0x1fd0 - 0x1eca];
    struct characterdata_s *character_data;
    u8 pad1fd4[0x22d0 - 0x1fd4];
} GAMEOBJECT;

extern i32 HIGHGAMEOBJECT;
extern struct GameObject_s Obj[];
struct PLAYERPACKET;

typedef struct characterdata_s {
    u8 pad00[0x24];
    PLAYERCHARACTERCONFIG *game_character; // 0x24
    u8 pad28[0x8];
    f32 collision_radius; // 0x30
    u8 pad34[0x4];
    f32 bottom; // 0x38
    f32 top;    // 0x3c
    u8 pad40[0xbc];
    u8 flags; // 0xfc
    u8 padfd[0xb];
} CHARACTERDATA;

int FUN_00786bb0(struct GameObject_s *);
typedef i32 (*FUN_00786bb0_fn)(GAMEOBJECT *object);

extern "C" void GetTopBot(GAMEOBJECT *);
extern "C" GAMEOBJECT *player;

void RecomputeHighGameObject(void) {
    i32 index;
    HIGHGAMEOBJECT = 0;
    for (index = 0; index < 64; ++index) {
        if (((*(GAMEOBJECT **)&Obj)[index].flags_1fc_word & APIOBJECT_FLAG_IN_USE) != 0) {
            HIGHGAMEOBJECT = index + 1;
        }
    }
}

extern i32 HIGHGAMEOBJECT;

// from lb1 batman/unk_005be5b0.cpp
struct Unk_GameObject50;
struct Unk_GameObject54_24;

struct Unk_GameObject54 {
    u8 pad00[0x2c];
    Unk_GameObject54_24 *p24; // 0x2c
    f32 radius2c;             // 0x30
    f32 collision_radius;     // 0x34
    f32 bottom34;             // 0x38
    f32 top38;                // 0x3c
};

struct GameObject_s {
    u8 pad00[0x10];
    f32 collision_radius; // 0x10
    u8 pad14[0x58];
    char b24c; // 0x6c
    u8 pad6d[0x1783];
    f32 f11cc; // 0x17f0
    u8 pad17f4[0x63c];
    f32 f152c; // 0x1e30
    f32 f1530; // 0x1e34
    u8 pad1e38[0xc];
    f32 collision_y_scale; // 0x1e44
    u8 pad1e48[0x99];
    u8 b15c1; // 0x1ee1
    u8 pad1ee2[0xea];
    Unk_GameObject50 *p50; // 0x1fcc
    Unk_GameObject54 *p54; // 0x1fd0
    u8 pad1fd4[0x40];
    f32 scaled_radius;    // 0x2014
    f32 scale;            // 0x2018
    f32 collision_height; // 0x201c
    f32 scaled_height;    // 0x2020
    u8 pad2024[0x108];
    f32 radius; // 0x212c
    f32 height; // 0x2130
    u8 pad2134[0x58];
    u8 b258; // 0x218c
    u8 pad218d[0x3];
};

typedef struct AREADATA_s {
    u8 pad00[0xc4];
    f32 object_scale; // 0xc4
} AREADATA;

struct WORLDINFO_s {
    u8 pad00[0x134];
    struct AREADATA_s *area; // 0x134
    u8 pad138[0x5290];
};

extern WORLDINFO_s *WORLD;

void ScaleGameObject(GameObject_s *object) {
    if (object->b24c != -1 && WORLD->area != NULL) {
        object->scaled_radius = object->p54->radius2c * object->scale * WORLD->area->object_scale;
    } else {
        object->scaled_radius = object->p54->radius2c * object->scale;
    }
    object->collision_radius = object->f1530 * object->scale;
    object->collision_height = object->collision_radius * object->collision_y_scale;
    object->scaled_height = (object->p54->top38 - object->p54->bottom34) * object->f152c;
}

void GetTopBot(GAMEOBJECT *object) {
    CHARACTERDATA *character = object->character_data;
    object->character_bottom = character->bottom;
    object->character_top = character->top;
    if (object->collision_radius_unscaled == 0.0f) {
        object->collision_y_scale = 0.0f;
    } else {
        object->collision_y_scale =
            (f32)((f64)(object->character_top - object->character_bottom) / ((f64)object->collision_radius_unscaled * 2.0));
    }
}

i32 FUN_00786bb0(struct GameObject_s *object_) {
    GAMEOBJECT *object = (GAMEOBJECT *)object_;
    if ((*(u32 *)((u8 *)object + 0x4c) & 0x100) != 0) {
        return 1;
    }
    if (object->player.takeover_source != NULL && (*(u32 *)((u8 *)object->player.takeover_source + 0x4c) & 0x100) != 0) {
        return 1;
    }
    return 0;
}
