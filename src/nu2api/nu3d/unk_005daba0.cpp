// from lb1 nu2api/nu3d/nu3d_pc_includes.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <d3d9.h>
#include <stdio.h>
#include <string.h>
#include <vector>
#include <math.h>
#include <stdlib.h>
#include <windows.h>
#include <stddef.h>
#include <xmemory>
#include <float.h>
#include <stdarg.h>
struct Unk6f8c00Params;

struct NuPostFilterGen {
    NuPostFilterGen() : enabled(false) {
    }

    virtual ~NuPostFilterGen() {
    }

    virtual void initResources();
    virtual void destroyResources();

    virtual void initTextureResources(i32 width, i32 height) {
    }

    virtual void destroyTextureResources() {
    }

    virtual void render() {
    }

    virtual void reset();
    virtual void resetAll();
    virtual bool isEnabled();

    bool enabled; // 0x04
    i32 program;  // 0x08
};

struct NuSSAOFilterGen : NuPostFilterGen {
    NuSSAOFilterGen();
    virtual void initResources();
    virtual void destroyResources();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void render();
};

struct NuSSAOFilter : NuSSAOFilterGen {
    NuSSAOFilter();
    virtual void initResources();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void render();

    i32 program2;                   // 0x0c
    struct Unk6f8c00Params *params; // 0x10
    u8 pad_sample_count[0x14];
    i32 sample_count; // 0x14

    struct {
        f32 x, y, z, w;
    } samples[8]; // 0x18
};

#pragma pack(push, 1)
#pragma pack(pop)

NuSSAOFilter::NuSSAOFilter() {
    sample_count = 8;
    for (i32 i = 0; i != sample_count; i++) {
        f32 angle = i * 0.7853982f;
        samples[i].x = cosf(angle);
        samples[i].y = sinf(angle);
        samples[i].w = samples[i].z = 0.0f;
    }
}
