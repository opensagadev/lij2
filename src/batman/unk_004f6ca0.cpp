// from lb1 batman/unk_004f6ca0.cpp

#include "../gameapi/emptystring_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
void NuRndrRect2di(i32 x, i32 y, i32 w, i32 h, u32 colour, void *material);

struct FADEMTL_s;
extern FADEMTL_s *g_unk0105b7f0;

void FUN_005a1900(i32 unused, i32 unused2, f32 v) {
    u32 c = ((u32)(i32)(v * 100.0) << 24) | 0xffffff;
    ((void (*)(i32, i32, i32, i32, u32, i32))NuRndrRect2di)(0, 0, 0x2800, 0xe20, c, (i32)g_unk0105b7f0);
}

void FUN_005a1900(i32 unused, i32 unused2, f32 v);
