// from lij1 nu2api/nu3d/unk_0070acb0.cpp

#include "../../nu2api/nucore/common.h"
#include <stdlib.h>
#include <xmmintrin.h>
#include <stddef.h>
#include <string.h>
#include <stdarg.h>
#include <stdio.h>
struct HdrView;
struct RelocHdr;
struct numtx_s;
typedef struct numtx_s NUMTX;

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

typedef struct numtx_s NUMTX;

struct AnimFixHdr0072c390 *FUN_0072c390(struct AnimFixHdr0072c390 *, unsigned int, int, unsigned int);
typedef void *(*FUN_0072c390_fn)(void *h, u32 base, i32 mode, u32 extra);

struct HdrView;
struct RelocHdr;
i32 lij1_fn_006e2840(HdrView *h);
void FUN_005dde30(RelocHdr *h, i32 d);

void *FUN_0066d5e0(void **data, VARIPTR *cursor) {
    void *source = *data;
    if (source == 0) {
        return 0;
    }
    if ((*(u32 *)source & 0xffffff00) == 0x414e4900) {
        u32 size = lij1_fn_006e2840((HdrView *)source);
        void *destination = (void *)((cursor->addr + 15) & ~15u);
        cursor->addr = ((cursor->addr + 15) & ~15u) + size;
        *data = destination;
        memcpy(destination, source, size);
        FUN_005dde30((RelocHdr *)destination, (i32)((u32)destination - (u32)source));
        return destination;
    }
    cursor->addr = (cursor->addr + 15) & ~15u;
    source = *data;
    memcpy(cursor->void_ptr, source, *(i16 *)((char *)source + 0xa));
    u32 delta = cursor->addr - (u32)source;
    void *result = ((FUN_0072c390_fn)FUN_0072c390)(source, delta, 0, 0);
    cursor->addr += *(i16 *)((char *)result + 0xa);
    return result;
}
