// from lij1 gameapi/screen_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
int qrand(void);

static f32 FUN_00839e90(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

typedef struct nuvec_s {
    f32 x; // 0x0
    f32 y; // 0x4
    f32 z;
    u8 pad_c[0x4]; // 0x8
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

typedef struct nuhspecial_s NUHSPECIAL;

int NuSpecialDrawAtAlpha(struct nuhspecial_s *, struct numtx_s *, float, int);
typedef i32 (*NuSpecialDrawAtAlpha_fn)(nuhspecial_s *, NUMTX *, f32);

int NuSpecialExistsFn(nuhspecial_s *sp);
extern nuhspecial_s RenderBackdropSpecials[4];
extern struct NUGSCN_s *backdrop_scene;
extern void (*g_unk0105b84c)(f32 *);
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);

void BackDrop_Draw(f32 alpha, i32 flag) {
    if ((*(i32 *)&backdrop_scene) != 0) {
        if (flag == 0 && g_unk0105b84c != NULL) {
            g_unk0105b84c(&alpha);
        }
        if (alpha > 0.0f) {
            nuhspecial_s *sp;
            for (sp = RenderBackdropSpecials; (i32)sp < (i32)&RenderBackdropSpecials[4]; sp++) {
                if (NuSpecialExistsFn(sp)) {
                    NUMTX mtx = *NuSpecialGetDrawMtx(sp);
                    ((NuSpecialDrawAtAlpha_fn)NuSpecialDrawAtAlpha)(sp, &mtx, alpha);
                    NUVEC p = *(NUVEC *)&mtx.m30;
                    u16 ang = (u16)qrand();
                    for (i32 i = 3; i != 0; i--) {
                        mtx.m30 = FUN_00839e90(ang) * (f64)0.01f + p.x;
                        mtx.m31 = FUN_00839e90(ang + 0x4000) * (f64)0.01f + p.y;
                        mtx.m32 = p.z;
                        ((NuSpecialDrawAtAlpha_fn)NuSpecialDrawAtAlpha)(sp, &mtx, alpha);
                        ang += 0x5555;
                    }
                }
            }
        }
    }
}
