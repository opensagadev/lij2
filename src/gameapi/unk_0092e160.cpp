// from saga-pc legoapi/gizturret.cpp

#include "../nu2api/nucore/common.h"
#include <new>
#include <string.h>
struct AISYS;
struct GIZBUILDITANIMDATA_s;
struct GIZFORCEANIMDATA_s;
struct nuhspecial_s;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

extern "C" void EdFileRead(void *buffer, i32 length);
extern "C" i32 EdFileReadInt(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" i16 EdFileReadShort(void);
extern "C" void EdFileReadNuVec(NUVEC *out);
extern "C" char EdFileReadChar(void);
struct WORLDINFO_s;
struct area_data_s;
typedef i32 AIFINDALTERNATIVESPECIALOBJECT(AISYS *system, struct nuhspecial_s *special);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct gameanimsys_s GAMEANIMSYS;
typedef struct gameanimset_s GAMEANIMSET;
struct GIZTURRET_s;
typedef struct GIZTURRET_s GIZTURRET_s;
struct GIZTURRETSYS_s;
typedef struct GIZTURRETSYS_s GIZTURRETSYS_s;
typedef struct gameanimobj_s GAMEANIMOBJ;

struct gameanimobj_s {
    u8 pad00[0x1f7c];
    // size 0x28
    GAMEANIMOBJ *next;
    u8 pad1f80[0x1c];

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

    u8 pad0c[0x8];
    GAMEANIMSYS *system;  // 0x14
    GAMEANIMOBJ *objects; // 0x18
};

struct gameanimsys_s {
    u8 pad00[0x10];
};

#define TURRET_ORIGIN_AT_ANIMATION 0x2
#define TURRET_OPPONENT_RANGE_FIRES 0x800

struct GIZTURRET_s {
    u8 pad00[0x1c];
    char name[16];                  // 0x1c
    struct gameanimset_s *anim_set; // 0x2c
    u8 pad30[0x8];
    NUVEC position;        // 0x38
    NUVEC opponent_origin; // 0x44
    NUVEC initial_origin;  // 0x50
    NUVEC opponent_bounds; // 0x5c
    u8 pad68[0x4];
    i32 pitch_upper; // 0x6c
    i32 pitch_lower; // 0x70
    u8 pad74[0x4];
    i32 yaw_upper;           // 0x78
    i32 yaw_lower;           // 0x7c
    i32 fixed_pitch;         // 0x80
    i32 fixed_yaw;           // 0x84
    NUVEC muzzle_offsets[4]; // 0x88
    u8 padb8[0x48];
    f32 opponent_range;   // 0x100
    f32 fire_range;       // 0x104
    f32 reflection_alpha; // 0x108
    u8 pad10c[0x4];
    f32 fire_interval;    // 0x110
    f32 pitch_turn_speed; // 0x114
    f32 yaw_turn_speed;   // 0x118

    union { // size 0x4
        u32 behavior_flags;

        struct {                     // size 0x4
            u8 behavior_flags_low;   // 0x108
            u8 animation_flags;      // 0x109
            u16 behavior_flags_high; // 0x10a
        };
    }; // 0x108

    union { // size 0x2
        i16 unknown_10c;
        u16 completion_score;
    }; // 0x10c

    u8 pad122[0x2];
    i16 pickup_pitch;    // 0x124
    i16 pickup_yaw;      // 0x126
    NUVEC pickup_offset; // 0x128
    f32 pickup_radius;   // 0x134
    i16 blowup_type;     // 0x138
    i16 rotate_sfx;      // 0x13a
    i16 base_y_rotation; // 0x13c
    i16 fire_sfx;        // 0x13e
    u8 pad140;
    i8 bolt_type_id; // 0x141
    u8 pad142;
    u8 initial_state;  // 0x143
    u8 muzzle_count;   // 0x144
    u8 shots_required; // 0x145
    u8 pad146[0x2];
    u16 y_rotation; // 0x148
    u8 pad14a[0x2];
    i16 destroy_sfx; // 0x14c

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
    u8 pad0a[0x6];
};

#pragma pack(push, 1)
#pragma pack(pop)

enum AREA_FLAGS {
    AREAFLAG_VEHICLE_AREA = 0x1,                                            /* vehicle_area */
    AREAFLAG_ENDING_AREA = 0x2,                                             /* ending_area */
    AREAFLAG_BONUS_AREA = 0x4,                                              /* bonus_area */
    AREAFLAG_SINGLE_BUFFER = 0x8,                                           /* single_buffer */
    AREAFLAG_MINIKIT = 0x10,                                                /* minikit */
    AREAFLAG_TEST_AREA = 0x20,                                              /* test_area */
    AREAFLAG_HUB_AREA = 0x40,                                               /* hub_area */
    AREAFLAG_NO_CHARACTER_COLLISION = 0x80,                                 /* nocharactercollision(s), no_character_collision(s) */
    AREAFLAG_SUPER_BONUS = 0x100,                                           /* the bit super_bonus_area adds to AREAFLAG_BONUS_AREA */
    AREAFLAG_SUPER_BONUS_AREA = AREAFLAG_SUPER_BONUS | AREAFLAG_BONUS_AREA, /* super_bonus_area */
    AREAFLAG_NOPICKUPGRAVITY = 0x200,                                       /* nopickupgravity */
    AREAFLAG_OVERRIDE_THINGS_SCENE = 0x400,                                 /* override_things_scene */
    AREAFLAG_NO_GOLD_BRICK = 0x800,                                         /* no_gold_brick */
    AREAFLAG_NO_FREEPLAY = 0x1000,                                          /* no_freeplay */
    AREAFLAG_NO_COMPLETION_POINTS = 0x2000                                  /* no_completion_points */
};

typedef struct area_data_s {
    u8 pad00[0x7a];
    u16 flags; // 0x7a
    u8 index;  // 0x7c
    u8 pad7d[0x1f];
} AREA_DATA;

extern "C" i32 saga_fn_GizmoBlowupGetNameTableId(char *);
extern "C" i32 saga_fn_GizmoFileReadGameAnimSet(GAMEANIMSET *, void *, void (*)(GAMEANIMOBJ *, u8), u8, char *, char *);
struct gameanimsys_s;

typedef struct WORLDINFO_s {
    // size 0x51ac
    char name[0x80];
    u8 pad80[0xac];
    struct area_data_s *area; // 0x12c
    u8 pad130[0x507c];
} WORLDINFO;

extern WORLDINFO *WORLD;
struct gameanimobj_s;

i32 FUN_007dd7d0(char *);

int BoltType_FindIDByName(char *, struct BTWorld_s *);
typedef i32 (*BoltType_FindIDByName_fn)(const char *, struct WORLDINFO_s *);

extern "C" i32 saga_fn_GetSfxId(char *name);

typedef struct TURRET_ANIM_DATA {
    // size 0x4
    u8 flags;
    u8 role; // 0x1
    u8 pad02[0x2];
} TURRET_ANIM_DATA;

extern "C" i32 GizTurretAnimDataVersion;

static void GizTurretClear(GIZTURRET_s *turret) {
    GAMEANIMSET *set;
    if (turret == NULL) {
        return;
    }
    set = turret->anim_set;
    memset(turret, 0, sizeof(*turret));
    turret->behavior_flags |= TURRET_ORIGIN_AT_ANIMATION | TURRET_OPPONENT_RANGE_FIRES;
    turret->fire_interval = 1.0f;
    turret->pitch_turn_speed = 8.0f;
    turret->flags &= 0xf7fe;
    turret->yaw_turn_speed = 8.0f;
    turret->anim_set = set;
    turret->initial_state = 1;
    turret->shots_required = 1;
    turret->fire_sfx = -1;
    turret->rotate_sfx = -1;
    turret->destroy_sfx = -1;
    turret->muzzle_count = 1;
    turret->blowup_type = -1;
    turret->bolt_type_id = -1;
    if (WORLD->area != NULL && (WORLD->area->flags & AREAFLAG_VEHICLE_AREA)) {
        turret->pickup_radius = 12.0f;
    } else {
        turret->pickup_radius = 1.75f;
    }
}

static void GizTurretReadAnimSetData(GAMEANIMOBJ *object, u8 version) {
    TURRET_ANIM_DATA scratch;
    TURRET_ANIM_DATA *data;
    if (object == NULL || version <= 2) {
        return;
    }
    data = object->turret_data;
    if (data == NULL) {
        data = &scratch;
    }
    if ((u8)GizTurretAnimDataVersion > 4) {
        data->flags = (u8)EdFileReadChar();
        data->role = (u8)EdFileReadChar();
    } else {
        data->flags = (u8)EdFileReadShort();
    }
}

extern "C" i32 GizTurrets_Load(WORLDINFO *world, GIZTURRETSYS_s *system) {
    u8 version = (u8)EdFileReadChar();
    i32 index;
    i32 vector_index;
    i32 object_index;
    GIZTURRET_s *turret;
    GAMEANIMOBJ *object;
    TURRET_ANIM_DATA *data;
    char name[256];
    system->count = (u16)EdFileReadShort();
    if (system->count == 0) {
        return 1;
    }
    turret = system->turrets;
    for (index = 0; index < system->count; ++index, ++turret) {
        GizTurretClear(turret);
        EdFileRead(turret->name, 16);
        saga_fn_GizmoFileReadGameAnimSet(turret->anim_set, world, GizTurretReadAnimSetData, version, "GizTurret", turret->name);
        EdFileReadNuVec(&turret->position);
        EdFileReadNuVec(&turret->opponent_origin);
        EdFileReadNuVec(&turret->initial_origin);
        EdFileReadNuVec(&turret->opponent_bounds);
        turret->pitch_upper = EdFileReadInt();
        turret->pitch_lower = EdFileReadInt();
        turret->yaw_upper = EdFileReadInt();
        turret->yaw_lower = EdFileReadInt();
        turret->fixed_pitch = EdFileReadInt();
        turret->fixed_yaw = EdFileReadInt();
        if (version > 1) {
            turret->behavior_flags = (u32)EdFileReadInt();
        }
        turret->muzzle_count = (u8)EdFileReadChar();
        for (vector_index = 0; vector_index < turret->muzzle_count; ++vector_index) {
            EdFileReadNuVec(&turret->muzzle_offsets[vector_index]);
        }
        turret->opponent_range = EdFileReadFloat();
        turret->fire_range = EdFileReadFloat();
        turret->reflection_alpha = EdFileReadFloat();
        turret->fire_interval = EdFileReadFloat();
        turret->pitch_turn_speed = EdFileReadFloat();
        turret->yaw_turn_speed = EdFileReadFloat();
        turret->completion_score = EdFileReadShort();
        turret->pickup_pitch = EdFileReadShort();
        turret->pickup_yaw = EdFileReadShort();
        EdFileReadNuVec(&turret->pickup_offset);
        if (version >= 6) {
            turret->pickup_radius = EdFileReadFloat();
        } else if (world->area != NULL && (world->area->flags & AREAFLAG_VEHICLE_AREA)) {
            turret->pickup_radius = 12.0f;
        } else {
            turret->pickup_radius = 1.75f;
        }
        turret->initial_state = (u8)EdFileReadChar();
        if (version > 3) {
            turret->shots_required = (u8)EdFileReadChar();
            turret->base_y_rotation = EdFileReadShort();
        }
        if (FUN_007dd7d0(name)) {
            turret->bolt_type_id = ((BoltType_FindIDByName_fn)BoltType_FindIDByName)(name, world);
        }
        if (FUN_007dd7d0(name)) {
            turret->fire_sfx = (i16)saga_fn_GetSfxId(name);
        }
        if (FUN_007dd7d0(name)) {
            turret->rotate_sfx = (i16)saga_fn_GetSfxId(name);
        }
        if (version >= 7 && FUN_007dd7d0(name)) {
            turret->destroy_sfx = (i16)saga_fn_GetSfxId(name);
        }
        if (FUN_007dd7d0(name)) {
            turret->blowup_type = (i16)saga_fn_GizmoBlowupGetNameTableId(name);
            if (turret->blowup_type != -1) {
                turret->blowup_pending = 1;
            }
        }
        turret->y_rotation = (u16)EdFileReadShort();
        if (version <= 4) {
            object_index = 0;
            for (object = turret->anim_set->objects; object != NULL; object = object->next, ++object_index) {
                data = object->turret_data;
                if (object_index == 0) {
                    data->role = 1;
                } else if (object_index == 1) {
                    data->role = 2;
                } else if (data->flags & 1) {
                    data->role = 3;
                }
            }
        }
    }
    return 1;
}
