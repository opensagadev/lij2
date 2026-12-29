// from lij1 nu2api/nulgt_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>

typedef struct nudisplay_scene_view_s {
    u8 pad00[0x60];
    i32 sort_count; // 0x60
    u8 pad64[0x20];
} NUDISPLAY_LIST_VIEW;

struct Unk6f8160Obj {
    u8 pad00[0x134];
    u32 f12c; // 0x134
};

struct Unk6f8160Scene {
    u8 pad00[0x10];
    i32 f10; // 0x10
    u8 pad14[0x64];
    Unk6f8160Obj *f78; // 0x78
    u8 pad7c[0x14];
};

void FUN_005e5a30(NUDISPLAY_LIST_VIEW *sc, u32 *p) {
    Unk6f8160Scene *scene = (Unk6f8160Scene *)sc;
    Unk6f8160Obj *o = scene->f78;
    i32 size = (scene->f10 + 7) / 8;

    o->f12c = (*p + 0x7f) & ~0x7f;
    *p = ((*p + 0x7f) & ~0x7f) + size;
}
