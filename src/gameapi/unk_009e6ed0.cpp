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
