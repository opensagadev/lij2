// from lb1 gameapi/unk_00584780.cpp

#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec4.h"
#include "addpart_unk.h"
#include "gameobject_unk.h"
#include <float.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

struct PARTTYPE_s {             // size 0x1bc
    char name[16];              // 0x000
    char object_names[8][16];   // 0x010
    i16 effect_ids[8];          // 0x090
    i8 effect_pages[8];         // 0x0a0
    i8 scene_indices[8];        // 0x0a8
    i8 variant_count;           // 0x0b0
    u8 variant_mode;            // 0x0b1
    i8 page;                    // 0x0b2
    u8 effect_list;             // 0x0b3
    f32 particle_scale;         // 0x0b4
    f32 effect_scale;           // 0x0b8
    f32 lifetime;               // 0x0bc
    f32 lifetime_random;        // 0x0c0
    f32 speed;                  // 0x0c4
    f32 gravity;                // 0x0c8
    f32 emission_rate;          // 0x0cc
    f32 bounce;                 // 0x0d0
    NUVEC position_random;      // 0x0d4
    NUVEC velocity_random;      // 0x0e0
    f32 emission_period;        // 0x0ec
    f32 emission_period_random; // 0x0f0
    f32 emission_pause;         // 0x0f4
    f32 emission_pause_random;  // 0x0f8
    i32 rotation[3];            // 0x0fc
    i32 rotation_random[3];     // 0x108
    u32 flags;                  // 0x114
    i32 trail_effects[2];       // 0x118
    f32 trail_rates[2];         // 0x120
    i32 attached_effect;        // 0x128
    i32 impact_effect;          // 0x12c
    i32 impact_part;            // 0x130
    char impact_part_name[16];  // 0x134
    i32 kill_effect;            // 0x144
    i32 sounds[4];              // 0x148
    u8 sound_modes[4];          // 0x158
    f32 maximum_distance;       // 0x15c
    NUVEC lighting_scale;       // 0x160
    f32 last_used_time;         // 0x16c
    f32 scale;                  // 0x170
    u32 source_type;            // 0x174
    i32 unk178;                 // 0x178
    f32 unk17c;                 // 0x17c
    i32 debris180;              // 0x180
    i32 part184;                // 0x184
    char name188[16];           // 0x188
};

struct PART_EMIT {       // size 0x6c
    NUVEC position;      // 0x00
    i32 effect_id;       // 0x0c
    char name[16];       // 0x10
    f32 time_20;         // 0x20
    f32 time_24;         // 0x24
    f32 time_28;         // 0x28
    i16 rotation_2c;     // 0x2c
    i16 rotation_2e;     // 0x2e
    i16 rotation_30;     // 0x30
    i8 page;             // 0x32
    u8 variant;          // 0x33
    i32 shots_remaining; // 0x34
    f32 time_38;         // 0x38
    u8 enabled;          // 0x3c
    u8 state;            // 0x3d
    u8 unknown_3e;       // 0x3e
    u8 unknown_3f;       // 0x3f
    f32 camera_distance; // 0x40
    i16 trigger_type;    // 0x44
    i16 trigger_id;      // 0x46
    i32 instance_id;     // 0x48
    i32 trailing_state_words[8];
    u8 pad_end[0x84]; // 0x4c
};

#include "../nu2api/nu3d/nulightstate_unk.h"
extern PARTTYPE_s part_types[128];
extern PART_EMIT part_emits[40];
extern f32 partglobaltime;
extern i32 g_unk00a37410;
extern i32 part_emits_used;
i32 AddFiniteShotPART(i32 effect, nuvec_s *position, i32 count);

void FUN_009b02d0(i32 index, f32 scale);

// from saga-pc gameapi/objectsall.cpp
void edpartDestroy(i32 index) {
    if (part_emits[index].effect_id != -1) {
        --part_emits_used;
        part_emits[index].effect_id = -1;
    }
}

i32 CreateScaledPARTEffect(i32, f32);

// from saga gameapi/objectsall.cpp
i32 CreateScaledPARTEffect(i32 effect_index, f32 requested_scale) {
    i32 closest_index;
    i32 i;
    i32 result = 0;
    f32 ratio;
    f32 closest_distance;
    if (effect_index < 0) {
        return -1;
    }
    if (effect_index >= 128) {
        return -1;
    }
    if (part_types[effect_index].effect_ids[0] == -1) {
        return -1;
    }
    if (part_types[effect_index].scale != 1.0f) {
        effect_index = part_types[effect_index].source_type;
        if (part_types[effect_index].effect_ids[0] == -1) {
            return -1;
        }
    }
    if (requested_scale == 1.0f) {
        result = effect_index;
    }
    if (requested_scale < 0.01f) {
        requested_scale = 0.01f;
    }

    if (result == 0) {
        ratio = requested_scale / part_types[effect_index].scale;
        if (ratio <= 1.0f) {
            ratio = 1.0f - ratio;
        } else {
            ratio = ratio - 1.0f;
        }
        closest_index = effect_index;
        closest_distance = ratio;
        for (i = 0; i < 128; ++i) {
            if (part_types[i].effect_ids[0] != -1 && part_types[i].source_type == (u32)effect_index) {
                ratio = requested_scale / part_types[i].scale;
                ratio = ratio <= 1.0f ? 1.0f - ratio : ratio - 1.0f;
                if (ratio < closest_distance) {
                    closest_index = i;
                    closest_distance = ratio;
                }
            }
        }
        if (closest_index != 0 && closest_distance < 1.1f) {
            result = closest_index;
        } else {
            for (i = 0; i < 128; ++i) {
                PARTTYPE_s *scaled;
                PARTTYPE_s *source;
                if (part_types[i].effect_ids[0] != -1) {
                    continue;
                }
                source = &part_types[effect_index];
                scaled = &part_types[i];
                *scaled = *source;
                FUN_009b02d0(i, requested_scale);
                part_types[i].last_used_time = partglobaltime;
                part_types[i].scale = requested_scale;
                part_types[i].source_type = effect_index;
                if (strlen(source->name) <= 12) {
                    sprintf(scaled->name, "%s%03d", source->name, i);
                } else {
                    char shortened[16];
                    sprintf(shortened, "%s", source->name);
                    shortened[12] = '\0';
                    sprintf(scaled->name, "%s%03d", shortened, i);
                }
                ++g_unk00a37410;
                result = i;
                break;
            }
            if (result == 0) {
                result = closest_index;
            }
        }
    }
    return result;
}

// from lij1 gameapi/unk_0057a8f0.cpp
#include <xmmintrin.h>

struct PARTTYPE_sLij1 {
    // size 0x1bc
    char name[16];
    u8 pad10[0x80];
    i16 effect_ids[8]; // 0x90
    u8 pada0[0x44];
    f32 emission_rate; // 0xe4
    u8 pade8[0x1c];
    f32 emission_period;        // 0x104
    f32 emission_period_random; // 0x108
    u8 pad10c[0x7c];
    f32 last_used_time; // 0x188
    f32 scale;          // 0x18c
    u32 source_type;    // 0x190
    u8 pad194[0x28];
};

extern f32 partglobaltime;
extern struct PARTTYPE_s part_types[];
extern i32 g_unk0109b3bc;
extern i32 part_emits_used;

struct PARTEMIT_s {
    u8 pad00[0x14];
    f32 time_20; // 0x14
    f32 time_24; // 0x18
    f32 time_28; // 0x1c
    u8 pad20[0x8];
    i32 shots_remaining; // 0x28
    u8 pad2c[0xc4];
};

extern PARTEMIT_s part_slots[40];
extern i32 g_unk010a3fd0;
extern i32 g_unk010a3fd4;

void FUN_009ed6a0(void) {
    g_unk010a3fd4++;
    if (g_unk010a3fd4 > 5) {
        i32 idx = g_unk010a3fd0;
        g_unk010a3fd4 = 0;
        if (((PARTTYPE_sLij1 *)&part_types)[idx].effect_ids[0] != -1) {
            if (partglobaltime > ((PARTTYPE_sLij1 *)&part_types)[idx].last_used_time + 5.0) {
                if (((PARTTYPE_sLij1 *)&part_types)[idx].scale != 1.0f) {
                    i32 used = part_emits_used;
                    char *s = (char *)part_slots;
                    while ((i32)s < (i32)&part_slots[40]) {
                        i32 e = *(i32 *)s;
                        if (e == idx && e != -1) {
                            *(i32 *)s = -1;
                            used--;
                        }
                        s += 0xf0;
                    }
                    g_unk0109b3bc--;
                    part_emits_used = used;
                    ((PARTTYPE_sLij1 *)&part_types)[idx].name[0] = 0;
                    ((PARTTYPE_sLij1 *)&part_types)[idx].effect_ids[0] = -1;
                }
            }
        }
        idx++;
        g_unk010a3fd0 = idx;
        if (idx >= 0x80) {
            g_unk010a3fd0 = 0;
        }
    }
}

// from lij1 gameapi/unk_0057a8f0.cpp
struct nuvec_sLij1_9ed9c0;

typedef struct nuvec_sLij1_9ed9c0 {
    u8 pad00[0xc];
} NUVECLij1_9ed9c0;

struct PARTTYPE_sLij1_9ed9c0 {
    // size 0x1bc
    char name[16];
    u8 pad10[0x80];
    i16 effect_ids[8]; // 0x90
    u8 pada0[0x44];
    f32 emission_rate; // 0xe4
    u8 pade8[0x1c];
    f32 emission_period;        // 0x104
    f32 emission_period_random; // 0x108
    u8 pad10c[0x7c];
    f32 last_used_time; // 0x188
    f32 scale;          // 0x18c
    u32 source_type;    // 0x190
    u8 pad194[0x28];
};

extern u32 partseed;
extern f32 partglobaltime;
extern PARTTYPE_sLij1_9ed9c0 g_unk01067d60[128];
f32 NuRandFloatSeeded(u32 *seed);
extern PARTEMIT_s part_slots[40];
i32 AddPARTEffect(i32 effect, nuvec_sLij1_9ed9c0 *position);

i32 AddFiniteShotPART(i32 effect, struct nuvec_s *position_, i32 count) {
    nuvec_sLij1_9ed9c0 *position = (nuvec_sLij1_9ed9c0 *)position_;
    if (effect == -1) {
        return effect;
    }
    if (((PARTTYPE_sLij1_9ed9c0 *)&part_types)[effect].effect_ids[0] == -1) {
        return -1;
    }
    i32 index = AddPARTEffect(effect, position);
    if (index != -1) {
        part_slots[index].shots_remaining = count;
        part_slots[index].time_24 = partglobaltime;
        part_slots[index].time_28 = partglobaltime + ((PARTTYPE_sLij1_9ed9c0 *)&part_types)[effect].emission_period +
                                    NuRandFloatSeeded(&partseed) * ((PARTTYPE_sLij1_9ed9c0 *)&part_types)[effect].emission_period_random;
        part_slots[index].time_20 = partglobaltime - 1.0f / ((PARTTYPE_sLij1_9ed9c0 *)&part_types)[effect].emission_rate;
    }
    return index;
}

i32 AddScaledFiniteShotPART(i32 effect, nuvec_s *position, i32 count, f32 scale) {
    i32 scaled = CreateScaledPARTEffect(effect, scale);
    if (scaled != -1) {
        return AddFiniteShotPART(scaled, position, count);
    }
    return -1;
}
