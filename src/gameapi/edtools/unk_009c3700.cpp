// from lij1 gameapi/edtools/unk_0076ee00.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
#include <stddef.h>

struct Unk_00771460_Block {
    u8 pad00[0xc];
};

struct Unk_00771460_s {
    Unk_00771460_Block items[8]; // 0x0
    u8 pad60[0x120];
    i32 count; // 0x180
    void Push(Unk_00771460_Block item);
    Unk_00771460_Block Pop();
};

void Unk_00771460_s::Push(Unk_00771460_Block item) {
    if (count < 32) {
        items[count++] = item;
    }
}

Unk_00771460_Block Unk_00771460_s::Pop() {
    return items[--count];
}
