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

struct FADETYPE {        // size 0x4
    FADETYPE_VALUE type; // 0x0
};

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
    u8 pad00[0x4];
    f32 fade;                    // 0x4
    f32 rate;                    // 0x8
    i32 busy;                    // 0xc
    i32 stage;                   // 0x10
    FadeBase *fades[4];          // 0x14
    FADETYPE_VALUE pending_type; // 0x24
    i32 fade_started;            // 0x28
};

class FadeSystem : public FADEINFO_s { // size 0x2c
  public:
    FadeSystem();
    ~FadeSystem();

    void SetFadeStarted(i32 started) {
        fade_started = started;
    }

    i32 GetFadeStarted() {
        return fade_started;
    }

    f32 GetFade() {
        return fade;
    }

    void SetFade(f32 value) {
        fade = value;
    }

    FADEINFO_s *GetInfo() {
        return this;
    }

    FADETYPE_VALUE GetPendingType() {
        return pending_type;
    }

    void Init();
    void Update();
    void Draw();
    void SetStage(char stage);
    i32 SetFade(FADETYPE const &type, u32 frames);
    i32 AddFade(FadeBase *fade);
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

inline FadeSystem::FadeSystem() {
}

inline FadeSystem::~FadeSystem() {
}

extern "C" Fade fade;
#pragma pack(push, 1)
#pragma pack(pop)
typedef struct FadeBase FadeBase;
extern f32 FRAMETIME;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

void FadeSystem::Update() {
    f32 old_fade = fade;
    FADETYPE_VALUE type = pending_type;
    if (type == FADE_TYPE_NONE) {
        return;
    }

    fade = fade + rate * FRAMETIME;
    if (fade > 1.0f) {
        fade = 1.0f;
    } else if (fade < 0.0f) {
        fade = 0.0f;
    }

    if (old_fade < 1.0f && fade == 1.0f) {
        busy = 1;
    } else if (busy != 0) {
        --busy;
    }

    if (fades[type] != 0) {
        fades[type]->UpdateFade();
    }
    if (fade == 0.0f || fade == 1.0f) {
        if (fade == 0.0f) {
            pending_type = FADE_TYPE_NONE;
        }
        rate = 0.0f;
    }
}
