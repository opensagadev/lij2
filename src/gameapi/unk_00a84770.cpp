// from lb1 gameapi/unk_00584780.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <float.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
struct AddPartLightData;
struct GameObject_s;

typedef struct nugscn_s {
    u8 pad00[0x20c];
} NUGSCN;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

typedef struct numtx_s {
    f32 m00;
    f32 m01;
    f32 m02;
    f32 m03;
    f32 m10;
    f32 m11;
    f32 m12;
    f32 m13;
    f32 m20;
    f32 m21;
    f32 m22;
    f32 m23;
    f32 m30;
    f32 m31;
    f32 m32;
    f32 m33;
} NUMTX;

extern NUMTX numtx_identity;
struct nugscn_s;
struct nuspecial_s;

struct nuhspecial_s {
    u8 pad00[0x4];
    struct nuspecial_s *special; // 0x4
    u8 pad08[0x4];
};

struct nuspecial_s {
    u8 pad00[0x44];
    char *name;         // 0x44
    unsigned int flags; // 0x48
    u8 pad4c[0x4];
};

static f32 NuFdiv(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) {
        return 0.0f;
    }
    return a / b;
}

struct nuvec_s;
struct numtx_s;

void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
void NuMtxSetIdentity(NUMTX *m);
void NuMtxRotateX(NUMTX *m, i32 a);
void NuMtxRotateY(NUMTX *m, i32 a);
void NuMtxRotateZ(NUMTX *m, i32 a);
struct PART_s;
typedef void (*PART_ACTION)(PART_s *part);
typedef void (*PART_MOVE)(PART_s *part, f32 elapsed);
typedef i32 (*PART_DRAW)(PART_s *part);
typedef void (*PART_KILL)(PART_s *part, i32 mode);

struct AddPartParams {
    // size 0xd8
    NUMTX *matrix;
    NUVEC *position;            // 0x4
    NUVEC *velocity;            // 0x8
    struct GameObject_s *owner; // 0xc
    u8 pad10[0x8];
    struct GameObject_s *recipient; // 0x18
    f32 start_radius;               // 0x1c
    f32 end_radius;                 // 0x20
    f32 gravity;                    // 0x24
    f32 bounce;                     // 0x28
    nuhspecial_s *special;          // 0x2c
    i32 part_id;                    // 0x30
    u32 flags;                      // 0x34
    PART_ACTION callback_30;        // 0x38
    PART_MOVE move_fn;              // 0x3c
    PART_ACTION deflect_fn;         // 0x40
    PART_ACTION impact_fn;          // 0x44
    PART_ACTION collision_fn;       // 0x48
    u8 pad4c[0x4];
    PART_KILL kill_fn;               // 0x50
    PART_ACTION unknown_fn_48;       // 0x54
    PART_ACTION update_fn;           // 0x58
    PART_ACTION stop_fn;             // 0x5c
    PART_ACTION destroy_fn;          // 0x60
    PART_DRAW draw_fn;               // 0x64
    i32 effect_id_5c;                // 0x68
    i32 *debris_handle;              // 0x6c
    i32 trail_effect_a;              // 0x70
    i32 trail_effect_b;              // 0x74
    f32 trail_rate_a;                // 0x78
    f32 trail_rate_b;                // 0x7c
    i32 impact_effect;               // 0x80
    i32 impact_part;                 // 0x84
    i32 kill_effect;                 // 0x88
    f32 effect_scale;                // 0x8c
    i32 word_84;                     // 0x90
    i32 word_88;                     // 0x94
    f32 float_8c;                    // 0x98
    i32 *lighting_handle;            // 0x9c
    i32 lighting_id;                 // 0xa0
    f32 lifetime;                    // 0xa4
    f32 time_step;                   // 0xa8
    u32 hostility_group;             // 0xac
    AddPartLightData *lighting_data; // 0xb0
    f32 lighting_scale_x;            // 0xb4
    f32 lighting_scale_y;            // 0xb8
    f32 lighting_scale_z;            // 0xbc
    f32 fade_time;                   // 0xc0
    u32 rotation_parameters[6];      // 0xc4
    f32 model_scale;                 // 0xdc
    u8 flicker_flags;                // 0xe0
    u8 pade1[0x3];
};

struct PART_s {
    union {
        numtx_s transform; // 0x00

        struct {
            u8 pad0[0x30];
            nuvec_s position; // 0x30
        };
    };

    numtx_s previous_transform; // 0x40
    nuvec_s velocity;           // 0x80
    nuvec_s collision_min;      // 0x8c
    nuvec_s collision_max;      // 0x98
    nuvec_s impact_position;    // 0xa4
    nuvec_s impact_normal;      // 0xb0
    u8 padbc[0xc];
    nuvec_s previous_position; // 0xc8
    GameObject_s *owner;       // 0xd4
    GameObject_s *recipient;   // 0xd8
    f32 radius;                // 0xdc
    f32 glow_radius;           // 0xe0
    f32 collision_radius;      // 0xe4
    f32 gravity;               // 0xe8
    f32 bounce;                // 0xec
    f32 cutoff_height;         // 0xf0
    f32 time_of_impact;        // 0xf4
    f32 time_step;             // 0xf8
    f32 scale_time;            // 0xfc
    f32 time_remaining;        // 0x100
    f32 initial_time;          // 0x104
    u8 pad108[0x8];
    i32 pickup_data; // 0x110
    u8 pad114[0x2a];
    u16 rotation_y; // 0x13e
    u8 pad140[0x2];
    i16 type; // 0x142
    u8 pad144[0x8];
    struct nuhspecial_s *source_special; // 0x14c

    struct {
        void *scene; // 0x150
        u32 pad[2];
    } special; // 0x150

    u8 pad15c[0xa0];
    i32 kill_effect; // 0x1fc
    u8 pad200[0x14];
    u16 damage; // 0x214
    u8 pad216[0x3a];
};

struct PARTTYPE_s {
    // size 0x198
    char name[16];
    u8 pad10[0x80];
    i16 effect_ids[8]; // 0x90
    u8 pada0[0x8];
    i8 scene_indices[8]; // 0xa8
    i8 variant_count;    // 0xb0
    u8 variant_mode;     // 0xb1
    i8 page;             // 0xb2
    u8 padb3;
    f32 particle_scale;         // 0xb4
    f32 effect_scale;           // 0xb8
    f32 lifetime;               // 0xbc
    f32 lifetime_random;        // 0xc0
    f32 speed;                  // 0xc4
    f32 gravity;                // 0xc8
    f32 emission_rate;          // 0xcc
    f32 bounce;                 // 0xd0
    NUVEC position_random;      // 0xd4
    NUVEC velocity_random;      // 0xe0
    f32 emission_period;        // 0xec
    f32 emission_period_random; // 0xf0
    f32 emission_pause;         // 0xf4
    f32 emission_pause_random;  // 0xf8
    u8 padfc[0x18];
    i32 rotation[3];        // 0x114
    i32 rotation_random[3]; // 0x120
    u32 flags;              // 0x12c
    i32 trail_effects[2];   // 0x130
    f32 trail_rates[2];     // 0x138
    i32 attached_effect;    // 0x140
    i32 impact_effect;      // 0x144
    u8 pad148[0x4];
    char impact_part_name[16]; // 0x14c
    u8 pad15c[0x10];
    i32 impact_part; // 0x16c
    u8 pad170[0x10];
    i32 kill_effect;      // 0x180
    i32 sounds[4];        // 0x184
    u8 sound_modes[4];    // 0x194
    f32 maximum_distance; // 0x198
    NUVEC lighting_scale; // 0x19c
    f32 last_used_time;   // 0x1a8
    u8 pad1ac[0x8];
    i32 unk178;       // 0x1b4
    f32 unk17c;       // 0x1b8
    i32 debris180;    // 0x1bc
    i32 part184;      // 0x1c0
    char name188[16]; // 0x1c4
};

extern struct MagicPartIndy g_unk00ed5a10;
extern u32 partseed;
extern PARTTYPE_s part_types[128];
extern i32 lb1_var_00a37380[32];
extern f32 partglobaltime;
static f32 NuFdiv(f32 a, f32 b);
f32 NuRandFloatSeeded(u32 *seed);
i32 PARTLookupType(char *name);

void NuGScnGetSpecial(struct nuhspecial_s *, struct NUGSCN_s *, int);
typedef void (*NuGScnGetSpecial_fn)(nuhspecial_s *, NUGSCN *, i32);

struct PART_s *FUN_00a830b0(struct MagicPartIndy *, int);
typedef PART_s *(*FUN_00a830b0_fn)(AddPartParams *parameters);

void AddVariableShotPARTEffect(i32, NUVEC *, f32, f32, NUMTX *);
void FUN_00623f10(NUVEC *out, NUVEC *v, NUMTX *m);
void lb1_fn_PlaySfxById(i32 sfx_id, NUVEC *position);

void AddVariableShotPARTEffect(i32 effect_index, NUVEC *position, f32 rate, f32 duration, NUMTX *orientation) {
    PARTTYPE_s *type = &part_types[effect_index];
    f32 interval;
    f32 aligned_time;
    f32 emission_time;
    f32 end_time;
    i32 count;
    if (type->name[0] == 0 || type->emission_rate <= 0.0f) {
        return;
    }
    if (rate <= 0.0f) {
        rate = type->emission_rate;
    }
    if (orientation == NULL) {
        orientation = &numtx_identity;
    }
    if (rate != 0.0f) {
        interval = 1.0f / rate;
    } else {
        interval = 0.0f;
    }
    end_time = partglobaltime + duration;
    emission_time = NuFdiv(partglobaltime, interval);
    count = 0;
    aligned_time = (i32)emission_time * interval;
    emission_time = aligned_time + interval;
    if (emission_time <= end_time) {
        do {
            if (++count >= 100) {
                break;
            }
            AddPartParams params = (*(AddPartParams *)&g_unk00ed5a10);
            NUVEC part_position;
            NUVEC velocity;
            nuhspecial_s special;
            NUMTX matrix;
            i16 angle_x;
            i16 angle_y;
            i16 angle_z;
            i32 variant;
            i32 sound;
            part_position.x = NuRandFloatSeeded(&partseed) * 2.0f * type->position_random.x - type->position_random.x;
            part_position.y = NuRandFloatSeeded(&partseed) * 2.0f * type->position_random.y - type->position_random.y;
            part_position.z = NuRandFloatSeeded(&partseed) * 2.0f * type->position_random.z - type->position_random.z;
            FUN_00623f10(&part_position, &part_position, orientation);
            NuVecAdd(&part_position, &part_position, position);
            params.position = &part_position;
            velocity.x = velocity.z = 0.0f;
            velocity.y = type->speed;
            velocity.x += NuRandFloatSeeded(&partseed) * 2.0f * type->velocity_random.x - type->velocity_random.x;
            velocity.y += NuRandFloatSeeded(&partseed) * 2.0f * type->velocity_random.y - type->velocity_random.y;
            velocity.z += NuRandFloatSeeded(&partseed) * 2.0f * type->velocity_random.z - type->velocity_random.z;
            FUN_00623f10(&velocity, &velocity, orientation);
            params.gravity = type->gravity;
            params.velocity = &velocity;
            params.bounce = type->bounce;
            if (type->variant_count == 0) {
                variant = 0;
            } else if (type->variant_mode == 0 || type->variant_mode == 1) {
                variant = (i32)((f64)NuRandFloatSeeded(&partseed) * 65535.0) % type->variant_count;
            } else {
                variant = 0;
            }
            params.part_id = type->effect_ids[variant];
            if (type->effect_ids[variant] == 9999) {
                params.special = NULL;
            } else if (type->effect_ids[variant] != -1) {
                params.special = &special;
                ((NuGScnGetSpecial_fn)NuGScnGetSpecial)(&special, (NUGSCN *)lb1_var_00a37380[type->scene_indices[variant]], params.part_id);
            }
            params.fade_time = type->lifetime + NuRandFloatSeeded(&partseed) * type->lifetime_random;
            NuMtxSetIdentity(&matrix);
            angle_x =
                (i16)(i32)(NuRandFloatSeeded(&partseed) * 2.0f * type->rotation_random[0] + type->rotation[0] - type->rotation_random[0]);
            angle_y =
                (i16)(i32)(NuRandFloatSeeded(&partseed) * 2.0f * type->rotation_random[1] + type->rotation[1] - type->rotation_random[1]);
            angle_z =
                (i16)(i32)(NuRandFloatSeeded(&partseed) * 2.0f * type->rotation_random[2] + type->rotation[2] - type->rotation_random[2]);
            params.rotation_parameters[0] = type->rotation[0];
            params.rotation_parameters[1] = type->rotation[1];
            params.rotation_parameters[2] = type->rotation[2];
            params.rotation_parameters[3] = type->rotation_random[0];
            params.rotation_parameters[4] = type->rotation_random[1];
            params.rotation_parameters[5] = type->rotation_random[2];
            NuMtxRotateX(&matrix, angle_x);
            NuMtxRotateY(&matrix, angle_y);
            NuMtxRotateZ(&matrix, angle_z);
            matrix.m30 = part_position.x;
            matrix.m31 = part_position.y;
            matrix.m32 = part_position.z;
            params.matrix = &matrix;
            params.flags = type->flags & ~0x60000;
            if (type->trail_effects[0] != -1) {
                params.trail_effect_a = type->trail_effects[0];
                params.flags |= 0x40000;
            }
            if (type->trail_effects[1] != -1) {
                params.trail_effect_b = type->trail_effects[1];
                params.flags |= 0x40000;
            }
            if (type->attached_effect != -1) {
                params.effect_id_5c = type->attached_effect;
                params.flags |= 0x20000;
            }
            params.trail_rate_a = type->trail_rates[0];
            params.trail_rate_b = type->trail_rates[1];
            params.impact_effect = type->impact_effect;
            if (type->impact_part == -1 && type->impact_part_name[0] != 0) {
                type->impact_part = PARTLookupType(type->impact_part_name);
            }
            params.impact_part = type->impact_part;
            params.kill_effect = type->kill_effect;
            params.lighting_scale_x = type->lighting_scale.x;
            params.lighting_scale_y = type->lighting_scale.y;
            params.lighting_scale_z = type->lighting_scale.z;
            ((FUN_00a830b0_fn)FUN_00a830b0)(&params);
            for (sound = 0; sound < 4; ++sound) {
                if (type->sounds[sound] != -1 && type->sound_modes[sound] == 3) {
                    lb1_fn_PlaySfxById(type->sounds[sound], &part_position);
                }
            }
            type->last_used_time = emission_time;
            emission_time += interval;
        } while (emission_time <= end_time);
    }
}
