// from lij1 nu2api/nu3d/unk_006d4370.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdarg.h>
extern i32 PCDeviceHardwareVertexProcessingPC;
extern u8 g_unk00ceaef8[];
extern u8 lij1_var_00864740[];
extern u8 g_unk00ceb5f8[];
extern u8 g_unk00ceb158[];

struct NuPostFilterGen {
    virtual ~NuPostFilterGen();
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

struct NuProcessColourFilterGen : NuPostFilterGen {
    virtual void initResources();

    u8 pad0c[0x18 - 0xc];
    i32 i18; // 0x18
};

struct NuProcessColourFilter : NuProcessColourFilterGen {
    virtual void initResources();
};

i32 FUN_006fd8d0(i32 count, ...);

void NuProcessColourFilter::initResources() {
    NuProcessColourFilterGen::initResources();
    if (PCDeviceHardwareVertexProcessingPC > 1) {
        program = FUN_006fd8d0(2, g_unk00ceaef8, lij1_var_00864740);
        i18 = 0x1e;
    } else {
        program = FUN_006fd8d0(2, g_unk00ceb5f8, g_unk00ceb158);
        i18 = 0;
    }
}
