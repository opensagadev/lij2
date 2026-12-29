// from lij1 nu2api/nu3d/unk_006ca660.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <math.h>
#include <stdio.h>
#include <xmemory>
#include <stddef.h>
#include <string.h>
struct nueffecttex_s;
struct PC_EFFECT_SURFACE;
extern u8 g_unk00eb5289;

struct PC_EFFECT_SURFACE {
    i32 f0;
    u8 f4;
    char pad5[3];
    i32 f8;
    i16 fc;
    char pad0e[2];
    i32 f10;
    i16 f14;
    i16 f16;
    i16 registry_index;
    char pad1a[6];
    PC_EFFECT_SURFACE();
    ~PC_EFFECT_SURFACE();
    void Reset();
};

struct NUATTACH_s : PC_EFFECT_SURFACE {
    void Unk006bf0f0(nueffecttex_s *tex, i32 a, i32 b); // attach
    void Unk006bf090();                                 // release
};

struct NuPostFilterGen {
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

struct NuMainFilterGen : NuPostFilterGen {
    NuMainFilterGen();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void reset();
    virtual bool isEnabled();

    u8 pad0c[0x58 - 0xc];
    i32 active_filter_count; // 0x58
    u8 pad5c[0x80];
    f32 program_scale; // 0x70
    u8 pad74[0x54];
    u8 pad_134[0x5b8];
};

struct NuMainFilter : NuMainFilterGen {
    NuMainFilter();
    virtual void initResources();
    virtual void destroyResources();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void render();
    void RenderBloom(); // the shader model 1 render path

    NUATTACH_s attachment; // 0x134
};

NuMainFilter::NuMainFilter() {
    if (!g_unk00eb5289) {
        program_scale = 0.25f;
    }
}
