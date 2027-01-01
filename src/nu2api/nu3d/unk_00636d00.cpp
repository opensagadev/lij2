// from lij1 nu2api/nu3d/unk_006ca660.cpp

#include "../../nu2api/nucore/common.h"
#include <xmemory>

struct Unk006c9f10Pool {
    u8 pad00[0xb00];
    u8 occupied[8]; // 0xb00
    void SetProgramOccupied(i32 index, bool set);
};

void Unk006c9f10Pool::SetProgramOccupied(i32 index, bool set) {
    i32 bit = index & 7;

    if (set) {
        occupied[index >> 3] |= 1 << bit;
    } else {
        occupied[index >> 3] &= ~(1 << bit);
    }
}
