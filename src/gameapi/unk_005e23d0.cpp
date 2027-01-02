// from lb1 gameapi/unk_005e23d0.cpp

#include "../nu2api/nucore/numem.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "splinepos_unk.h"
#include "timer_unk.h"
#include <stddef.h>
#include <stdlib.h>
struct AIPATH_s;
struct AIPATHCNX_s;

// TCS layout, from saga-pc legoapi/actions/movement/climbing.h
typedef struct climb_slot_s { // size 0x20
    NUVEC normal;             // 0x00
    f32 impact_x;             // 0x0c
    f32 impact_z;             // 0x10
    AIPATHCNX_s *connection;  // 0x14
    AIPATH_s *path;           // 0x18
    u32 flags;                // 0x1c
} CLIMB_SLOT;

// TCS layout, from saga-pc gameapi/ai/aisys/gameaiscript.h
typedef struct climb_system_s {   // size 0x8
    struct climb_slot_s *objects; // 0x0
    u16 count;                    // 0x4
    u16 capacity;                 // 0x6
} CLIMB_SYSTEM;

void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);

void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

extern u32 g_unk009623b4;
extern "C" i32 NewRayCastScaleYMask(nuvec_s *a, nuvec_s *b, f32 x, f32 y, i32 z, u32 mask);

extern "C" i32 NewRayCastGetImpactTerrainType(void);

struct Unk5e2e90Ent {
    void *spline; // 0x00
    u32 p4;
    u32 sp[3]; // 0x08 nuhspecial_s
    i16 id;    // 0x14
    i16 p16;
};

struct nuhspecial_s;
i32 NuSpecialExistsFn(nuhspecial_s *sp);

void InitSplinePosition(SPLINEPOS_s *pos, struct nugspline_s *spline, f32 d, i32 a);

void MoveSplinePosition(SPLINEPOS_s *pos, f32 d);

f32 NuVecMag(nuvec_s *v);

extern i32 g_unk00ad1fdc;

struct Unk5e3410Ent {
    char pad0[0x4c];
    nuvec_s *pts; // 0x4c
    i32 n;        // 0x50
};

struct Unk5e30f0World {
    u8 pad00[0x2060 - 0x0];
    Unk5e2e90Ent *ents;
    // 0x481c
    i32 count;
    u8 pad2068[0x3ea4 - 0x2068];
    Unk5e3410Ent *tbl;
    // 0x53a4
    i32 tblcount;
    u8 pad3eac[0x53ac - 0x3eac]; // 0x53a8
};

// from saga-pc legoapi/climbing.cpp
#include <new>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
#include <string.h>
struct AIPACKET;
extern NUVEC v000;
typedef void (*NuVecAdd_fn_8ccec0)(struct nuvec_s *, struct nuvec_s *, struct nuvec_s *);
typedef void (*NuVecAdd_fn)(NUVEC *dst, const NUVEC *a, const NUVEC *b);
struct gameobject_s;
struct CHARACTER_MODEL_LAYERS;

typedef struct animpacket_s {
    u8 pad00[0x30];
    u8 flags; // 0x30
    u8 pad31[0x13];
} ANIMPACKET;

float *AnimPlaying(struct ANIMPACKET_s *, int, int, int);
typedef f32 *(*AnimPlaying_fn)(ANIMPACKET *, i32, i32, i32);
extern "C" i32 LedgeTerrain_CheckAnims;
extern "C" void LedgeTerrain_MoveCode(struct gameobject_s *);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct GAMEPAD;
struct PLAYERCHARACTERCONFIG;
struct characterdata_s;
#define APIOBJECT_FLAG_PLAYER_ACTIVE 0x80
#define GROUND_NEAR 0x2
#define APIOBJECT_NO_JUMP 0x1000
#define CHARACTER_CONTEXT_NONE (-1)

typedef struct CHARACTER_MODEL_LAYERS {
    u8 pad00[0xc];

    union { // size 0x4
        void **action_animations;
        void **model_data_b;
    }; // 0x0c

    u8 pad10[0x44];
} CHARACTER_MODEL_LAYERS;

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

    f32 context_hover_target_y; // 0xb4
    f32 context_timer;          // 0xb8
    u8 padbc[0x4];
    f32 context_duration; // 0xc0
    u8 padc4[0x4];
    f32 jump_start_height; // 0xc8
    u8 padcc[0x1a];
    i16 context_animation; // 0xe6
    u8 pade8[0x7];
    u8 context_phase; // 0xef
    u8 padf0;
    i8 character_context; // 0xf1
    u8 padf2[0x6];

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

    u8 padfc[0x4e4];
    struct GAMEPAD *pad; // 0x5e0
    u8 pad5e4[0x178];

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
    u8 pad00[0x12];
    u16 movement_facing_angle; // 0x12
    NUVEC position;            // 0x14
    NUVEC velocity;            // 0x20
    u8 pad2c[0x1c];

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

    u8 pad50[0x1d];
    u8 ground_flags; // 0x6d
    u8 pad6e[0x6aa];
    NUVEC contact_position; // 0x718
    NUVEC contact_normal;   // 0x724

    union { // size 0x4
        u32 contact_material_word;
        u8 contact_material[4];
    }; // 0x06c0

    u8 pad734[0x18];
    PLAYERPACKET player; // 0x74c
    u8 paded4[0xe20];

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

    u8 pad1d00[0x1c8];
    i16 id; // 0x1ec8
    u8 pad1eca[0x16];
    u8 contact_count; // 0x1ee0
    u8 pad1ee1[0x9b];

    // size 0x10d8

    union { // size 0x4c

        struct {                         // size 0x4c
            struct gameobject_s *objptr; // 0x0000
            AIPACKET *ai;                // 0x0004
            ANIMPACKET anim_packet;      // 0x0008
        };

        struct {                             // size 0x40
            u8 unknown_0000_animation[0x39]; // 0x0000
            u8 anim_blending;                // 0x0039
            u8 unknown_003a[4];              // 0x003a
            i16 animation_index;             // 0x003e
        };
    }; // 0x0000

    u8 pad1fc8[0x4];
    CHARACTER_MODEL_LAYERS *character_model; // 0x1fcc
    struct characterdata_s *character_data;  // 0x1fd0
    u8 pad1fd4[0x1c];
    NUVEC collision_position; // 0x1ff0
    u8 pad1ffc[0xe8];
    NUVEC upper_position; // 0x20e4
    u8 pad20f0[0x3c];
    f32 bounds_radius; // 0x212c
    u8 pad2130[0x40];

    union { // size 0x4
        u8 unknown_0224[4];
        f32 roof_height;
    }; // 0x0224
} GAMEOBJECT;

void FUN_00852750(char *, int, int);
typedef void (*FUN_00852750_fn)(GAMEOBJECT *, i32);
#define TERSURFACE_DEADLY 0x1
#define TERSURFACE_HURTS 0x80
#define TERSURFACE_CONVEYOR 0x100
#define TERSURFACE_SLIDE 0x400

typedef struct terrain_surface_s {
    u8 pad00[0x4];

    union { // size 0x4
        u32 flags;

        struct {                // size 0x4
            u32 deadly : 1;     // 0x4:0 TERSURFACE_DEADLY
            u32 reflective : 1; // 0x4:1 TERSURFACE_REFLECTIVE
        };
    }; // 0x4

    u8 pad08[0x4];
} TERRAIN_SURFACE;

#pragma pack(push, 1)
#pragma pack(pop)
struct PLAYERPACKET;

typedef struct GAMEPAD {
    u8 pad00[0x8];
    u32 buttons_pressed; // 0x8
    u8 pad0c[0x1c];
    f32 input_magnitude; // 0x28
    u8 pad2c[0x2e];

    union { // size 0x2
        u16 runtime_flags;

        struct {               // size 0x2
            u16 allocated : 1; // 0x5a:0 (GamePad_Allocate)
            u16 : 2;           // 0x5a:1
            u16 waggle : 1;    // 0x5a:3 (GAMEPAD_WAGGLE)
            u16 : 12;          // 0x5a:4
        };
    }; // 0x5a

    u8 pad5c[0x4];
} GAMEPAD;

typedef struct PLAYERCHARACTERCONFIG {
    u8 pad00[0x24];
    f32 gravity; // 0x24
    u8 pad28[0xf8];
} PLAYERCHARACTERCONFIG;

struct animpacket_s;

typedef struct characterdata_s {
    u8 pad00[0x24];
    PLAYERCHARACTERCONFIG *game_character; // 0x24
    u8 pad28[0x18];
    u8 flags; // 0x40
    u8 pad41[0xb];
} CHARACTERDATA;

f32 PushingTowardsAngle(u16 push_heading, u16 target_heading);
extern "C" f32 LEDGETERRAINLOOKAHEAD;
extern i16 g_unk00ec7b50;
extern i16 g_unk00ec7b58;
extern "C" i16 LEGOACT_LEDGE_LEFT;
extern "C" i16 LEGOACT_LEDGE_RIGHT;
extern "C" i32 LEGOCONTEXT_JUMP;
extern "C" i32 LEGOCONTEXT_CLIMB;
extern "C" i32 LEGOCONTEXT_LEDGETERRAIN;
f32 FUN_007aef20(i32, i32, f32, f32, i32);
void FUN_007a9e50(void *, int);
typedef void (*FUN_007a9e50_fn)(ANIMPACKET *, i32);
extern "C" f32 AnimSpeed(CHARACTER_MODEL_LAYERS *, i32);
int FUN_007901c0(struct GameObject_s *, int);
typedef u16 (*FUN_007901c0_fn)(GAMEOBJECT *, GAMEPAD *);
extern "C" u32 GAMEPAD_JUMP;
extern f32 FRAMETIME;
float GameShadow(struct GameObject_s *, struct nuvec_s *, float, int);
typedef f32 (*GameShadow_fn)(GAMEOBJECT *object, NUVEC *position, f32 probe, i32 mask);
i32 RotDiff(u16 current, u16 target);
extern struct TERRSURFACE_s TerSurface[];
extern NUVEC g_unk01084150;
extern "C" f32 FUN_008cca20(f32 f);
extern "C" NUANG FUN_008cccd0(f32 dx, f32 dy);
extern "C" f32 NuTrigTable[32768];

static __inline f32 ClimbingFabs(f32 value) {
    u32 bits = *(u32 *)&value & 0x7fffffff;
    return *(f32 *)&bits;
}

static i32 LedgeTerrain_Attach(GAMEOBJECT *object, u16 facing, NUVEC *position, u16 *wall_angle) {
    i8 surface;
    i32 difference;
    u16 inward_angle;
    f32 distance;
    f32 height;
    f32 height_difference;
    if (object->contact_count == 0) {
        return 0;
    }
    surface = (i8)object->contact_material[0];
    if (surface >= 0 ? surface < 32 && (((TERRAIN_SURFACE *)&TerSurface)[surface].flags &
                                        (TERSURFACE_DEADLY | TERSURFACE_HURTS | TERSURFACE_CONVEYOR | TERSURFACE_SLIDE)) != 0
                     : 0) { /* the original surface-flag macro shape */
        return 0;
    }
    if (object->contact_position.y <= object->collision_position.y - (f64)0.05f ||
        ClimbingFabs(object->contact_normal.y) > NuTrigTable[0x3000]) {
        return 0;
    }
    *wall_angle = FUN_008cccd0(object->contact_normal.x, object->contact_normal.z);
    difference = abs(RotDiff(facing, *wall_angle));
    if (difference < 0x4000) {
        return 0;
    }
    inward_angle = *wall_angle + 0x8000;
    distance = object->bounds_radius + LEDGETERRAINLOOKAHEAD;
    position->x = NuTrigTable[inward_angle >> 1] * distance + object->position.x;
    position->y = object->upper_position.y;
    position->z = NuTrigTable[((inward_angle + 0x4000) >> 1) & 0x7fff] * distance + object->position.z;
    height = ((GameShadow_fn)GameShadow)(NULL, position, 5.0f, -1);
    if (height == 2000000.0f || g_unk01084150.y < NuTrigTable[0x2555]) {
        return 0;
    }
    height_difference = position->y - height;
    if (height_difference > (f64)0.025f || height_difference < (f64)-0.1f) {
        return 0;
    }
    if (object->roof_height != 2000000.0f && height > object->roof_height) {
        return 0;
    }
    position->y = height;
    return 1;
}

void LedgeTerrain_MoveCode(GAMEOBJECT *object) {
    NUVEC position;
    u16 wall_angle;
    if (LEGOCONTEXT_LEDGETERRAIN == -1) {
        return;
    }
    if (object->player.character_context == LEGOCONTEXT_LEDGETERRAIN) {
        f32 travelled;
        u16 input;
        u16 sideways;
        f32 push;
        f32 speed;
        NUVEC offset;
        if ((object->player.pad->buttons_pressed & GAMEPAD_JUMP) != 0) {
            ((FUN_00852750_fn)FUN_00852750)(object, 0);
            object->player.flags_e24 |= APIOBJECT_NO_JUMP;
            f32 ledge_height = object->player.external_force.y;
            f32 start_height = object->player.jump_start_height;
            f32 height = ledge_height + (f64)0.1f - start_height;
            if (height > 0.0f) {
                object->velocity.y = FUN_008cca20(object->character_data->game_character->gravity * -2.0 * height);
            }
            return;
        }
        if ((object->ground_flags & GROUND_NEAR) != 0) {
            object->player.character_context = CHARACTER_CONTEXT_NONE;
            return;
        }
        if (object->player.context_phase != 0 || object->player.context_animation != g_unk00ec7b50 ||
            ((AnimPlaying_fn)AnimPlaying)(&object->anim_packet, object->player.context_animation, 1, 0) != NULL) {
            object->player.context_timer += FRAMETIME;
        }
        if (object->player.context_phase == 0 && object->player.context_timer >= object->player.context_hover_target_y) {
            object->player.context_phase = 1;
        }
        if (LedgeTerrain_Attach(object, object->movement_facing_angle, &position, &wall_angle) != 0) {
            object->movement_facing_angle = wall_angle + 0x8000;
            f32 x = object->player.external_force.x;
            f32 z = object->player.external_force.z;
            object->player.launch_origin = position;
            object->player.external_force.x = object->position.x;
            object->player.external_force.y = position.y;
            object->player.external_force.z = object->position.z;
            object->player.context_duration = 0.25f;
            x = object->player.external_force.x - x;
            z = object->player.external_force.z - z;
            travelled = FUN_008cca20(x * x + z * z);
        } else {
            object->player.context_duration -= FRAMETIME;
            if (object->player.context_duration <= 0.0f) {
                object->player.character_context = CHARACTER_CONTEXT_NONE;
                return;
            }
            travelled = 0.0f;
        }
        if (object->player.context_phase == 0) {
            return;
        }
        if (object->player.pad->input_magnitude > 0.0f) {
            input = ((FUN_007901c0_fn)FUN_007901c0)(object, object->player.pad);
            sideways = object->movement_facing_angle + 0x4000;
            push = PushingTowardsAngle(input, sideways);
            if (push > NuTrigTable[0x3555]) {
                if (LEGOACT_LEDGE_RIGHT != -1 && object->character_model->model_data_b[LEGOACT_LEDGE_RIGHT] != NULL) {
                    object->player.context_animation = LEGOACT_LEDGE_RIGHT;
                    speed = ClimbingFabs(AnimSpeed(object->character_model, object->player.context_animation));
                } else {
                    if (LedgeTerrain_CheckAnims != 0) {
                        return;
                    }
                    speed = 0.5f;
                }
            } else if (push < -NuTrigTable[0x3555]) {
                if (LEGOACT_LEDGE_LEFT != -1 && object->character_model->model_data_b[LEGOACT_LEDGE_LEFT] != NULL) {
                    object->player.context_animation = LEGOACT_LEDGE_LEFT;
                    speed = -ClimbingFabs(AnimSpeed(object->character_model, object->player.context_animation));
                } else {
                    if (LedgeTerrain_CheckAnims != 0) {
                        return;
                    }
                    speed = -0.5f;
                }
            } else {
                object->player.context_animation = g_unk00ec7b58;
                speed = 0.0f;
            }
            if (speed == 0.0f) {
                return;
            }
            if (LedgeTerrain_CheckAnims != 0 &&
                ((AnimPlaying_fn)AnimPlaying)(&object->anim_packet, object->player.context_animation, 1, 0) == NULL) {
                return;
            }
            if (speed < 0.0f) {
                travelled = -travelled;
            }
            offset.x = NuTrigTable[sideways >> 1] * (FRAMETIME * speed + travelled);
            offset.y = 0.0f;
            offset.z = NuTrigTable[((sideways + 0x4000) >> 1) & 0x7fff] * (FRAMETIME * speed + travelled);
            ((NuVecAdd_fn)((NuVecAdd_fn_8ccec0)NuVecAdd))(&object->player.external_force, &object->player.external_force, &offset);
            ((NuVecAdd_fn)((NuVecAdd_fn_8ccec0)NuVecAdd))(&object->player.launch_origin, &object->player.launch_origin, &offset);
        } else {
            object->player.context_animation = g_unk00ec7b58;
        }
        return;
    }
    if (object->ground_flags != 0 || !(object->velocity.y <= 0.0f)) {
        return;
    }
    if (LedgeTerrain_CheckAnims != 0 && (g_unk00ec7b58 == -1 || object->character_model->model_data_b[g_unk00ec7b58] == NULL)) {
        return;
    }
    if (object->player.character_context != CHARACTER_CONTEXT_NONE &&
        !(LEGOCONTEXT_CLIMB != -1 && object->player.character_context == LEGOCONTEXT_CLIMB) &&
        !(LEGOCONTEXT_JUMP != -1 && object->player.character_context == LEGOCONTEXT_JUMP && object->player.context_timer >= (f64)0.1f)) {
        return;
    }
    if ((object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) == 0 && (object->flags_ef4 & 0x8000) == 0) {
        return;
    }
    if (!(object->player.pad->input_magnitude > 0.0f)) {
        return;
    }
    if (LedgeTerrain_Attach(object, ((FUN_007901c0_fn)FUN_007901c0)(object, object->player.pad), &position, &wall_angle) == 0) {
        return;
    }
    object->player.character_context = LEGOCONTEXT_LEDGETERRAIN;
    object->velocity = v000;
    object->player.context_timer = 0.0f;
    object->player.context_phase = 0;
    if (g_unk00ec7b50 != -1 && object->character_model->model_data_b[g_unk00ec7b50] != NULL) {
        object->player.context_animation = g_unk00ec7b50;
        object->player.context_hover_target_y = FUN_007aef20(object->id, object->player.context_animation, 0.0f, 0.0f, 1);
    } else {
        object->player.context_animation = g_unk00ec7b58;
        object->player.context_hover_target_y = 0.1f;
        ((FUN_007a9e50_fn)FUN_007a9e50)(&object->anim_packet, object->player.context_animation);
    }
    object->player.external_force.x = object->position.x;
    object->player.external_force.y = position.y;
    object->player.external_force.z = object->position.z;
    object->movement_facing_angle = wall_angle + 0x8000;
    object->player.launch_origin = position;
    object->player.context_duration = 0.25f;
}

extern i32 LedgeTerrain_CheckAnims;
extern f32 LEDGETERRAINLOOKAHEAD;

void FUN_008cda90(Unk5e30f0World *w, u32 *mem, void **unused) {
    f32 buf[384];
    SPLINEPOS_s pos;
    nuvec_s best;
    i32 i;
    nuvec_s dir;
    f32 bestd;
    i32 n;
    i32 total = 0;
    i32 a;
    f32 *out;
    if (w->tbl == 0) {
        *mem = (*mem + 3) & 0xfffffffc;
        w->tbl = (Unk5e3410Ent *)*mem;
        *mem += 0x2a0;
        memset(w->tbl, 0, 0x2a0);
        w->tblcount = 0;
        for (i = 0; i < w->count; i++) {
            if (w->ents[i].id == g_unk00ad1fdc && NuSpecialExistsFn((nuhspecial_s *)w->ents[i].sp) == 0) {
                i16 *sp = (i16 *)w->ents[i].spline;
                if (sp != 0 && *sp >= 1) {
                    n = 0;
                    memset(buf, 0, 0x600);
                    InitSplinePosition(&pos, (nugspline_s *)w->ents[i].spline, 0.0f, 0);
                    if (pos.finished == 0) {
                        out = buf;
                        do {
                            if (total == 0x80) {
                                break;
                            }
                            MoveSplinePosition(&pos, 0.15f);
                            bestd = 10.0f;
                            a = 0;
                            do {
                                dir.x = NuSinApprox(a / 0x168);
                                dir.y = 0.0f;
                                dir.z = NuSinApprox(a / 0x168 + 0x4000);
                                NuVecScale(&dir, &dir, 0.4f);
                                if (NewRayCastScaleYMask(&pos.position, &dir, 0.0f, 1.0f, 0, g_unk009623b4 | g_unk00aca1f0 | 0x5f) != 0 &&
                                    NewRayCastGetImpactTerrainType() == 5) {
                                    f32 m = NuVecMag(&dir);
                                    if (m < bestd) {
                                        NuVecAdd(&dir, &pos.position, &dir);
                                        best = dir;
                                        bestd = m;
                                    }
                                }
                                a += 0x2d0000;
                            } while (a < 0x1680000);
                            if (bestd != 10.0f) {
                                *(nuvec_s *)out = best;
                                total++;
                                n++;
                                out += 3;
                            }
                        } while (pos.finished == 0);
                        if (n != 0) {
                            i32 size = n * 0xc;
                            *(u32 *)((char *)w->tbl + w->tblcount * 0x54 + 0x4c) = *mem;
                            *mem += size;
                            NuMemCpy(*(void **)((char *)w->tbl + w->tblcount * 0x54 + 0x4c), buf, size);
                            *(i32 *)((char *)w->tbl + w->tblcount * 0x54 + 0x50) = n;
                            w->tblcount++;
                        }
                    }
                    if (total == 0x80 || w->tblcount == 8) {
                        return;
                    }
                }
            }
        }
    }
}

extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
struct WORLDINFO_s;
extern nuvec_s v001;
struct WORLDINFO_s;

// from saga-pc legoapi/climbing.cpp
void *CreateClimbObjectSys(VARIPTR *buffer, VARIPTR *end, i32 count) {
    CLIMB_SYSTEM *system = NULL;
    if (count != 0) {
        system = (CLIMB_SYSTEM *)GameBufferAlloc(buffer, end, sizeof(*system));
        if (system != NULL) {
            system->capacity = (u16)count;
            system->objects = (CLIMB_SLOT *)GameBufferAlloc(buffer, end, system->capacity * sizeof(CLIMB_SLOT));
        }
    }
    return system;
}

extern NUVEC v001;

struct ClimbInfo008cc840 {
    char pad0[0x10];
    f32 f10;
    char pad14[4];
    f32 f18;
    i32 f1c;
    AIPATH_s *f20;
};

struct World008cc840 {
    u8 pad00[0x440 - 0x0];
    i32 f2bf8;
    u8 pad444[0x1fd4 - 0x444];
    CLIMB_SYSTEM *climb;
    u8 pad1fd8[0x4790 - 0x1fd8];
};

void AddClimbHelper(WORLDINFO_s *world_, AIPATHCNX_s *connection, struct AILOCATOR_s *locator) {
    World008cc840 *world = (World008cc840 *)world_;
    ClimbInfo008cc840 *info = (ClimbInfo008cc840 *)locator;
    if (world != 0 && world->f2bf8 != 0 && world->climb != 0) {
        if (connection != 0 && info != 0) {
            CLIMB_SLOT *object = 0;
            for (i32 i = 0; i < world->climb->count; i++) {
                if (world->climb->objects[i].connection == connection) {
                    object = &world->climb->objects[i];
                    break;
                }
            }
            if (object == 0) {
                if (world->climb->count < world->climb->capacity) {
                    object = &world->climb->objects[world->climb->count++];
                }
            }
            if (object != 0) {
                object->flags = (object->flags & ~2) | 1;
                object->connection = connection;
                object->path = info->f20;
                object->impact_x = info->f10;
                object->impact_z = info->f18;
                object->normal = v001;
                NuVecRotateY(&object->normal, &object->normal, info->f1c + 0x8000);
            }
        }
    }
}
