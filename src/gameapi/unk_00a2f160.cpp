// from lb1 gameapi/sfx_unk.cpp

#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numusic/debris_types.h"
#include "../nu2api/numusic/numusic_types.h"
#include "../nu2api/numusic/sfx_id.h"
#include "anim_unk.h"
#include "basething_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include <stdio.h>
#include <string.h>
void AddVariableShotDebrisEffectTimed5(i32, NUVEC *, NUVEC *, NUVEC *, i32, f32, NUMTX *, NUMTX *, u16, i8);

i32 CreateScaledEffect(i32 effect_index, f32 requested_scale);

void AddVariableShotDebrisEffectTimed5(i32 effect_index, NUVEC *position, NUVEC *momentum, NUVEC *position_delta, i32 count, f32 duration,
                                       NUMTX *emitter_orientation, NUMTX *particle_orientation, u16 render_priority, i8 timed_flags);

void AddVariableShotDebrisEffectTimed1(i32, NUVEC *, i32, f32, i16, i16, NUMTX *);

i32 CreateScaledEffect(i32, f32);

void AddVariableShotDebrisEffectTimed3(i32 effect, NUVEC *position, NUVEC *momentum, i32 count, f32 time, NUMTX *emitter_orientation,
                                       NUMTX *particle_orientation);

struct nuvec_s;
extern nuvec_s APIObjectZeroMomentumPC;
void AddVariableShotDebrisEffectTimed1(i32 effect, NUVEC *position, i32 count, f32 time, i16 z_rotation, i16 y_rotation,
                                       NUMTX *particle_orientation);

// from lij1 gameapi/sfx_unk.cpp
#include <xmmintrin.h>
extern f32 panelglobaltime;
extern f32 globaltime;

typedef struct debris_info_sLij1 {
    // size 0x428
    char name[16];
    u8 pad10[0x2a0];
    struct debris_part_header_s *native_data; // 0x2b0
    f32 last_render_time;                     // 0x2b4
    u8 pad2b8[0x41];
    i8 time_group; // 0x2f9
    u8 pad2fa[0xde];
    i16 particle_keys[8]; // 0x3d8
    u8 pad3e8[0x44];
    i32 base_effect_index; // 0x42c
    f32 scale;             // 0x430
} DEBRIS_INFOLij1;

extern i32 debinf_count;
extern struct debris_info_s *debtab[];
struct DebScale;
extern DebScale *debscale;
extern i32 EDPP_SCALE_TYPES;
extern i32 edpp_types_used;
extern DEBRIS_INFOLij1 *effecttypes;

typedef struct DebScale {
    i32 base_effect_index;   // 0x0
    i32 scaled_effect_index; // 0x4
    f32 scale;               // 0x8
} DebScale;

extern "C" void lij1_fn_0054e1a0(const char *fmt, ...);
void DebrisReScale(i32 effect_index, f32 scale);

i32 CreateScaledEffect(i32 effect_index, f32 requested_scale) {
    i32 i;
    i32 result;
    i32 closest_index;
    f32 ratio;
    f32 distance;
    f32 closest_distance;
    char shortened[16];
    i32 scans;
    result = 0;
    scans = 0;
    if (effect_index < 1) {
        return -1;
    }
    if (effect_index > debinf_count) {
        return -1;
    }
    if ((*(DEBRIS_INFOLij1 ***)&debtab)[effect_index] == NULL) {
        return -1;
    }
    if ((*(DEBRIS_INFOLij1 ***)&debtab)[effect_index]->scale != 1.0f) {
        effect_index = (*(DEBRIS_INFOLij1 ***)&debtab)[effect_index]->base_effect_index;
        if ((*(DEBRIS_INFOLij1 ***)&debtab)[effect_index] == NULL) {
            return -1;
        }
    }
    if (requested_scale > (f64)0.9f && requested_scale < 1.1f) {
        result = effect_index;
    }
    if (requested_scale < 0.01f) {
        requested_scale = 0.01f;
    }
    if (result == 0) {
        for (i = 0; i < EDPP_SCALE_TYPES; ++i) {
            if (debscale[i].base_effect_index == effect_index && debscale[i].scale == requested_scale) {
                result = debscale[i].scaled_effect_index;
            }
            if (result != 0) {
                if ((*(DEBRIS_INFOLij1 ***)&debtab)[result] != NULL &&
                    (*(DEBRIS_INFOLij1 ***)&debtab)[result]->base_effect_index == debscale[i].base_effect_index) {
                    break;
                }
                debscale[i].scale = 0.0f;
                result = 0;
            }
            ++scans;
        }
        if (result == 0) {
            ratio = requested_scale / (*(DEBRIS_INFOLij1 ***)&debtab)[effect_index]->scale;
            if (ratio <= 1.0f) {
                ratio = 1.0f - ratio;
            } else {
                ratio = ratio - 1.0;
            }
            closest_index = effect_index;
            closest_distance = ratio;
            for (i = 1; i < debinf_count; ++i) {
                if ((*(DEBRIS_INFOLij1 ***)&debtab)[i] != NULL && (*(DEBRIS_INFOLij1 ***)&debtab)[i]->base_effect_index == effect_index) {
                    ratio = NuFdiv(requested_scale, (*(DEBRIS_INFOLij1 ***)&debtab)[i]->scale);
                    distance = ratio <= 1.0f ? 1.0f - ratio : ratio - 1.0;
                    if (distance < closest_distance) {
                        closest_distance = distance;
                        closest_index = i;
                    }
                }
            }
            if (closest_index != 0 && closest_distance < (f64)0.1f) {
                result = closest_index;
            } else {
                for (i = 1; i < debinf_count; ++i) {
                    if ((*(DEBRIS_INFOLij1 ***)&debtab)[i] == NULL) {
                        result = i;
                        (*(DEBRIS_INFOLij1 ***)&debtab)[result] = &effecttypes[result];
                        *(*(DEBRIS_INFOLij1 ***)&debtab)[result] = *(*(DEBRIS_INFOLij1 ***)&debtab)[effect_index];
                        (*(DEBRIS_INFOLij1 ***)&debtab)[result]->native_data = NULL;
                        for (i = 0; i < 8; ++i) {
                            (*(DEBRIS_INFOLij1 ***)&debtab)[result]->particle_keys[i] = -1;
                        }
                        DebrisReScale(result, requested_scale);
                        if ((*(DEBRIS_INFOLij1 ***)&debtab)[result]->time_group == 4) {
                            (*(DEBRIS_INFOLij1 ***)&debtab)[result]->last_render_time = globaltime;
                        } else {
                            (*(DEBRIS_INFOLij1 ***)&debtab)[result]->last_render_time = panelglobaltime;
                        }
                        (*(DEBRIS_INFOLij1 ***)&debtab)[result]->scale = requested_scale;
                        (*(DEBRIS_INFOLij1 ***)&debtab)[result]->base_effect_index = effect_index;
                        if (strlen((*(DEBRIS_INFOLij1 ***)&debtab)[effect_index]->name) <= 12) {
                            sprintf((*(DEBRIS_INFOLij1 ***)&debtab)[result]->name, "%s%03d",
                                    (*(DEBRIS_INFOLij1 ***)&debtab)[effect_index]->name, result);
                        } else {
                            sprintf(shortened, "%s", (*(DEBRIS_INFOLij1 ***)&debtab)[effect_index]->name);
                            shortened[12] = 0;
                            sprintf((*(DEBRIS_INFOLij1 ***)&debtab)[result]->name, "%s%03d", shortened, result);
                        }
                        ++edpp_types_used;
                        for (i = 0; i < EDPP_SCALE_TYPES; ++i) {
                            if (debscale[i].scale == 0.0f) {
                                debscale[i].base_effect_index = effect_index;
                                debscale[i].scale = requested_scale;
                                debscale[i].scaled_effect_index = result;
                                break;
                            }
                        }
                        break;
                    }
                }
                if (result == 0) {
                    lij1_fn_0054e1a0((const char *)(*(DEBRIS_INFOLij1 ***)&debtab)[effect_index], requested_scale, scans);
                    result = closest_index;
                }
            }
        }
    }
    return result;
}

void DebrisReColour(i32 index, i32 r, i32 g, i32 b);

i32 FUN_00a2ef60(i32 effect_index, i32 r, i32 g, i32 b) {
    i32 result;
    i32 i;
    char shortened[16];
    DEBRIS_INFOLij1 *copy;

    if (effect_index < 1) {
        return -1;
    }
    if (effect_index > debinf_count) {
        return -1;
    }
    if ((*(DEBRIS_INFOLij1 ***)&debtab)[effect_index] == NULL) {
        return -1;
    }
    if ((*(DEBRIS_INFOLij1 ***)&debtab)[effect_index]->base_effect_index != 0) {
        effect_index = (*(DEBRIS_INFOLij1 ***)&debtab)[effect_index]->base_effect_index;
        if ((*(DEBRIS_INFOLij1 ***)&debtab)[effect_index] == NULL) {
            return -1;
        }
    }
    result = 0;
    for (i = 1; i < debinf_count; ++i) {
        if ((*(DEBRIS_INFOLij1 ***)&debtab)[i] == NULL) {
            result = i;
            (*(DEBRIS_INFOLij1 ***)&debtab)[i] = &effecttypes[i];
            *(*(DEBRIS_INFOLij1 ***)&debtab)[i] = *(*(DEBRIS_INFOLij1 ***)&debtab)[effect_index];
            (*(DEBRIS_INFOLij1 ***)&debtab)[i]->native_data = NULL;
            (*(DEBRIS_INFOLij1 ***)&debtab)[i]->particle_keys[0] = -1;
            (*(DEBRIS_INFOLij1 ***)&debtab)[i]->particle_keys[1] = -1;
            (*(DEBRIS_INFOLij1 ***)&debtab)[i]->particle_keys[2] = -1;
            (*(DEBRIS_INFOLij1 ***)&debtab)[i]->particle_keys[3] = -1;
            (*(DEBRIS_INFOLij1 ***)&debtab)[i]->particle_keys[4] = -1;
            (*(DEBRIS_INFOLij1 ***)&debtab)[i]->particle_keys[5] = -1;
            (*(DEBRIS_INFOLij1 ***)&debtab)[i]->particle_keys[6] = -1;
            (*(DEBRIS_INFOLij1 ***)&debtab)[i]->particle_keys[7] = -1;
            DebrisReColour(i, r, g, b);
            copy = (*(DEBRIS_INFOLij1 ***)&debtab)[i];
            if (copy->time_group == 4) {
                copy->last_render_time = globaltime;
            } else {
                copy->last_render_time = panelglobaltime;
            }
            (*(DEBRIS_INFOLij1 ***)&debtab)[i]->base_effect_index = effect_index;
            if (strlen((*(DEBRIS_INFOLij1 ***)&debtab)[effect_index]->name) <= 12) {
                sprintf((*(DEBRIS_INFOLij1 ***)&debtab)[i]->name, "%s%03d", (*(DEBRIS_INFOLij1 ***)&debtab)[effect_index]->name, i);
            } else {
                sprintf(shortened, "%s", (*(DEBRIS_INFOLij1 ***)&debtab)[effect_index]->name);
                shortened[12] = 0;
                sprintf((*(DEBRIS_INFOLij1 ***)&debtab)[i]->name, "%s%03d", shortened, i);
            }
            ++edpp_types_used;
            break;
        }
    }
    if (result == 0) {
        lij1_fn_0054e1a0((*(DEBRIS_INFOLij1 ***)&debtab)[effect_index]->name);
        result = effect_index;
    }
    return result;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
i32 AddScaledVariableShotDebrisEffect(i32 effect, NUVEC *position, i32 count, f32 time, i16 z_rotation, i16 y_rotation, f32 scale) {
    i32 scaled = CreateScaledEffect(effect, scale);
    if (scaled != -1) {
        AddVariableShotDebrisEffectTimed1(scaled, position, count, time, z_rotation, y_rotation, NULL);
    }
    return scaled;
}

void AddVariableShotDebrisEffectTimed3(i32, NUVEC *, NUVEC *, i32, f32, NUMTX *, NUMTX *);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
i32 AddScaledVariableShotDebrisEffect1(i32 effect, NUVEC *position, i32 count, f32 time, i16 z_rotation, i16 y_rotation, NUMTX *orientation,
                                       f32 scale) {
    i32 scaled = CreateScaledEffect(effect, scale);
    if (scaled != -1) {
        AddVariableShotDebrisEffectTimed1(scaled, position, count, time, z_rotation, y_rotation, orientation);
    }
    return scaled;
}

i32 AddScaledVariableShotDebrisEffect2(i32 effect, NUVEC *position, i32 count, f32 time, NUMTX *emitter, NUMTX *particle, f32 scale) {
    i32 scaled = CreateScaledEffect(effect, scale);
    if (scaled != -1) {
        AddVariableShotDebrisEffectTimed3(scaled, position, &APIObjectZeroMomentumPC, count, time, emitter, particle);
    }
    return scaled;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
i32 AddScaledVariableShotDebrisEffect3(i32 effect, NUVEC *position, NUVEC *momentum, i32 count, f32 time, NUMTX *emitter_orientation,
                                       NUMTX *particle_orientation, f32 scale) {
    i32 scaled = CreateScaledEffect(effect, scale);
    if (scaled != -1) {
        AddVariableShotDebrisEffectTimed3(scaled, position, momentum, count, time, emitter_orientation, particle_orientation);
    }
    return scaled;
}

i32 AddScaledVariableShotDebrisEffect4(i32 effect, NUVEC *position, NUVEC *momentum, i32 count, f32 time, NUMTX *emitter_orientation,
                                       NUMTX *particle_orientation, u16 priority, i8 flags, f32 scale) {
    i32 scaled = CreateScaledEffect(effect, scale);
    if (scaled != -1) {
        AddVariableShotDebrisEffectTimed5(scaled, position, momentum, NULL, count, time, emitter_orientation, particle_orientation,
                                          priority, flags);
    }
    return scaled;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
i32 AddScaledVariableShotDebrisEffect5(i32 effect, NUVEC *position, NUVEC *momentum, NUVEC *position_delta, i32 count, f32 time,
                                       NUMTX *emitter_orientation, NUMTX *particle_orientation, u16 priority, i8 flags, f32 scale) {
    i32 scaled = CreateScaledEffect(effect, scale);
    if (scaled != -1) {
        AddVariableShotDebrisEffectTimed5(scaled, position, momentum, position_delta, count, time, emitter_orientation,
                                          particle_orientation, priority, flags);
    }
    return scaled;
}

void DebrisSetup2(VARIPTR *, VARIPTR, VARIPTR *, VARIPTR, char *, i32, i32, i32, i32);

void DebrisSetup2(VARIPTR *buffer, VARIPTR buffer_end, VARIPTR *trash_buffer, VARIPTR trash_end, char *texture_name, i32 chunk_count,
                  i32 glass_chunk_count, i32 key_count, i32 effect_count);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisSetup(VARIPTR *buffer, VARIPTR buffer_end, char *texture_name, i32 chunk_count, i32 key_count, i32 effect_count) {
    DebrisSetup2(buffer, buffer_end, buffer, buffer_end, texture_name, chunk_count, 0x20, key_count, effect_count);
}
