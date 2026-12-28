// from lb1 nu2api/numusic/sfx_unk.cpp

#include "../gamelib/crc_unk.h"
#include "../nucore/common.h"
#include "../nucore/numem.h"
#include "../nucore/nustring.h"
#include "../numath/nufloat.h"
#include "../nusound/nusound_api.h"
#include "numusic_types.h"
#include "sfx_id.h"
#include <string.h>
#include "../nufile/nufpar.h"
#include "../numath/nuvec.h"
extern f32 debris_render_global_time;

struct SFX_GROUP { // size 0x8
    i16 first_sample;
    i16 sample_count;
    i16 cursor;
    i16 unknown_0006;
};

extern "C" {
    SFX_GROUP NuSound3Groups[240];
}

extern "C" {
    char plathitid[8];
}

extern "C" {
    i32 g_sfxFileCount;
}

extern "C" {
    u16 SfxBits[100];
}

extern "C" {
    u16 g_globalSfxBits[100];
}

#include <stddef.h>
#include <stdlib.h>
#include "debris_types.h"
struct debris_key_s;
#include "../numath/numtx.h"
struct debris_particle_chunk_s;

void AddChunkToRenderStack(DEBRIS_RENDER_CHUNK *chunk, DEBRIS_RENDER_CHUNK **stack) {
    DEBRIS_RENDER_CHUNK *current;
    DEBRIS_RENDER_CHUNK *next;
    chunk->next = NULL;
    chunk->previous = NULL;
    if (*stack == NULL) {
        *stack = chunk;
        return;
    }
    current = *stack;
    next = current->next;
    if (chunk->render_priority > current->render_priority) {
        chunk->next = current;
        current->previous = chunk;
        *stack = chunk;
        return;
    }
    if (chunk->render_priority == current->render_priority && (u32)chunk->effect <= (u32)current->effect) {
        chunk->next = current;
        current->previous = chunk;
        *stack = chunk;
        return;
    }
    while (next != NULL && (chunk->render_priority < next->render_priority ||
                            (chunk->render_priority == next->render_priority && (u32)chunk->effect > (u32)next->effect))) {
        current = next;
        next = next->next;
    }
    current->next = chunk;
    chunk->previous = current;
    if (next != NULL) {
        chunk->next = next;
        next->previous = chunk;
    }
}

// from saga-pc gameapi/gameliball.cpp
void RemoveChunkFromRenderStack(DEBRIS_RENDER_CHUNK *chunk, DEBRIS_RENDER_CHUNK **stack) {
    if (*stack == chunk) {
        DEBRIS_RENDER_CHUNK *next = chunk->next;
        *stack = next;
        if (next != NULL) {
            next->previous = NULL;
        }
    } else if (chunk->previous != NULL) {
        chunk->previous->next = chunk->next;
        if (chunk->next != NULL) {
            chunk->next->previous = chunk->previous;
        }
    }
    chunk->previous = NULL;
    chunk->next = NULL;
}

extern struct debris_render_chunk_s *ParticleChunkRenderStack[6];

void RemoveParticleChunkFromRenderStack(struct debris_render_chunk_s *chunk) {
    struct debris_render_chunk_s **p;
    for (p = ParticleChunkRenderStack; (i32)p < (i32)(ParticleChunkRenderStack + 6); p++) {
        if (*p == chunk) {
            *p = chunk->next;
            if (*p != NULL) {
                (*p)->previous = NULL;
            }
            chunk->previous = NULL;
            chunk->next = NULL;
        }
    }
    if (chunk->previous != NULL) {
        chunk->previous->next = chunk->next;
        if (chunk->next != NULL) {
            chunk->next->previous = chunk->previous;
        }
    }
    chunk->previous = NULL;
    chunk->next = NULL;
}

void RemoveChunkControlFromStack(DEBRIS_CHUNK_CONTROL *control, DEBRIS_CHUNK_CONTROL **stack);

// TCS layout, from saga-pc nu2api/nustencilshadows_PC.h
typedef struct debris_particle_chunk_s DEBRIS_PARTICLE_CHUNK;

extern i32 freechunkcontrolsptr;
extern DEBRIS_CHUNK_CONTROL **freechunkcontrols;
extern DEBRIS_CHUNK_CONTROL *debris_chunk_control_stack[2];

// from saga-pc gameapi/gameliball.cpp
void RemoveAnyChunkControls(DEBRIS_PARTICLE_CHUNK *chunk) {
    i32 i;
    for (i = 0; i < 2; ++i) {
        DEBRIS_CHUNK_CONTROL *control = debris_chunk_control_stack[i];
        while (control != NULL) {
            DEBRIS_CHUNK_CONTROL *next = control->next;
            if (control->particle_chunk == chunk) {
                RemoveChunkControlFromStack(control, &debris_chunk_control_stack[i]);
                freechunkcontrols[--freechunkcontrolsptr] = control;
                control->particle_chunk = NULL;
            }
            control = next;
        }
    }
}

extern struct debris_info_s **debtab;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisTypeStatusAlwaysOff(i32 type) {
    if (type != -1) {
        debtab[type]->status = 0;
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisTypeStatusAlwaysOn(i32 type) {
    if (type != -1) {
        debtab[type]->status = 2;
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisTypeStatusNormal(i32 index) {
    if (index != -1) {
        debtab[index]->status = 1;
    }
}

extern i32 debinf_count;
extern struct debris_info_s **debtab;
extern struct debris_key_s *debris_keystack;
#define DEBRIS_PARTICLE_GLASS 7

#define DEBRIS_PARTICLE_SUBTRACTIVE 3

#define DEBRIS_PARTICLE_MODULATIVE 2

#define DEBRIS_PARTICLE_ADDITIVE 0

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
u16 DebrisQueryPriority(i32 effect_index) {
    if (effect_index >= 0 && effect_index < debinf_count && debtab[effect_index] != NULL) {
        switch (debtab[effect_index]->particle_type) {
            case DEBRIS_PARTICLE_ADDITIVE:
                return 20000;
            case DEBRIS_PARTICLE_MODULATIVE:
                return 40000;
            case DEBRIS_PARTICLE_SUBTRACTIVE:
                return 30000;
            case DEBRIS_PARTICLE_GLASS:
                return 10000;
        }
    }
    return 0;
}

// from saga-pc gameapi/gameliball.cpp
void AddDebrisEffectToStack(DEBRISKEY *key) {
    if (debris_keystack != NULL) {
        debris_keystack->next = key;
    }
    key->previous = debris_keystack;
    debris_keystack = key;
}

void RemoveDebrisEffectFromStack(DEBRISKEY *key) {
    if (key->next == NULL) {
        debris_keystack = key->previous;
        if (debris_keystack != NULL) {
            debris_keystack->next = NULL;
        }
    } else {
        key->next->previous = key->previous;
        if (key->previous != NULL) {
            key->previous->next = key->next;
        }
    }
    key->next = NULL;
    key->previous = NULL;
}

extern f32 debris_render_panel_time;
extern f32 debris_render_global_time;
#include "../numath/numtx_inline_unk.h"

DEBRISKEY *FUN_009a1340(i32 id) {
    for (DEBRISKEY *key = debris_keystack; key != NULL; key = key->previous) {
        if (key->trigger_second != -1 && key->trigger_second == id) {
            return key;
        }
    }
    return NULL;
}

extern i32 globalframes;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisResetGlobalTime(void) {
    globalframes = 0;
    panelglobaltime = 0.0f;
    debris_render_panel_time = 0.0f;
    globaltime = 0.0f;
    debris_render_global_time = 0.0f;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
DEBRIS_INFO *DebrisGetInfo(i32 index) {
    if (index >= 0 && index < debinf_count && debtab[index] != NULL) {
        return debtab[index];
    }
    return NULL;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
f32 DebrisGetCycleTime(i32 index) {
    if (index >= 0 && index < debinf_count && debtab[index] != NULL) {
        DEBRIS_INFO *info = debtab[index];
        return info->emission_period_random + info->emission_period + info->emission_pause + info->emission_pause_random;
    }
    return 0.0f;
}

extern "C" {
    extern i32 g_numGroups;
}

extern DEBRIS_CHUNK_CONTROL **freechunkcontrols;
DEBRIS_CHUNK_CONTROL **freechunkcontrols = 0;
