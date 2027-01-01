// from lij1 legogame/unk_004114b0.cpp

#include "../nu2api/nucore/common.h"
struct GameObject_s;
struct TechnoView_005adb00;
struct UnkAIResetView;
#define UAT(p, o, T) (*(T *)((char *)(p) + (o)))
struct GameObject_s;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

f32 NuVecDistSqr(NUVEC *v0, NUVEC *v1, NUVEC *delta);
f32 NuVecXZDistSqr(NUVEC *v0, NUVEC *v1, NUVEC *delta);

struct nuhspecial_s {
    u8 pad00[0xc];
};

static f32 NuFabs(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
}

struct UnkAIResetView;
void GameObjectSetCanUse(GameObject_s *object, void *target, u8 action, u8 b, f32 time);
i32 NuSpecialExistsFn(nuhspecial_s *special);
extern u32 lij1_var_00933130;
void UnkAIReset(UnkAIResetView *o);
extern u32 g_unk00ec63c0;
extern "C" void SetSpecialMove(UnkAIResetView *o, u32 a, u32 b, u8 c);
struct TechnoView_005adb00;

int FUN_007bb000(struct GameObject_s *);
typedef i32 (*FUN_007bb000_fn)(TechnoView_005adb00 *t);

i32 FUN_007ec030(void *self, void *unused, void *p3) {
    char *go = UAT(p3, 0, char *);
    char *n = UAT(UAT(go, 0x208, char *), (UAT(go, 0x3f0, u8) == 0) + 0x10, u8) * 0x5c + UAT(UAT(go, 0x830, char *), 0x7c, char *);
    i8 t = UAT(go, 0x9c5, i8);
    char *tg;
    char *p;
    char *c;
    f32 d1;
    f32 d2;
    if (t == 0x46 || t == 0x6b || t == 0x6c) {
        GameObjectSetCanUse((GameObject_s *)go, UAT(go, 0x9a8, void *), 1, 0x0, 0.0f);
        if (NuSpecialExistsFn((nuhspecial_s *)(UAT(go, 0x9a8, char *) + 0x17c)) != 0) {
            p = UAT(go, 0x1f0c, char *);
            c = go + 0x1ff0;
            if (NuFabs(UAT(p, 8, f32) - UAT(n, 8, f32)) > UAT(p, 0x14, f32) + UAT(n, 0x14, f32)) {
                d1 = NuVecDistSqr((nuvec_s *)c, (nuvec_s *)(p + 4), 0);
                d2 = NuVecDistSqr((nuvec_s *)c, (nuvec_s *)(n + 4), 0);
            } else {
                d1 = NuVecXZDistSqr((nuvec_s *)c, (nuvec_s *)(p + 4), 0);
                d2 = NuVecXZDistSqr((nuvec_s *)c, (nuvec_s *)(n + 4), 0);
            }
            if (d1 > UAT(UAT(go, 0x1f0c, char *), 0x14, f32) + 0.5 && d2 > UAT(n, 0x14, f32) + 0.5) {
                UAT(go, 0x1eeb, u8) = 1;
                UAT(UAT(go, 0x1730, char *), 4, u32) |= lij1_var_00933130;
                UAT(go, 0x1b4, nuvec_s) = UAT(go, 0x5c, nuvec_s);
                UAT(go, 0x1c0, f32) = 0.0f;
                return 1;
            }
            if (UAT(go, 0x1eeb, u8) == 0) {
                if (UAT(go, 0x1ef8, f32) < 0.0f) {
                    UnkAIReset((UnkAIResetView *)go);
                    return 0;
                }
                UAT(UAT(go, 0x1730, char *), 4, u32) |= lij1_var_00933130;
                UAT(go, 0x1b4, nuvec_s) = UAT(go, 0x5c, nuvec_s);
                UAT(go, 0x1c0, f32) = 0.0f;
                return 1;
            } else {
                UAT(go, 0x1b4, nuvec_s) = UAT(UAT(go, 0x244, char *), 4, nuvec_s);
                UAT(go, 0x1c0, f32) = 0.0f;
                UAT(UAT(go, 0x1730, char *), 8, u32) |= g_unk00ec63c0;
                SetSpecialMove((UnkAIResetView *)go, UAT(go, 0x244, u32), 0, 0);
                UAT(go, 0x1eeb, u8) = 0;
                return 1;
            }
        } else {
            tg = UAT(go, 0x244, char *);
            if (UAT(tg, 8, f32) > UAT(UAT(go, 0x1f0c, char *), 8, f32)) {
                if (((FUN_007bb000_fn)FUN_007bb000)((TechnoView_005adb00 *)go) != 0) {
                    UAT(go, 0x1b4, nuvec_s) = UAT(UAT(go, 0x244, char *), 4, nuvec_s);
                    UAT(go, 0x1c0, f32) = 0.0f;
                    UAT(UAT(go, 0x1730, char *), 8, u32) |= g_unk00ec63c0;
                    SetSpecialMove((UnkAIResetView *)go, UAT(go, 0x244, u32), 0, 0);
                    return 1;
                } else {
                    UAT(go, 0x1ede, u8) = 1;
                    UAT(go, 0x1b4, nuvec_s) = UAT(go, 0x5c, nuvec_s);
                    UAT(go, 0x1c0, f32) = 0.0f;
                    return 1;
                }
            } else if ((UAT(go, 0x128c, u32) & 0x200) != 0) {
                UAT(go, 0x1b4, nuvec_s) = UAT(UAT(go, 0x244, char *), 4, nuvec_s);
                UAT(go, 0x1c0, f32) = 0.0f;
                UAT(UAT(go, 0x1730, char *), 8, u32) |= g_unk00ec63c0;
                SetSpecialMove((UnkAIResetView *)go, UAT(go, 0x244, u32), 0, 0);
                return 1;
            } else {
                UAT(go, 0x1ede, u8) = 2;
                UAT(go, 0x1b4, nuvec_s) = UAT(go, 0x5c, nuvec_s);
                UAT(go, 0x1c0, f32) = 0.0f;
                return 1;
            }
        }
    }
    UnkAIReset((UnkAIResetView *)go);
    return 0;
}
