// from lij1 nu2api/nu3d/unk_0070acb0.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <string.h>
#include <stdarg.h>
#include <stdio.h>

struct Pool0070ab30 {
    char items[0x2d00]; // 0x0
    char bits[0x20];    // 0x2d00
    i32 next;           // 0x2d20
    void *Alloc();
};

void *Pool0070ab30::Alloc() {
    i32 i;
    for (i = next; i < 0xc8; i++) {
        if (!((bits[i >> 3] >> (i & 7)) & 1)) {
            bits[i >> 3] |= (u8)(1 << (i & 7));
            next = (i + 1) % 0xc8;
            return items + i * 0x30;
        }
    }
    for (i = 0; i < next; i++) {
        if (!((bits[i >> 3] >> (i & 7)) & 1)) {
            bits[i >> 3] |= (u8)(1 << (i & 7));
            next = (i + 1) % 0xc8;
            return items + i * 0x30;
        }
    }
    return 0;
}
