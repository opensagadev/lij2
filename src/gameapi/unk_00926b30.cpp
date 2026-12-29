// from lij1 gameapi/playeritems_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
extern "C" f32 FRAMETIME;
void lij1_fn_005d6a60(f32 step);

struct Unk5f3630Entry {
    u8 pad00[0x20];
    u8 f4; // 0x20
};

struct Unk5d7690Set {
    Unk5f3630Entry **entries; // 0x0
    u8 pad04;
    i8 count; // 0x5
    u8 f6;    // 0x6
    u8 pad07;
};

void FUN_00926b30(Unk5d7690Set *set) {
    lij1_fn_005d6a60(FRAMETIME);
    if (set != 0) {
        i32 i = 0;
        if (set->count > 0) {
            do {
                set->entries[i]->f4 = 0;
                i++;
            } while (i < set->count);
        }
        set->f6 = 0;
    }
}
