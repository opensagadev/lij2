// from lij1 legogame/shop_unk.cpp

#include "../nu2api/nucore/common.h"
struct numtx_s;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

struct nuhspecial_s {
    u8 pad00[0xc];
};

struct LEVEL_OBJECT_RUNTIME_s {
    u8 pad00[0x10];
};

struct WORLDINFO_s {
    u8 pad00[0x2ad0];
    LEVEL_OBJECT_RUNTIME_s *lev_objs; // 0x2ad0
    u8 pad2ad4[0x2858];
    void *shop; // 0x532c
};

extern "C" WORLDINFO_s *WORLD;
extern "C" float NuFmod(float a, float b);
extern "C" i32 NuSpecialExistsFn(nuhspecial_s *sp);

struct TIMER_s {
    union {
        struct {
            f32 time_elapsed;
            f32 last_time_elapsed;
            f32 time_elapsed_mod_seconds;
        };

        nuvec_s elapsed_components;
    };

    u8 pad0c[0x4];
};

extern TIMER_s GameTimer;

struct COLLECTID {
    i16 id; // 0x0
    u8 pad02[0x1a];
};

COLLECTID *CollectIDUnlocked(i32 id);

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

void NuMtxSetScale(NUMTX *m, NUVEC *s);
void NuMtxTranslate(NUMTX *m, NUVEC *v);
extern "C" i32 NuSpecialDrawAtAlpha(void *sp, void *m, f32 alpha);

static f32 NuSinApprox(i32 angle) {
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

static f32 NuCosApprox(i32 angle) {
    return NuSinApprox(angle + 0x4000);
}

static void NuMtxRotateXInline(f32 *m, i32 a) {
    f32 cosx = NuCosApprox(a);
    f32 sinx = NuSinApprox(a);
    f32 m01 = m[1];
    f32 m11 = m[5];
    f32 m21 = m[9];
    f32 m31 = m[13];

    m[1] = -(m[2] * sinx) + m01 * cosx;
    m[2] = m01 * sinx + m[2] * cosx;
    m[5] = m11 * cosx - m[6] * sinx;
    m[6] = m11 * sinx + m[6] * cosx;
    m[9] = m21 * cosx - m[10] * sinx;
    m[10] = m21 * sinx + m[10] * cosx;
    m[13] = m31 * cosx - m[14] * sinx;
    m[14] = m31 * sinx + m[14] * cosx;
}

static void NuMtxRotateYInline(f32 *m, i32 a) {
    f32 cosx = NuCosApprox(a);
    f32 sinx = NuSinApprox(a);
    f32 m00 = m[0];
    f32 m10 = m[4];
    f32 m20 = m[8];
    f32 m30 = m[12];

    m[0] = m00 * cosx + m[2] * sinx;
    m[2] = m[2] * cosx - m00 * sinx;
    m[4] = m10 * cosx + m[6] * sinx;
    m[6] = m[6] * cosx - m10 * sinx;
    m[8] = m20 * cosx + m[10] * sinx;
    m[10] = m[10] * cosx - m20 * sinx;
    m[12] = m30 * cosx + m[14] * sinx;
    m[14] = m[14] * cosx - m30 * sinx;
}

static void NuMtxRotateZInline(f32 *m, i32 a) {
    f32 cosx = NuCosApprox(a);
    f32 sinx = NuSinApprox(a);
    f32 m00 = m[0];
    f32 m10 = m[4];
    f32 m20 = m[8];
    f32 m30 = m[12];

    m[0] = -(m[1] * sinx) + m00 * cosx;
    m[1] = m00 * sinx + m[1] * cosx;
    m[4] = m10 * cosx - m[5] * sinx;
    m[5] = m10 * sinx + m[5] * cosx;
    m[8] = m20 * cosx - m[9] * sinx;
    m[9] = m20 * sinx + m[9] * cosx;
    m[12] = m30 * cosx - m[13] * sinx;
    m[13] = m30 * sinx + m[13] * cosx;
}

struct CHARACTERDATA;
extern CHARACTERDATA *CDataList;

static void FUN_0068c250(char *item, f32 *pos, f32 scale, f32 ypush, u16 xrot, u16 yrot, u16 zrot) {
    char *s = (char *)WORLD->shop;
    if (s != 0) {
        pos[2] = (f32)(pos[2] + (f64)0.4f);
        if (*(i32 *)(s + 0x564) > 0) {
            if (NuSpecialExistsFn((nuhspecial_s *)(s + 0xc)) != 0) {
                i32 id;
                i32 unavail;
                f32 alpha;
                f32 sc[3];
                f32 m[16];
                i32 icon;
                if (item == s + 0x880) {
                    item = *(char **)(s + 0xb40) -
                           (i32)(NuFmod(GameTimer.time_elapsed, (f32)(*(i32 *)(s + 0x564) * (f64)0.2f)) / (f64)-0.2f) * 0x74;
                }
                id = *(u16 *)(item + 0x60);
                unavail = 1;
                if (CollectIDUnlocked(id) != 0 && item[0x63] == 1) {
                    unavail = 0;
                }
                alpha = CollectIDUnlocked(id) != 0 ? 1.0f : 0.5f;
                sc[0] = sc[1] = sc[2] = (f32)(scale * 3.0);
                NuMtxSetScale((numtx_s *)m, (nuvec_s *)sc);
                pos[0] = (f32)(pos[0] - (f64)0.02f);
                pos[2] = (f32)(pos[2] - (f64)0.4f);
                NuMtxTranslate((numtx_s *)m, (nuvec_s *)pos);
                m[13] = m[13] + ypush;
                NuSpecialDrawAtAlpha((nuhspecial_s *)(s + 0xc), (numtx_s *)m, 1.0f);
                sc[0] = sc[1] = sc[2] = scale;
                NuMtxSetScale((numtx_s *)m, (nuvec_s *)sc);
                NuMtxRotateXInline(m, xrot);
                NuMtxRotateYInline(m, yrot);
                NuMtxRotateZInline(m, zrot);
                pos[0] = (f32)(pos[0] + (f64)0.02f);
                NuMtxTranslate((numtx_s *)m, (nuvec_s *)pos);
                m[13] = m[13] + ypush;
                icon = *(i16 *)((char *)CDataList + id * 0x48 + 0x16);
                if (icon != -1) {
                    if (unavail != 0) {
                        icon = icon + 1;
                    }
                    if (((char *)(WORLD)->lev_objs)[icon * 16 + 0xe]) {
                        NuSpecialDrawAtAlpha((nuhspecial_s *)((char *)(WORLD)->lev_objs + icon * 16), (numtx_s *)m, alpha);
                    }
                }
            }
        }
    }
}

void FUN_006aa6f0(char *item, f32 *pos, f32 scale, f32 ypush, u16 xrot, u16 yrot, u16 zrot) {
    FUN_0068c250(item, pos, scale, ypush, xrot, yrot, zrot);
}

struct nuvec_s;
