// from lij1 nu2api/nualloc.c

#include "../nu2api/nucore/common.h"
#include <stddef.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
#include <stdlib.h>
#include <string.h>
typedef struct nualloc_manager_prefix_s NUALLOC_MANAGER_PREFIX;
typedef struct nualloc_arena_s NUALLOC_ARENA;
extern NUALLOC_ARENA *memexternal;
extern void *NuAllocManager;
extern void *NuAllocPeakEnd0;
void *NuAllocManagerAllocateAligned(NUALLOC_MANAGER_PREFIX *manager, u32 size, u32 alignment, i32 unk);
typedef struct nualloc_pool_s NUALLOC_POOL;
extern u32 NuAllocTrackedBytes;
extern NUALLOC_POOL *NuAllocPool;
extern void *NuAllocPeakEnd1;

struct nualloc_arena_s { // size 0x8
    u32 *cursor;         // 0x0
    u32 end;             // 0x4
};

struct nualloc_pool_s { // size 0x10
    u32 capacity;       // 0x0
    u32 remaining;      // 0x4
    u32 cursor;         // 0x8
    u32 unknown_0c;     // 0xc
};

void *NuAllocUntracked(u32 size) {
    void *user_data;
    void *allocation_end;
    NUALLOC_ARENA *arena;
    NUALLOC_POOL *pool;

    arena = memexternal;
    if (arena != NULL) {
        *arena->cursor = (*arena->cursor + 15) & 0xfffffff0U;
        if (arena->end - *arena->cursor >= size) {
            user_data = (void *)*arena->cursor;
            *arena->cursor += size;
            return user_data;
        }
        return NULL;
    }
    pool = NuAllocPool;
    if (pool != NULL) {
        u32 aligned_size = (size + 30) & 0xfffffff0U;
        if ((i32)aligned_size < (i32)pool->remaining) {
            user_data = (void *)pool->cursor;
            pool->cursor += aligned_size;
            pool->remaining -= aligned_size;
            return user_data;
        }
        return NULL;
    }
    NuAllocTrackedBytes += size;
    if (NuAllocManager != NULL) {
        user_data = NuAllocManagerAllocateAligned(NuAllocManager, size, 16, 0);
    } else {
        user_data = malloc(size);
    }
    memset(user_data, 0, size);
    allocation_end = (u8 *)user_data + size;
    if ((i32)allocation_end > (i32)NuAllocPeakEnd0) {
        NuAllocPeakEnd0 = allocation_end;
    }
    if ((i32)allocation_end > (i32)NuAllocPeakEnd1) {
        NuAllocPeakEnd1 = allocation_end;
    }
    return user_data;
}
