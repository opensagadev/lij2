// from lb1 batman/unk_0067b780.cpp

#include "../nu2api/nu3d/nucamera.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include <stddef.h>

// saga-pc nu2api/nu3d/nuobject.h, size 0x40; only `active` has evidence here.
struct PC_NUFADEGROUP_s {
    i16 active; // 0x00
    u8 pad2[0xc - 2];
    void *terrain; // 0x0c
    u8 pad10[0x18 - 0x10];
    i16 *platforms; // 0x18
    u8 pad1c[0x2a - 0x1c];
    i16 count; // 0x2a
    u8 pad2c[0x40 - 0x2c];
};

i32 NuFadeObjDataIndex = 0;

static i32 NuFadeMaxDataPC = 0;

static i32 NuFadeMaxGroupsPC = 0;

i16 *NuFadeData = 0;

struct PC_NUFADEGROUP_s *NuFadeObjGroup = NULL;

// from saga-pc nu2api/nuobject.c (exact there, same size)
struct PC_NUFADEGROUP_s *NuFadeObjAllocateGrp(void) {
    i32 index;
    for (index = 0; index < NuFadeMaxGroupsPC; ++index) {
        if (!NuFadeObjGroup[index].active) {
            NuFadeObjGroup[index].active = 1;
            return &NuFadeObjGroup[index];
        }
    }
    return NULL;
}

// from saga-pc nu2api/nuobject.c
i16 *NuFadeObjAllocData(i32 count) {
    if (NuFadeObjDataIndex + count < NuFadeMaxDataPC) {
        NuFadeObjDataIndex += count;
        return &NuFadeData[NuFadeObjDataIndex - count];
    }
    return NULL;
}

// from saga-pc nu2api/nuobject.c
void NuFadeObjSetup(variptr_u *buffer, variptr_u *buffer_end, i32 max_data, i32 max_groups) {
    NuFadeMaxDataPC = max_data;
    NuFadeMaxGroupsPC = max_groups;
    buffer->addr = (buffer->addr + 15) & ~15;
    NuFadeObjGroup = (struct PC_NUFADEGROUP_s *)buffer->void_ptr;
    buffer->addr += max_groups * sizeof(struct PC_NUFADEGROUP_s);
    buffer->addr = (buffer->addr + 15) & ~15;
    NuFadeData = (i16 *)buffer->void_ptr;
    buffer->addr += max_data * sizeof(i16);
}
