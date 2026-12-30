// from lb1 gameapi/unk_00674d10.cpp

#include "../nu2api/nucore/common.h"
#include <stdlib.h>
#include <xmmintrin.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

struct IdListInit {
    u8 pad00[0x104];
    unsigned int pos; // 0x104
    u8 pad108[0x1f14];
    int f47e0;     // 0x201c
    char *buf47e4; // 0x2020
    int f47e8;     // 0x2024
    char *buf47ec; // 0x2028
};

int Unk_InitIdList(IdListInit *o) {
    if (o == 0) {
        return 0;
    }
    o->pos = (o->pos + 3) & ~3;
    o->buf47e4 = (char *)o->pos;
    o->pos += 0x13b0;
    o->f47e0 = 0;
    memset(o->buf47e4, 0, 0x13b0);
    o->pos = (o->pos + 0xf) & ~0xf;
    o->buf47ec = (char *)o->pos;
    o->pos = (o->pos + 0x1683) & ~3;
    o->f47e8 = 0;
    memset(o->buf47ec, 0, 0x1680);
    return 1;
}
