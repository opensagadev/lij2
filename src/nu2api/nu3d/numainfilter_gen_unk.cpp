// from lb1 nu2api/nu3d/numainfilter_gen_unk.cpp

#include "../nucore/common.h"
#include "../numath/nuinline_unk.h"
#include "../numath/numtx.h"
#include "../numath/numtx_api.h"
#include "../numath/numtx_inline_unk.h"
#include "../numath/nutrig_unk.h"
#include "nu3d_types.h"
#include "nudynamiclight_unk.h"
#include "pc/devicestatecache_unk.h"
#include "../numath/nuvec.h"
#include "../numath/nuvec4.h"
#include "nulightstate_unk.h"
#include <math.h>
#include <string.h>
extern i32 PCDeviceSamplerInvalidation[][2];

void Unk_005d84d0(void) {
    for (i32 i = 0; i != 16; i++) {
        ((u32(*)[2])PCDeviceSamplerInvalidation)[i][0] = 0xffffffff;
        ((u32(*)[2])PCDeviceSamplerInvalidation)[i][1] = 0xffffffff;
    }
}

struct NuMotionFilterGen_febd0 {
    u8 unk_00[0x30];
    NUMTX previous; // 0x30
    NUMTX current;  // 0x70
    f32 scale;      // 0xb0
    f32 maximum;    // 0xb4
    f32 falloff;    // 0xb8
    void SetMotion(const NUMTX *previous, const NUMTX *current, f32 scale, f32 maximum, f32 falloff);
};

// from saga-pc nu2api/nu3d_includes.cpp
void NuMotionFilterGen_febd0::SetMotion(const NUMTX *previous, const NUMTX *current, f32 scale, f32 maximum, f32 falloff) {
    this->previous = *previous;
    this->current = *current;
    this->scale = scale;
    this->maximum = maximum;
    this->falloff = falloff;
}

extern "C" f32 PostGaussianWeight(f32 x, f32 y, f32 sigma) {
    f32 exponent = -(x * x + y * y) / (2.0f * sigma * sigma);
    f32 numerator = (f32)exp((f64)exponent);
    f32 variance = 6.2831855f * sigma * sigma;
    f32 denominator = (f32)sqrt((f64)variance);
    return numerator / denominator;
}

struct nueffecttex_s;

struct NuPostFilterGen {
    NuPostFilterGen();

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
    void releaseAllResources();

    bool enabled; // 0x04
    i32 program;  // 0x08
};

struct nushaderprogram_s;

struct Unk006fe540Shaders {
    void *vertex;
    void *pixel;
};

extern NuPostFilterGen *g_filterParams;

extern NuPostFilterGen *g_unk029f3e08;

extern NuPostFilterGen *g_unk029f3e0c;

extern NuPostFilterGen *g_v6ff600B;

struct UnkRenderTexFilter;

struct UnkGraphicsRenderTexture;

struct Unk006fe540Shaders;

struct Unk006fe5bloom { // bloom parameters, only the fields used here
    u32 pad0[7];
    f32 iterations; // 0x1c
    u32 pad20;
    f32 threshold; // 0x24
};

struct NU_POST_DOF_PARAMETERS {
    u32 unk0;
    f32 strength;      // 0x04
    f32 near_distance; // 0x08
    f32 far_distance;  // 0x0c
    i32 mode;          // 0x10
    i32 bias;          // 0x14
};

struct NuMainFilterGen : NuPostFilterGen {
    void SetFilterEnabled(i32 filter, bool enable);
    void SetDofParameters(const NU_POST_DOF_PARAMETERS *parameters);
    void SetBloomParameters(Unk006fe5bloom *parameters);
    void SetMotion(const NUMTX *previous, const NUMTX *current, f32 scale, f32 maximum, f32 falloff);
    void Unk_005d8780(i32 a, f32 b, f32 c, i32 d);
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void reset();
    void preprocessBlurTextures(nueffecttex_s *color, UnkRenderTexFilter *normal);
    void preprocessDofMotionBlur(UnkGraphicsRenderTexture *depth);

    // +8 (program) .. +0x18: the dof / motion blur shader variants
    Unk006fe540Shaders *program0c;
    Unk006fe540Shaders *program10;
    Unk006fe540Shaders *program14;
    Unk006fe540Shaders *program18;
    u8 pad1c[0x44 - 0x1c];
    nushaderprogram_s *program44; // 0x44
    nushaderprogram_s *program48; // 0x48
    u8 pad4c[4];
    Unk006fe540Shaders *program50;     // 0x50
    u16 u54;                           // 0x54, saga's dof_enabled/bloom_enabled (one word store here)
    bool motion_blur_enabled;          // 0x56
    u8 u57;                            // 0x57
    i32 active_filter_count;           // 0x58
    nueffecttex_s *blur_texture;       // 0x5c
    nueffecttex_s *downsample_texture; // 0x60
    nueffecttex_s *texture64;          // 0x64
    i32 texture64_size;                // 0x68
    u32 texture64_levels;              // 0x6c
    f32 blur_gain;                     // 0x70
    u32 downsample_lod;                // 0x74
    f32 blur_radius;                   // 0x78
    Unk006fe5bloom *bloom;             // 0x7c
    f32 dof_strength;                  // 0x80
    f32 dof_near;                      // 0x84
    f32 dof_far;                       // 0x88
    f32 dof_blur;                      // 0x8c
    i32 dof_mode;                      // 0x90
    i32 dof_bias;                      // 0x94
    NUMTX motion_previous;             // 0x98
    NUMTX motion_current;              // 0xd8
    f32 motion_scale;                  // 0x118
    f32 motion_maximum;                // 0x11c
    f32 motion_falloff;                // 0x120
    i32 unk124;                        // 0x124
    f32 unk128;                        // 0x128
    f32 unk12c;                        // 0x12c
    i32 unk130;                        // 0x130
};

inline NuPostFilterGen::NuPostFilterGen() : enabled(false) {
}

// from saga-pc nu2api/nu3d_includes.cpp
void NuMainFilterGen::SetFilterEnabled(i32 filter, bool enable) {
    bool &flag = ((bool *)&u54)[filter];
    if (enable) {
        if (!flag) {
            ++active_filter_count;
            flag = true;
        }
    } else if (flag) {
        --active_filter_count;
        flag = false;
    }
}

void NuMainFilterGen::SetDofParameters(const NU_POST_DOF_PARAMETERS *parameters) {
    dof_strength = parameters->strength;
    dof_near = parameters->near_distance;
    dof_far = parameters->far_distance;
    dof_bias = parameters->bias;
    dof_mode = parameters->mode;
}

void NuMainFilterGen::Unk_005d8780(i32 a, f32 b, f32 c, i32 d) {
    unk124 = a;
    unk128 = b;
    unk12c = c;
    unk130 = d;
}

struct UnkGraphicsRenderTexture;

struct UnkGraphicsRenderTexture;

struct PC_POST_BUFFER_PROXY {
    i32 unk00;
    i32 kind;
    u8 enabled;
    u8 resolved;
    void Resolve();
    void SetProxy(i32 a, i32 b, u8 c, u8 d);
};

void PC_POST_BUFFER_PROXY::SetProxy(i32 a, i32 b, u8 c, u8 d) {
    unk00 = a;
    kind = b;
    enabled = c;
    resolved = d;
}

struct Unk_006feff0_s {
    u8 unk_00[0x10];
    i32 current;  // 0x10
    f32 minimum;  // 0x14
    f32 maximum;  // 0x18
    i32 step;     // 0x1c
    i32 original; // 0x20
    void Init(i32 value, f32 low, f32 high, i32 count);
};

void Unk_006feff0_s::Init(i32 value, f32 low, f32 high, i32 count) {
    maximum = high;
    minimum = low;
    current = value;
    step = count < 1 ? 1 : count;
    original = value;
}

void NuPostFiltersResetAll(void) {
    if (g_unk029f3e08) {
        g_unk029f3e08->resetAll();
    }
    if ((NuPostFilterGen *)g_filterParams) {
        ((NuPostFilterGen *)g_filterParams)->resetAll();
    }
    if (g_unk029f3e0c) {
        g_unk029f3e0c->resetAll();
    }
    if ((NuPostFilterGen *)g_v6ff600B) {
        ((NuPostFilterGen *)g_v6ff600B)->resetAll();
    }
}

struct FilterParamsSrc {
    char pad0[4];
    f32 a, b, c;
    u32 d, e;
};

struct FilterParamsDst {
    u8 pad00[0x178 - 0x0];
    f32 a, b, c;
    u8 pad184[0x188 - 0x184];
    u32 d, e;
};

void FilterParamsSet(FilterParamsSrc *s) {
    FilterParamsDst *p = (FilterParamsDst *)g_filterParams;
    if (p != 0) {
        p->a = s->a;
        p->b = s->b;
        p->c = s->c;
        p->e = s->e;
        p->d = s->d;
    }
}

struct Unk_006ff570Main {
    u8 pad00[0x98 - 0x0];
    NUMTX previous;
    u8 padd8[0x1e8 - 0xd8];
    // 0x98
    NUMTX current;
    // 0xd8
    f32 scale;
    // 0x118
    f32 maximum;
    // 0x11c
    f32 falloff; // 0x120
};

struct Unk_006ff570Motion {
    char pad0[0x30];
    NUMTX previous; // 0x30
    NUMTX current;  // 0x70
    f32 scale;      // 0xb0
    f32 maximum;    // 0xb4
    f32 falloff;    // 0xb8
};

// from saga-pc nu2api/nu3d_includes.cpp
void Unk_005da230(const NUMTX *previous, const NUMTX *current, f32 scale, f32 maximum, f32 falloff) {
    Unk_006ff570Main *main = (Unk_006ff570Main *)(NuPostFilterGen *)g_filterParams;
    if (main == 0) {
        return;
    }
    main->previous = *previous;
    main->current = *current;
    main->scale = scale;
    main->maximum = maximum;
    main->falloff = falloff;
    Unk_006ff570Motion *motion = (Unk_006ff570Motion *)g_unk029f3e0c;
    motion->previous = *previous;
    motion->current = *current;
    motion->scale = scale;
    motion->maximum = maximum;
    motion->falloff = falloff;
}

struct View6ff600A {
    u8 pad00[0x238 - 0x0];
    i32 f124;
    f32 f128;
    f32 f12c;
    i32 f130;
};

struct View6ff600B {
    u8 pad00[0x10 - 0x0];
    i32 f10;
    u8 pad14[0x18 - 0x14];
    f32 f14;
    f32 f18;
    i32 f1c;
    i32 f20;
};

void FUN_005da2e0(i32 a, f32 b, f32 c, i32 d) {
    View6ff600A *p = (View6ff600A *)g_filterParams;
    if (p != 0) {
        p->f124 = a;
        p->f128 = b;
        p->f12c = c;
        p->f130 = d;
        if ((View6ff600B *)g_v6ff600B != 0) {
            View6ff600B *q = (View6ff600B *)g_v6ff600B;
            i32 *r = (i32 *)(View6ff600B *)g_v6ff600B + 0x10 / 4;
            q->f18 = c;
            q->f14 = b;
            q->f10 = a;
            if (d < 1) {
                d = 1;
            }
            q->f1c = d;
            q->f20 = *r;
        }
    }
}

struct nueffecttex_s;

struct UnkRenderTexFilter;
