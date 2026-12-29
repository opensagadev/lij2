// from lij1 gameapi/playeritems_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
extern float g_unk00e00e90[][2];

u32 FUN_00485f70(int idx) {
    int i = idx % 4;
    i32 g = (i32)(g_unk00e00e90[i][0] * -140.0);
    i32 b = (i32)(g_unk00e00e90[i][0] * -15.0);
    i32 a = (i32)(g_unk00e00e90[i][0] * 70.0);
    i32 r = ((0x73 - g) << 8) & 0xff00;
    r |= (-16 - b) & 0xff;
    return ((a | -256) << 16) | r;
}
