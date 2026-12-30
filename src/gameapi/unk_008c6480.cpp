// from lb1 batman/unk_0040d270.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
struct numtx_s;
struct nuvec_s;
typedef struct numtx_s NUMTX;
typedef struct nuvec_s NUVEC;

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

typedef struct numtx_s NUMTX;

struct nuhspecial_s {
    u8 pad00[0xc];
};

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

extern TIMER_s GameTimer;
float NuFmod(float a, float b);

static f32 FUN_008c4d60(i32 angle) {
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

void NuMtxSetRotationZ(NUMTX *m, i32 a);
void NuMtxTranslate(NUMTX *m, NUVEC *v);
void NuMtxRotateY(NUMTX *m, i32 a);
void NuMtxPreRotateY(NUMTX *m, i32 a);

struct LEVEL_OBJECT_RUNTIME_s {
    u8 pad00[0xe];
    u8 active; // 0xe
    u8 pad0f;
};

struct WORLDINFO_s {
    u8 pad00[0x34c];
    LEVEL_OBJECT_RUNTIME_s *lev_objs; // 0x34c
    u8 pad350[0x5078];
};

extern WORLDINFO_s *WORLD;

struct Slot40d5f0 {
    i32 id; // 0x0
    u8 pad04[0x10];
};

struct Group40d5f0 {
    // size 0x190
    union {
        Slot40d5f0 slots[19];

        struct {
            char pad0[0x164];
            i32 owner; // 0x164
            char pad168[0x174 - 0x168];
            i32 f174;
            char pad178[0x184 - 0x178];
            i16 f184;
            i16 f186;
        };
    };

    u8 pad188;
    u8 active; // 0x189
    u8 pad18a[0x6];
};

extern Group40d5f0 lb1_var_009be678[8];
static f32 FUN_008c4d60(i32 angle);
i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

int NuSpecialDrawAtAlpha(struct nuhspecial_s *, struct numtx_s *, float, int);
typedef i32 (*NuSpecialDrawAtAlpha_fn)(nuhspecial_s *sp, numtx_s *mtx, f32 alpha);

struct Unk40f070Rec {
    u8 pad00[0xc8];
    NUVEC pos; // 0xc8
    u8 padd4[0xa8];
    i32 rot; // 0x17c
    u16 ry;  // 0x180
    u16 pry; // 0x182
    i16 s1;  // 0x184
    i16 s2;  // 0x186
    u8 pad188;
    u8 active; // 0x189
    u8 pad18a[0x6];
};

void FUN_008c6480(void) {
    f32 mtx[16];
    f32 alpha = (f32)(FUN_008c4d60((i32)((NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f) * 2.0f) * 65536.0)) * (f64)0.15f + (f64)0.85f);
    Unk40f070Rec *r = (Unk40f070Rec *)lb1_var_009be678;
    for (i32 i = 0; i < 8; i++, r++) {
        if (r->active) {
            NuMtxSetRotationZ((numtx_s *)mtx, r->rot);
            NuMtxRotateY((numtx_s *)mtx, r->ry);
            NuMtxPreRotateY((numtx_s *)mtx, r->pry);
            NuMtxTranslate((numtx_s *)mtx, &r->pos);
            if (r->s1 != -1) {
                if (((char *)WORLD->lev_objs)[r->s1 * 16 + 0xe]) {
                    NuSpecialDrawAt((nuhspecial_s *)((char *)WORLD->lev_objs + r->s1 * 16), (numtx_s *)mtx);
                }
            }
            if (r->s2 != -1) {
                if (((char *)WORLD->lev_objs)[r->s2 * 16 + 0xe]) {
                    ((NuSpecialDrawAtAlpha_fn)NuSpecialDrawAtAlpha)((nuhspecial_s *)((char *)WORLD->lev_objs + r->s2 * 16), (numtx_s *)mtx,
                                                                    alpha);
                }
            }
        }
    }
}
