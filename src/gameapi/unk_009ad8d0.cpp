// from lij1 gameapi/saveload_unk.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <xmmintrin.h>
#include <stddef.h>
#include <stdio.h>
extern struct vufnt_s *QFont2D;
extern void *g_unk0109b380;
extern f32 g_unk00ed59a8;

struct FntEnt0069bd40 {
    u16 id;  // 0x0
    u16 idx; // 0x2
};

struct FntGlyph0069bd40 {
    u8 pad00[0x8];
    f32 f8; // 0x8
};

struct Fnt0069bd40 {
    u8 pad00[0xc];
    i32 count; // 0xc
    u8 pad10[0x4];
    f32 f14; // 0x14
    u8 pad18[0x1c];
    FntGlyph0069bd40 *tab34; // 0x34
    FntEnt0069bd40 *list38;  // 0x38
};

void FUN_006c3f10(struct Fnt006c3f10 *dst_, struct Fnt006c3f10 *src_) {
    Fnt0069bd40 *dst = (Fnt0069bd40 *)dst_;
    Fnt0069bd40 *src = (Fnt0069bd40 *)src_;
    Fnt0069bd40 *game = dst;
    Fnt0069bd40 *btn = src;
    if (game == NULL) {
        game = (Fnt0069bd40 *)(*(void **)&QFont2D);
    }
    if (btn == NULL) {
        btn = (Fnt0069bd40 *)g_unk0109b380;
    }
    dst = game;
    src = btn;
    if (dst != NULL && src != NULL) {
        f32 ratio = dst->f14 / src->f14 * g_unk00ed59a8;
        for (i32 i = 0; i < src->count; i++) {
            for (i32 j = 0; j < dst->count; j++) {
                if (dst->list38[j].id == src->list38[i].id) {
                    if (src->list38[i].id >= 0x531 && src->list38[i].id <= 0x544) {
                        f32 v = src->tab34[src->list38[i].idx].f8 * ratio;
                        dst->tab34[dst->list38[j].idx].f8 = v;
                    }
                    break;
                }
            }
        }
    }
}
