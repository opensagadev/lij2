// from lij1 gameapi/parts_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <string.h>
struct nuvec_s;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

typedef struct edanim_param_s {
    // size 0x2d4
    i32 instance_id;
    u8 pad04[0x4];
    i32 sound_count; // 0x8
    u8 pad0c[0x194];
    char sound_names[8][16]; // 0x180
    i32 sound_ids[8];        // 0x200
    i32 sound_flags[8];      // 0x220
    f32 sound_values[8];     // 0x240
    u8 pad280[0x78];
} EDANIM_PARAM;

extern EDANIM_PARAM g_unk010841b4[64];
extern i32 edanim_nearest_param_id;

typedef struct debris_info_s {
    u8 pad00[0x14];
    i16 max_particles; // 0x14
    i16 frequency;     // 0x16
    u8 pad18[0x4];
    f32 emission_period;        // 0x1c
    f32 emission_period_random; // 0x20
    f32 emission_pause;         // 0x24
    u8 pad28[0x7c];
    f32 particle_lifetime; // 0xa4
    u8 pada8[0x252];
    u8 collision_flags; // 0x2fa
    u8 pad2fb[0x11d];
    i8 trail_count; // 0x418
    u8 pad419[0x17];
} DEBRIS_INFO;

typedef struct debris_key_s DEBRISKEY;

struct debris_key_s {
    u8 pad00[0x182];
    i16 effect_index; // 0x182
    u8 finite;        // 0x184
    u8 pad185[0xb];
    NUVEC position; // 0x190
    u8 pad19c[0x2c];
    DEBRISKEY *previous; // 0x1c8
    u8 pad1cc[0x16e];
    i16 allocation_index; // 0x33a
    u8 pad33c[0x4];
};

typedef struct edpp_particle_s {
    // size 0x58
    NUVEC position;
    i32 effect_index; // 0xc
    i32 instance_id;  // 0x10
    u8 pad14[0x48];
} EDPP_PARTICLE;

extern struct debris_key_s *debkeydata;
extern EDPP_PARTICLE edpp_ptls[512];
void edanimSoundPlace(i32 sound_index, NUVEC *position);
extern i32 edanim_sound_type;
extern struct debris_info_s *debtab[];

struct DsKey {
    u8 pad00[0x182];
    u16 effect_index; // 0x182
    u8 pad184[0xc];
    NUVEC position; // 0x190
    u8 pad19c[0x194];
};

void DebReAlloc(debris_key_s *key, i32 particle_count);

struct DebEffectView {
    u8 pad00[0x2fa];
    u8 collision_flags; // 0x2fa
};

void edanimSoundCreate(NUVEC *position) {
    i32 index = g_unk010841b4[edanim_nearest_param_id].sound_count;
    if (index != 8 && edanim_sound_type != -1) {
        edanimSoundPlace(index, position);
        g_unk010841b4[edanim_nearest_param_id].sound_ids[index] = edanim_sound_type;
        g_unk010841b4[edanim_nearest_param_id].sound_flags[index] = 1;
        strcpy(g_unk010841b4[edanim_nearest_param_id].sound_names[index], NULL);
        g_unk010841b4[edanim_nearest_param_id].sound_values[index] = 50.0f;
        ++g_unk010841b4[edanim_nearest_param_id].sound_count;
    }
}

extern "C" const f64 ActionSnapWeightedRandomZero;

void UpdateTotalPtls(DEBRIS_INFO *effect) {
    f32 active = 0.0f;
    f32 elapsed = 0.0f;
    if (effect->particle_lifetime > ActionSnapWeightedRandomZero) {
        f64 emission = (f64)effect->emission_period_random + effect->emission_period;
        do {
            f32 remaining = effect->particle_lifetime - elapsed;
            if (remaining < emission) {
                active += remaining;
                elapsed += remaining;
            } else {
                active += emission;
                elapsed += emission;
            }
            remaining = effect->particle_lifetime - elapsed;
            if (remaining < effect->emission_pause) {
                elapsed += remaining;
            } else {
                elapsed += effect->emission_pause;
            }
        } while (elapsed < effect->particle_lifetime);
    }
    f32 ratio = active / elapsed;
    effect->max_particles = (i16)(i32)(effect->frequency * ratio * effect->particle_lifetime);
    if (effect->max_particles < 1) {
        effect->max_particles = 1;
    }
    effect->max_particles = (i16)(effect->max_particles * (i16)(effect->trail_count + 1));
    for (i32 i = 0; i < 512; ++i) {
        i32 id = edpp_ptls[i].instance_id;
        if (id != -1 && id != 99999) {
            if (((DEBRIS_INFO **)(*(struct DebEffectView ***)&debtab))[debkeydata[id].effect_index] == effect) {
                DebReAlloc((debris_key_s *)((DsKey *)&debkeydata[id]), effect->max_particles);
            }
        }
    }
}
