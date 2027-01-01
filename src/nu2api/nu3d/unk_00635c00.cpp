// from lij1 nu2api/nu3d/unk_006ca660.cpp

#include "../../nu2api/nucore/common.h"
#include <xmemory>

struct Unk006c9e00Item {
    char pad[0x90];
};

struct Unk006c9e00Pool {
    Unk006c9e00Item items[16]; // 0x0
    i32 Contains(Unk006c9e00Item *item);
};

i32 Unk006c9e00Pool::Contains(Unk006c9e00Item *item) {
    return (u32)(item - items) > 15 ? 0 : 1;
}
