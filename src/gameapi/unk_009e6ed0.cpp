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
typedef struct debris_info_s DEBRIS_INFO;

extern DEBRIS_INFO **debtab;
void DebReAlloc2(DEBRISKEY *key);

void DebReAlloc(DEBRISKEY *key, i32 particle_count) {
    DEBRIS_INFO *effect = debtab[key->effect_index];
    key->previous_particle_count = (i16)particle_count;
    if (effect->particle_type == 7) {
        key->previous_allocated_chunk_count = (i16)((particle_count + 11) / 12);
    } else {
        key->previous_allocated_chunk_count = (i16)((particle_count + 31) / 32);
    }
    if (key->previous_allocated_chunk_count > 32) {
        key->previous_allocated_chunk_count = 32;
        key->previous_particle_count = effect->particle_type == 7 ? 0x180 : 0x400;
    }
    if (key->previous_allocated_chunk_count == key->allocated_chunk_count) {
        key->particle_count = key->previous_particle_count;
    } else if (key->previous_allocated_chunk_count != 0 && key->allocated_chunk_count == 0) {
        DebReAlloc2(key);
    }
}

extern DEBRIS_INFO **debtab;
extern DEBRIS_INFO **debtab;

struct SfxMtxEntry {
    u8 pad00[0x40 - 0x0];
    f32 mtx[16];
    u8 pad80[0xc0 - 0x80];
    f32 mtx2[16];
    u8 pad100[0x182 - 0x100];
    u16 f182;
    u8 pad184[0x309 - 0x184];
    u8 f2f9;
    u8 pad30a[0x310 - 0x30a];
    f32 f300;
    u8 pad314[0x330 - 0x314];
    u8 pad_end[0x10];
};

struct debris_key_s;

extern debris_key_s *debkeydata;

void DebFreeInstantly(i32 *handle);

extern i32 maxdebkeys;

extern i16 *freedebkeys;

void FUN_0055bb80(i32 index);

void DebFreeChunksInstantly(i32 *handle);

void RemoveDebrisEffectFromStack(DEBRISKEY *key);

void DebFree(i32 *handle);

// from lij1 gameapi/sfx_unk.cpp
#include <xmmintrin.h>

typedef struct numtx_sLij1 {
    u8 pad00[0x40];
} NUMTXLij1;

struct numtx_sLij1;
typedef struct numtx_sLij1 NUMTXLij1;
struct nuvec_s;

typedef struct debris_info_sLij1 {
    u8 pad00[0x2e];
    i8 particle_type; // 0x2e
    u8 pad2f[0x75];
    f32 particle_lifetime; // 0xa4
    u8 pada8[0x249];
    i8 time_group; // 0x2f1
    u8 pad2f2[0xe6];
    i16 particle_keys[8]; // 0x3d8
    u8 pad3e8[0x30];
    i8 trail_count; // 0x418
    u8 pad419[0x3];
    f32 trail_time; // 0x41c
    u8 pad420[0x10];
} DEBRIS_INFOLij1;

typedef struct debris_key_sLij1 DEBRISKEYLij1;

typedef struct debris_render_chunk_sLij1 {
    // size 0x64
    struct debris_particle_chunk_sLij1 *particle_chunk;
    struct debris_info_sLij1 *effect;           // 0x4
    DEBRISKEYLij1 *key;                         // 0x8
    NUMTXLij1 effect_orientation;               // 0xc
    NUVEC position;                             // 0x4c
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
    u8 pad1e[0xe];
} DEBRIS_CHUNK_CONTROLLij1;

struct debris_key_sLij1 {
    u8 pad00[0x40];
    NUMTXLij1 effect_orientation; // 0x40
    u8 pad80[0x80];
    struct debris_particle_chunk_sLij1 *particle_chunks[32]; // 0x100
    i16 allocated_chunk_count;                               // 0x180
    i16 effect_index;                                        // 0x182
    u8 pad184;
    u8 allocation_locked; // 0x185
    u8 pad186[0xa];
    NUVEC position; // 0x190
    u8 pad19c[0x2c];
    DEBRISKEYLij1 *previous; // 0x1c8
    DEBRISKEYLij1 *next;     // 0x1cc
    u8 pad1d0[0x15a];
    i16 allocation_index; // 0x32a
    u8 pad32c[0x14];
};

struct debris_particle_chunk_sLij1 {
    u8 pad00[0x420];
};

extern volatile i32 g_unk0109a8bc;
extern i32 freechunkcontrolsptr;
extern struct debris_chunk_control_s *freechunkcontrols[];
extern struct debris_chunk_control_s *debris_chunk_control_stack[];
extern i32 g_unk00ed444c;
extern i32 g_unk00ed4450;
extern DEBRIS_RENDER_CHUNKLij1 *g_unk01094030;
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);
void RemoveAnyChunkControls(struct debris_particle_chunk_s *);
typedef void (*RemoveAnyChunkControls_fn)(debris_particle_chunk_sLij1 *chunk);
extern struct debris_key_s *debris_keystack;

static __forceinline void DebGetLockInline() {
    while (g_unk0109a8bc != 0) {
        Sleep(1);
    }
    g_unk0109a8bc = 1;
}

static inline void DebReleaseLockInline() {
    g_unk0109a8bc = 0;
}

static inline void AddChunkControlInline(DEBRIS_CHUNK_CONTROLLij1 *control, DEBRIS_CHUNK_CONTROLLij1 **stack) {
    while (*stack != NULL && control->expiry_time > (*stack)->expiry_time) {
        stack = &(*stack)->next;
    }
    control->next = *stack;
    *stack = control;
}

static inline void RemoveDebrisEffectInline(DEBRISKEYLij1 *key) {
    if (key->next == NULL) {
        (*(DEBRISKEYLij1 **)&debris_keystack) = key->previous;
        if ((*(DEBRISKEYLij1 **)&debris_keystack) != NULL) {
            (*(DEBRISKEYLij1 **)&debris_keystack)->next = NULL;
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

void DebFree(i32 *handle) {
    DEBRIS_INFOLij1 *effect;
    i32 i;
    i32 linked;
    i32 panel_time;
    DEBRIS_CHUNK_CONTROLLij1 *control;
    if (*handle == -1) {
        return;
    }
    FUN_0055bb80(*handle);
    for (i = freedebkeyptr; i < maxdebkeys; ++i) {
        if (freedebkeys[i] == *handle) {
            (*(DEBRISKEYLij1 **)&debkeydata)[*handle].allocation_locked = 0;
            *handle = -1;
            return;
        }
    }
    if ((*(DEBRISKEYLij1 **)&debkeydata)[*handle].effect_index == 0) {
        (*(DEBRISKEYLij1 **)&debkeydata)[*handle].allocation_locked = 0;
        return;
    }
    effect = (*(DEBRIS_INFOLij1 ***)&debtab)[(*(DEBRISKEYLij1 **)&debkeydata)[*handle].effect_index];
    if ((*(DEBRISKEYLij1 **)&debkeydata)[*handle].allocated_chunk_count != 0) {
        DebGetLockInline();
        for (i = 0; i < (*(DEBRISKEYLij1 **)&debkeydata)[*handle].allocated_chunk_count; ++i) {
            ((RemoveAnyChunkControls_fn)RemoveAnyChunkControls)((*(DEBRISKEYLij1 **)&debkeydata)[*handle].particle_chunks[i]);
            (*(DEBRIS_CHUNK_CONTROLLij1 ***)&freechunkcontrols)[freechunkcontrolsptr]->particle_chunk =
                (*(DEBRISKEYLij1 **)&debkeydata)[*handle].particle_chunks[i];
            if (effect->particle_type == 7) {
                (*(DEBRIS_CHUNK_CONTROLLij1 ***)&freechunkcontrols)[freechunkcontrolsptr]->active = 7;
            } else {
                (*(DEBRIS_CHUNK_CONTROLLij1 ***)&freechunkcontrols)[freechunkcontrolsptr]->active = 0;
            }
            (*(DEBRIS_CHUNK_CONTROLLij1 ***)&freechunkcontrols)[freechunkcontrolsptr]->owner = NULL;
            if (effect->time_group == 4) {
                (*(DEBRIS_CHUNK_CONTROLLij1 ***)&freechunkcontrols)[freechunkcontrolsptr]->expiry_time =
                    (*(DEBRIS_INFOLij1 ***)&debtab)[(*(DEBRISKEYLij1 **)&debkeydata)[*handle].effect_index]->trail_count *
                        (*(DEBRIS_INFOLij1 ***)&debtab)[(*(DEBRISKEYLij1 **)&debkeydata)[*handle].effect_index]->trail_time +
                    ((*(DEBRIS_INFOLij1 ***)&debtab)[(*(DEBRISKEYLij1 **)&debkeydata)[*handle].effect_index]->particle_lifetime +
                     globaltime);
                panel_time = 1;
            } else {
                (*(DEBRIS_CHUNK_CONTROLLij1 ***)&freechunkcontrols)[freechunkcontrolsptr]->expiry_time =
                    (*(DEBRIS_INFOLij1 ***)&debtab)[(*(DEBRISKEYLij1 **)&debkeydata)[*handle].effect_index]->trail_count *
                        (*(DEBRIS_INFOLij1 ***)&debtab)[(*(DEBRISKEYLij1 **)&debkeydata)[*handle].effect_index]->trail_time +
                    ((*(DEBRIS_INFOLij1 ***)&debtab)[(*(DEBRISKEYLij1 **)&debkeydata)[*handle].effect_index]->particle_lifetime +
                     panelglobaltime);
                panel_time = 0;
            }
            control = (*(DEBRIS_CHUNK_CONTROLLij1 ***)&freechunkcontrols)[freechunkcontrolsptr];
            AddChunkControlInline(control, &((DEBRIS_CHUNK_CONTROLLij1 **)&debris_chunk_control_stack)[panel_time]);
            ++freechunkcontrolsptr;
        }
        DebReleaseLockInline();
        for (i = 0; i < g_unk00ed444c + g_unk00ed4450; ++i) {
            if (g_unk01094030[i].particle_chunk == (*(DEBRISKEYLij1 **)&debkeydata)[*handle].particle_chunks[0]) {
                g_unk01094030[i].effect = effect;
                g_unk01094030[i].key = NULL;
                g_unk01094030[i].effect_orientation = (*(DEBRISKEYLij1 **)&debkeydata)[*handle].effect_orientation;
                g_unk01094030[i].position.x = (*(DEBRISKEYLij1 **)&debkeydata)[*handle].position.x;
                g_unk01094030[i].position.y = (*(DEBRISKEYLij1 **)&debkeydata)[*handle].position.y;
                g_unk01094030[i].position.z = (*(DEBRISKEYLij1 **)&debkeydata)[*handle].position.z;
                break;
            }
        }
    }
    linked = 0;
    for (i = 0; i < 8; ++i) {
        if (effect->particle_keys[i] == *handle) {
            linked = 1;
            effect->particle_keys[i] = -1;
        }
    }
    if (linked == 0) {
        RemoveDebrisEffectInline(&(*(DEBRISKEYLij1 **)&debkeydata)[*handle]);
    }
    for (i = 0; i < (*(DEBRISKEYLij1 **)&debkeydata)[*handle].allocated_chunk_count; ++i) {
        (*(DEBRISKEYLij1 **)&debkeydata)[*handle].particle_chunks[i] = NULL;
    }
    (*(DEBRISKEYLij1 **)&debkeydata)[*handle].allocated_chunk_count = 0;
    (*(DEBRISKEYLij1 **)&debkeydata)[*handle].effect_index = 0;
    (*(DEBRISKEYLij1 **)&debkeydata)[*handle].allocation_index = -1;
    freedebkeys[--freedebkeyptr] = (i16)*handle;
    (*(DEBRISKEYLij1 **)&debkeydata)[*handle].allocation_locked = 0;
    *handle = -1;
}

void DebFreeInstantly(i32 *handle) {
    DEBRIS_INFO *effect;
    i32 i;
    i32 linked;
    if (*handle == -1) {
        return;
    }
    FUN_0055bb80(*handle);
    for (i = freedebkeyptr; i < maxdebkeys; ++i) {
        if (freedebkeys[i] == *handle) {
            debkeydata[*handle].allocation_locked = 0;
            *handle = -1;
            return;
        }
    }
    if (debkeydata[*handle].effect_index == 0) {
        debkeydata[*handle].allocation_locked = 0;
        return;
    }
    effect = debtab[debkeydata[*handle].effect_index];
    DebFreeChunksInstantly(handle);
    linked = 0;
    for (i = 0; i < 8; ++i) {
        if (effect->particle_keys[i] == *handle) {
            linked = 1;
            effect->particle_keys[i] = -1;
        }
    }
    if (linked == 0) {
        RemoveDebrisEffectFromStack(&debkeydata[*handle]);
    }
    debkeydata[*handle].effect_index = 0;
    debkeydata[*handle].allocation_index = -1;
    freedebkeys[--freedebkeyptr] = (i16)*handle;
    debkeydata[*handle].allocation_locked = 0;
    *handle = -1;
}

void DebrisKeyFree(DEBRISKEY *key) {
    i32 handle = key->allocation_index;
    DebFree(&handle);
}

void DebFreeAllCreatedEffects(void) {
    i32 i;
    for (i = 0; i < maxdebkeys; ++i) {
        SfxMtxEntry *key = &((SfxMtxEntry *)debkeydata)[i];
        if (key->f182 != 0 && key->f2f9 != 0) {
            i32 handle = i;
            DebFreeInstantly(&handle);
        }
    }
}

// from saga-pc gameapi/gameliball.cpp
void DebFreeAllPanelEffects(void) {
    i32 j;
    for (j = 0; j < maxdebkeys; ++j) {
        if (debkeydata[j].effect_index != 0 &&
            (debtab[debkeydata[j].effect_index]->time_group == 5 || debtab[debkeydata[j].effect_index]->time_group == 4)) {
            i32 key = j;
            DebFreeInstantly(&key);
        }
    }
}

void DebrisOrientation(i32 index, i16 rot_z, i16 rot_y) {
    if (index != -1) {
        NuMtxCopyInline(((SfxMtxEntry *)debkeydata)[index].mtx, (f32 *)&vumtx_identity);
        NuMtxRotateZInline(((SfxMtxEntry *)debkeydata)[index].mtx, rot_z);
        NuMtxRotateYInline(((SfxMtxEntry *)debkeydata)[index].mtx, rot_y);
        ((SfxMtxEntry *)debkeydata)[index].f300 = 0.0f;
    }
}

void DebrisEmitterOrientation(i32 index, i16 rot_z, i16 rot_y, i16 rot_x) {
    if (index != -1) {
        NuMtxCopyInline((f32 *)((u8 *)&((SfxMtxEntry *)debkeydata)[index] + 0x80), (f32 *)&vumtx_identity);
        NuMtxRotateZInline((f32 *)((u8 *)&((SfxMtxEntry *)debkeydata)[index] + 0x80), rot_z);
        NuMtxRotateYInline((f32 *)((u8 *)&((SfxMtxEntry *)debkeydata)[index] + 0x80), rot_y);
        NuMtxRotateXInline((f32 *)((u8 *)&((SfxMtxEntry *)debkeydata)[index] + 0x80), rot_x);
        ((SfxMtxEntry *)debkeydata)[index].f300 = 0.0f;
    }
}

void DebrisSetFacing(i32 index, u8 val, i16 rot_x, i16 rot_y) {
    if (index != -1) {
        *((u8 *)&((SfxMtxEntry *)debkeydata)[index] + 0x30a) = val;
        NuMtxCopyInline(((SfxMtxEntry *)debkeydata)[index].mtx2, (f32 *)&vumtx_identity);
        NuMtxRotateXInline(((SfxMtxEntry *)debkeydata)[index].mtx2, rot_x);
        NuMtxRotateYInline(((SfxMtxEntry *)debkeydata)[index].mtx2, rot_y);
    }
}

extern i32 freedebkeyptr;

void FUN_0055bb80(i32 index);

extern i16 *freedebkeys;

extern i32 maxdebkeys;

extern debris_key_s *debkeydata;

extern i16 *freedebkeys;

extern i32 maxdebkeys;

extern debris_key_s *debkeydata;
