// from lij1 nu2api/nucore/numem_unk.cpp

#include "../../nu2api/nucore/common.h"

struct NUMEMDISCARDABLE {
    i32 capacity;  // 0x0
    i32 remaining; // 0x4
    u8 *cursor;    // 0x8
    u8 pad0c[0x4];
};

extern "C" NUMEMDISCARDABLE *NuAllocPool;

static NUMEMDISCARDABLE *NuMemSetDiscardable(NUMEMDISCARDABLE *buffer) {
    NUMEMDISCARDABLE *previous = NuAllocPool;
    NuAllocPool = buffer;
    return previous;
}

extern "C" void *NuAllocUntracked(int size, const char *file, int line);

NUMEMDISCARDABLE *NuMemCreateDiscardable(i32 size) {
    NUMEMDISCARDABLE *previous = NuMemSetDiscardable(0);
    NUMEMDISCARDABLE *pool = (NUMEMDISCARDABLE *)NuAllocUntracked(size + sizeof(NUMEMDISCARDABLE), ".\\numem_gen.cpp", 0x7b);
    if (pool != 0) {
        NuMemSetDiscardable(previous);
        pool->capacity = size;
        pool->remaining = size;
        pool->cursor = (u8 *)(pool + 1);
    } else {
        NuMemSetDiscardable(previous);
    }
    return pool;
}
