// from lij1 nu2api/nu3d/unk_006ca660.cpp

#include "../../nu2api/nucore/common.h"
#include <xmemory>

struct POST_VERTEX_SHADER_CACHE_ENTRY {
    u8 pad00[0x8];
};

struct Unk006f33b0Entry {
    u8 pad00[0x8];
};

void FUN_00636e80(POST_VERTEX_SHADER_CACHE_ENTRY *first, POST_VERTEX_SHADER_CACHE_ENTRY *last,
                  const POST_VERTEX_SHADER_CACHE_ENTRY *value) {
    for (; first != last; ++first) {
        *first = *value;
    }
}

void FUN_00636e30(Unk006f33b0Entry *first, Unk006f33b0Entry *last, const Unk006f33b0Entry *value) {
    for (; first != last; ++first) {
        *first = *value;
    }
}
