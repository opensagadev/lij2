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

// from lij1 gameapi/sfx_unk.cpp
#include <xmmintrin.h>
#include <stdio.h>
extern volatile i32 g_unk0109a8bc;
extern "C" __declspec(dllimport) void __stdcall Sleep(u32 ms);

void DebGetLockInline() {
    while (g_unk0109a8bc != 0) {
        Sleep(1);
    }
    g_unk0109a8bc = 1;
}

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

float NuRandFloatSeeded(unsigned int *seed);

extern debris_key_s *debkeydata;

float NuRandFloatSeeded(unsigned int *seed);

extern i32 debrisseed;

extern i32 debris_sort_this_stack;

extern i32 debris_update_this_stack;

extern i32 debris_update_delay;

extern i32 g_unk0095df3c;

void SortDebrisRenderStack(void) {
    i32 stack_index;
    i32 start;
    DEBRIS_RENDER_CHUNK *chunk;
    if (--g_unk0095df3c > 0) {
        return;
    }
    g_unk0095df3c = 6;
    stack_index = debris_sort_this_stack;
    start = stack_index;
    if (ParticleChunkRenderStack[stack_index] == NULL) {
        do {
            if (++stack_index >= 6) {
                stack_index = 0;
            }
            if (stack_index == start) {
                break;
            }
        } while (ParticleChunkRenderStack[stack_index] == NULL);
        debris_sort_this_stack = stack_index;
    }
    chunk = ParticleChunkRenderStack[stack_index];
    while (chunk != NULL) {
        DEBRIS_RENDER_CHUNK *next = chunk->next;
        if (next == NULL) {
            return;
        }
        if (chunk->render_priority < next->render_priority ||
            (chunk->render_priority == next->render_priority && (u32)chunk->effect > (u32)next->effect)) {
            break;
        }
        chunk = chunk->next;
    }
    if (chunk != NULL) {
        chunk = chunk->next;
        if (chunk != NULL) {
            RemoveChunkFromRenderStack(chunk, &ParticleChunkRenderStack[stack_index]);
            AddChunkToRenderStack(chunk, &ParticleChunkRenderStack[stack_index]);
        }
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void UpdateDebrisRenderStackPriority(void) {
    i32 stack_index;
    i32 start;
    DEBRIS_RENDER_CHUNK *chunk;
    if (--debris_update_delay > 0) {
        return;
    }
    debris_update_delay = 6;
    stack_index = debris_update_this_stack;
    start = stack_index;
    if (ParticleChunkRenderStack[stack_index] == NULL) {
        do {
            if (++stack_index >= 6) {
                stack_index = 0;
            }
            if (stack_index == start) {
                break;
            }
        } while (ParticleChunkRenderStack[stack_index] == NULL);
        debris_update_this_stack = stack_index;
        if (ParticleChunkRenderStack[stack_index] == NULL) {
            return;
        }
    }
    for (chunk = ParticleChunkRenderStack[debris_sort_this_stack]; chunk != NULL; chunk = chunk->next) {
        DEBRISKEY *key = chunk->key;
        if (key != NULL) {
            if (key->timed_flags != 0) {
                f32 priority = key->render_priority + key->cutoff_distance * 25.0;
                if (priority > 65535.0) {
                    priority = 65535.0f;
                }
                chunk->render_priority = (u16)(i32)priority;
            } else {
                chunk->render_priority = key->render_priority;
            }
        }
    }
}

// from saga-pc gameapi/gameliball.cpp
void AddChunkControlToStack(DEBRIS_CHUNK_CONTROL *control, DEBRIS_CHUNK_CONTROL **stack) {
    while (*stack != NULL && control->expiry_time > (*stack)->expiry_time) {
        stack = &(*stack)->next;
    }
    control->next = *stack;
    *stack = control;
}

// from saga-pc gameapi/gameliball.cpp
void RemoveChunkControlFromStack(DEBRIS_CHUNK_CONTROL *control, DEBRIS_CHUNK_CONTROL **stack) {
    DEBRIS_CHUNK_CONTROL **link = stack;
    while (*link != NULL) {
        if (*link == control) {
            *link = control->next;
            break;
        }
        link = &(*link)->next;
    }
    control->next = NULL;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisStatusAlwaysOff(i32 *handle) {
    if (*handle != -1) {
        debkeydata[*handle].status = 0;
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisStatusAlwaysOn(i32 *handle) {
    if (*handle != -1) {
        debkeydata[*handle].status = 2;
    }
}

void DebFreeChunksInstantly(i32 *);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisStatusNormal(i32 *handle) {
    if (*handle != -1) {
        debkeydata[*handle].status = 1;
    }
}

void DebFreeChunksInstantly(i32 *handle);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebFreeAllChunksInstantly(void) {
    i32 i;
    for (i = 0; i < maxdebkeys; ++i) {
        i32 handle;
        if (debkeydata[i].effect_index == 0) {
            continue;
        }
        handle = i;
        DebFreeChunksInstantly(&handle);
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisPosOrientationMtx(i32 handle, NUMTX *source) {
    if (handle != -1) {
        debkeydata[handle].effect_orientation = *source;
        debkeydata[handle].position.x = source->m30;
        debkeydata[handle].position.y = source->m31;
        debkeydata[handle].position.z = source->m32;
        debkeydata[handle].effect_orientation.m30 = 0.0f;
        debkeydata[handle].effect_orientation.m31 = 0.0f;
        debkeydata[handle].effect_orientation.m32 = 0.0f;
        debkeydata[handle].orientation_dirty = 0.0f;
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisOrientationMtx(i32 handle, NUMTX *source) {
    if (handle != -1) {
        debkeydata[handle].effect_orientation = *source;
        debkeydata[handle].effect_orientation.m30 = 0.0f;
        debkeydata[handle].effect_orientation.m31 = 0.0f;
        debkeydata[handle].effect_orientation.m32 = 0.0f;
        debkeydata[handle].orientation_dirty = 0.0f;
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisEmitterOrientationMtx(i32 handle, NUMTX *source) {
    if (handle != -1) {
        debkeydata[handle].emitter_orientation = *source;
        debkeydata[handle].emitter_orientation.m30 = 0.0f;
        debkeydata[handle].emitter_orientation.m31 = 0.0f;
        debkeydata[handle].emitter_orientation.m32 = 0.0f;
        debkeydata[handle].orientation_dirty = 0.0f;
    }
}

#define DEBRIS_GENERATOR_RADIAL_ROTOR 7 /* GenDebIndexRadialRotor */

#define DEBRIS_DRAW_PANEL 4 /* timed by panelglobaltime */

float NuRandFloatSeeded(unsigned int *seed);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
i32 DebrisGetParticleCount(i32 handle) {
    if (handle == -1) {
        return 0;
    }
    return debkeydata[handle].allocated_chunk_count;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisStartOffsetEx(DEBRISKEY *key, f32 offset) {
    i32 frame_count = (i32)(60.0 * offset);
    DEBRIS_INFO *effect;
    f32 now;
    f32 start;
    f32 interval;
    if (key == NULL) {
        return;
    }
    effect = debtab[key->effect_index];
    now = (effect->time_group == 5 || effect->time_group == 4) ? panelglobaltime : globaltime;

    if (effect->emission_period_random == 0.0f && effect->emission_pause_random == 0.0f) {
        interval = effect->emission_period + effect->emission_pause;
        start = (f32)((i32)(now / interval)) * interval;
        if (effect->generator_type == DEBRIS_GENERATOR_RADIAL_ROTOR && effect->emission_pause == 0.0f) {
            key->emitter_rotation_x = (i16)((i32)(effect->rotor_speed_x * (f32)frame_count));
            key->emitter_rotation_y = (i16)((i32)(effect->rotor_speed_y * (f32)frame_count));
            key->emission_time = start + interval;
        } else {
            key->emission_time = start + offset + interval;
        }
        while (now < key->emission_time) {
            key->emission_time -= interval;
        }
    } else {
        key->emission_time = now;
    }
    key->emission_end_time =
        NuRandFloatSeeded((u32 *)&debrisseed) * effect->emission_period_random + (effect->emission_period + key->emission_time);
    key->previous_emission_time = -10.0f;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisStartOffset(i32 handle, f32 offset) {
    DebrisStartOffsetEx(debkeydata + handle, offset);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisSetGroupID(i32 handle, i16 group) {
    if (handle != -1) {
        debkeydata[handle].render_group = group;
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisSetPriority(i32 handle, i16 priority, u8 automatic) {
    if (handle != -1) {
        debkeydata[handle].timed_flags = automatic;
        if (automatic == 0) {
            debkeydata[handle].render_priority = priority;
        }
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisSetDrawFlag(i32 handle, i8 draw_flag) {
    if (handle != -1) {
        debkeydata[handle].draw_enabled = draw_flag;
    }
}

struct NUGSCN_s;

i16 NuPortalWhichRoom(NUGSCN_s *scene, NUVEC *pos);

void DebrisSetRoomID(i32 handle, NUGSCN_s *scene) {
    if (scene != NULL) {
        debkeydata[handle].portal_room = NuPortalWhichRoom(scene, &debkeydata[handle].position);
        debkeydata[handle].gscene = debkeydata[handle].portal_room != -1 ? scene : NULL;
    } else {
        debkeydata[handle].portal_room = -1;
        debkeydata[handle].gscene = NULL;
    }
}

extern "C" {
    extern i32 g_numGroups;
}

// from lij1 nu2api/numusic/sfx_unk.cpp
typedef struct debris_info_sLij1 {
    u8 pad00[0x2e];
    i8 particle_type; // 0x2e
    u8 pad2f[0x281];
    struct debris_part_header_s *native_data; // 0x2b0
    u8 pad2b4[0x45];
    i8 time_group; // 0x2f9
    u8 pad2fa[0x12e];
    f32 scale; // 0x428
    u8 pad42c[0x4];
} DEBRIS_INFOLij1;

typedef struct debris_key_sLij1 DEBRISKEYLij1;

typedef struct debris_render_chunk_sLij1 {
    // size 0x64
    struct debris_particle_chunk_sLij1 *particle_chunk;
    struct debris_info_sLij1 *effect; // 0x4
    DEBRISKEYLij1 *key;               // 0x8
    u8 pad0c[0x4c];
    struct debris_render_chunk_sLij1 *previous; // 0x58
    struct debris_render_chunk_sLij1 *next;     // 0x5c
    u8 pad60[0x4];
} DEBRIS_RENDER_CHUNKLij1;

typedef struct debris_chunk_control_sLij1 {
    // size 0x2c
    struct debris_particle_chunk_sLij1 *particle_chunk;
    f32 expiry_time;                         // 0x4
    i32 active;                              // 0x8
    struct debris_key_sLij1 *owner;          // 0xc
    struct debris_chunk_control_sLij1 *next; // 0x10
    u8 pad14[0x8];
    i16 effect_index; // 0x1c
    u8 pad1e[0x6];
    f32 collision_plane; // 0x24
    u8 pad28[0x4];
} DEBRIS_CHUNK_CONTROLLij1;

struct debris_key_sLij1 {
    u8 pad00[0x100];
    struct debris_particle_chunk_sLij1 *particle_chunks[32]; // 0x100
    i16 allocated_chunk_count;                               // 0x180
    i16 effect_index;                                        // 0x182
    u8 pad184[0x2];
    i16 particle_count;                 // 0x186
    i16 controlled_chunk_count;         // 0x188
    i16 particle_cursor;                // 0x18a
    i16 previous_allocated_chunk_count; // 0x18c
    i16 previous_particle_count;        // 0x18e
    u8 pad190[0x38];
    DEBRISKEYLij1 *previous; // 0x1c8
    DEBRISKEYLij1 *next;     // 0x1cc
    u8 pad1d0[0x100];
    i32 trigger_first;    // 0x2d0
    i32 trigger_second;   // 0x2d4
    f32 switch_variable;  // 0x2d8
    i16 reflection_x;     // 0x2dc
    i16 reflection_y;     // 0x2de
    f32 collision_plane;  // 0x2e0
    f32 reflection_scale; // 0x2e4
    u8 pad2e8[0xe];
    u8 visible; // 0x2f6
    u8 pad2f7[0x49];
};

struct debris_particle_chunk_sLij1 {
    u8 pad00[0x420];
};

extern u32 debris_trash_size;
extern i32 EDPP_MAX_DMADEBTYPES;
extern i32 g_unk00ed4450;
extern i32 g_unk00ed444c;
extern u32 debris_trash_space;

void DebrisReserveTrashableSpace(VARIPTR *buffer, VARIPTR end, i32 chunk_count, i32 glass_chunk_count) {
    if (debris_trash_space == 0) {
        u32 start = (buffer->addr + 0x7f) & ~0x7f;
        buffer->addr = start;
        g_unk00ed444c = chunk_count;
        g_unk00ed4450 = glass_chunk_count;
        debris_trash_space = start;
        buffer->addr += EDPP_MAX_DMADEBTYPES * 0x10b0 + chunk_count * 0x430 + glass_chunk_count * 0x1b0;
        debris_trash_size = buffer->addr - start;
    }
}

struct debris_particle_chunk_sLij1;
extern struct debris_particle_chunk_sLij1 **freedebchunks;
extern struct debris_particle_chunk_sLij1 **freedebchunksglass;
extern DEBRIS_RENDER_CHUNKLij1 *g_unk01094030;
extern i32 freedebchkptr;
extern i32 g_unk01093120;
extern struct debris_part_header_s **DmaDebTypes;

static inline void DebrisTrashReport(u32 cursor, u32 end) {
}

struct debris_part_header_s *CreateDmaPartEffectList(void *memory, i32 *size);
struct debris_particle_chunk_sLij1 *CreateDmaParticleSetGlass(void *memory, i32 *size);
struct debris_particle_chunk_sLij1 *CreateDmaParticleSet(void *memory, i32 *size);
extern DEBRIS_CHUNK_CONTROLLij1 *debris_chunk_controls;
extern i32 debris_setup_called;

void DebrisTrashableSetup(VARIPTR *buffer, VARIPTR *end) {
    u32 cursor;
    i32 i;
    i32 size;
    if (debris_setup_called == 0) {
        return;
    }
    cursor = debris_trash_space;
    if (cursor == 0) {
        if (buffer == NULL) {
            return;
        }
        buffer->addr = (buffer->addr + 0xf) & ~0xf;
        cursor = buffer->addr;
    }
    memset(debris_chunk_controls, 0, (g_unk00ed444c + g_unk00ed4450) * 2 * sizeof(DEBRIS_CHUNK_CONTROLLij1));
    memset((*(DEBRIS_CHUNK_CONTROLLij1 ***)&freechunkcontrols), 0,
           (g_unk00ed444c + g_unk00ed4450) * 2 * sizeof(DEBRIS_CHUNK_CONTROLLij1 *));
    memset(freedebchunks, 0, g_unk00ed444c * sizeof(debris_particle_chunk_sLij1 *));
    memset(freedebchunksglass, 0, g_unk00ed4450 * sizeof(debris_particle_chunk_sLij1 *));
    memset(g_unk01094030, 0, (g_unk00ed444c + g_unk00ed4450) * sizeof(DEBRIS_RENDER_CHUNKLij1));
    for (i = 0; i < g_unk00ed444c; ++i) {
        freedebchunks[i] = CreateDmaParticleSet((void *)cursor, &size);
        cursor += size;
    }
    for (i = 0; i < g_unk00ed4450; ++i) {
        freedebchunksglass[i] = CreateDmaParticleSetGlass((void *)cursor, &size);
        cursor += size;
    }
    freedebchkptr = 0;
    g_unk01093120 = 0;
    for (i = 0; i < EDPP_MAX_DMADEBTYPES; ++i) {
        DmaDebTypes[i] = CreateDmaPartEffectList((void *)cursor, &size);
        cursor += size;
    }
    if (cursor > end->addr) {
        DebrisTrashReport(cursor, end->addr);
    }
    if (debris_trash_space == 0) {
        debris_trash_space = buffer->addr;
        debris_trash_size = cursor - buffer->addr;
        buffer->addr = cursor;
    }
    ((DEBRIS_CHUNK_CONTROLLij1 **)&debris_chunk_control_stack)[0] = NULL;
    ((DEBRIS_CHUNK_CONTROLLij1 **)&debris_chunk_control_stack)[1] = NULL;
    for (i = 0; i < (g_unk00ed444c + g_unk00ed4450) * 2; ++i) {
        (*(DEBRIS_CHUNK_CONTROLLij1 ***)&freechunkcontrols)[i] = &debris_chunk_controls[i];
    }
    freechunkcontrolsptr = 0;
    for (i = 0; i < (g_unk00ed444c + g_unk00ed4450); ++i) {
        g_unk01094030[i].particle_chunk = NULL;
        g_unk01094030[i].effect = NULL;
        g_unk01094030[i].key = NULL;
        g_unk01094030[i].previous = NULL;
        g_unk01094030[i].next = NULL;
    }
    for (i = 0; i < 5; ++i) {
        ((DEBRIS_RENDER_CHUNKLij1 **)&ParticleChunkRenderStack)[i] = NULL;
    }
}

typedef struct debris_particle_chunk_sLij1 DEBRIS_PARTICLE_CHUNKLij1;
extern i32 freeDmaDebType;

void DebrisTypesReleaseDmaData(void) {
    i32 i;
    for (i = 1; i < debinf_count; ++i) {
        if ((*(struct debris_info_sLij1 ***)&debtab)[i] != NULL && (*(struct debris_info_sLij1 ***)&debtab)[i]->native_data != NULL) {
            DmaDebTypes[--freeDmaDebType] = (*(struct debris_info_sLij1 ***)&debtab)[i]->native_data;
            (*(struct debris_info_sLij1 ***)&debtab)[i]->native_data = NULL;
        }
    }
}

void DebrisReflectionOrientation(i32 handle, i16 x, i16 y, f32 plane, f32 scale) {
    if (handle != -1) {
        (*(struct debris_key_sLij1 **)&debkeydata)[handle].reflection_x = x;
        (*(struct debris_key_sLij1 **)&debkeydata)[handle].reflection_y = y;
        (*(struct debris_key_sLij1 **)&debkeydata)[handle].collision_plane = plane;
        (*(struct debris_key_sLij1 **)&debkeydata)[handle].reflection_scale = scale;
    }
}

void DebrisSetTrigger(i32 handle, i32 first, i32 second, f32 third) {
    if (handle != -1) {
        (*(struct debris_key_sLij1 **)&debkeydata)[handle].trigger_first = first;
        (*(struct debris_key_sLij1 **)&debkeydata)[handle].trigger_second = second;
        (*(struct debris_key_sLij1 **)&debkeydata)[handle].switch_variable = third;
    }
}

struct debris_part_header_s {
    u8 pad00[0x18];
};

// from lij1 nu2api/numusic/sfx_unk.cpp
struct debris_particle_chunk_s;
typedef struct debris_key_sLb1 DEBRISKEYLb1;

struct debris_key_sLb1 {
    u8 pad00[0x100];
    struct debris_particle_chunk_s *particle_chunks[32]; // 0x100
    i16 allocated_chunk_count;                           // 0x180
    i16 effect_index;                                    // 0x182
    u8 pad184[0x2];
    i16 particle_count;                 // 0x186
    i16 controlled_chunk_count;         // 0x188
    i16 particle_cursor;                // 0x18a
    i16 previous_allocated_chunk_count; // 0x18c
    i16 previous_particle_count;        // 0x18e
    u8 pad190[0x24];
    NUVEC emitter_momentum; // 0x1b4
    NUVEC momentum;         // 0x1c0
    u8 pad1c0[0x12a];
    u8 visible; // 0x2f6
    u8 pad2f7[0x49];
};

void DebrisEmitterMomentum(i32 handle, f32 x, f32 y, f32 z) {
    if (handle != -1) {
        (*(struct debris_key_sLb1 **)&debkeydata)[handle].emitter_momentum.x = x;
        (*(struct debris_key_sLb1 **)&debkeydata)[handle].emitter_momentum.y = y;
        (*(struct debris_key_sLb1 **)&debkeydata)[handle].emitter_momentum.z = z;
    }
}

void DebrisParticleMomentum(i32 handle, f32 x, f32 y, f32 z) {
    if (handle != -1) {
        (*(struct debris_key_sLb1 **)&debkeydata)[handle].momentum.x = x;
        (*(struct debris_key_sLb1 **)&debkeydata)[handle].momentum.y = y;
        (*(struct debris_key_sLb1 **)&debkeydata)[handle].momentum.z = z;
    }
}
