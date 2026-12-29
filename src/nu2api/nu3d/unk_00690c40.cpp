// from lij1 nu2api/nu3d/nuspecial_unk.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct TEXTURE_ANIM_PROGRAM {
    // size 0x1bc
    TEXTURE_ANIM_PROGRAM *next;
    TEXTURE_ANIM_PROGRAM *previous; // 0x4
    u8 pad08[0x1ae];
    i16 flags; // 0x1b6
    u8 pad1b8[0x4];
};

extern struct NuTexAnmProg *g_texAnmProgs;
extern "C" void NuFree(void *addr, const char *file, int line);

void _NuTexAnimProgDestroy(TEXTURE_ANIM_PROGRAM *program) {
    if (program->previous != NULL) {
        program->previous->next = program->next;
    } else {
        (*(void **)&g_texAnmProgs) = program->next;
    }
    if (program->next != NULL) {
        program->next->previous = program->previous;
    }
    if ((program->flags & 1) != 0) {
        NuFree(program, "c:\\projects\\indy_branch\\nu2api\\nu3d\\nutexanm_gen.cpp", 353);
    }
}
