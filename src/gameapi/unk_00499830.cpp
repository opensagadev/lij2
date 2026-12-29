// from lij1 legogame/unk_004415f0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <string.h>
typedef void (*GIZMOADDLEVELSFXFN)(void *world, void *data, i32 *ids, i32 *count, i32 capacity);

struct AiMaskEntry {
    u32 cur0; // 0x0
    u32 cur1; // 0x4
    u32 src0; // 0x8
    u32 src1; // 0xc
    u8 pad10[0x18];
};

struct AiMaskGroup {
    u8 pad00[0x12];
    u16 count; // 0x12
    u8 pad14[0x6c];
    AiMaskEntry *entries; // 0x80
};

struct AiMaskList {
    u8 count; // 0x0
    u8 pad01[0x3];
    AiMaskGroup **groups; // 0x4
};

struct AiMaskOwner {
    u8 pad00[0x224];
    AiMaskList *list; // 0x224
};

extern u32 g_aiMask;

void AiApplyMask(AiMaskOwner *owner) {
    AiMaskList *list = owner->list;
    if (list == 0) {
        return;
    }
    for (i32 i = 0; i < list->count; i++) {
        AiMaskGroup *g = list->groups[i];
        for (i32 j = 0; j < g->count; j++) {
            AiMaskEntry *e = &g->entries[j];
            e->cur0 = e->src0;
            if (g_aiMask != 0) {
                e->cur0 = ~g_aiMask & e->src0;
            }
            u32 v = e->src1;
            e->cur1 = v;
            if (g_aiMask != 0) {
                e->cur1 = ~g_aiMask & v;
            }
        }
        list = owner->list;
    }
}
