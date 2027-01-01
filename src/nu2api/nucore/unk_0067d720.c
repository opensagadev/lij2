// from lij1 nu2api/nucore/nuheap_unk.c

#include "../../nu2api/nucore/common.h"
#include <string.h>
#include <stddef.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
#include <d3d9types.h>

typedef struct NUHEAPBLOCK_s {
    u32 size_and_flags;
    struct NUHEAPBLOCK_s *next_free;
    struct NUHEAPBLOCK_s *previous_free;
} NUHEAPBLOCK;

typedef struct NUHEAP_s {
    void *base;
    u32 size;
    i32 cs; // 0x08, critical section
    u32 allocated_blocks;
    u32 allocated_bytes;
} NUHEAP;

void NuThreadCriticalSectionBegin(i32 cs);
void NuThreadCriticalSectionEnd(i32 cs);

static NUHEAPBLOCK *NuHeapBlock_GetNextFree(NUHEAPBLOCK *block) {
    return block->next_free;
}

u32 NuHeapGetFreeBlockCount(void *heap) {
    NUHEAPBLOCK *block;
    u32 count;
    NUHEAP *control = heap;
    NuThreadCriticalSectionBegin(control->cs);
    block = (NUHEAPBLOCK *)((u8 *)control->base + sizeof(NUHEAP));
    count = 0;
    while (block != NULL) {
        count++;
        block = NuHeapBlock_GetNextFree(block);
    }
    NuThreadCriticalSectionEnd(control->cs);
    return count;
}
