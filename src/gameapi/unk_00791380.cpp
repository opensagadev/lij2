// from lb1 batman/unk_0059d680.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

struct vufnt_s;
extern struct vufnt_s *QFont2D;
typedef struct vufnt_s VUFNT;
extern f32 g_unk00ec6468;
extern f32 g_unk00ec646c;
extern f32 g_unk00ec6470;
extern f32 g_unk00ec6474;
void NuQFntSetSpaceWidth(VUFNT *, f32);
void SetQFont2D(void);
void NuQFntSet(VUFNT *font);

struct TextResetView {
    u8 pad00[0x3eac];
    i32 enabled; // 0x3eac
};

extern f32 TextScaleX;
extern f32 TextScaleY;
extern i32 g_unk00ed5a00;
extern i32 g_unk00ed5a04;
extern i32 g_unk00ed5a08;
void FUN_009ad1d0(i32 v);

struct TextFontView {
    u8 pad00[0x3eac];
    VUFNT *font; // 0x3eac
};

i32 Text_SelectFont(TextFontView *t) {
    if (t->font) {
        NuQFntSet(t->font);
        FUN_009ad1d0((i32)t->font);
        NuQFntSetSpaceWidth(t->font, 24.0f);
        g_unk00ec6468 = TextScaleX;
        g_unk00ec646c = TextScaleY;
        g_unk00ed5a00 = 0xff;
        g_unk00ed5a04 = 0xff;
        g_unk00ed5a08 = 0xff;
        TextScaleX = TextScaleX * g_unk00ec6470;
        TextScaleY = TextScaleY * g_unk00ec6474;
        return 1;
    }
    return 0;
}

void FUN_00791410(TextResetView *view) {
    if (view->enabled != 0) {
        FUN_009ad1d0((i32)QFont2D);
        SetQFont2D();
        TextScaleX = g_unk00ec6468;
        g_unk00ed5a00 = -1;
        TextScaleY = g_unk00ec646c;
        g_unk00ed5a04 = -1;
        g_unk00ed5a08 = -1;
    }
}
