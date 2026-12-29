// from lij1 nu2api/nu3d/unk_006ca660.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <math.h>
#include <stdio.h>
#include <xmemory>
#include <stddef.h>
#include <string.h>

struct Unk006ce8b0Item {
    char pad[0xb0];
};

struct Unk006ce8b0Pool {
    Unk006ce8b0Item items[16]; // 0x0
    u8 occupied[4];            // 0xb00
    int cursor;                // 0xb04
    void Free(Unk006ce8b0Item *p);
};

void Unk006ce8b0Pool::Free(Unk006ce8b0Item *p) {
    int index = p - items;
    occupied[index >> 3] &= ~(u8)(1 << (index & 7));
    cursor = index;
}
