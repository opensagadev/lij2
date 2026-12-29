// from lb1 nu2api/nucore/numemblk_gen.cpp

#include "common.h"

typedef struct numemblklink_s {
    struct numemblklink_s *next;
} NUMEMBLKLINK;

typedef struct numemblk_s {
    NUMEMBLKLINK *free_list; // 0x00
    u32 stride;              // 0x04
    i32 capacity;            // 0x08
    u16 flags;               // 0x0c, 1 = external storage
    i16 free_count;          // 0x0e
} NUMEMBLK;

NUMEMBLK *NuMemBlkCreateEx(i32 element_size, i32 count, u32 alignment_mask, void *storage);

static i32 NuMemBlkSize(i32 element_size, i32 count, i32 alignment_mask) {
    i32 header_size = (sizeof(NUMEMBLK) + alignment_mask) & ~alignment_mask;
    i32 stride = (element_size + alignment_mask) & ~alignment_mask;
    return stride * count + header_size;
}

NUMEMBLK *NuMemBlkCreateVari(i32 element_size, i32 count, u32 alignment_mask, VARIPTR *buffer) {
    NUMEMBLK *pool;

    buffer->addr = (buffer->addr + alignment_mask) & ~alignment_mask;
    pool = NuMemBlkCreateEx(element_size, count, alignment_mask, buffer->void_ptr);
    buffer->addr += NuMemBlkSize(element_size, count, alignment_mask);
    return pool;
}
