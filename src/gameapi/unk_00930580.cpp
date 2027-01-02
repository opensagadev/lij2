// from saga-pc legoapi/gizturret.cpp

#include "../nu2api/nucore/common.h"
#include <new>
struct AISYS;
struct nuhspecial_s;
typedef i32 NUANG;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

f32 NuVecDistSqr(NUVEC *v0, NUVEC *v1, NUVEC *delta);
extern "C" void NuVecRotateY(NUVEC *out, NUVEC *input, NUANG angle);
extern "C" void NuVecSub(NUVEC *dst, NUVEC *a, NUVEC *b);
struct gameobject_s;
struct APIOBJECT;
typedef i32 AIFINDALTERNATIVESPECIALOBJECT(AISYS *system, struct nuhspecial_s *special);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct characterdata_s;
#define APIOBJECT_FLAG_PLAYER_ACTIVE 0x80

typedef struct APIOBJECT {
    // size 0x2b8
    struct gameobject_s *owner;
    u8 pad04[0x50];
    struct characterdata_s *character_data; // 0x54
    u8 pad58[0x4];
    NUVEC position; // 0x5c
    u8 pad68[0x18];
    NUVEC collision_position; // 0x80
    u8 pad8c[0x170];

    union { // size 0x4
        u32 flags_low;

        struct {                       // size 0x4
            u32 : 7;                   // 0x1fc:0
            u32 player_controlled : 1; // 0x1fc:7
            u32 : 9;                   // 0x1fc:8
            u32 ignore_antinodes : 1;  // 0x1fc:17
            u32 : 14;                  // 0x1fc:18
        };
    }; // 0x1fc

    u8 pad200[0xb8];
} APIOBJECT;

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

    u8 padfc[0x510];

    union { // size 0x4
        struct gameobject_s *takeover_source;
        struct gameobject_s *rider;
    }; // 0x60c

    u8 pad610[0x14c];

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
    u8 pad00[0x14];
    NUVEC position; // 0x14
    u8 pad20[0x28];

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

    u8 pad50[0x110c];
    PLAYERPACKET player; // 0x115c
    u8 pad18e4[0x410];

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

    u8 pad1d00[0x20c];
    struct gameobject_s *opponent; // 0x1f0c
    u8 pad1f10[0xc0];
    struct characterdata_s *character_data; // 0x1fd0
    u8 pad1fd4[0x1c];
    NUVEC collision_position; // 0x1ff0
} GAMEOBJECT;

struct GIZTURRET_s;
typedef struct GIZTURRET_s GIZTURRET_s;
struct GIZTURRETSYS_s;
typedef struct GIZTURRETSYS_s GIZTURRETSYS_s;
#define TURRET_BOUNDED 0x1
#define TURRET_TARGETS_BADDIES 0x4
#define TURRET_TARGETS_RIDERS 0x20
#define TURRET_CAMERA 0x4000
#define TURRET_FLAG_AIM_LOCKED 0x8
#define TURRET_FLAG_AIM_AT_FIXED_ANGLES 0x10
#define TURRET_FLAG_UPDATE_DISABLED 0x20

struct GIZTURRET_s {
    u8 pad00[0x20];
    NUVEC position;        // 0x20
    NUVEC opponent_origin; // 0x2c
    u8 pad38[0xc];
    NUVEC opponent_bounds; // 0x44
    u8 pad50[0xf8];
    void *opponent; // 0x148
    u8 pad14c[0x4];
    f32 opponent_range; // 0x150
    u8 pad154[0x18];

    union { // size 0x4
        u32 behavior_flags;

        struct {                     // size 0x4
            u8 behavior_flags_low;   // 0x108
            u8 animation_flags;      // 0x109
            u16 behavior_flags_high; // 0x10a
        };
    }; // 0x108

    u8 pad170[0x1e];
    u8 opponent_type; // 0x18e
    u8 pad18f[0x7];
    u16 y_rotation; // 0x196
    u8 pad198[0x6];

    union { // size 0x2
        u16 flags;

        struct {                            // size 0x2
            u16 : 1;                        // 0x13a:0
            u16 active : 1;                 // 0x13a:1
            u16 visible : 1;                // 0x13a:2
            u16 aim_locked : 1;             // 0x13a:3
            u16 aim_at_fixed_angles : 1;    // 0x13a:4
            u16 update_disabled : 1;        // 0x13a:5
            u16 rapid_fire_pending : 1;     // 0x13a:6
            u16 fired_this_frame : 1;       // 0x13a:7
            u16 blowup_pending : 1;         // 0x13a:8
            u16 has_platform : 1;           // 0x13a:9
            u16 reward_released : 1;        // 0x13a:10
            u16 rotation_sound_playing : 1; // 0x13a:11
            u16 : 4;                        // 0x13a:12
        };
    }; // 0x13a
};

struct GIZTURRETSYS_s {
    // size 0x10
    struct GIZTURRET_s *turrets;
    u8 pad04[0x4];
    u16 count; // 0x8
    u8 pad0a[0x2];
    i8 opponent_cursor; // 0xc
    u8 pad0d[0x3];
};

#pragma pack(push, 1)
#pragma pack(pop)
struct PLAYERPACKET;
#define CHARACTER_MODEL_DROID 0x10
#define CHARACTER_MODEL_UNTARGETABLE 0x80000

typedef struct characterdata_s {
    u8 pad00[0x4];
    u32 model_flags; // 0x4
    u8 pad08[0x38];
    u8 flags; // 0x40
    u8 pad41[0xb];
} CHARACTERDATA;

extern "C" void GizTurrets_OpponentSelection(struct GIZTURRETSYS_s *, i32, APIOBJECT **, i32, APIOBJECT **);

extern "C" GAMEOBJECT *player;

static i32 GizTurretPointWithinBounds(GIZTURRET_s *turret, NUVEC *position) {
    NUVEC local;
    if (turret->behavior_flags & TURRET_BOUNDED) {
        NuVecSub(&local, position, &turret->opponent_origin);
        NuVecRotateY(&local, &local, -turret->y_rotation);
        if (local.x > turret->opponent_bounds.x) {
            return 0;
        }
        if (local.x < -turret->opponent_bounds.x) {
            return 0;
        }
        if (local.y > turret->opponent_bounds.y) {
            return 0;
        }
        if (local.y < 0.0f) {
            return 0;
        }
        if (local.z > turret->opponent_bounds.z) {
            return 0;
        }
        if (local.z < -turret->opponent_bounds.z) {
            return 0;
        }
    }
    return 1;
}

extern "C" void GizTurrets_OpponentSelection(GIZTURRETSYS_s *system, i32 goody_count, APIOBJECT **goodies, i32 baddy_count,
                                             APIOBJECT **baddies) {
    GIZTURRET_s *turret;
    APIOBJECT **candidates;
    GAMEOBJECT *candidate;
    GAMEOBJECT *selected;
    i32 count;
    i32 index;
    f32 distance;
    f32 selected_distance = 1000000000.0f;
    u32 flags;
    u32 candidate_flag;
    if (system == NULL || system->count == 0) {
        return;
    }
    system->opponent_cursor = (i8)(system->opponent_cursor + 1);
    if (system->opponent_cursor >= system->count) {
        system->opponent_cursor = 0;
    }
    turret = &system->turrets[system->opponent_cursor];
    if (turret->flags & 1) {
        return;
    }
    turret->opponent = NULL;
    if (!turret->visible || !turret->active ||
        (turret->flags & (TURRET_FLAG_AIM_LOCKED | TURRET_FLAG_AIM_AT_FIXED_ANGLES | TURRET_FLAG_UPDATE_DISABLED))) {
        return;
    }
    if (turret->behavior_flags & TURRET_TARGETS_BADDIES) {
        count = baddy_count;
        candidates = baddies;
    } else {
        count = goody_count;
        candidates = goodies;
    }
    if (count == 0 || candidates == NULL) {
        return;
    }
    selected = NULL;
    for (index = 0; index < count; ++index) {
        candidate = candidates[index]->owner;
        flags = turret->behavior_flags;
        if (!(flags & TURRET_CAMERA) && (candidate->character_data->model_flags & CHARACTER_MODEL_UNTARGETABLE)) {
            continue;
        }
        if ((flags & TURRET_TARGETS_RIDERS) && candidate->player.rider == NULL) {
            continue;
        }
        distance = NuVecDistSqr(&candidate->collision_position, &turret->opponent_origin, NULL);
        if (!(distance < turret->opponent_range * turret->opponent_range)) {
            continue;
        }
        if (!GizTurretPointWithinBounds(turret, &candidate->collision_position)) {
            continue;
        }
        flags = turret->behavior_flags;
        if (flags & 0x10) {
            if (selected != NULL) {
                candidate_flag = candidate->character_data->model_flags & CHARACTER_MODEL_DROID;
                if (!candidate_flag || (selected->character_data->model_flags & CHARACTER_MODEL_DROID)) {
                    if (candidate_flag != (selected->character_data->model_flags & CHARACTER_MODEL_DROID)) {
                        continue;
                    }
                    if (!(distance < selected_distance)) {
                        continue;
                    }
                }
            }
        } else if (flags & 8) {
            if (selected != NULL) {
                candidate_flag = (candidate->flags_1fc_word >> 7) & 1;
                if (!candidate_flag || (selected->flags_1fc_word & APIOBJECT_FLAG_PLAYER_ACTIVE)) {
                    if (candidate_flag != ((selected->flags_1fc_word >> 7) & 1)) {
                        continue;
                    }
                    if (!(distance < selected_distance)) {
                        continue;
                    }
                }
            }
        } else if (!(distance < selected_distance)) {
            continue;
        }
        selected = candidate;
        selected_distance = distance;
    }
    if (selected != NULL) {
        turret->opponent = selected;
        turret->opponent_type = 0;
    }
}
