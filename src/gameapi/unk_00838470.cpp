// from saga-pc legoapi/fade.cpp

#include "../nu2api/nucore/common.h"
#include <new>

enum FADETYPE_VALUE {
    FADE_TYPE_NONE = -1,
    FADE_TYPE_SCREEN = 0,
    FADE_TYPE_WIPE = 1,
    FADE_TYPE_STILL_WIPE = 2,
    FADE_TYPE_STILL = 3,
};

struct FADEINFO_s;

class FadeBase {
  public:
    FADEINFO_s *info;

    FadeBase() : info(NULL) {
    }

    virtual ~FadeBase() {
    }

    virtual void Init(FADEINFO_s *info) = 0;
    virtual void InitFade() = 0;
    virtual void UpdateFade() = 0;
    virtual void DrawFade() = 0;
    virtual FADETYPE_VALUE GetFadeType() const = 0;
};

struct FADEINFO_s {
    // size 0x2c
    u32 direction;
    f32 fade; // 0x4
    f32 rate; // 0x8
    u8 pad0c[0x4];
    i32 stage; // 0x10
    u8 pad14[0x18];
};

class Fade : public FadeBase {
  public:
    Fade() {
    }

    ~Fade() {
    }

    void Init(FADEINFO_s *state);
    void InitFade();
    void UpdateFade();
    void DrawFade();

    FADETYPE_VALUE GetFadeType() const {
        return FADE_TYPE_SCREEN;
    }
};

class FadeWipe : public FadeBase {
  public:
    FadeWipe() {
    }

    ~FadeWipe() {
    }

    void Init(FADEINFO_s *state);
    void InitFade();
    void UpdateFade();
    void DrawFade();

    FADETYPE_VALUE GetFadeType() const {
        return FADE_TYPE_WIPE;
    }
};

extern "C" Fade fade;
i32 qrand(void);
#pragma pack(push, 1)
#pragma pack(pop)
typedef struct FadeBase FadeBase;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

void FadeWipe::InitFade() {
    u32 old_direction = info->direction;

    if ((info->stage & 1) != 0) {
        info->fade = 1.0f;
        info->rate = -1.3333334f;
    } else {
        info->fade = 0.0f;
        info->rate = 2.0f;
    }
    do {
        info->direction = 1u << (qrand() / 0x4000);
    } while (info->direction == old_direction);
}
