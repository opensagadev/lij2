// from lij1 legogame/unk_005ef2e0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>

typedef struct PUSHBLOCK_s {
    u8 pad00[0xf4];
} PUSHBLOCK;

extern f32 PushBlockGapEpsilon;
extern "C" PUSHBLOCK *BlockInBlock(void *world_ptr, void *block_ptr, i32 excluded, PUSHBLOCK **support);

struct Unk5ef400Pos {
    u8 pad00[0x4];
    f32 f4; // 0x4
};

struct Unk5ef400Obj {
    f32 f0; // 0x0
    u8 pad04[0x18];
    Unk5ef400Obj *p1c; // 0x1c
    u8 pad20[0xa4];
    f32 f4; // 0xc4
    u8 padc8[0x7c];
    Unk5ef400Pos *p58; // 0x144
    u8 pad148[0x64];
    f32 fcc; // 0x1ac
    u8 pad1b0[0x8];
    f32 fd8; // 0x1b8
};

void FUN_0088e8b0(void *a, Unk5ef400Obj *o, void *c) {
    BlockInBlock(a, (PUSHBLOCK *)o, (i32)c, (PUSHBLOCK **)&o->p1c);
    f64 k = PushBlockGapEpsilon;
    if (o->p1c != 0) {
        o->f4 = o->p1c->p58->f4 + o->p1c->fd8 + k;
    }
    f32 t = o->fcc + o->p58->f4;
    t = t - o->f4;
    o->f0 = t;
    if (t > k + 0.0) {
        o->p58->f4 = o->p58->f4 - t;
        o->f0 = 0.0f;
    }
}
