// from lij1 gameapi/parts_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <string.h>

static f32 NuFdiv(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) {
        return 0.0f;
    }
    return a / b;
}

typedef struct debris_process_sphere_s {
    u8 pad00[0x18];
    f32 time; // 0x18
} DEBRIS_PROCESS_SPHERE;

extern f32 globaltime;
extern f32 panelglobaltime;

struct debris_particle_s {
    u8 pad00[0x20];
};

typedef struct debris_particle_s DEBRISPARTICLE;

typedef struct debris_info_s {
    u8 pad00[0x14];
    i16 max_particles; // 0x14
    i16 frequency;     // 0x16
    u8 pad18[0x8c];
    f32 particle_lifetime; // 0xa4
    u8 pada8[0x249];
    i8 time_group; // 0x2f1
    u8 pad2f2[0x6];
    i8 process_spheres; // 0x2f8
    u8 pad2f9[0x3];
    f32 thinning; // 0x2fc
    u8 pad300[0x130];
} DEBRIS_INFO;

typedef struct debris_key_s DEBRISKEY;
typedef struct debris_particle_s *(*DEBRISGENERATOR)(struct debris_key_s *, struct debris_info_s *, f32);

struct debris_key_s {
    u8 pad00[0x180];
    i16 allocated_chunk_count; // 0x180
    i16 effect_index;          // 0x182
    u8 finite;                 // 0x184
    u8 pad185[0x7];
    i16 previous_allocated_chunk_count; // 0x18c
    u8 pad18e[0x32];
    DEBRISGENERATOR generator; // 0x1c0
    u8 pad1c4[0x1c];
    f32 emission_time; // 0x1e0
    u8 pad1e4[0x4];
    DEBRIS_PROCESS_SPHERE process_spheres[8]; // 0x1e8
    u8 pad2c8[0x5c];
    f32 emission_epoch; // 0x324
    u8 pad328[0x18];
};

struct DsKey {
    u8 pad00[0x182];
    u16 effect_index; // 0x182
    u8 pad184[0x1ac];
};

struct DsEff {
    u8 pad00[0x3e0];
};

extern struct debris_key_s debkeydata[];
extern struct debris_info_s *debtab[];
void DebReAlloc(debris_key_s *key, i32 particle_count);
extern f32 g_unklb1x008513fc;
extern f32 g_debrisSetterF32;
extern f32 debris_thinning_level;
extern i32 forced_debris_thinning;
f32 FUN_00963c20(f32 a, f32 b);
f32 NuFmax(f32 a, f32 b);
void DebrisProcessSpheres(DEBRISPARTICLE *particle, f32 time, DEBRIS_INFO *effect, DEBRISKEY *key, i32 finite);

void FUN_00a16ed0(i32 handle, f32 duration) {
    if (duration < 0.0f || handle == -1) {
        return;
    }
    DEBRISKEY *key = (DEBRISKEY *)(*(DsKey **)&debkeydata) + handle;
    DEBRIS_INFO *effect = ((DEBRIS_INFO **)(*(DsEff ***)&debtab))[key->effect_index];
    if (effect->frequency == 0.0) {
        return;
    }
    if (duration == 0.0f) {
        duration = effect->particle_lifetime;
    }
    f32 end_time;
    f32 emission_time;
    if (effect->time_group == 4) {
        end_time = panelglobaltime + g_debrisSetterF32;
        emission_time = panelglobaltime - duration;
    } else {
        end_time = globaltime + g_debrisSetterF32;
        emission_time = globaltime - duration;
    }
    // Set only when chunks are (re)allocated, yet read below either way.
    f32 thin;
    if (key->previous_allocated_chunk_count == 0) {
        thin = forced_debris_thinning != 0 ? debris_thinning_level : FUN_00963c20(effect->thinning, debris_thinning_level);
        f32 frequency = (f32)effect->frequency;
        if (NuFdiv(frequency, thin) < g_unklb1x008513fc) {
            thin = NuFmax(1.0f, NuFdiv(frequency, g_unklb1x008513fc));
        }
        DebReAlloc(key, (i32)NuFdiv((f32)effect->max_particles, thin));
    }
    key->finite = 1;
    if (key->allocated_chunk_count <= 0) {
        return;
    }
    f32 interval = 1.0f / ((f32)effect->frequency / thin);
    key->emission_epoch = emission_time;
    f32 time = emission_time + interval;
    i32 count = 0;
    while (time < end_time && ++count < 1000) {
        DEBRISPARTICLE *particle = key->generator(key, effect, time);
        if (effect->process_spheres != 0 && particle != 0) {
            DebrisProcessSpheres(particle, time, effect, key, 0);
        }
        time = key->emission_epoch + interval;
    }
}

extern f32 debris_render_global_time;
extern f32 debris_render_panel_time;
extern f32 globaltime, panelglobaltime, debris_render_global_time, debris_render_panel_time;
