// from lb1 gameapi/unk_006334f0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

struct PickV2 {
    u8 pad00[0xc0];
    u32 flags; // 0xc0
};

struct PickV1 {
    u8 pad00[0x64];
    u32 flags; // 0x64
};

struct PickV {
    u8 pad00[0x12c];
    PickV1 *a; // 0x12c
    PickV2 *b; // 0x130
};

extern i32 lb1_var_00acd810;

i32 FUN_008ba350(PickV *o) {
    if (o->a->flags & 0x80000) {
        return 1;
    }
    if (o->b) {
        u32 f = o->b->flags;
        if (f & 0x200100) {
            return 1;
        }
        if (lb1_var_00acd810 && (f & 1)) {
            return 1;
        }
    }
    return 0;
}
