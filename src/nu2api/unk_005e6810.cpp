// from lij1 nu2api/nulgt_unk.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <xmmintrin.h>
#include <stddef.h>
extern u32 g_unk00fd6d38;
extern u32 g_unk00f24634;
extern void *g_unk00f7cdc4;

void FUN_005e6810(u32 *cursor, i32 unused) {
    g_unk00fd6d38 = (*cursor + 3) & ~3;
    *cursor = ((*cursor + 3) & ~3) + 0x57e40;
    g_unk00f24634 = (*cursor + 3) & ~3;
    *cursor = ((*cursor + 3) & ~3) + 0x1f40;
    g_unk00f7cdc4 = (void *)((*cursor + 3) & ~3);
    *cursor = ((*cursor + 3) & ~3) + 0x1f40;
    memset(g_unk00f7cdc4, 0, 0x1f40);
}
