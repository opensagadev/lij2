// from lij1 gameapi/unk_0064d660.cpp

#include "../nu2api/nucore/common.h"

static f32 FUN_00838770(i32 angle) {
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

struct numtl_s;

struct FADEINFO_s {
    i32 mask; // 0x0
    u8 pad04[0xc];
    f32 fade; // 0x10
    f32 rate; // 0x14
    u8 pad18[0x4];
    u32 flags; // 0x1c
};

class FadeBase {
  public:
    FadeBase();
    virtual ~FadeBase();
    virtual void Init(FADEINFO_s *info) = 0;
    virtual void InitFade() = 0;
    virtual void UpdateFade() = 0;
    virtual void DrawFade() = 0;
    virtual i32 GetFadeType() const = 0;

    FADEINFO_s *info; // 0x04
};

class Fade : public FadeBase {
  public:
    Fade();
    virtual ~Fade();
    virtual void Init(FADEINFO_s *info);
    virtual void InitFade();
    virtual void UpdateFade();
    virtual void DrawFade();
    virtual i32 GetFadeType() const;
};

void NuRndrRect2di(i32 x, i32 y, i32 w, i32 h, u32 colour, void *mtl);
extern numtl_s *g_unk00a97cf0;

void Fade::DrawFade() {
    if (info->fade > 0.0f && g_unk00a97cf0 != 0) {
        NuRndrRect2di(0, 0, 0x2800, 0xe00, (u32)(FUN_00838770((i32)((info->fade - 0.0f) * 16384.0f + 49152.0f) + 0x4000) * 128.0f) << 24,
                      g_unk00a97cf0);
    }
}
