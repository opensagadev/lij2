// from lij1 nu2api/nucore/numemblk_gen.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
#define ORIGINAL_FILE "c:\\projects\\indy_branch\\nu2api\\nucore\\numemblk_gen.cpp"
extern "C" void *NuAllocUntracked(int size, const char *file, int line);

typedef struct numemblklink_s {
    struct numemblklink_s *next;
} NUMEMBLKLINK;

typedef struct numemblk_s {
    NUMEMBLKLINK *free_list; // 0x0
    u32 stride;              // 0x4
    i32 capacity;            // 0x8
    u16 flags;               // 0xc
    i16 free_count;          // 0xe
} NUMEMBLK;

NUMEMBLK *NuMemBlkCreate(i32 element_size, i32 count, u32 alignment_mask) {
    if (element_size < (i32)sizeof(NUMEMBLKLINK)) {
        element_size = sizeof(NUMEMBLKLINK);
    }
    u32 stride = (element_size + alignment_mask) & ~alignment_mask;
    NUMEMBLK *pool =
        (NUMEMBLK *)NuAllocUntracked(((sizeof(NUMEMBLK) + alignment_mask) & ~alignment_mask) + stride * count, ORIGINAL_FILE, 0x6c);
    NUMEMBLKLINK *link = (NUMEMBLKLINK *)(((u32)pool + sizeof(NUMEMBLK) + alignment_mask) & ~alignment_mask);
    pool->stride = stride;
    pool->free_list = link;
    pool->capacity = count;
    pool->free_count = count;
    pool->flags = 0;
    u32 stride_words = stride / sizeof(u32);
    for (i32 i = 0; i < count - 1; i++) {
        link->next = (NUMEMBLKLINK *)((u32 *)link + stride_words);
        link = link->next;
    }
    link->next = NULL;
    return pool;
}
