// from lij1 legogame/credits_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>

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

struct nuhspecial_s {
    u8 pad00[0xc];
};

typedef struct nuhspecial_s NUHSPECIAL;
struct numtx_s;
typedef struct numtx_s NUMTX;

typedef struct LEVELDATA_s {
    u8 pad00[0x177];
    u8 max_pushblock_endpos; // 0x177
    u8 pad178[0x40];
} LEVELDATA;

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

extern float LevTime[];

struct Unk4a64e0Entry {
    i16 id; // 0x0
    u8 b2;  // 0x2
    u8 b3;  // 0x3
};

extern nuhspecial_s LevHSpecial[];
extern f32 FRAMETIME;
i32 NuSpecialExistsFn(nuhspecial_s *special);
extern Unk4a64e0Entry FreePlayModelList[];
extern i32 g_unk00f0f56c;
extern i16 g_unk010569f0[];

i32 Unk_AddCreditEntry(i32 id, u8 flag) {
    i32 count;
    i32 i;
    if (id == -1) {
    full:
        return 0;
    }
    count = g_unk00f0f56c;
    if (count >= 0x50) {
        goto full;
    }
    if (count < 2) {
        g_unk010569f0[count] = (i16)id;
    }
    for (i = 0; i < count; i++) {
        if (FreePlayModelList[i].id == id) {
            return 0;
        }
    }
    FreePlayModelList[count].id = (i16)id;
    FreePlayModelList[count].b2 = 1;
    FreePlayModelList[count].b3 = flag;
    count++;
    g_unk00f0f56c = count;
    FreePlayModelList[count].id = -1;
    return 1;
}

typedef struct nufpar_s NUFPAR;
i32 NuFParGetInt(NUFPAR *parser);
extern LEVELDATA *levelconfig_ldata;

void LC_BL_max_pushblock_endpos(NUFPAR *parser) {
    levelconfig_ldata->max_pushblock_endpos = NuFParGetInt(parser);
    if (levelconfig_ldata->max_pushblock_endpos > 0x20) {
        levelconfig_ldata->max_pushblock_endpos = 0x20;
    }
}

extern "C" i32 GAMEDEMO;

int NuSpecialDrawAtAlpha(struct nuhspecial_s *, struct numtx_s *, float, int);
typedef i32 (*NuSpecialDrawAtAlpha_fn)(nuhspecial_s *handle, numtx_s *matrix, f32 alpha);

extern struct LEVELDATA_s *NewLData;
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);

void FUN_005684b0(void) {
    f32 ft = FRAMETIME;
    (*(f32 *)&LevTime) = (*(f32 *)&LevTime) + ft;
    if ((*(f32 *)&LevTime) > 9.3f && GAMEDEMO == 1 && (*(i32 *)&NewLData) == 0) {
        (*(f32 *)&LevTime) = 9.3f;
    }
    if (NuSpecialExistsFn(LevHSpecial) != 0 && (*(f32 *)&LevTime) < 9.9f) {
        numtx_s mtx = *NuSpecialGetDrawMtx(LevHSpecial);
        f32 alpha;
        if ((*(f32 *)&LevTime) <= 9.3f) {
            alpha = 1.0f;
        } else {
            alpha = NuSinApprox(0x4000 - (i32)((((*(f32 *)&LevTime) - (f64)9.3f) / (f64)0.6f) * -16384.0));
        }
        ((NuSpecialDrawAtAlpha_fn)NuSpecialDrawAtAlpha)(LevHSpecial, &mtx, alpha);
    }
}
