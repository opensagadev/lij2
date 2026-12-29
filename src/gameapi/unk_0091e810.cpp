// from lij1 gameapi/losehat_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>

static f32 NuFabs(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
}

struct nuvec_s;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
int qrand(void);
i32 NuAngSub(i32 a, i32 b);
void PartRandomizeSeedsUnk(char *p);

void FUN_0091e810(char *p) {
    *(u32 *)(p + 0x11c) |= 0x80;
    PartRandomizeSeedsUnk(p);
    i32 ang = NuAngSub(0xa000, qrand() / 4);
    f32 *v = (f32 *)(p + 0x80);
    NuVecRotateY((nuvec_s *)v, (nuvec_s *)v, ang);
    f64 q = 0.25;
    ((f32 *)(p + 0x80))[0] *= q;
    *(u32 *)(p + 0x1c0) = 0;
    *(f32 *)(p + 0x88) *= q;
    *(f32 *)(p + 0x84) = NuFabs(*(f32 *)(p + 0x84));
}
