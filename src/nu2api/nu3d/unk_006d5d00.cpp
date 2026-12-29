// from lij1 nu2api/nu3d/unk_0070acb0.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <string.h>
#include <stdarg.h>
#include <stdio.h>
struct Fix0072c220A;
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
extern void lij1_fn_006d46c0(void);
extern "C" int NuFileLoadBuffer(char *filepath, void *buf, int buf_size);
struct Fix0072c220A;
extern Fix0072c220A *FUN_005dcf30(Fix0072c220A *a, u32 base);

struct AnimHeader0070d410 {
    i32 size;                // 0x0
    u32 base;                // 0x4
    Fix0072c220A *animation; // 0x8
};

extern "C" void *NuAnimData2Load(char *path, VARIPTR *buffer, VARIPTR *buffer_end) {
    buffer->addr = (buffer->addr + 15) & ~15u;
    i32 size = NuFileLoadBuffer(path, buffer->void_ptr, (i32)(buffer_end->addr - buffer->addr));
    if (size == 0) {
        // The empty diagnostic stub leaves the caller's EAX, reused as the size.
        size = ((i32(*)(char *))lij1_fn_006d46c0)(path);
    }
    AnimHeader0070d410 *header = (AnimHeader0070d410 *)buffer->void_ptr;
    buffer->addr += size;
    if (header->size != 1) {
        ((void (*)(char *))lij1_fn_006d46c0)(path);
    }
    header->base = (u32)header - header->base;
    header->animation = FUN_005dcf30(header->animation, header->base);
    return header->animation;
}
