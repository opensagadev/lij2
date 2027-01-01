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

struct FADEINFO_s {
    u8 pad00[0x10];
    f32 fade; // 0x10
    u8 pad14[0x8];
    u32 flags; // 0x1c
};

class FadeBase {
  public:
    FadeBase();
    virtual ~FadeBase();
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
    virtual void InitFade();
    virtual void UpdateFade();
    virtual void DrawFade();
    virtual i32 GetFadeType() const;
};

class BlackCrossFade : public Fade {
  public:
    BlackCrossFade();
    virtual ~BlackCrossFade();
    virtual void InitFade();
    virtual void UpdateFade();
    virtual void DrawFade();
    virtual i32 GetFadeType() const;
};

extern i32 wait_till_next_frame;
extern i32 lij1_var_00ac1664;
void DrawCurrentScreenWithAlpha(i32 clear, f32 alpha);

void BlackCrossFade::DrawFade() {
    if (wait_till_next_frame == 0) {
        if (info->flags & 2) {
            lij1_var_00ac1664 = 0;
            f32 alpha = 1.0f - (FUN_00838770((i32)(info->fade * 16384.0f + 32768.0f) + 0x4000) + 1.0f);
            DrawCurrentScreenWithAlpha(0, alpha);
        } else {
            lij1_var_00ac1664 = 0;
            f32 alpha = 1.0f - (FUN_00838770((i32)(info->fade * 16384.0f + 32768.0f) + 0x4000) + 1.0f);
            DrawCurrentScreenWithAlpha(0, alpha);
        }
    }
}
