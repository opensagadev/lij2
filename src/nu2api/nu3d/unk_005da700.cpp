// from lij1 nu2api/nu3d/numotionaccumfilter_gen_unk.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
struct nueffecttex_s;

struct NuPostFilterGen {
    NuPostFilterGen() : enabled(false) {
    }

    virtual ~NuPostFilterGen() {
    }

    virtual void initResources();
    virtual void destroyResources();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void render();
    virtual void reset();
    virtual void resetAll();
    virtual bool isEnabled();

    bool enabled; // 0x04
    i32 program;  // 0x08
};

struct NuMotionAccumFilterGen : NuPostFilterGen {
    NuMotionAccumFilterGen();
    virtual void initResources();
    virtual void destroyResources();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void render();

    nueffecttex_s *accumulation_texture; // 0x0c
    i32 f10;                             // 0x10
    f32 blend;                           // 0x14
    f32 f18;                             // 0x18
    i32 frames;                          // 0x1c
    i32 mode;                            // 0x20
    i32 current_frame;                   // 0x24
    bool b28;                            // 0x28
    bool b29;                            // 0x29
    f32 FUN_005da780(i32 *out);
    f32 *FUN_006d9040();
};

NuMotionAccumFilterGen::NuMotionAccumFilterGen() {
    f10 = 0;
    blend = 1.0f;
    f18 = 0.0f;
    frames = 1;
    mode = 0;
    current_frame = 0;
    b28 = false;
    b29 = false;
}

extern f32 g_unk0104982c;

f32 NuMotionAccumFilterGen::FUN_005da780(i32 *out) {
    i32 n = f10;
    if (n == 0 || g_unk0104982c == 0.0f) {
        *out = 1;
        return 0.0f;
    }
    if (blend > 1.0f) {
        blend = 1.0f;
    }
    if (blend < 0.0f) {
        blend = 0.0f;
    }
    f32 r = g_unk0104982c / n;
    *out = current_frame == 0;
    return r;
}
