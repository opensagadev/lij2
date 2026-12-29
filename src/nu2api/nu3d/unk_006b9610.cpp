// from lij1 nu2api/nu3d/unk_006ca660.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <math.h>
#include <stdio.h>
#include <xmemory>
#include <stddef.h>
#include <string.h>
struct nushaderprogram_s;

struct nueffecttex_s {
    u8 pad[0x38];
};

struct PC_EFFECT_SURFACE;

struct PC_EFFECT_SURFACE {
    i32 f0;
    u8 f4;
    char pad5[3];
    i32 f8;
    i16 fc;
    char pad0e[2];
    i32 f10;
    i16 f14;
    i16 f16;
    i16 registry_index;
    char pad1a[6];
    PC_EFFECT_SURFACE();
    ~PC_EFFECT_SURFACE();
    void Reset();
};

struct NUATTACH_s : PC_EFFECT_SURFACE {
    void FUN_005e8930(nueffecttex_s *tex, i32 a, i32 b); // attach
    void Unk006bf090();                                  // release
};

struct nushaderprogram_s;

struct NuPostFilter {
    static void copy(nueffecttex_s *a0, i32 a1, nueffecttex_s *a2, i32 a3, nushaderprogram_s *a4, nueffecttex_s *a5);
    static void blurSM1(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst, i32 dst_level, i32 a, i32 b, bool c, f32 scale,
                        nushaderprogram_s *program);
};

extern nushaderprogram_s *g_unk00fd63ac;
extern "C" void FUN_00676a10(void *src, const void *src_rect, void *dst, const void *dst_rect, i32 filter);
void FUN_006b3760(void *info, void *src, void *tex0, i32 nib, nushaderprogram_s *shaders, void *tex1);

static __forceinline void Unk6d2020Stretch(nueffecttex_s *a0, i32 a1, nueffecttex_s *a2, i32 a3) {
    static PC_EFFECT_SURFACE s_src;
    static PC_EFFECT_SURFACE s_dst;
    ((NUATTACH_s *)&s_src)->FUN_005e8930(a2, a3, 0);
    ((NUATTACH_s *)&s_dst)->FUN_005e8930(a0, a1, 0);
    bool differs = s_dst.f14 != s_src.f14 || s_dst.f16 != s_src.f16;
    FUN_00676a10((void *)s_src.f8, 0, (void *)s_dst.f8, 0, differs ? 2 : 0);
}

void NuPostFilter::copy(nueffecttex_s *a0, i32 a1, nueffecttex_s *a2, i32 a3, nushaderprogram_s *a4, nueffecttex_s *a5) {
    if (a4 == g_unk00fd63ac) {
        Unk6d2020Stretch(a0, a1, a2, a3);
    } else {
        FUN_006b3760(a0, (void *)a1, a2, a3, a4, a5);
    }
}
