// from lij1 nu2api/nu3d/unk_0066a840.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>

struct LayerOwnerView {
    u8 pad00[0x8];
    i32 f4, f8, fc, f10; // 0x8
    u8 pad18[0x1a0];
    u8 flags1b4; // 0x1b8
    u8 pad1b9[0x3];
};

struct LayerOtherView {
    u8 pad00[0x74];
    i16 s74; // 0x74
};

struct LayerCheck {
    LayerOwnerView *owner; // 0x0
    LayerOtherView *other; // 0x4
    i32 f8;                // 0x8
    u8 pad0c[0x4];
    u8 b10; // 0x10
    u8 pad11[0xb];
    i32 f1c; // 0x1c
    bool Check(i32 idx);
};

bool LayerCheck::Check(i32 idx) {
    if (idx == 0 || f8 > 1) {
        if (b10 == 0 || (owner->flags1b4 & 0xf) != 0) {
            switch (idx) {
                case 0:
                    return owner->f4 > f1c || (other != 0 && other->s74 > f1c);
                case 1:
                    return owner->f8 > f1c;
                case 2:
                    return owner->fc > f1c;
                case 3:
                    return owner->f10 > f1c;
            }
        }
    }
    return false;
}
