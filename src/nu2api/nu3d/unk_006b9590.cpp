// from lij1 nu2api/nu3d/numtl_unk.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
#include <stddef.h>
#include <float.h>

typedef struct numtx_s {
    f32 m00;
    f32 m01;
    f32 m02;
    f32 m03;
    f32 m10;
    f32 m11;
    f32 m12;
    f32 m13;
    f32 m20;
    f32 m21;
    f32 m22;
    f32 m23;
    f32 m30;
    f32 m31;
    f32 m32;
    f32 m33;
} NUMTX;

struct numtx_s;
typedef struct numtx_s NUMTX;

typedef struct nunativetex_s {
    u8 pad00[0x28];
} NUNATIVETEX;

extern "C" NUNATIVETEX **g_unk00f829ac;
extern i32 lij1_var_029ef2fc;
extern i32 *g_unk00fb48e8;
extern i32 g_unk00f2c954;
extern "C" void NuTexInitExPS(VARIPTR *buffer);

void NuTexInitEx(VARIPTR *buffer, i32 count) {
    NUNATIVETEX **list;
    i32 *order;
    u32 a;
    lij1_var_029ef2fc = count;
    a = buffer->addr + 3;
    list = (NUNATIVETEX **)(a & ~3u);
    g_unk00f829ac = list;
    buffer->addr = (a & ~3u) + count * sizeof(*list);
    memset(list, 0, count * sizeof(*list));
    a = buffer->addr + 3;
    order = (i32 *)(a & ~3u);
    g_unk00fb48e8 = order;
    buffer->addr = (a & ~3u) + count * sizeof(*order);
    memset(order, 0, count * sizeof(*order));
    g_unk00f2c954 = 0;
    NuTexInitExPS(buffer);
}
