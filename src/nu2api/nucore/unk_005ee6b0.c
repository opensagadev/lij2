// from lij1 nu2api/nucore/nuheap_unk.c

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>

typedef struct NUHEAPBLOCK_s {
    u32 size_and_flags;
    struct NUHEAPBLOCK_s *next_free;
    struct NUHEAPBLOCK_s *previous_free;
} NUHEAPBLOCK;

#define NUHEAPBLOCK_IN_USE 0x80000000u
#define NUHEAPBLOCK_SIZE_MASK 0x7fffffffu

static void NuHeapBlock_SetInUse(NUHEAPBLOCK *block, u32 in_use) {
    if (in_use) {
        block->size_and_flags |= NUHEAPBLOCK_IN_USE;
    } else {
        block->size_and_flags &= NUHEAPBLOCK_SIZE_MASK;
    }
}

static void NuHeapBlock_SetSize(NUHEAPBLOCK *block, u32 size) {
    block->size_and_flags &= NUHEAPBLOCK_IN_USE;
    block->size_and_flags |= size;
}

static u32 NuHeapBlock_GetSize(NUHEAPBLOCK *block) {
    return block->size_and_flags & NUHEAPBLOCK_SIZE_MASK;
}

static void NuHeapBlock_SetNextFree(NUHEAPBLOCK *block, NUHEAPBLOCK *next) {
    block->next_free = next;
}

static void NuHeapBlock_SetPrevFree(NUHEAPBLOCK *block, NUHEAPBLOCK *previous) {
    block->previous_free = previous;
}

static void NuHeapBlock_WriteFooter(NUHEAPBLOCK *block) {
    *(NUHEAPBLOCK **)((u8 *)block + sizeof(NUHEAPBLOCK) + NuHeapBlock_GetSize(block)) = block;
}

void NuHeapBlock_SplitFreeBlock(NUHEAPBLOCK *block, u32 *size, NUHEAPBLOCK **allocated, NUHEAPBLOCK **remainder, u32 alignment) {
    u32 remaining_size;
    u8 *base = (u8 *)block;
    u32 total_size = NuHeapBlock_GetSize(block) + sizeof(NUHEAPBLOCK) + sizeof(NUHEAPBLOCK *);
    u32 address;
    u32 aligned_address;

    remaining_size = total_size - *size - 2 * (sizeof(NUHEAPBLOCK) + sizeof(NUHEAPBLOCK *));
    *remainder = (NUHEAPBLOCK *)base;
    *allocated = (NUHEAPBLOCK *)(base + remaining_size + sizeof(NUHEAPBLOCK) + sizeof(NUHEAPBLOCK *));
    if (alignment > 0) {
        address = (u32)(*allocated + 1);
        aligned_address = (alignment + address - 1) & ~(alignment - 1);
        *allocated = (NUHEAPBLOCK *)((u8 *)*allocated + (aligned_address - address));
        remaining_size += aligned_address - address;
        *size += address - aligned_address;
    }
    NuHeapBlock_SetInUse(*allocated, 1);
    NuHeapBlock_SetSize(*allocated, *size);
    NuHeapBlock_SetNextFree(*allocated, NULL);
    NuHeapBlock_SetPrevFree(*allocated, NULL);
    NuHeapBlock_WriteFooter(*allocated);
    NuHeapBlock_SetInUse(*remainder, 0);
    NuHeapBlock_SetSize(*remainder, remaining_size);
    NuHeapBlock_SetNextFree(*remainder, NULL);
    NuHeapBlock_SetPrevFree(*remainder, NULL);
    NuHeapBlock_WriteFooter(*remainder);
}
