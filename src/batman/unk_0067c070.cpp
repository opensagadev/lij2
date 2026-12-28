// from lb1 batman/unk_0067c070.cpp

#include "../nu2api/nu3d/nucamera.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
i32 g_nuWindState0 = 0;

i32 g_nuWindState1 = 0;

i32 g_nuWindState2 = 0;

i32 g_nuWindArg = 0;

i32 g_nuWindCount = 0;

u8 *g_nuWindBuf = 0;

void NuWindInit(void) {
    i32 n = g_nuWindCount;
    i32 i;
    g_nuWindState2 = 0;
    g_nuWindState1 = 0;
    g_nuWindState0 = 0;
    for (i = 0; i < n; i++) {
        *(u16 *)(g_nuWindBuf + i * 0x4c) = 0;
    }
}

struct NUWINDGROUP_s {
    u16 in_use;
    u8 pad2[0x4a];
};

// from saga-pc nu2api/nuwind.c
u8 *NuWindAllocateGrp(void) {
    i32 index;
    for (index = 0; index < g_nuWindCount; ++index) {
        if (((NUWINDGROUP_s *)g_nuWindBuf)[index].in_use == 0) {
            ((NUWINDGROUP_s *)g_nuWindBuf)[index].in_use = 1;
            return (u8 *)&((NUWINDGROUP_s *)g_nuWindBuf)[index];
        }
    }
    return 0;
}

void NuWindSetup(u8 **mem, i32 unused, i32 arg, i32 count) {
    g_nuWindCount = count;
    g_nuWindArg = arg;
    *mem = (u8 *)(((u32)*mem + 0xf) & ~0xf);
    g_nuWindBuf = *mem;
    *mem += count * 0x4c;
}
