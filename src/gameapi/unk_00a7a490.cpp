// from lij1 gameapi/parts_unk.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

extern "C" f32 FUN_0099f140(NUVEC *v0, NUVEC *v1, NUVEC *dist);
struct nuvec_s;
extern f32 globaltime;
extern f32 panelglobaltime;

typedef struct debris_info_s {
    u8 pad00[0x38];
    f32 clip_extent;          // 0x38
    f32 sound_range;          // 0x3c
    f32 sound_range_override; // 0x40
    u8 pad44[0x3a4];
    i32 sound_data[12]; // 0x3e8
    u8 pad418[0x18];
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
    DEBRISKEY *next;     // 0x1cc
    u8 pad1d0[0x8];
    i16 emission_disabled; // 0x1d8
    u8 pad1da[0x6];
    f32 emission_time;     // 0x1e0
    f32 emission_end_time; // 0x1e4
    u8 pad1e8[0xe8];
    i32 trigger_first;  // 0x2d0
    i32 trigger_second; // 0x2d4
    u8 pad2d8[0x2d];
    u8 process_collision_sound; // 0x305
    u8 pad306[0x26];
    f32 cutoff_distance; // 0x32c
    u8 pad330[0x4];
    f32 emission_epoch; // 0x334
    u8 pad338[0x8];
};

void DebrisStartOffsetEx(struct debris_key_s *, f32);
extern struct debris_info_s *debtab[];

struct DebEffectView {
    u8 pad00[0x2f3];
};

struct DebKeyView2 {
    u8 pad00[0x182];
    i16 effect_index; // 0x182
    u8 finite;        // 0x184
    u8 pad185[0x43];
    DebKeyView2 *previous; // 0x1c8
    u8 pad1cc[0x160];
};

extern struct debris_key_s *debris_keystack;
extern NUVEC *g_cameraEmitterPos;
extern f32 debris_render_global_time;
extern f32 debris_render_panel_time;
extern char g_credits_flags[];
void SetSfxBitOnByIndex(i32 index);
void lij1_fn_PlaySfxByIdEx(i32, NUVEC *, f32, f32);

void DebrisProcessTriggers(void) {
    i32 last_switch_change;
    DEBRIS_INFO *effect;
    DEBRISKEY *next;
    f32 shift;
    f32 range;
    f32 volume;
    DEBRISKEY *key;
    i32 i;
    i32 switch_changes[32][2];
    last_switch_change = -1;
    for (key = (DEBRISKEY *)(*(DebKeyView2 **)&debris_keystack); key != NULL; key = next) {
        next = key->previous;
        effect = ((DEBRIS_INFO **)(*(struct DebEffectView ***)&debtab))[key->effect_index];
        switch (key->trigger_first) {
            case 1:
                if (key->finite == 2) {
                    continue;
                }
                if (key->trigger_second != -1) {
                    switch (((u8 *)&g_credits_flags)[key->trigger_second]) {
                        case 0:
                            key->finite = 0;
                            break;
                        case 1:
                            key->finite = 1;
                            break;
                        case 2:
                            last_switch_change = (last_switch_change + 1) & 31;
                            switch_changes[last_switch_change][1] = 3;
                            key->finite = 2;
                            switch_changes[last_switch_change][0] = key->trigger_second;
                            break;
                        case 3:
                            last_switch_change = (last_switch_change + 1) & 31;
                            switch_changes[last_switch_change][1] = 0;
                            switch_changes[last_switch_change][0] = key->trigger_second;
                            break;
                        case 4:
                            last_switch_change = (last_switch_change + 1) & 31;
                            switch_changes[last_switch_change][1] = 0;
                            key->finite = 2;
                            switch_changes[last_switch_change][0] = key->trigger_second;
                            break;
                    }
                }
                if (key->finite != 2) {
                    continue;
                }
                DebrisStartOffsetEx(key, 0.0f);
                key->emission_disabled = 0;
                shift = key->emission_time - globaltime;
                key->emission_time -= shift;
                key->emission_end_time -= shift;
                key->emission_epoch = globaltime;
                if (key->process_collision_sound == 0) {
                    continue;
                }
                volume = 0.0f;
                key->cutoff_distance = g_cameraEmitterPos == NULL ? 0.0f : FUN_0099f140(&key->position, g_cameraEmitterPos, NULL);
                range = effect->sound_range_override == 0.0f ? (effect->sound_range == 0.0f ? effect->clip_extent : effect->sound_range)
                                                             : effect->sound_range_override;
                if (range > key->cutoff_distance) {
                    for (i = 0; i < 4; ++i) {
                        if (effect->sound_data[i * 3] != -1) {
                            SetSfxBitOnByIndex(effect->sound_data[i * 3]);
                        }
                    }
                    volume = (range - key->cutoff_distance) / range;
                }
                if (range > key->cutoff_distance) {
                    {
                        i32 sound_index;
                        for (sound_index = 0; sound_index < 4; ++sound_index) {
                            if (effect->sound_data[sound_index * 3] != -1 && effect->sound_data[sound_index * 3 + 1] == 1) {
                                lij1_fn_PlaySfxByIdEx(effect->sound_data[sound_index * 3], &key->position, volume, 1.0f);
                            }
                        }
                    }
                }
                break;
        }
    }
    for (i = 0; i <= last_switch_change; ++i) {
        ((u8 *)&g_credits_flags)[switch_changes[i][0]] = (u8)switch_changes[i][1];
    }
}

extern f32 globaltime, panelglobaltime, debris_render_global_time, debris_render_panel_time;
