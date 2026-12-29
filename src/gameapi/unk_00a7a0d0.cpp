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

void AddFiniteShotDebrisEffect2(i32 *handle, i32 effect, NUVEC *position, NUVEC *emitter_momentum, NUVEC *particle_momentum, i32 count);
extern f32 panelglobaltime;
extern f32 globaltime;

typedef struct debris_info_s {
    u8 pad00[0x38];
    f32 clip_extent;          // 0x38
    f32 sound_range;          // 0x3c
    f32 sound_range_override; // 0x40
    u8 pad44[0x2ad];
    i8 time_group; // 0x2f1
    u8 pad2f2[0xee];
    i32 sound_data[12]; // 0x3e0
    u8 pad410[0x18];
} DEBRIS_INFO;

typedef struct debris_key_s DEBRISKEY;

struct debris_key_s {
    u8 pad00[0x184];
    u8 finite; // 0x184
    u8 pad185[0xb];
    NUVEC position; // 0x190
    u8 pad19c[0x18];
    NUVEC emitter_momentum; // 0x1b4
    u8 pad1c0[0x14];
    i32 finite_count;      // 0x1d4
    i16 emission_disabled; // 0x1d8
    u8 pad1da[0x6];
    f32 emission_time;     // 0x1e0
    f32 emission_end_time; // 0x1e4
    u8 pad1e8[0x10d];
    u8 process_collision_sound; // 0x2f5
    u8 pad2f6[0x36];
    f32 cutoff_distance;  // 0x32c
    f32 last_update_time; // 0x330
    f32 emission_epoch;   // 0x334
    u8 pad338[0x8];
};

extern struct debris_key_s *debkeydata;
void AddDebrisEffect(i32 *, i32, f32, f32, f32);
extern struct debris_info_s *debtab[];
void AddDebrisEffect(i32 *handle, i32 effect_index, f32 x, f32 y, f32 z);

struct DebEffectView {
    u8 pad00[0x2f3];
};

extern NUVEC *g_cameraEmitterPos;
extern "C" f32 FUN_0099f140(NUVEC *v0, NUVEC *v1, NUVEC *d);
extern i32 g_unk0109a8b4;
extern f32 debris_render_global_time;
extern f32 debris_render_panel_time;
void SetSfxBitOnByIndex(i32 index);
void PlaySfxByIdEx(i32, NUVEC *, f32, f32);
extern i32 update_debris_enabled;
void DebrisEmitterMomentum(i32, f32, f32, f32);
void DebrisParticleMomentum(i32, f32, f32, f32);

void AddFiniteShotDebrisEffect2(i32 *handle, i32 effect, NUVEC *position, NUVEC *emitter_momentum, NUVEC *particle_momentum, i32 count) {
    i32 sound;
    f32 now;
    f32 offset;
    f32 range;
    f32 volume;
    if (g_unk0109a8b4 != 0 || update_debris_enabled == 0) {
    } else {
        f32 y;
        f32 emission_time;
        y = position->y;
        AddDebrisEffect(handle, effect, position->x, y, position->z);
        if (*handle == -1) {
            return;
        }
        debkeydata[*handle].finite_count = count;
        now = ((DEBRIS_INFO **)(*(struct DebEffectView ***)&debtab))[effect]->time_group == 4 ? globaltime : panelglobaltime;
        debkeydata[*handle].emission_disabled = 0;
        emission_time = debkeydata[*handle].emission_time;
        offset = emission_time - now;
        debkeydata[*handle].emission_time -= offset;
        debkeydata[*handle].emission_end_time -= offset;
        debkeydata[*handle].emission_epoch = debkeydata[*handle].last_update_time;
        debkeydata[*handle].finite = 1;
        debkeydata[*handle].cutoff_distance = g_cameraEmitterPos == NULL ? 0.0f : FUN_0099f140(position, g_cameraEmitterPos, NULL);
        if (debkeydata[*handle].process_collision_sound != 0) {
            volume = 0.0f;
            if (((DEBRIS_INFO **)(*(struct DebEffectView ***)&debtab))[effect]->sound_range_override == 0.0f) {
                if (((DEBRIS_INFO **)(*(struct DebEffectView ***)&debtab))[effect]->sound_range == 0.0f) {
                    range = ((DEBRIS_INFO **)(*(struct DebEffectView ***)&debtab))[effect]->clip_extent;
                } else {
                    range = ((DEBRIS_INFO **)(*(struct DebEffectView ***)&debtab))[effect]->sound_range;
                }
            } else {
                range = ((DEBRIS_INFO **)(*(struct DebEffectView ***)&debtab))[effect]->sound_range_override;
            }
            if (debkeydata[*handle].cutoff_distance < range) {
                for (sound = 0; sound < 4; ++sound) {
                    if (((DEBRIS_INFO **)(*(struct DebEffectView ***)&debtab))[effect]->sound_data[sound * 3] != -1) {
                        SetSfxBitOnByIndex(((DEBRIS_INFO **)(*(struct DebEffectView ***)&debtab))[effect]->sound_data[sound * 3]);
                    }
                }
                volume = (range - debkeydata[*handle].cutoff_distance) / range;
            }
            if (debkeydata[*handle].cutoff_distance < range) {
                for (sound = 0; sound < 4; ++sound) {
                    if (((DEBRIS_INFO **)(*(struct DebEffectView ***)&debtab))[effect]->sound_data[sound * 3] != -1 &&
                        ((DEBRIS_INFO **)(*(struct DebEffectView ***)&debtab))[effect]->sound_data[sound * 3 + 1] == 1) {
                        PlaySfxByIdEx(((DEBRIS_INFO **)(*(struct DebEffectView ***)&debtab))[effect]->sound_data[sound * 3], position,
                                      volume, 1.0f);
                    }
                }
            }
        }
        if (emitter_momentum != NULL) {
            DebrisEmitterMomentum(*handle, emitter_momentum->x, emitter_momentum->y, emitter_momentum->z);
        }
        if (particle_momentum != NULL) {
            DebrisParticleMomentum(*handle, particle_momentum->x, particle_momentum->y, particle_momentum->z);
        }
    }
}

extern i32 update_debris_enabled, g_unk00931fdc;
extern i32 g_unk0109a8b4, globalframes;
extern f32 panelglobaltime, globaltime, debris_render_global_time, debris_render_panel_time;
