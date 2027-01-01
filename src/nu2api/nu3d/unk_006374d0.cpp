// from lij1 nu2api/nu3d/numtl_unk.cpp

#include "../../nu2api/nucore/common.h"

struct Unk_006fe7b0_s {
    u8 pad00[0xc80];
    u8 occupied[240 / 8]; // 0xc80
    Unk_006fe7b0_s();
    void SetOccupied(i32 index, bool set);
    u8 padca0[0x2084];
};

void Unk_006fe7b0_s::SetOccupied(i32 index, bool set) {
    i32 bit = index & 7;
    if (set) {
        occupied[index >> 3] |= 1 << bit;
    } else {
        occupied[index >> 3] &= ~(1 << bit);
    }
}
