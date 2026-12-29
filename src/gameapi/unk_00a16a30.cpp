// from lij1 gameapi/parts_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <string.h>
struct nuvec_s;

typedef struct nuvec_s {
    f32 x; // 0x0
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

typedef struct debris_process_sphere_s {
    u8 pad00[0xc];
    NUVEC momentum; // 0xc
    f32 time;       // 0x18
} DEBRIS_PROCESS_SPHERE;

extern f32 panelglobaltime;
extern f32 globaltime;

typedef struct debris_info_s {
    u8 pad00[0x13];
    u8 disabled; // 0x13
    u8 pad14[0x4];
    f32 emission_start_offset; // 0x18
    u8 pad1c[0x10];
    i8 generator_type;           // 0x2c
    i8 momentum_adjustment_type; // 0x2d
    i8 particle_type;            // 0x2e
    u8 pad2f[0x2c9];
    i8 process_spheres; // 0x2f8
    i8 time_group;      // 0x2f9
    u8 pad2fa[0xee];
    i32 sound_data[12]; // 0x3e8
    u8 pad418[0x18];
} DEBRIS_INFO;

typedef struct debris_key_s DEBRISKEY;
typedef void (*DEBRISMOMENTUMADJUSTER)(struct debris_key_s *, struct debris_info_s *, struct debris_particle_s *);
typedef struct debris_particle_s *(*DEBRISGENERATOR)(struct debris_key_s *, struct debris_info_s *, f32);

struct debris_key_s {
    u8 pad00[0x182];
    i16 effect_index; // 0x182
    u8 finite;        // 0x184
    u8 pad185[0x17];
    NUVEC emission_position;                  // 0x19c
    NUVEC momentum;                           // 0x1a8
    NUVEC emitter_momentum;                   // 0x1b4
    DEBRISGENERATOR generator;                // 0x1c0
    DEBRISMOMENTUMADJUSTER momentum_adjuster; // 0x1c4
    DEBRISKEY *previous;                      // 0x1c8
    DEBRISKEY *next;                          // 0x1cc
    i16 emitter_rotation_x;                   // 0x1d0
    i16 emitter_rotation_y;                   // 0x1d2
    i32 finite_count;                         // 0x1d4
    i16 emission_disabled;                    // 0x1d8
    u8 orientation_flags;                     // 0x1da
    u8 pad1db[0x9];
    f32 emission_end_time;                    // 0x1e4
    DEBRIS_PROCESS_SPHERE process_spheres[8]; // 0x1e8
    i16 sphere_index;                         // 0x2c8
    u8 pad2ca[0x2];
    f32 sphere_next_time; // 0x2cc
    i32 trigger_first;    // 0x2d0
    i32 trigger_second;   // 0x2d4
    f32 switch_variable;  // 0x2d8
    u8 pad2dc[0xc];
    i16 collision_timers[4]; // 0x2e8
    u8 pad2f0[0x12];
    i16 portal_room; // 0x302
    u8 pad304;
    u8 process_collision_sound; // 0x305
    u8 pad306[0x3];
    u8 runtime_created; // 0x309
    u8 custom_facing;   // 0x30a
    u8 pad30b;
    struct NUGSCN_s *gscene; // 0x30c

    union { // size 0x4
        f32 orientation_dirty;
        f32 clip_radius;
    }; // 0x300

    u8 pad314[0x18];
    f32 cutoff_distance;  // 0x32c
    f32 last_update_time; // 0x330
    f32 emission_epoch;   // 0x334
    u16 render_priority;  // 0x338
    u8 pad33a[0x2];
    void *user_data; // 0x33c
};

void DebrisReflectionOrientation(i32, i16, i16, f32, f32);
void DebrisEmitterOrientation(i32, i16, i16, i16);
void DebrisOrientation(i32, i16, i16);
extern struct debris_key_s *debkeydata;
void AddDebrisEffect(i32 *, i32, f32, f32, f32);
extern i32 debinf_count;
i32 DebAlloc(void);
void DebrisStartOffset(i32, f32);
void DebrisEmitterPos(i32, f32, f32, f32);
extern struct debris_info_s *debtab[];
extern DEBRISGENERATOR gensorttab[13];
extern DEBRISMOMENTUMADJUSTER gencodetab[7];
extern struct debris_key_s *debris_keystack;

static inline void DebrisSetTriggerInline(i32 handle, i32 first, i32 second, f32 third) {
    if (handle != -1) {
        debkeydata[handle].trigger_first = first;
        debkeydata[handle].trigger_second = second;
        debkeydata[handle].switch_variable = third;
    }
}

static inline void AddDebrisEffectToStackInline(DEBRISKEY *key) {
    if (((DEBRISKEY *)(*(struct DebrisKeyView **)&debris_keystack)) != NULL) {
        ((DEBRISKEY *)(*(struct DebrisKeyView **)&debris_keystack))->next = key;
    }
    key->previous = ((DEBRISKEY *)(*(struct DebrisKeyView **)&debris_keystack));
    (*(struct DebrisKeyView **)&debris_keystack) = (DebrisKeyView *)key;
}

void AddDebrisEffect(i32 *handle, i32 effect_index, f32 x, f32 y, f32 z) {
    i32 i;
    DEBRIS_INFO *effect;
    i32 newly_allocated;
    i32 key_index;
    f32 now;
    newly_allocated = 0;
    if (effect_index == -1 || effect_index == 0 || effect_index >= debinf_count) {
        return;
    }
    effect = ((DEBRIS_INFO **)(*(struct DebEffectView ***)&debtab))[effect_index];
    if (effect == NULL) {
        return;
    }
    if (effect->disabled != 0) {
        return;
    }

    if (*handle == -1) {
        *handle = DebAlloc();
        newly_allocated = 1;
    }
    key_index = *handle;
    if (key_index == -1) {
        return;
    }

    now = effect->time_group == 4 ? globaltime : panelglobaltime;
    debkeydata[key_index].effect_index = (i16)(effect_index);
    debkeydata[key_index].finite = 0;
    DebrisStartOffset(key_index, effect->emission_start_offset);
    debkeydata[key_index].generator = gensorttab[effect->generator_type];
    debkeydata[key_index].momentum_adjuster = gencodetab[effect->momentum_adjustment_type];
    debkeydata[key_index].finite_count = 0;
    debkeydata[key_index].emitter_rotation_x = 0;
    debkeydata[key_index].emitter_rotation_y = 0;
    debkeydata[key_index].sphere_index = 0;
    debkeydata[key_index].sphere_next_time = 0.0f;
    for (i = 0; i < ((DEBRIS_INFO **)(*(struct DebEffectView ***)&debtab))[effect_index]->process_spheres; ++i) {
        debkeydata[key_index].process_spheres[i].time = -1.0f;
    }
    debkeydata[key_index].emission_position.x = 0.0f;
    debkeydata[key_index].emission_position.y = 0.0f;
    debkeydata[key_index].emission_position.z = 0.0f;
    debkeydata[key_index].momentum.x = 0.0f;
    debkeydata[key_index].momentum.y = 0.0f;
    debkeydata[key_index].momentum.z = 0.0f;
    debkeydata[key_index].emitter_momentum.x = 0.0f;
    debkeydata[key_index].emitter_momentum.y = 0.0f;
    debkeydata[key_index].emitter_momentum.z = 0.0f;
    debkeydata[key_index].portal_room = -1;
    debkeydata[key_index].orientation_flags = 7;
    debkeydata[key_index].gscene = NULL;
    debkeydata[key_index].orientation_dirty = 0.0f;
    debkeydata[key_index].cutoff_distance = 999999.0f;
    debkeydata[key_index].process_collision_sound = 0;
    debkeydata[key_index].last_update_time = now;
    debkeydata[key_index].runtime_created = 1;
    debkeydata[key_index].user_data = NULL;
    debkeydata[key_index].custom_facing = 0;
    if (debkeydata[key_index].emission_end_time < now) {
        debkeydata[key_index].emission_epoch = debkeydata[key_index].emission_end_time;
    } else {
        debkeydata[key_index].emission_epoch = now;
    }
    debkeydata[key_index].emission_disabled = 0;

    switch (effect->particle_type) {
        case 3:
            debkeydata[key_index].render_priority = 40000;
            break;
        case 7:
            debkeydata[key_index].render_priority = 20000;
            break;
        case 2:
            debkeydata[key_index].render_priority = 50000;
            break;
        default:
            debkeydata[key_index].render_priority = 30000;
            break;
    }
    for (i = 0; i < 4; ++i) {
        debkeydata[key_index].collision_timers[i] = 9999;
        if (effect->sound_data[i * 3] != -1) {
            if (effect->sound_data[i * 3 + 1] == 4 || effect->sound_data[i * 3 + 1] == 3) {
                debkeydata[key_index].collision_timers[i] = 1;
            }
            debkeydata[key_index].process_collision_sound = 1;
        }
    }
    DebrisEmitterPos(key_index, x, y, z);
    DebrisEmitterOrientation(key_index, 0, 0, 0);
    DebrisOrientation(key_index, 0, 0);
    DebrisReflectionOrientation(key_index, 0, 0, 0, 0.9f);
    DebrisSetTriggerInline(key_index, 0, -1, 0);
    if (newly_allocated) {
        AddDebrisEffectToStackInline(debkeydata + key_index);
    }
}

struct DebrisKeyView {
    u8 pad00[0x1c8];
    DebrisKeyView *previous; // 0x1c8
};

struct DebEffectView {
    u8 pad00[0x2f3];
};

extern i32 freeDmaDebType;
extern f32 debris_render_global_time;
extern f32 debris_render_panel_time;
extern f32 panelglobaltime, globaltime, debris_render_global_time, debris_render_panel_time;
extern i32 g_unk00932180, freeDmaDebType, g_unk00a23ff8, debinf_count;
