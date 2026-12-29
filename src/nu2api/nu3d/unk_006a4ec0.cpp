// from lij1 nu2api/nu3d/nuspecial_unk.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct numtx_s;
typedef struct numtx_s NUMTX;
i32 NuStrCpy(char *dst, const char *src);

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

struct TEXTURE_ANIM_PROGRAM {
    u8 pad00[0x8];
    char name[32]; // 0x8
    u8 pad28[0x18e];
    i16 flags; // 0x1b6
    u8 pad1b8[0x4];
};

void NuTexAnimProgInit(TEXTURE_ANIM_PROGRAM *program);
extern "C" void *NuAllocUntracked(int size, const char *file, int line);

TEXTURE_ANIM_PROGRAM *NuTexAnimProgCreate(VARIPTR *buffer, i32 extra_bytes, const char *name) {
    TEXTURE_ANIM_PROGRAM *program;
    if (buffer != NULL) {
        program = (TEXTURE_ANIM_PROGRAM *)buffer->addr;
        buffer->addr += sizeof(*program) + extra_bytes;
    } else {
        program = (TEXTURE_ANIM_PROGRAM *)NuAllocUntracked(sizeof(*program) + extra_bytes,
                                                           "c:\\projects\\indy_branch\\nu2api\\nu3d\\nutexanm_gen.cpp", 402);
    }
    if (program != NULL) {
        NuTexAnimProgInit(program);
        if (buffer == NULL) {
            program->flags |= 1;
        }
        if (name != NULL) {
            NuStrCpy(program->name, name);
        }
    }
    return program;
}
