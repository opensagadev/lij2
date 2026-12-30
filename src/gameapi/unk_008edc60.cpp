// from lb1 batman/unk_004dbbc0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
class FadeBase;
struct Unk_GameObject1144;
struct nuvec_s;
typedef struct nuvec_s NUVEC;
struct FADETYPE;

struct FADEINFO_s {
    u8 pad00[0x4];
    f32 fade; // 0x4
    u8 pad08[0x8];
    u32 flags; // 0x10
};

struct FadeSystem : FADEINFO_s {
    void Init();
    void Update();
    void Draw();
    void SetStage(char stage);
    i32 AddFade(FadeBase *fade);
    i32 SetFade(FADETYPE const &type, u32 frames);

    FadeBase *fades[7]; // 0x14
    i32 current;        // 0x30
    i32 i34;            // 0x34
};

extern FadeSystem FadeSys;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct FADETYPE {
    i32 type;
};

extern f32 g_unk00d1415c;
struct nuspecial_s;

struct nuhspecial_s {
    u8 pad00[0x4];
    struct nuspecial_s *special; // 0x4
    u8 pad08[0x4];
};

static f32 FUN_008eccb0(i32 angle) {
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

extern f32 g_unk00ec6398;
extern f32 lb1_var_00943880;
extern f32 lb1_var_00943888;
static f32 FUN_008eccb0(i32 angle);
extern f32 builduptime;
struct nuhspecial_s;

void FUN_00810df0(int, struct IconDrawName *, float, float, float, float, int, float, float, int, struct nuhspecial_s *, int);
typedef void (*FUN_00810df0_fn)(i32 id, Unk_GameObject1144 *name, f32 x, f32 y, f32 z, f32 scale, i32 special_index, f32 alpha_a,
                                f32 alpha_b, i32 draw_icon, nuhspecial_s *special);

i32 TrueHeroBarActive(void);
extern f32 lb1_var_009606c4;
i32 NuSpecialExistsFn(nuhspecial_s *special);

void FUN_008edc60(i16 *ids, nuvec_s *flags_, f32 *alphas, i32 count, void *normal, void *special) {
    u8 *flags = (u8 *)flags_;
    i32 i = 0;
    i32 has_special = 0;
    f32 y;
    f32 base;
    f32 x;
    f32 step;
    f32 icon_scale;
    if (FadeSys.fade == 0.0f && count > 0) {
        if (special != 0 && NuSpecialExistsFn((nuhspecial_s *)special) != 0) {
            has_special = 1;
        }

        icon_scale = lb1_var_009606c4 * g_unk00ec6398;
        step = g_unk00ec6398 * lb1_var_00943880;
        base = g_unk00d1415c;
        y = base;
        if (((u32(*)())TrueHeroBarActive)() > 0) {
            f32 sine = FUN_008eccb0(0x4000 - (i32)(builduptime * -32768.0));
            y = (f32)((1.0 - (sine + 1.0) * 0.5) * ((f32)(lb1_var_00943888 + g_unk00d1415c) - base) + base);
        }
        x = (f32)((1 - count) * step * 0.5);
        for (; i < count; i++) {
            if (alphas != 0) {
                if (has_special != 0 && flags[i] != 0) {
                    ((FUN_00810df0_fn)FUN_00810df0)(ids[i], 0, x, y, 0.0f, icon_scale, 0x86, alphas[i], alphas[i], 1,
                                                    (nuhspecial_s *)special);
                } else {
                    ((FUN_00810df0_fn)FUN_00810df0)(ids[i], 0, x, y, 0.0f, icon_scale, 0x86, alphas[i], alphas[i], 1,
                                                    (nuhspecial_s *)normal);
                }
            } else {
                f32 a = flags[i] != 0 ? 0.25f : 1.0f;
                ((FUN_00810df0_fn)FUN_00810df0)(ids[i], 0, x, y, 0.0f, icon_scale, 0x86, a, a, 1, 0);
                if (has_special != 0 && flags[i] != 0) {
                    ((FUN_00810df0_fn)FUN_00810df0)(ids[i], 0, x, y, 0.0f, icon_scale, 0x86, a, a, 1, (nuhspecial_s *)special);
                } else {
                    ((FUN_00810df0_fn)FUN_00810df0)(ids[i], 0, x, y, 0.0f, icon_scale, 0x86, a, a, 1, (nuhspecial_s *)normal);
                }
            }
            x += step;
        }
    }
}
