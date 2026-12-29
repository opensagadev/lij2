// from lij1 nu2api/nu3d/nurndrstat_android_unk.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <string.h>

static void PCGraphicsError(...) {
}

void PCGraphicsError(...);
extern void *g_unk00fd6ec4;
extern i32 g_unk00fd6ec8;
extern void *g_unk00f8c268;
extern void *g_unk00f24308;
extern u8 g_unk00f24330[];
extern u8 g_unk00f286c0[];
extern u8 g_unk00fc8630[];
extern void *g_unk00f192f4;
extern void *g_unk00f194ac;
extern i32 g_unk00f19288;
extern void *g_unk00fd5b10;

i32 FUN_005ea3b0(void *owner, i32 value) {
    if (g_unk00fd6ec4 != NULL) {
        PCGraphicsError();
    }
    g_unk00fd6ec4 = owner;
    g_unk00f8c268 = g_unk00f286c0;
    g_unk00f24308 = g_unk00f286c0;
    g_unk00f192f4 = g_unk00fc8630;
    g_unk00f194ac = g_unk00fc8630;
    g_unk00fd6ec8 = value;
    g_unk00f19288 = 0;
    g_unk00fd5b10 = g_unk00f24330;
    return 1;
}
