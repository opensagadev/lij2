// from lb1 batman/aiactions_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

i32 NuStrICmp(const char *a, const char *b);

struct Unk473da0Inner {
    u8 pad00[0x810];
    u8 count; // 0x810
    u8 pad811[0x73];
    char *entries; // 0x884
};

struct Unk473da0Mid {
    u8 pad00[0x8];
    Unk473da0Inner *inner; // 0x8
};

struct Unk473da0Obj {
    u8 pad00[0x134];
    Unk473da0Mid *mid; // 0x134
    u8 pad138[0xe8];
};

char *FUN_008fbcd0(Unk473da0Obj *obj, const char *name, i32 *out_index) {
    i32 i;
    for (i = 0; i < obj->mid->inner->count; i++) {
        if (NuStrICmp(*(char **)(obj->mid->inner->entries + i * 0x28), name) == 0) {
            *out_index = i;
            return obj->mid->inner->entries + i * 0x28;
        }
    }
    return NULL;
}
