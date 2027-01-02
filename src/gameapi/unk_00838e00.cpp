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
    u8 pad00[0x10];
    i32 stage; // 0x10
    u8 pad14[0x18];
};

class FadeStill : public FadeBase {
  public:
    FadeStill() {
    }

    ~FadeStill() {
    }

    void Init(FADEINFO_s *state);
    void InitFade();
    void UpdateFade();
    void DrawFade();

    FADETYPE_VALUE GetFadeType() const {
        return FADE_TYPE_STILL;
    }
};

#pragma pack(push, 1)
#pragma pack(pop)
typedef struct FadeBase FadeBase;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
extern "C" void FUN_00839b10(void);
extern "C" void DrawStillScreen(i32 clear);
extern i32 wait_till_next_frame;

void FadeStill::DrawFade() {
    if (wait_till_next_frame == 0) {
        if ((info->stage & 2) != 0) {
            DrawStillScreen(1);
        } else {
            FUN_00839b10();
        }
    } else {
        wait_till_next_frame--;
    }
}
