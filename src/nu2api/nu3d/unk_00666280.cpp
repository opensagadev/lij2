// from lij1 nu2api/nu3d/unk_006ca660.cpp

#include "../../nu2api/nucore/common.h"
#include <xmemory>

u32 *CopyPairs(u32 *first, u32 *last, u32 *dest) {
    for (; first != last; first += 2, dest += 2) {
        if (dest) {
            dest[0] = first[0];
            dest[1] = first[1];
        }
    }
    return dest;
}

u32 *CopyPairs2(u32 *first, u32 *last, u32 *dest) {
    for (; first != last; first += 2, dest += 2) {
        if (dest) {
            dest[0] = first[0];
            dest[1] = first[1];
        }
    }
    return dest;
}

struct Unk006d1f20Tag {
    char c;
};

struct Unk006fa5d0Cat {};

u32 *CopyPairs(u32 *first, u32 *last, u32 *dest, void *al, Unk006fa5d0Cat cat, Unk006d1f20Tag t);
u32 *CopyPairs2(u32 *first, u32 *last, u32 *dest, void *al, Unk006fa5d0Cat cat, Unk006d1f20Tag t);
