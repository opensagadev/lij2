// from lb1 batman/unk_004efef0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <math.h>
#include <stddef.h>
#include <string.h>

i32 NuStrICmp(const char *a, const char *b);

struct PickupHolder_s {
    char *items; // 0x0
    i32 count;   // 0x4
    u8 pad08[0x51d4];
};

char *FUN_007994e0(PickupHolder_s *w, char *name) {
    char *item = w->items;
    for (i32 i = 0; i < w->count; i++) {
        if (NuStrICmp(item + 0x40, name) == 0) {
            return item;
        }
        item += 0x190;
    }
    return NULL;
}
