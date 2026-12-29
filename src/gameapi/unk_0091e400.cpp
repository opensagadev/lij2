// from lij1 gameapi/playeritems_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct PART_s {
    u8 pad00[0x250];
};

struct nuhspecial_s {
    u8 pad00[0xc];
};

typedef struct nuhspecial_s NUHSPECIAL;

struct WORLDINFO_s {
    u8 pad00[0x53c8];
};

extern WORLDINFO_s *WORLD;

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

void NuMtxSetRotationZ(numtx_s *m, i32 a);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);
void NuMtxMulR(numtx_s *m, numtx_s *m0, numtx_s *m1);
struct numtx_s;
typedef struct numtx_s NUMTX;
struct nuvec_s;

struct TIMER_s {
    // size 0x10

    union {
        struct {
            f32 time_elapsed;             // 0x00
            f32 last_time_elapsed;        // 0x04
            f32 time_elapsed_mod_seconds; // 0x08
        };

        nuvec_s elapsed_components; // 0x00
    };

    u8 pad0c[0x4];
};

typedef struct TIMER_s TIMER;
extern TIMER_s GameTimer;
struct WORLDINFO_s;
struct nuhspecial_s;
struct MkdCam;
extern void (*lij1_var_00ac9ffc)(i32, void *, void *, f32);
extern i32 g_unk00ec839c;
extern f32 g_unk00ec6508[];
extern struct GAMECAMERA_s *GameCam;
extern struct PART_s *Part;
i32 PartDraw_Flickerer(PART_s *p);
void SetLevelLights(void *set, f32 scale);

int NuSpecialDrawAt(struct nuhspecial_s *, struct numtx_s *, int);
typedef i32 (*NuSpecialDrawAt_fn)(nuhspecial_s *sp, numtx_s *mtx);

f32 NuFmod(f32 a, f32 b);

struct Unklb1x_5f0_c80Type {
    u8 pad00[0x30];
    u64 flags; // 0x30
};

struct Unklb1x_5f0_c80Raw {
    u32 d[16];
};

struct Unklb1x_5f0_c80Part {
    Unklb1x_5f0_c80Raw mtx; // 0x0
    u8 pad40[0x10c];
    u32 f14c; // 0x14c
    u8 pad150[0xc];
    u32 f148;           // 0x15c
    nuhspecial_s *f150; // 0x160
    u8 pad164[0xca];
    u8 f21a; // 0x22e
    u8 pad22f;
    f32 f21c; // 0x230
    u8 pad234[0x24];
    Unklb1x_5f0_c80Type *type; // 0x258
};

i32 FUN_0091e400(Unklb1x_5f0_c80Part *p) {
    i32 r = PartDraw_Flickerer((PART_s *)p);
    if (r != 0) {
        if (lij1_var_00ac9ffc != 0) {
            lij1_var_00ac9ffc(0, p, p->type, p->f21c);
        }
        if ((p->f148 & 2) != 0 && (p->f21a & 4) != 0 && p->type != 0 && (p->type->flags & 0x800000000ULL) != 0) {
            p->f148 &= ~0x200;
            if (p->f14c != 0) {
                u32 num = (u32)((u8 *)p - (*(u8 **)&Part)) / 0x250;
                Unklb1x_5f0_c80Raw mraw = p->mtx;
                u32 idx = num & 3;
                numtx_s *m = (numtx_s *)&mraw;
                SetLevelLights(*(void **)((u8 *)WORLD + 0x33c), g_unk00ec6508[idx]);
                if (((NuSpecialDrawAt_fn)NuSpecialDrawAt)((nuhspecial_s *)&p->f150, m) != 0) {
                    p->f148 |= 0x600;
                    if ((p->type->flags & 0x1000000000ULL) != 0 && g_unk00ec839c != -1 &&
                        *(char *)(*(u8 **)((u8 *)WORLD + 0x34c) + 0xe + g_unk00ec839c * 0x14) != 0) {
                        f32 sign = (num & 1) ? 1.0f : -1.0f;
                        NuMtxSetRotationZ(
                            m, (i32)((f32)(i32)((idx << 14) - (u16)(NuFmod(GameTimer.time_elapsed, 15.0f) / 15.0 * 65536.0)) * sign));
                        NuMtxMulR(m, m, (numtx_s *)((u8 *)(*(MkdCam **)&GameCam) + 0xb8));
                        NuMtxTranslate(m, (nuvec_s *)((u8 *)p + 0x30));
                        ((NuSpecialDrawAt_fn)NuSpecialDrawAt)((nuhspecial_s *)(*(u8 **)((u8 *)WORLD + 0x34c) + g_unk00ec839c * 0x14), m);
                    }
                }
                SetLevelLights(*(void **)((u8 *)WORLD + 0x33c), 1.0f);
            }
            r = 0;
        }
    }
    return r;
}

struct PART_s;

struct MkdCam {
    u8 pad00[0x128];
};
