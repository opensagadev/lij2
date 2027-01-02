// from saga-pc legoapi/gizobstacle.cpp

#include "../nu2api/nucore/common.h"
#include <new>
struct GIZBUILDITANIMDATA_s;
struct GIZFORCEANIMDATA_s;
typedef i32 NUANG;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

f32 NuVecDistSqr(NUVEC *v0, NUVEC *v1, NUVEC *delta);
extern "C" void NuVecRotateY(NUVEC *out, NUVEC *input, NUANG angle);
void NuVecSub(NUVEC *dst, NUVEC *a, NUVEC *b);
struct gameobject_s;
extern "C" i16 EdFileReadShort(void);
struct WORLDINFO_s;
struct level_data_s;
struct gizobstacle_s;
extern "C" struct gizobstacle_s *LevGizObst[8];
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct characterdata_s;
#define APIOBJECT_FLAG_IN_USE 0x1
#define APIOBJECT_FLAG_PLAYER_ACTIVE 0x80
#define APIOBJECT_FLAG_CHARACTER 0x1000
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERPACKET {
    u8 pad00[0xf1];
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

    u8 pad764[0xa];
    u8 jump_variant_state; // 0x76e
    u8 pad76f[0x19];
} PLAYERPACKET;

typedef struct gameobject_s {
    u8 pad00[0x54];
    struct characterdata_s *character_data; // 0x54
    u8 pad58[0x4];
    NUVEC position; // 0x5c
    u8 pad68[0x18];
    NUVEC collision_position; // 0x80
    u8 pad8c[0x110];
    NUVEC lower_position; // 0x19c
    u8 pad1a8[0x50];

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

    u8 pad200[0x7e];
    i16 supporting_platform_id; // 0x27e

    union { // size 0x1
        u8 player_slot;
        i8 player_index; /* -1 when no player controls the object */
    }; // 0x0280

    u8 ground_flags; // 0x281
    u8 pad282[0x3];

    union { // size 0x1
        u8 jump_animation_state;
        i8 floor_surface; /* LightGameObject: the TerSurface entry under the object */
    }; // 0x0285

    u8 pad286[0x5];
    u8 dead; // 0x28b
    u8 pad28c[0x438];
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

    u8 padef8[0x14c];
    u32 flags_1044; // 0x1044
    u8 pad1048[0x90];
} GAMEOBJECT;

extern i32 HIGHGAMEOBJECT;
extern struct GameObject_s Obj[];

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
typedef struct gameanimset_s GAMEANIMSET;
#define GAMEANIMSET_STATE_AT_START 0
#define GAMEANIMSET_STATE_AT_END 2
#define GAMEANIMSET_STATE_BACKWARD 3
#define GAMEANIMSET_STATE_PART_WAY 4
#define GAMECAM_MODE_NONE (-1)

typedef struct gamecamera_s {
    u8 pad00[0x11c];
    NUVEC position; // 0x11c
    u8 pad128[0x104];
    i8 mode; // 0x22c
    u8 pad22d[0x3];
} GAMECAMERA;

typedef struct gameanimobj_s GAMEANIMOBJ;

struct gameanimobj_s {
    // size 0x28
    GAMEANIMOBJ *next;
    u8 pad04[0x1c];

    union { // size 0x4

        struct {               // size 0x4
            u8 flags;          // 0x20
            u8 reserved_21[3]; // 0x21
        };

        u32 serialized_flags;
    }; // 0x20

    /* The owning gizmo type's data for this object. */
    union { // size 0x4
        void *object_data;
        struct GIZFORCEANIMDATA_s *force_data;
        struct GIZBUILDITANIMDATA_s *buildit_data;
        struct TURRET_ANIM_DATA *turret_data;
    }; // 0x24
};

struct gameanimset_s {
    u8 pad00[0xa];

    union { // size 0x2
        u16 flags;

        struct {                    // size 0x2
            u16 playing : 1;        // 0x0a:0
            u16 stopped : 1;        // 0x0a:1
            u16 in_active_list : 1; // 0x0a:2
            u16 unused : 13;        // 0x0a:3
        };
    }; // 0x0a

    i32 state; // 0xc
    u8 pad10[0x8];
    GAMEANIMOBJ *objects; // 0x18
};

typedef struct gizobstacle_s {
    u8 pad00[0x10];
    NUVEC position;           // 0x10
    NUVEC secondary_position; // 0x1c
    u8 pad28[0xc];
    GAMEANIMSET *anim_set;                  // 0x34
    struct gameobject_s *triggering_object; // 0x38
    f32 auto_return_delay;                  // 0x3c
    f32 auto_return_timer;                  // 0x40
    f32 trigger_radius;                     // 0x44
    u8 pad48[0x14];
    NUVEC trigger_box_half_extents; // 0x5c
    u32 config_flags;               // 0x68
    u8 pad6c[0x18];
    i16 trigger_box_yaw; // 0x84
    u8 pad86[0xa];
    u8 playback_state; // 0x90
    u8 mode;           // 0x91
    u8 trigger_mode;   // 0x92
    u8 pad93[0x5];
    i32 proximity_output; // 0x98

    union { // size 0x4
        u32 runtime_flags;

        struct {                         // size 0x4
            u32 pickups_spawned : 1;     // 0x9c:0
            u32 pending_blowup_type : 1; // 0x9c:1
            u32 ai_active : 1;           // 0x9c:2
            u32 blocked : 1;             // 0x9c:3
            u32 has_platform : 1;        // 0x9c:4
            u32 anim_object_bit_1 : 1;   // 0x9c:5
            u32 trigger_latched : 1;     // 0x9c:6
            u32 destroyed : 1;           // 0x9c:7
            u32 unknown : 24;            // 0x9c:8
        } runtime_bits;
    }; // 0x9c
} GIZOBSTACLE;

#define GIZOBSTACLE_LOCKED_OPEN 0x4
#define GIZOBSTACLE_LOCKED_SHUT 0x8
#define GIZOBSTACLE_ON_PLATFORM 0x10
#define GIZOBSTACLE_TRIGGER_LATCHED 0x40
#define GIZOBSTACLE_CONFIG_INVERTED 0x1
#define GIZOBSTACLE_CONFIG_PLAYERS_ONLY 0x4
#define GIZOBSTACLE_CONFIG_VEHICLES_ONLY 0x8
#define GIZOBSTACLE_CONFIG_STAND_ON 0x10
#define GIZOBSTACLE_CONFIG_ACTIVE_PLAYERS_ONLY 0x20
#define GIZOBSTACLE_CONFIG_RIDERS_ONLY 0x400
#define GIZOBSTACLE_CONFIG_ALL_PLAYERS 0x2000
#define GIZOBSTACLE_CONFIG_BADDIES_ONLY 0x4000
#define OBSTACLE_TRIGGER_PROXIMITY 1
#define OBSTACLE_TRIGGER_PROXIMITY_GROUND 2
#define OBSTACLE_TRIGGER_IN_BOX 5
#define OBSTACLE_TRIGGER_IN_BOX_AND_GROUND 6
#pragma pack(push, 1)
#pragma pack(pop)
struct PLAYERPACKET;
#define CHARACTER_MODEL_BADDIE 0x4
#define CHARACTER_MODEL_VEHICLE 0x2000

typedef struct characterdata_s {
    u8 pad00[0x4];
    u32 model_flags; // 0x4
    u8 pad08[0x38];
    u8 flags; // 0x40
    u8 pad41[0xb];
} CHARACTERDATA;

extern "C" i32 LEGOCONTEXT_DOOMED;

typedef struct WORLDINFO_s {
    u8 pad00[0x128];
    struct level_data_s *current_level; // 0x128
    u8 pad12c[0x5080];
} WORLDINFO;

extern WORLDINFO *WORLD;
struct gameanimobj_s;

extern "C" NUVEC *GizObstacleTriggers[16];
extern "C" i32 (*GizObstacleExcludeFn)(GIZOBSTACLE *, GAMEOBJECT *);
extern "C" void GizObstacle_PlayForwards(GIZOBSTACLE *);
extern "C" void GizObstacle_PlayBackwards(GIZOBSTACLE *);

extern f32 FRAMETIME;

typedef struct level_data_s {
    u8 pad00[0x64];
    u32 flags; // 0x64
    u8 pad68[0xc8];
} LEVELDATA;

extern "C" struct level_data_s *ObstacleReturnLevel;
extern "C" GAMEOBJECT *player;
extern struct GAMECAMERA_s *GameCam;

void Gizobstacle_ReadAnimSetData(GAMEANIMOBJ *object, u8 version) {
    union { // size 0x4
        u32 storage;
        u16 value;
    } fallback_data;

    u16 *data;
    if (!object) {
        return;
    }
    data = (u16 *)object->object_data;
    if (!data) {
        fallback_data.storage = 0;
        data = &fallback_data.value;
    }
    if (version > 7) {
        *data = (u16)EdFileReadShort();
    } else if (object->flags & 2) {
        *data |= 1;
    }
}

extern i32 ngizobstacletriggers;
extern i32 (*GizObstacleExcludeFn)(GIZOBSTACLE *, GAMEOBJECT *);

typedef struct gizobstacle_object_data_s {
    // size 0x4
    i16 flags;
    i16 platform_id; // 0x2
} GIZOBSTACLE_OBJECT_DATA;

void GizObstacle_PlayForwards(GIZOBSTACLE *obstacle);
void GizObstacle_PlayBackwards(GIZOBSTACLE *obstacle);

static i32 GizObstacle_PosWithinBox(GIZOBSTACLE *obstacle, NUVEC *position) {
    NUVEC local;
    if (obstacle->mode != OBSTACLE_TRIGGER_IN_BOX && obstacle->mode != OBSTACLE_TRIGGER_IN_BOX_AND_GROUND) {
        return 1;
    }
    NuVecSub(&local, position, &obstacle->secondary_position);
    NuVecRotateY(&local, &local, -(u16)obstacle->trigger_box_yaw);
    if (local.x > obstacle->trigger_box_half_extents.x) {
        return 0;
    }
    if (local.x < -obstacle->trigger_box_half_extents.x) {
        return 0;
    }
    if (local.y > obstacle->trigger_box_half_extents.y) {
        return 0;
    }
    if (local.y < 0.0f) {
        return 0;
    }
    if (local.z > obstacle->trigger_box_half_extents.z) {
        return 0;
    }
    if (local.z < -obstacle->trigger_box_half_extents.z) {
        return 0;
    }
    return 1;
}

static i32 GizObstacle_SatisfyingTerrainChecks(GIZOBSTACLE *obstacle, GAMEOBJECT *object) {
    GAMEANIMOBJ *anim_object;
    if ((i8)obstacle->trigger_mode >= 0) {
        if ((!object->ground_flags && !(object->flags_ef4 & 0x20000000)) || object->jump_animation_state != obstacle->trigger_mode) {
            return 0;
        }
    } else if (obstacle->config_flags & GIZOBSTACLE_CONFIG_STAND_ON) {
        if (!object->ground_flags && !(object->flags_ef4 & 0x20000000)) {
            return 0;
        }
        if (object->supporting_platform_id >= 0 && obstacle->anim_set && (obstacle->runtime_flags & GIZOBSTACLE_ON_PLATFORM)) {
            for (anim_object = obstacle->anim_set->objects; anim_object; anim_object = anim_object->next) {
                if (((GIZOBSTACLE_OBJECT_DATA *)anim_object->object_data)->platform_id == object->supporting_platform_id) {
                    return 1;
                }
            }
        }
        return 0;
    }
    return 1;
}

extern NUVEC *GizObstacleTriggers[16];

static void GizObstacleUpdate_Proximity(GIZOBSTACLE *obstacle) {
    i32 state;
    u32 players = 0;
    obstacle->proximity_output = 0;
    if (!(obstacle->runtime_flags & GIZOBSTACLE_LOCKED_SHUT)) {
        f32 closest = obstacle->trigger_radius * obstacle->trigger_radius;
        NUVEC *closest_position = NULL;
        GAMEOBJECT *closest_object = NULL;
        f32 distance;
        i32 i;
        GAMEOBJECT *object;
        if (obstacle->mode == OBSTACLE_TRIGGER_PROXIMITY || obstacle->mode == OBSTACLE_TRIGGER_PROXIMITY_GROUND ||
            obstacle->mode == OBSTACLE_TRIGGER_IN_BOX || obstacle->mode == OBSTACLE_TRIGGER_IN_BOX_AND_GROUND) {
            if ((obstacle->mode == OBSTACLE_TRIGGER_PROXIMITY || obstacle->mode == OBSTACLE_TRIGGER_IN_BOX) &&
                (*(GAMECAMERA **)&GameCam)->mode != GAMECAM_MODE_NONE && obstacle->trigger_mode == 0xff &&
                !(obstacle->config_flags &
                  (GIZOBSTACLE_CONFIG_INVERTED | GIZOBSTACLE_CONFIG_PLAYERS_ONLY | GIZOBSTACLE_CONFIG_STAND_ON |
                   GIZOBSTACLE_CONFIG_ACTIVE_PLAYERS_ONLY | GIZOBSTACLE_CONFIG_RIDERS_ONLY | GIZOBSTACLE_CONFIG_BADDIES_ONLY))) {
                distance = NuVecDistSqr(&(*(GAMECAMERA **)&GameCam)->position, &obstacle->secondary_position, NULL);
                if (distance < closest && GizObstacle_PosWithinBox(obstacle, &(*(GAMECAMERA **)&GameCam)->position)) {
                    closest = distance;
                    closest_position = &(*(GAMECAMERA **)&GameCam)->position;
                }
            }
            if (!(obstacle->config_flags & GIZOBSTACLE_CONFIG_INVERTED)) {
                for (i = 0; i < ngizobstacletriggers; ++i) {
                    distance = NuVecDistSqr(&obstacle->secondary_position, GizObstacleTriggers[i], NULL);
                    if (distance < closest && GizObstacle_PosWithinBox(obstacle, GizObstacleTriggers[i])) {
                        closest_position = GizObstacleTriggers[i];
                        closest = distance;
                    }
                }
            }
        }
        for (i = 0, object = (*(GAMEOBJECT **)&Obj); i < HIGHGAMEOBJECT; ++i, ++object) {
            i8 player;
            if (!(object->flags_1fc_word & APIOBJECT_FLAG_IN_USE) || !(object->flags_1fc_word & APIOBJECT_FLAG_CHARACTER) || object->dead ||
                (LEGOCONTEXT_DOOMED != -1 && object->player.character_context == LEGOCONTEXT_DOOMED) || !(object->flags_1044 & 1) ||
                (object->player.flags_e20 & 0x20)) {
                continue;
            }
            player = object->player_index;
            if (player != -1) {
                players |= 1 << player;
            }
            if ((obstacle->config_flags & GIZOBSTACLE_CONFIG_PLAYERS_ONLY) && player == -1) {
                continue;
            }
            if (((obstacle->config_flags & GIZOBSTACLE_CONFIG_ACTIVE_PLAYERS_ONLY) &&
                 !(object->flags_1fc_word & APIOBJECT_FLAG_PLAYER_ACTIVE)) ||
                ((*(CHARACTER_CONTEXT_INFO **)&CInfo)[object->player.character_context].flags & 0x8000) ||
                ((obstacle->config_flags & GIZOBSTACLE_CONFIG_RIDERS_ONLY) && !object->player.rider) ||
                ((obstacle->config_flags & GIZOBSTACLE_CONFIG_BADDIES_ONLY) &&
                 !(object->character_data->model_flags & CHARACTER_MODEL_BADDIE)) ||
                ((obstacle->config_flags & GIZOBSTACLE_CONFIG_VEHICLES_ONLY) &&
                 !(object->character_data->model_flags & CHARACTER_MODEL_VEHICLE)) ||
                (GizObstacleExcludeFn && GizObstacleExcludeFn(obstacle, object))) {
                continue;
            }
            if ((obstacle->mode == OBSTACLE_TRIGGER_PROXIMITY_GROUND || obstacle->mode == OBSTACLE_TRIGGER_IN_BOX_AND_GROUND) &&
                !object->ground_flags && !(object->flags_ef4 & 0x20000000) && object->player.jump_variant_state != 1) {
                GAMEANIMOBJ *anim_object = obstacle->anim_set ? obstacle->anim_set->objects : NULL;
                while (anim_object) {
                    i16 platform = ((GIZOBSTACLE_OBJECT_DATA *)anim_object->object_data)->platform_id;
                    if (platform != -1 && object->supporting_platform_id == platform) {
                        break;
                    }
                    anim_object = anim_object->next;
                }
                if (!anim_object) {
                    continue;
                }
            }
            distance = NuVecDistSqr(&obstacle->secondary_position, &object->lower_position, NULL);
            if (distance < closest) {
                if (GizObstacle_PosWithinBox(obstacle, &object->collision_position) &&
                    GizObstacle_SatisfyingTerrainChecks(obstacle, object)) {
                    closest = distance;
                    closest_position = &object->lower_position;
                    closest_object = object;
                    if (object->player_index != -1) {
                        players &= ~(1 << object->player_index);
                    }
                }
            } else if ((obstacle->config_flags & GIZOBSTACLE_CONFIG_ALL_PLAYERS) && object->player_index != -1 &&
                       distance < obstacle->trigger_radius * obstacle->trigger_radius &&
                       GizObstacle_PosWithinBox(obstacle, &object->collision_position) &&
                       GizObstacle_SatisfyingTerrainChecks(obstacle, object)) {
                players &= ~(1 << object->player_index);
            }
        }
        if (obstacle->config_flags & GIZOBSTACLE_CONFIG_INVERTED) {
            if (!closest_position) {
                obstacle->triggering_object = closest_object;
                obstacle->proximity_output = 1;
            }
        } else if (closest_position && (!(obstacle->config_flags & GIZOBSTACLE_CONFIG_ALL_PLAYERS) || !players)) {
            obstacle->triggering_object = closest_object;
            obstacle->proximity_output = 1;
        }
    }
    state = obstacle->anim_set->state;
    if (state != GAMEANIMSET_STATE_AT_START && state != GAMEANIMSET_STATE_AT_END &&
        !(WORLD->current_level == ObstacleReturnLevel && obstacle == LevGizObst[0] && state == GAMEANIMSET_STATE_PART_WAY)) {
        return;
    }
    if (state == GAMEANIMSET_STATE_AT_END && !obstacle->playback_state) {
        return;
    }
    if (!state) {
        if (obstacle->proximity_output || (obstacle->runtime_flags & (GIZOBSTACLE_LOCKED_OPEN | GIZOBSTACLE_TRIGGER_LATCHED))) {
            GizObstacle_PlayForwards(obstacle);
            obstacle->auto_return_timer = obstacle->auto_return_delay;
        }
    } else if (!obstacle->proximity_output && !(obstacle->runtime_flags & (GIZOBSTACLE_LOCKED_OPEN | GIZOBSTACLE_TRIGGER_LATCHED))) {
        if (obstacle->auto_return_timer > 0.0f) {
            if (state == GAMEANIMSET_STATE_AT_END) {
                obstacle->auto_return_timer -= FRAMETIME;
            }
        } else {
            GizObstacle_PlayBackwards(obstacle);
        }
    }
}

static void GizObstacleUpdate_NoTrigger(GIZOBSTACLE *obstacle) {
    if (!(obstacle->config_flags & 0x800) && !(obstacle->runtime_flags & GIZOBSTACLE_LOCKED_OPEN) && !obstacle->anim_set->state) {
        return;
    }
    obstacle->runtime_flags |= GIZOBSTACLE_LOCKED_SHUT;
    GizObstacleUpdate_Proximity(obstacle);
}

static void GizObstacleUpdate_TechnoOnly(GIZOBSTACLE *obstacle) {
}

static void GizObstacleUpdate_PushOnly(GIZOBSTACLE *obstacle) {
}

static void GizObstacleUpdate_AutoStart(GIZOBSTACLE *obstacle);

static void (*GizObstacleUpdateFns[8])(GIZOBSTACLE *) = {
    GizObstacleUpdate_AutoStart,  GizObstacleUpdate_Proximity, GizObstacleUpdate_Proximity, GizObstacleUpdate_NoTrigger,
    GizObstacleUpdate_TechnoOnly, GizObstacleUpdate_Proximity, GizObstacleUpdate_Proximity, GizObstacleUpdate_PushOnly};

static void GizObstacleUpdate_AutoStart(GIZOBSTACLE *obstacle) {
    if (obstacle->config_flags & 0x800) {
        obstacle->runtime_flags |= GIZOBSTACLE_LOCKED_SHUT;
        GizObstacleUpdate_Proximity(obstacle);
    } else if (!obstacle->anim_set->state || obstacle->anim_set->state == GAMEANIMSET_STATE_BACKWARD) {
        GizObstacle_PlayForwards(obstacle);
    }
}
