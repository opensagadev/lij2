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

// from lij1 legogame/credits_unk.cpp
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <d3d9types.h>
typedef i32 NUANG;
struct numtx_sLb1;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

typedef struct nuvec4_s { // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0xc
} NUVEC4;

typedef struct numtx_sLb1 { // size 0x40

    union { // size 0x40

        struct {     // size 0x40
            f32 m00; // 0x00
            f32 m01; // 0x04
            f32 m02; // 0x08
            f32 m03; // 0x0c
            f32 m10; // 0x10
            f32 m11; // 0x14
            f32 m12; // 0x18
            f32 m13; // 0x1c
            f32 m20; // 0x20
            f32 m21; // 0x24
            f32 m22; // 0x28
            f32 m23; // 0x2c

            union { // size 0xc

                struct {     // size 0xc
                    f32 m30; // 0x30
                    f32 m31; // 0x34
                    f32 m32; // 0x38
                };

                NUVEC translation;
            }; // 0x30

            f32 m33; // 0x3c
        };

        NUVEC4 rows[4];
    }; // 0x00
} NUMTXLb1;

void NuMtxPreScale(struct numtx_s *, struct nuvec_s *);
typedef void (*NuMtxPreScale_fn)(NUMTXLb1 *matrix, NUVEC *scale);
void NuMtxPreRotateZ(struct numtx_s *, int);
typedef void (*NuMtxPreRotateZ_fn)(NUMTXLb1 *, NUANG);
struct nugscn_s;

struct nugscn_s {
    u8 pad00[0x114];
};

i32 NuStrCpy(char *dst, const char *src);
void NuStrCat(char *str, const char *ext);
typedef i32 NUANG;
typedef struct numtx_sLb1 NUMTXLb1;
struct nuvec_s;
extern i32 g_unk010585c8;
extern i32 Text_Language;

struct WORLDINFO_s {
    u8 pad00[0x18c];
    nugscn_s *scn148; // 0x18c
    u8 pad190[0x51a0];
};

i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);
extern f32 LevTime[16];
extern i32 lij1_var_00ad33f0;
extern f32 lij1_var_00ad3758;
extern nuhspecial_s LevHSpecial[];
i32 NuSpecialExistsFn(nuhspecial_s *special);
i32 NuStrCpy(char *dst, const char *src);
void NuStrCat(char *str, const char *ext);
char *Text_GetLanguagePath(i32 language);

// from saga-pc legogame/levels.cpp
#include <new>
struct level_data_s;
struct nufpar_sTcs;

typedef struct nufpar_sTcs {
    u8 pad00[0x584];
} NUFPARTcs;

int NuFParGetInt(struct nufpar_s *);
typedef i32 (*NuFParGetInt_fn)(NUFPARTcs *parser);
float NuFParGetFloat(struct nufpar_s *);
typedef f32 (*NuFParGetFloat_fn)(NUFPARTcs *parser);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct level_data_s {
    u8 pad00[0x16c];
    i16 max_gameantinodes; // 0x16c
    u8 pad16e[0x4];
    u8 max_torpmachines; // 0x172
    u8 pad173[0x6];
    u8 max_securitydoors; // 0x179
    u8 pad17a[0xc];
    f32 wind_speed; // 0x186
    f32 wind_size;  // 0x18a
    u8 pad18e[0x1a];
} LEVELDATATcs;

extern struct LEVELDATA_s *levelconfig_ldata;
extern "C" void LC_BL_max_securitydoors(NUFPARTcs *parser);
extern "C" void LC_BL_max_gameantinodes(NUFPARTcs *parser);
extern "C" void LC_BL_max_torpmachines(NUFPARTcs *parser);
extern "C" void LC_BL_wind_speed(NUFPARTcs *parser);
extern "C" void LC_BL_wind_size(NUFPARTcs *parser);

extern "C" void LC_BL_max_securitydoors(NUFPARTcs *parser) {
    (*(LEVELDATATcs **)&levelconfig_ldata)->max_securitydoors = (u8)((NuFParGetInt_fn)NuFParGetInt)(parser);
}

extern "C" void LC_BL_max_gameantinodes(NUFPARTcs *parser) {
    (*(LEVELDATATcs **)&levelconfig_ldata)->max_gameantinodes = (i16)((NuFParGetInt_fn)NuFParGetInt)(parser);
}

extern "C" void LC_BL_max_torpmachines(NUFPARTcs *parser) {
    (*(LEVELDATATcs **)&levelconfig_ldata)->max_torpmachines = (u8)((NuFParGetInt_fn)NuFParGetInt)(parser);
}

extern "C" void LC_BL_wind_speed(NUFPARTcs *parser) {
    (*(LEVELDATATcs **)&levelconfig_ldata)->wind_speed = ((NuFParGetFloat_fn)NuFParGetFloat)(parser);
}

extern "C" void LC_BL_wind_size(NUFPARTcs *parser) {
    (*(LEVELDATATcs **)&levelconfig_ldata)->wind_size = ((NuFParGetFloat_fn)NuFParGetFloat)(parser);
}

static void DemoLevelPath(char *dst) {
    i32 flag = 0;
    if (g_unk010585c8 == flag) {
        flag = 1;
    }
    NuStrCpy(dst, "demo_");
    if (flag) {
        if (Text_Language == 5) {
            NuStrCat(dst, "usfrench");
        } else if (Text_Language == 6) {
            NuStrCat(dst, "usspanish");
        } else {
            NuStrCat(dst, "us");
        }
    } else {
        NuStrCat(dst, Text_GetLanguagePath(Text_Language));
    }
}

extern __declspec(align(16)) numtx_sLb1 g_unk00f0f458;
void Credits_GetInfo(f32 *duration, i32 *flag, f32 *alpha);
extern i32 Credits_SpecialCount;
extern i32 CreditsFlag;
extern f32 g_unk01060f50;
extern f32 g_unk00e07cc0;
int NuSpecialDrawAtAlpha(struct nuhspecial_s *, struct numtx_s *, float, int);
typedef i32 (*NuSpecialDrawAtAlpha_fn_567f50)(nuhspecial_s *handle, numtx_sLb1 *matrix, f32 alpha);

void Credits_Draw_Game(WORLDINFO_s *world) {
    if (Credits_SpecialCount > 0 && LevTime[0] > 0.0f && CreditsFlag == 0) {
        f32 time = g_unk01060f50;
        f32 duration;
        f32 alpha;
        Credits_GetInfo(&duration, NULL, &alpha);
        alpha = g_unk00e07cc0 * LevTime[0] * alpha;
        duration -= 1.0f;
        f32 interval = (f32)(((f64)duration - 1.0) / Credits_SpecialCount);
        f32 picture_duration = interval + 1.0f;
        for (i32 i = 0; i < Credits_SpecialCount; ++i) {
            f64 hold_duration = (f64)picture_duration - 1.0;
            f32 start = interval * i + 1.0;
            f32 hold_end = start + hold_duration;
            f32 end = start + picture_duration;
            if (time > start) {
                f32 fade;
                f32 fade_in_end = start + 1.0f;
                if (time < fade_in_end) {
                    fade = time - start;
                } else if (time < hold_end) {
                    fade = 1.0f;
                } else if (time < end) {
                    fade = 1.0f - (time - hold_end);
                } else {
                    fade = 0.0f;
                }
                fade *= alpha;
                if (fade > 0.0f && NuSpecialExistsFn(&LevHSpecial[20 + i]) != 0) {
                    f32 progress = (f32)(((f64)time - start) / ((f64)end - start));
                    NUMTXLb1 matrix = g_unk00f0f458;
                    NUVEC scale;
                    scale.x = scale.y = scale.z = progress * 0.2f + 1.1f;
                    ((NuMtxPreScale_fn)NuMtxPreScale)(&matrix, &scale);
                    ((NuMtxPreRotateZ_fn)NuMtxPreRotateZ)(&matrix, (i32)(546.0 - progress * 1092.0));
                    matrix.m31 = progress * 0.15f - 0.075f;
                    ((NuSpecialDrawAtAlpha_fn_567f50)NuSpecialDrawAtAlpha)(&LevHSpecial[20 + i], &matrix, fade);
                }
            }
        }
    }
}

extern "C" i32 GAMEDEMO;

void Level_StatusUpdate2(WORLDINFO_s *world) {
    char name[64];
    memset(&LevHSpecial[0], 0, sizeof(LevHSpecial[0]));
    if (world->scn148 != 0) {
        DemoLevelPath(name);
        NuSpecialFind(world->scn148, LevHSpecial, name, 1);
    }
    if (GAMEDEMO != 0) {
        LevTime[0] = lij1_var_00ad3758 = 0.0f;
        lij1_var_00ad33f0 = 0;
    }
}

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
