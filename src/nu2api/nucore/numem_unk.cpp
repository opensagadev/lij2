// from lb1 nu2api/nucore/numem_unk.cpp

#include "../numath/nuinline_unk.h"
#include <string.h>

struct NUMEMDISCARDABLE {
    i32 capacity;  // 0x00
    i32 remaining; // 0x04
    u8 *cursor;    // 0x08
    u32 pad0c;
};

struct NUMEMEXTERNAL {
    variptr_u *cursor; // 0x00
    variptr_u end;     // 0x04
};

struct MEMBLK_HEAD {
    MEMBLK_HEAD *succ; // 0x00
    MEMBLK_HEAD *prev; // 0x04
    i32 line;          // 0x08
    i32 cnt;           // 0x0c
    i32 size;          // 0x10
    char mark[12];     // 0x14
};

static NUMEMEXTERNAL memext = {0};

static MEMBLK_HEAD *alloc_list = 0;

static NUMEMEXTERNAL *memexternal = 0;

extern "C" void free(void *ptr);

extern "C" void NuMemFlushFn(void) {
    MEMBLK_HEAD *p = alloc_list;
    MEMBLK_HEAD *next;

    while (p != 0) {
        next = p->succ;
        free(p);
        p = next;
    }
}

void NuMemFlushDiscardable(NUMEMDISCARDABLE *buffer) {
    if (buffer != 0) {
        NUMEMDISCARDABLE *pool = buffer;
        pool->cursor = (u8 *)(pool + 1);
        pool->remaining = pool->capacity;
    }
}

void NuMemSetExternal(variptr_u *cursor, variptr_u *end) {
    if (cursor != 0) {
        memexternal = &memext;
        memexternal->cursor = cursor;
        if (end != 0) {
            memexternal->end = *end;
        }
    } else {
        memexternal = 0;
    }
}

void NuMemSet128(void *dst, u8 value, i32 count) {
    memset(dst, value, count << 4);
}
