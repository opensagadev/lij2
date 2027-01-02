// from lb1 batman/unk_00409200.cpp

#include "../gameapi/ai/aisys_alloc.h"
#include "../gameapi/emptystring_unk.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"

struct AITriggerSetView00413230 {
    // size 0x254
    i32 owner;
    u8 pad04[0x250 - 0x4];
    u16 flags;
    u8 pad252[0x904 - 0x252];
    i32 trigger_indices[8];
    u8 pad_end[0x92c - 0x924];
};

struct AITriggerSetSys00413230 { // size 0x4b04
    AITriggerSetView00413230 sets[32];
    i8 assigned_set[64];     // 0x4a80
    i8 assigned_trigger[64]; // 0x4ac0
    u8 pad4b00[4];
};

static AITriggerSetView00413230 *FUN_004132b0(AITriggerSetSys00413230 *system, i32 index, i32 owner);

void FUN_00413230(char *p) {
    AITriggerSetSys00413230 *system = (AITriggerSetSys00413230 *)p;
    i32 index;
    if (system == 0) {
        return;
    }
    memset(system, 0, sizeof(*system));
    for (index = 0; index < 64; ++index) {
        system->assigned_set[index] = -1;
        system->assigned_trigger[index] = -1;
    }
    for (index = 0; index < 32; ++index) {
        memset(system->sets[index].trigger_indices, 0xff, sizeof(system->sets[index].trigger_indices));
    }
}

static AITriggerSetView00413230 *FUN_004132b0(AITriggerSetSys00413230 *system, i32 index, i32 owner) {
    if (system != 0 && (u32)index <= 31) {
        AITriggerSetView00413230 *set = &system->sets[index];
        if (!(set->flags & 1)) {
            set->flags |= 1;
            set->owner = owner;
        }
        return set;
    }
    return 0;
}

#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
#undef SET_LOCATOR

#undef GET_PATH_POS

#undef ADD_TRIGGER

#undef SHADOW_SNAP

void FUN_00413230(char *p);

// from lij1 legogame/unk_00408cc0.cpp

struct AITriggerSetView00408cc0 {
    // size 0x254
    i32 owner;
    u8 pad04[0x924];
    u16 flags; // 0x928
    u8 pad92a[0x2];
};

struct AITriggerSetSys00408cc0 {
    // size 0x4b04
    AITriggerSetView00408cc0 sets[32];
    u8 pad4a80[0x84];
};

AITriggerSetView00408cc0 *FUN_004132b0(AITriggerSetSys00408cc0 *system, i32 index, i32 owner) {
    if (system != 0 && (u32)index <= 31) {
        AITriggerSetView00408cc0 *set = &system->sets[index];
        if (!(set->flags & 1)) {
            set->flags |= 1;
            set->owner = owner;
        }
        return set;
    }
    return 0;
}

// from saga-pc legogame/move.cpp
#include <new>
#include <stddef.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
#include <string.h>
#include <stdio.h>
#include <float.h>
#include <stdlib.h>
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#define ACTION_FALL 5
#define ACTION_FALL2 40
#define ACTION_FALL3 75
#define ACTION_FALL4 76
#define ACTION_EXTRA_FALL 116

i32 FUN_004138f0(i32 animation) {
    if (animation == ACTION_FALL) {
        return 1;
    }
    if (animation == ACTION_FALL2) {
        return 1;
    }
    if (animation == ACTION_FALL3) {
        return 1;
    }
    if (animation == ACTION_FALL4) {
        return 1;
    }
    return animation == ACTION_EXTRA_FALL;
}

void *FUN_00413920(void *a, void *b) {
    void *p = AISysBufferAlloc((VARIPTR *)a, (VARIPTR *)b, 0x12604);
    FUN_00413230((char *)p);
    return p;
}
