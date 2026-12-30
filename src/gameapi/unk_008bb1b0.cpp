// from lb1 batman/powerup_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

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

struct numtx_s;
typedef struct numtx_s NUMTX;
struct nuvec_s;

struct nuhspecial_s {
    u8 pad00[0xc];
};

void NuMtxPreScale(NUMTX *m, NUVEC *s);
typedef struct numtx_s NUMTX;
typedef struct nuvec_s NUVEC;
extern f32 g_unk00ecdb00;
extern f32 g_unk00ecdb08;

struct Unk0048d210Obj {
    u8 pad00[0x100];
    f32 f100; // 0x100
    u8 pad104[0x58];
    u32 flags148;       // 0x15c
    char special150[4]; // 0x160
};

int NuSpecialDrawAt(struct nuhspecial_s *, struct numtx_s *, int);
typedef int (*NuSpecialDrawAt_fn)(nuhspecial_s *sp, numtx_s *mtx);

i32 FUN_008bb1b0(Unk0048d210Obj *o) {
    nuvec_s v;
    v.x = (1.0f - o->f100 / g_unk00ecdb00) * g_unk00ecdb08;
    if (v.x > 0.0f) {
        numtx_s m = *(numtx_s *)o;
        v.z = v.x;
        v.y = v.x;
        NuMtxPreScale(&m, &v);
        if (((NuSpecialDrawAt_fn)NuSpecialDrawAt)((nuhspecial_s *)o->special150, &m)) {
            o->flags148 |= 0x600;
        }
    }
    return 0;
}
