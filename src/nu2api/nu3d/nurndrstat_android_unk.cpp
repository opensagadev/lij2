// from lb1 nu2api/nu3d/nurndrstat_android_unk.cpp

#include "../../batman/pcsettings_unk.h"
#include "../nucore/common.h"
#include "../numath/nufloat.h"
#include "../numath/nutrig_unk.h"
#include "../numath/nuvec4.h"
#include "../numath/nuvec4_state.h"
#include "nu3d_types.h"
#include "nurndrlibscene.h"
#include "nurndrstat.h"
#include "pc/devicestatecache_unk.h"
#include "pc/pc_types.h"
#include <stddef.h>
#include <string.h>

extern NUGLOBALRNDRSTATE render_state;

void NuRndrClear(i32 clear_flags, i32 bg_colour, f32 alpha);

struct PC_DL_FACEON_DRAW_PACKET {
    int pad0;
    u32 primitive_count;
    void *vertex_buffer;
    u32 first_vertex;
};

extern "C" void PCDeviceSetStreamSource(u32 stream, void *buffer, u32 offset, u32 stride);
extern "C" void PCDeviceDrawPrimitive(u32 type, u32 start, u32 count);

static inline f32 FogFarOr(f32 zero, f32 v) {
    return v <= zero ? 30000.0f : v;
}

struct RndrMatView {
    char pad0[0x26c];
    u32 flags_26c;
    u32 flags_270;
};

extern RndrMatView *g_rndr_mat_b1ba7c;
extern f32 g_rndr_f_29de330[4];
extern i32 g_unk009a1960;
struct RndrSizePacket;

extern "C" void *NuMemAllocFn(int size, const char *file, int line);
void NuRndrResetStreamBuffer(void);
extern VARIPTR g_stream_b1bf68;
static VARIPTR g_stream_29d1074 = {0};
extern i32 g_stream_29dcc54;
extern i32 g_stream_29dcc58;
extern char g_unk00f221c8[4];
extern u32 g_stream_used_2993f78;
extern u32 g_stream_max_used_29d1060;

// Stand-in for 0x006e40d0 (lives in nucore/pc/nufile_pc.cpp): the empty error
// report; its callers know it clobbers nothing.
static void Unk_006e40d0(...) {
}

void Unk_HookUser_006e40d0_rndr(void *p) {
    Unk_006e40d0(p);
}

extern "C" __declspec(dllimport) void __stdcall DebugBreak(void);
extern int g_unk00fd50a4;

void NuRndrResetStreamBuffer(void) {
    switch (g_stream_29dcc58) {
        case 0:
            *(u32 *)g_unk00f221c8 = g_stream_b1bf68.addr;
            g_unk00fd50a4 = g_stream_b1bf68.addr + g_stream_29dcc54;
            break;
        case 1:
            *(u32 *)g_unk00f221c8 = g_stream_29d1074.addr;
            g_unk00fd50a4 = g_stream_29d1074.addr + g_stream_29dcc54;
            break;
    }
    if (*(u32 *)g_unk00f221c8 & 15) {
        *(u32 *)g_unk00f221c8 = (*(u32 *)g_unk00f221c8 + 15) & ~15u;
    }
}

void NuRndrStreamInit(i32 size, VARIPTR *buffer);

struct RndrQ4 {
    u32 a, b, c, d;
};

extern nuvec4_s g_rndr_b109c0;
struct Unk006effa0Dev;
extern Unk006effa0Dev *g_rndr_29dcbf4;
void FUN_006ebe80(f32 a, RndrQ4 q);
extern "C" void PCDeviceSetRenderState(i32 state, u32 value);
extern i32 g_rndr_29dcc5c;
extern i32 g_unk009a1a7c;

// Stand-in for 0x006e5b20 (lives in nutex_pc.cpp): gives FUN_006ebe80 and
// NuDisplayListFaceOnTransform their register convention.
static void SetDepthMode(i32 mode) {
    g_unk009a1a7c = mode;
    switch (mode) {
        case 0:
            PCDeviceSetRenderState(7, 1);
            PCDeviceSetRenderState(0xe, 1);
            PCDeviceSetRenderState(0x17, 4);
            break;
        case 1:
            PCDeviceSetRenderState(7, 1);
            PCDeviceSetRenderState(0xe, 0);
            PCDeviceSetRenderState(0x17, 4);
            break;
        case 2:
            PCDeviceSetRenderState(7, 1);
            PCDeviceSetRenderState(0xe, 1);
            PCDeviceSetRenderState(0x17, 8);
            break;
        case 3:
            PCDeviceSetRenderState(7, 0);
            break;
    }
}

extern u8 PCDeviceStateCacheEnabled;
extern f32 g_unk009a195c;

// Stand-in for 0x006e5bb0 (lives in nutex_pc.cpp): gives FUN_006ebe80 its
// register convention.
static void FUN_006e5bb0(i32 mode, u32 arg) {
    if (PCDeviceStateCacheEnabled != 0 && g_unk00fda2d0.state_key == mode && mode != 10) {
        return;
    }
    PCDeviceSetRenderState(0xce, 0);
    switch (mode) {
        case 0:
        case 15:
            PCDeviceSetRenderState(0x1b, 0);
            break;
        case 1:
            PCDeviceSetRenderState(0x1b, 1);
            PCDeviceSetRenderState(0xab, 1);
            PCDeviceSetRenderState(0x13, 5);
            PCDeviceSetRenderState(0x14, 6);
            break;
        case 2:
            PCDeviceSetRenderState(0x1b, 1);
            PCDeviceSetRenderState(0xab, 1);
            PCDeviceSetRenderState(0x13, 5);
            PCDeviceSetRenderState(0x14, 2);
            break;
        case 3:
            PCDeviceSetRenderState(0x1b, 1);
            PCDeviceSetRenderState(0xab, 3);
            PCDeviceSetRenderState(0x13, 5);
            PCDeviceSetRenderState(0x14, 2);
            break;
        case 10:
            PCDeviceSetRenderState(0x1b, 0);
            PCDeviceSetRenderState(0xf, 1);
            PCDeviceSetRenderState(0x18, arg);
            PCDeviceSetRenderState(0x19, 7);
            break;
    }
    g_unk00fda2d0.state_key = mode;
}

struct Unk6ebe80Mat {
    char pad0[0x40];
    u32 attribs;
};

extern "C" void PCDeviceSetRenderState(i32 state, u32 value);
extern void *g_unk029d106c;

struct Unk006ebd10Prim {
    i32 type;
    char pad4[0x14 - 4];
    u32 start;
    u32 count;
};

void Unk_006ebd10(Unk006ebd10Prim *p);

void FUN_006ebe80(f32 a, RndrQ4 q);

void FUN_00714f20(i32 a, f32 *v);
void FUN_00692d70(i32 a, i32 b, i32 c, i32 d);
extern i32 PCDeviceHardwareVertexProcessingPC;

void Unk_006ec180(f32 *p);

void NuRndrSetFaceOnState(f32 *p);

void NuDisplayListShadowTransform(void *data);

void NuDisplayListShadowTransformTranspose(void *data);

struct ShaderParamTableView;
void ShaderParamSetValuesByIndex(ShaderParamTableView *table, i32 index, i32 first_element, i32 count, const f32 *values);

// Stand-in for 0x006e40e0 (lives in nufile_pc.cpp): the empty body lets VC8
// keep the shader pointer in eax across the call.
static void NuPtlDmaSlotsExhausted006e40e0(...) {
    i32 length;
    i32 *out = &length;
    *out = 0;
}

void NuDisplayListSkinPalette(void *arg);

void NuDisplayListDrawFaceOn(void *arg);

struct RndrVec5View {
    i32 w0;
    f32 w4;
    f32 w8;
    f32 wc;
    f32 w10;
};

extern i32 g_rndr_29dcc5c;

struct RndrFaceMtx {
    f32 m[16];
};

struct RndrFaceVec4 {
    f32 x, y, z, w;
};

struct RndrFaceMat {
    char pad0[0x40];
    u32 attribs;
};

void NuMtxTranspose(numtx_s *m, numtx_s *m0);
extern "C" void PCDeviceSetVertexShaderConstantsF(u32 reg, const f32 *data, u32 count);
extern "C" void PCDeviceSetRenderState(i32 state, u32 value);

void NuDisplayListFaceOnTransform(void *arg);

struct nuvec_s;
struct nuvec4_s;
extern "C" void NuVecNorm(nuvec_s *out, nuvec_s *v);
void NuVec4Add(nuvec4_s *out, nuvec4_s *a, nuvec4_s *b);
extern i32 dat_00b10a18[4][12];

// Stand-in for 0x006e5520 (lives in nutex_pc.cpp): gives FUN_006ec540 its
// register convention.
static void FUN_006e5520(i32 *s) {
    dat_00b10a18[1][0] = s[0];
    dat_00b10a18[1][1] = s[1];
    dat_00b10a18[1][2] = s[2];
    dat_00b10a18[1][3] = s[3];
    dat_00b10a18[1][4] = s[4];
    dat_00b10a18[1][5] = s[5];
    dat_00b10a18[1][6] = s[6];
    dat_00b10a18[1][7] = s[7];
    dat_00b10a18[1][8] = s[8];
    dat_00b10a18[1][9] = s[9];
    dat_00b10a18[1][10] = s[10];
    dat_00b10a18[1][11] = s[11];
}

// Stand-in for 0x006e5590 (lives in nutex_pc.cpp): gives FUN_006ec540 its
// register convention.
static void FUN_006e5590(i32 *s) {
    dat_00b10a18[0][0] = s[0];
    dat_00b10a18[0][1] = s[1];
    dat_00b10a18[0][2] = s[2];
    dat_00b10a18[0][3] = s[3];
    dat_00b10a18[0][4] = s[4];
    dat_00b10a18[0][5] = s[5];
    dat_00b10a18[0][6] = s[6];
    dat_00b10a18[0][7] = s[7];
    dat_00b10a18[0][8] = s[8];
    dat_00b10a18[0][9] = s[9];
    dat_00b10a18[0][10] = s[10];
    dat_00b10a18[0][11] = s[11];
}

// Stand-in for 0x006e5600 (lives in nutex_pc.cpp): gives FUN_006ec540 its
// register convention.
static void FUN_006e5600(i32 *s) {
    dat_00b10a18[3][0] = s[0];
    dat_00b10a18[3][1] = s[1];
    dat_00b10a18[3][2] = s[2];
    dat_00b10a18[3][3] = s[3];
    dat_00b10a18[3][4] = s[4];
    dat_00b10a18[3][5] = s[5];
    dat_00b10a18[3][6] = s[6];
    dat_00b10a18[3][7] = s[7];
    dat_00b10a18[3][8] = s[8];
    dat_00b10a18[3][9] = s[9];
    dat_00b10a18[3][10] = s[10];
    dat_00b10a18[3][11] = s[11];
}

// Stand-in for 0x006e5670 (lives in nutex_pc.cpp): gives FUN_006ec540 its
// register convention.
static void FUN_006e5670(i32 *s) {
    dat_00b10a18[2][0] = s[0];
    dat_00b10a18[2][1] = s[1];
    dat_00b10a18[2][2] = s[2];
    dat_00b10a18[2][3] = s[3];
    dat_00b10a18[2][4] = s[4];
    dat_00b10a18[2][5] = s[5];
    dat_00b10a18[2][6] = s[6];
    dat_00b10a18[2][7] = s[7];
    dat_00b10a18[2][8] = s[8];
    dat_00b10a18[2][9] = s[9];
    dat_00b10a18[2][10] = s[10];
    dat_00b10a18[2][11] = s[11];
}

i32 NuTexAnm_GetUnk009a6ea4(void);

struct Unk6ec540Lights {
    f32 v[7][4];
};

struct Unk6ec540Mat {
    char pad0[0x26c];
    u32 flags;
};

void FUN_006ec540(f32 *p);

void NuRndrSetVec006ec7f0(RndrVec5View *p);

extern "C" void PCDeviceSetSamplerState(u32 stage, i32 state, u32 value);
extern "C" void PCDeviceSetTexture(u32 stage, void *texture);

struct RndrTexView {
    char pad0[0x7c];
    void *resource;
};
struct nunativetex_s *NuTextureGetDimensions(i32 tex_id);

struct RndrTexState006ec890 {
    i32 mode;
    i32 tex;
    i32 tex_ids[3];
    f32 a;
    f32 b;
    f32 c;
    f32 d;
};

extern RndrTexState006ec890 *g_rndr_tex_state_cur;
extern RndrTexState006ec890 *g_rndr_tex_state_last;

struct Unk6e5cf0 {
    i32 enabled;
    i32 color;
    f32 f8, fc, f10, f14;
};

// Stand-in for 0x006e5cf0 (lives in nutex_pc.cpp): gives FUN_006ec850 its
// register convention.
static void FUN_006e5cf0(Unk6e5cf0 *t, i32 zero) {
    if (t->enabled != 0) {
        i32 packed = (i32)t->color;
        f32 colour[4];
        f32 params[4];
        colour[0] = (f32)((f32)(packed & 255) / 255.0);
        colour[1] = (f32)((f32)((packed >> 8) & 255) / 255.0);
        colour[2] = (f32)((f32)((packed >> 16) & 255) / 255.0);
        colour[3] = (f32)((f32)((packed >> 24) & 255) / 255.0);
        params[0] = t->f8;
        params[1] = t->fc;
        params[2] = t->f14;
        params[3] = t->f10;
        f32 black[4] = {0.0f, 0.0f, 0.0f, 1.0f};
        FUN_00692d10(0x43, (zero != 0 ? black : colour));
        FUN_00692d10(0x44, params);
    } else {
        f32 params[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        FUN_00692d10(0x44, params);
    }
}

struct Unk006ec850State {
    Unk6e5cf0 tex;
    f32 f18;
};

extern i32 g_unk009a18c8;
extern Unk006ec850State g_unk009a18cc;

void Unk_006ec850(const Unk006ec850State *src);

// from lij1 nu2api/nu3d/nurndrstat_android_unk.cpp
#include <xmmintrin.h>
struct numtx_s;
void NuRndrResetStreamBuffer(void);
extern VARIPTR g_stream_b1bf68;
extern i32 g_stream_29dcc54;
extern i32 g_stream_29dcc58;
extern char g_unk00f221c8[];
extern u32 g_stream_used_lb1x_299_3f78;
extern u32 g_unk00fc84e8;

static void PCGraphicsError(...) {
}

extern "C" __declspec(dllimport) void __stdcall DebugBreak(void);

void NuRndrSwapStreamBuffers(void) {
    switch (g_stream_29dcc58) {
        case 0:
            g_stream_used_lb1x_299_3f78 = *(u32 *)g_unk00f221c8 - g_stream_b1bf68.addr;
            break;
        case 1:
            g_stream_used_lb1x_299_3f78 = *(u32 *)g_unk00f221c8 - g_stream_29d1074.addr;
            break;
    }
    if (g_stream_used_lb1x_299_3f78 > g_unk00fc84e8) {
        g_unk00fc84e8 = g_stream_used_lb1x_299_3f78;
    }
    if (g_stream_used_lb1x_299_3f78 > (u32)g_stream_29dcc54) {
        PCGraphicsError();
        DebugBreak();
    }
    g_stream_29dcc58 = (g_stream_29dcc58 + 1) % 2;
    NuRndrResetStreamBuffer();
}

void PCGraphicsError(...);

void Unk_005ea030(i32 value) {
    (*(i32 *)&g_rndr_tex_state_cur) = value;
}

void RndrSetTextures006eca10(i32 *tex_ids);

struct RndrTexParams006eca90 {
    i32 tex_ids[3];
    f32 a;
    f32 b;
};

void RndrSetTextures006eca90(RndrTexParams006eca90 *p);

void Unk_005ea040(void) {
}

int Unk_ReturnOne_005ea050(struct SceNumtx *m) {
    return 1;
}

struct RndrSizePacket {
    char pad0[8];
    i32 b8;
    i32 bc;
};

extern i32 g_rndr_size_c;
extern i32 g_rndr_size_8;

void Unk_005ea060(void) {
}

void NuRndrSetSize(RndrSizePacket *p);

extern i32 g_dwa_limit;
extern i32 g_dwa_count;
extern i32 DwaBlockCount;
extern i32 DwaWeightCapacity;
extern i32 DwaPointerCapacity;
extern i32 DwaBlockCapacity;
extern i32 DwaEnabled;
extern i32 DwaStreamCapacity;
extern char DwaBlockTable[0x400];

struct numtx_s;
void NuMtxSetIdentity(numtx_s *m);
void NuRndrInitGeneric(void);
extern numtx_s g_rndr_mtx_29dcac8;
extern i32 g_rndr_29dcc70;
extern i32 g_rndr_29dcc74;

struct RndrV3 {
    f32 x, y, z;
};

extern RndrV3 g_rndr_29dcc34;
extern f32 g_rndr_29f4628, g_rndr_29f462c;
extern u32 g_rndr_299658c;

struct RndrClearVec {
    f32 x, y, z;
};

struct RENDERER_CLEAR_RECORD {
    RndrClearVec position;
    f32 start_radius;
    f32 end_radius;
    f32 radius;
    u32 colour;
    u32 current_colour;
    i16 active;
    i16 duration;
    i16 extra_bytes;
};

extern RENDERER_CLEAR_RECORD RendererClearRecords[32];

void NuRndrStateInit006ecbd0(void);

extern i32 g_dwa_limit;
extern i32 g_dwa_count;
extern void *g_dwa_pool[2048];

extern char g_dwa_block_pool[7506528];

extern i32 g_unk029f3f70;

extern u32 g_unk029965ac;
extern i32 g_unk029dccb8;

extern i32 PCFogEnabled;

void Unk_005ea0f0(void) {
}

void Unk_005ea100(void) {
}

void Unk_005ea110(void) {
}

void Unk_005ea120(void) {
}

void FUN_007228d0(i32 paused);
void FUN_007233b0(i32 paused);
extern f32 NuRndrFxHeightOverride;
extern f32 NuRndrFxHeight;
extern f32 NuRndrFxPreviousHeight;
extern u32 NuRndrFxColour;

void Unk_005ea130(void) {
}

void Unk_005ea140(void) {
}

void RendererClearAdd(RndrClearVec *position, f32 start_radius, f32 end_radius, i32 duration, u32 colour, i32 extra) {
    for (i32 i = 0; i < 32; i++) {
        if (RendererClearRecords[i].active == 0) {
            position->y += 0.01f;
            RendererClearRecords[i].position = *position;
            RendererClearRecords[i].start_radius = start_radius;
            RendererClearRecords[i].radius = start_radius;
            RendererClearRecords[i].end_radius = end_radius;
            RendererClearRecords[i].active = duration;
            RendererClearRecords[i].duration = duration;
            RendererClearRecords[i].colour = colour;
            RendererClearRecords[i].current_colour = 0;
            RendererClearRecords[i].extra_bytes = extra * 4;
            return;
        }
    }
}

void RendererClearUpdate(i32 frames) {
    for (i32 i = 0; i < 32; i++) {
        RENDERER_CLEAR_RECORD *record = &RendererClearRecords[i];
        if (record->active != 0) {
            record->active -= frames;
            if (record->active <= 0) {
                record->active = 0;
            } else {
                f32 t = (f32)record->active / record->duration;
                f32 fade;
                record->radius = (record->start_radius - record->end_radius) * t + record->end_radius;
                if (t > 0.75f) {
                    fade = (1.0f - t) * 4.0f;
                } else {
                    fade = t * 1.3333334f;
                }
                record->current_colour = ((u32)((record->colour >> 24) * fade) << 24) + (record->colour & 0xffffff);
            }
        }
    }
}

void Unk_005ea300(void) {
}

void NuRndrFxSet(f32 height, u32 colour) {
    u32 swapped = colour >> 24;
    NuRndrFxHeight = height;
    swapped = (swapped << 8) + (colour & 0xff);
    u32 green = (colour >> 8) & 0xff;
    swapped = (swapped << 8) + green;
    i32 packed = (swapped << 8) + ((colour >> 16) & 0xff);
    NuRndrFxColour = packed;
}

extern i32 g_unk009a19dc;

void Unk_005ea350(i32 value) {
    g_unk009a19dc = value;
}

void NuRndrFxApplyHeight(i32 restore) {
    if (NuRndrFxHeightOverride != 0.0f) {
        NuRndrFxHeight = NuRndrFxHeightOverride;
        NuRndrFxColour = 0xc04080c0;
    }
    if (restore) {
        NuRndrFxHeight = NuRndrFxPreviousHeight;
    } else {
        NuRndrFxPreviousHeight = NuRndrFxHeight;
    }
}

extern void *g_unk029dccf4;
extern i32 g_unk029dccf8;
extern void *g_unk02996598;
extern void *g_unk00b09888;
extern u8 g_unk00b09890[512];
extern u8 g_unk00b09a90[8192];
extern u8 g_unk029d1078[512];
extern void *g_unk00b05ff0;
extern void *g_unk00b05ff8;
extern i32 g_unk00b05f88;
extern void *g_unk029dcba8;

extern void *g_unk029d1064;

void NuRndrStreamInit(i32 a, variptr_u *b);
void NuRndrStateInit006ecbd0(void);

void Unk_006e40e0(void);

struct RndrVtx2d {
    f32 x, y, z, rhw; // 0x00
    u32 colour;       // 0x10
    f32 uv[2];        // 0x14
};

extern "C" void PCDeviceSetVertexDeclaration(void *decl);
extern "C" void PCDeviceDrawPrimitiveUPPc(i32 type, u32 count, const void *vertices, u32 stride);

extern i32 g_unk029dcca0;

extern i32 g_unk029dcc9c;

extern i32 PS2_REZ_W;
extern i32 PS2_REZ_H;
extern numtx_s NuCameraScalingTemplate;

struct Unk73ab20Hier;
struct numtx_s;
typedef numtx_s NUMTX;
i32 NuHGobjRndrMtxDwa(struct NUHGOBJ_EVAL *model, NUMTX *world, i32 render_count, i16 *render_indices, NUMTX *joints,
                      struct DWA_WEIGHT_BLOCK **weights_, i32 flags);

void FUN_0071b710(i32 x, i32 y, i32 w, i32 h, f32 u0, f32 v0, f32 u1, f32 v1, u32 colour, void *material, i32 z);
extern void *g_unk00fd6ed4;

struct VpDevView {
    i32 x, y, width, height, min_z, max_z;
    f32 unk18, unk1c;
    f32 clip_min_x, clip_min_y, clip_max_x, clip_max_y;
    f32 projection_scale_x, projection_scale_y;
    f32 scissor_scale_x, scissor_scale_y;
};

struct VpRestoreViewport {
    i32 x, y;
    u32 width, height;
    i32 min_z, max_z;
};
struct nuvpcurrent_s;
extern nuvpcurrent_s vpCurrent_29e3ae0;
VpDevView vpDevice_29edbb0;
extern i32 vport_inval;
extern "C" void NuVpSubmit(const void *viewport);

extern numtx_s g_unk009a7220;

extern f32 g_unk029d1278;
extern f32 g_unk00b0bab0;
extern f32 g_unk00b0baf8;
extern f32 g_unk00b1bf6c;
void NudxFw_D3DBeginCriticalSection(void);
void NudxFw_D3DEndCriticalSection(void);

struct RPV_PREFIX {
    f32 source_x, source_y, source_right, source_bottom;
    f32 dest_x, dest_y, dest_right, dest_bottom;
    f32 width_scale, height_scale, x_offset, y_offset;

    struct {
        f32 x_scale, y_scale, x_offset, y_offset;
    } projection_adjust;
};
struct Unk006efb80Obj;
struct Unk006f1cf0Obj;
struct Unk006f50d0Item;
struct Unk006f6410Obj;
void FUN_006f5e60(Unk006efb80Obj *o);
void Unk_006f50d0(Unk006f50d0Item *item);
void Unk_006ec180(f32 *p);
void NuRndrSetFaceOnState(f32 *p);
void NuDisplayListDrawFaceOn(void *arg);
void NuDisplayListFaceOnTransform(void *arg);
void Unk_006ebd10(Unk006ebd10Prim *p);
void FUN_006ec540(f32 *p);
void NuDisplayListSkinPalette(void *arg);
void Unk_006f1cf0(Unk006f1cf0Obj *obj);
void NuRndrSetVec006ec7f0(RndrVec5View *p);
void Unk_006ec850(const Unk006ec850State *src);
void NuDisplayListDrawDebris(void *arg);
void FUN_006f1bd0(void *arg);
void FUN_006f1c10(void *arg);
void FUN_006effa0(i32 *p);
void Unk_005ea040(void);
void RndrSetTextures006eca10(i32 *tex_ids);
void RndrSetTextures006eca90(RndrTexParams006eca90 *p);
void Unk_005ea030(i32 value);
void NuRndrSetSize(RndrSizePacket *p);
void FUN_006f6410(Unk006f6410Obj *o);
void NuDisplayListShadowTransform(void *data);
void NuDisplayListShadowTransformTranspose(void *data);
void (*PCDisplayItemHandlerPrefix[50])(void *) = {
    (void (*)(void *))FUN_006f5e60,
    0,
    (void (*)(void *))Unk_006f50d0,
    (void (*)(void *))Unk_006ec180,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    (void (*)(void *))Unk_006f50d0,
    (void (*)(void *))NuRndrSetFaceOnState,
    0,
    0,
    (void (*)(void *))NuDisplayListDrawFaceOn,
    (void (*)(void *))NuDisplayListFaceOnTransform,
    0,
    0,
    (void (*)(void *))Unk_006ebd10,
    (void (*)(void *))FUN_006ec540,
    0,
    0,
    0,
    (void (*)(void *))Unk_006f50d0,
    (void (*)(void *))NuDisplayListSkinPalette,
    (void (*)(void *))Unk_006f1cf0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    (void (*)(void *))NuRndrSetVec006ec7f0,
    (void (*)(void *))Unk_006ec850,
    (void (*)(void *))NuDisplayListDrawDebris,
    0,
    (void (*)(void *))FUN_006f1bd0,
    (void (*)(void *))FUN_006f1c10,
    (void (*)(void *))FUN_006effa0,
    0,
    (void (*)(void *))Unk_005ea040,
    (void (*)(void *))RndrSetTextures006eca10,
    (void (*)(void *))RndrSetTextures006eca90,
    (void (*)(void *))Unk_005ea030,
    (void (*)(void *))NuRndrSetSize,
};
void (*PCDisplayShadowItemHandlers[50])(void *) = {
    (void (*)(void *))FUN_006f6410,
    0,
    (void (*)(void *))Unk_006f50d0,
    (void (*)(void *))NuDisplayListShadowTransform,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    (void (*)(void *))Unk_006f50d0,
    (void (*)(void *))NuDisplayListShadowTransformTranspose,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    (void (*)(void *))Unk_006f50d0,
    (void (*)(void *))NuDisplayListSkinPalette,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    (void (*)(void *))FUN_006f1bd0,
    (void (*)(void *))FUN_006f1c10,
    0,
    0,
    0,
    0,
    0,
    0,
    (void (*)(void *))NuRndrSetSize,
};
extern RPV_PREFIX RenderPostViewportPrefix;
extern i32 PS2_VREZ_W;
extern i32 PS2_VREZ_H;

struct debris_particle_chunk_s {
    u8 command;
    u8 pad[3];
    debris_particle_chunk_s *next;
};

struct DEBRISPARTICLE {
    struct {
        f32 x, y, z;
    } position;

    f32 start_time;

    struct {
        f32 x, y, z;
    } momentum;

    f32 inverse_lifetime;
};

struct DEBRIS_PARTICLE_FRAME { // 0x28

    struct {
        f32 x, y, z;
    } position; // 0x00

    struct {
        f32 x, y, z;
    } texture_offset; // 0x0c

    struct {
        f32 x, y, z;
    } extent; // 0x18

    u32 colour; // 0x24
};

struct debris_part_header_s {         // 0xa4c
    u8 fields_000[16];                // 0x000
    f32 gravity;                      // 0x010
    f32 last_render_time;             // 0x014
    u8 fields_018[16];                // 0x018
    f32 texture_u0;                   // 0x028
    f32 texture_v0;                   // 0x02c
    f32 texture_u1;                   // 0x030
    f32 texture_v1;                   // 0x034
    u8 fields_038[20];                // 0x038
    DEBRIS_PARTICLE_FRAME frames[64]; // 0x04c
};

#include "nuhspecial.h"
struct numtx_s;
void NuSpecialConstAlpha(int enabled, f32 alpha);
i32 NuDisplayListRndrSpecial(nuhspecial_s *handle, numtx_s *matrix, i32 a, i32 b, i32 c);

struct Unk006eddf0 {
    i32 field00;
    u8 pad04[0x80];
    i32 field84;
};

extern NURNDRLIBSCENE g_unk029e3dc0[16];
extern u32 g_unk029dcb28[32];
extern i32 g_unk029df988;
class NuShadowLightManagerUnk;
extern NuShadowLightManagerUnk nuspecial_shadow_manager;
extern int g_unk029ee87c;
struct DLVertexGroupCursor;
extern DLVertexGroupCursor *NuDisplayListStreamCursor;
extern u8 g_unk029dcc12;
void FUN_0073a5e0(struct Unk73a5e0Light *light, char **cursor, i32 arg, void **arr, i32 *out);

extern f32 g_unk009a2344;

extern NUMTX *g_unk029dcd0c;

#include "../numath/nuvec.h"
extern numtx_s g_rndr_mtx_29dcac8;
typedef numtx_s NUMTX;
struct nucamera_s;
extern "C" nucamera_s global_camera;
extern NUMTX numtx_identity;
void NuVecInvMtxRotate(NUVEC *out, NUVEC *v, NUMTX *m);
void NuVecLerp(NUVEC *out, NUVEC *left, NUVEC *right, f32 t);
void NuVecMtxRotate(NUVEC *out, NUVEC *v, NUMTX *m);
extern "C" void NuVecNorm(NUVEC *out, NUVEC *v);
f32 NuVecDot(NUVEC *a, NUVEC *b);
#include "../numath/nuvec_api.h"
void NuRndrStateSetSpecularLightEx(const NUVEC *direction, const NUMTX *m, const NUVEC *intensity);

extern void NudxFw_D3DBeginCriticalSection(void);
extern void NudxFw_D3DEndCriticalSection(void);
extern "C" void PCDeviceReleaseTexture(void **texture);
struct Unk_VtObj2;
extern Unk_VtObj2 *NuDebrisVertexBuffers[260];

extern "C" void PCDeviceCreateVertexBuffer(u32 size, u32 usage, u32 vertex_format, i32 pool, void **resource);
void FUN_005314f0(i32 a, i32 b, i32 c, i32 d, Unk_VtObj2 *o);
i32 NuDebrisCurrentBufferIndex;
i32 NuDebrisUseSystemMemory;
i32 NuDebrisCurrentVertexCount;
extern i32 NuDebrisVertexBufferSize;
struct DebrisVertex;
extern DebrisVertex *NuDebrisVertexData;
struct DebrisPartHeader;
extern DebrisPartHeader *NuDebrisLastHeader;

struct Unk_VtObj;
i32 FUN_00531520(Unk_VtObj *o);

extern i32 NuDebrisFrameVertexCount;

extern unsigned int NuDebrisSystemBuffers[8];

struct PC_DL_DEBRIS_DRAW_PACKET {
    u8 buffer_index;
    i32 use_system_buffer;
    u32 first_vertex;
    u32 vertex_count;
};

void NuDisplayListDrawDebris(void *arg);

extern i32 g_unk029dcd54;

extern NUVEC NuRndrDebBase;
extern NUVEC NuRndrDebRange;

struct PC_PARTICLE_SHAPE_KEY {
    NUVEC position;
    NUVEC texture_offset;
    NUVEC extent;
    u32 unk24;
};

struct PC_PARTICLE_SHAPE {
    char unk00[0x10];
    f32 gravity;
    char unk14[0x38];
    PC_PARTICLE_SHAPE_KEY keys[64];
};

struct PC_PARTICLE_LAUNCH {
    NUVEC position;
    f32 start_time;
    NUVEC velocity;
    f32 key_rate;
};

struct DebrisPlane {
    f32 x, y, z, w;
};

extern NUMTX NuRndr_DebrisMtx;
extern DebrisPlane NuRndr_DebrisPlane;
void NuVecMtxTransform(NUVEC *out, NUVEC *v, NUMTX *m);

struct DEBRIS_KEY {
    f32 time;
    f32 value;
};

struct DEBRIS_COLOUR_KEY {
    f32 time;
    u8 red, green, blue, pad;
};
typedef struct debris_info_s DEBRIS_INFO;

struct debris_info_s {
    u8 fields_000[0xa0];
    f32 gravity;                       // 0x0a0
    u8 fields_0a4[0xb0 - 0xa4];        // 0x0a4
    f32 jib_x_frequency;               // 0x0b0
    f32 jib_x_amplitude;               // 0x0b4
    f32 jib_y_frequency;               // 0x0b8
    f32 jib_y_amplitude;               // 0x0bc
    DEBRIS_COLOUR_KEY colour_keys[8];  // 0x0c0
    DEBRIS_KEY alpha_keys[8];          // 0x100
    u8 fields_140[0x150 - 0x140];      // 0x140
    DEBRIS_KEY height_keys[8];         // 0x150
    DEBRIS_KEY width_keys[8];          // 0x190
    u8 fields_1d0[0x1d8 - 0x1d0];      // 0x1d0
    DEBRIS_KEY rotation_keys[8];       // 0x1d8
    u8 fields_218[0x298 - 0x218];      // 0x218
    f32 texture_u0;                    // 0x298
    f32 texture_v0;                    // 0x29c
    f32 texture_u1;                    // 0x2a0
    f32 texture_v1;                    // 0x2a4
    debris_part_header_s *native_data; // 0x2a8
};

extern debris_part_header_s **DmaDebTypes;
extern i32 EDPP_MAX_DMADEBTYPES;
extern i32 freeDmaDebType;
void Unk_006e40e0(void);

extern i32 g_unk029d1040;
extern void *g_unk029d106c;
extern struct Unk029dcd34 **g_unk029dcd34;

extern f32 g_unk009a195c;
extern i32 g_unk009a1960;
extern i32 DwaWeightCapacity;
extern i32 DwaPointerCapacity;
extern i32 DwaBlockCapacity;
extern i32 g_dwa_limit;
extern i32 g_dwa_count;
extern i32 DwaEnabled;
extern i32 DwaStreamCapacity;
extern f32 NuRndrFxHeight;
extern f32 NuRndrFxPreviousHeight;
extern i32 g_unk009a19dc;
extern RPV_PREFIX RenderPostViewportPrefix;
extern i32 g_unk00b05f88;
extern void *g_unk00b05ff0;
extern void *g_unk00b05ff8;
extern char g_unk00f221c8[4];
extern u32 clip_outcode_workspace_prefix[8];
extern void *g_dwa_pool[2048];
extern f32 g_unk00b097c0;
extern NUMTX NuRndr_DebrisMtx;
extern i32 PCDeviceSamplerInvalidation[16][2];
extern void *g_unk00b09888;
extern u8 g_unk00b09890[512];
extern u8 g_unk00b09a90[8192];
extern f32 g_unk00b0bab0;
extern i32 g_unk00b0bab8[16];
extern f32 g_unk00b0baf8;
extern RENDERER_CLEAR_RECORD RendererClearRecords[32];
extern NUGLOBALRNDRSTATE render_state;
extern PC_EFFECT_SURFACE *PcSurfaceRegistry[256];
extern nuvec4_s g_rndr_b109c0;
extern RndrTexState006ec890 *g_rndr_tex_state_last;
// Vertex shader constants: four blocks of three vectors, cleared and set as
// one array.
extern i32 dat_00b10a18[4][12];
extern DebrisPlane NuRndr_DebrisPlane;
extern i32 NuQFntScanY;
extern RndrMatView *g_rndr_mat_b1ba7c;
extern VARIPTR g_stream_b1bf68;
extern f32 g_unk00b1bf6c;
extern char g_dwa_block_pool[7506528];
extern char g_unk012449d0[24309152];
extern char DwaBlockTable[0x400];
extern u8 g_unk02993f74;
extern u32 g_stream_used_2993f78;
extern u8 NuPortalVisibilityBits[632];
extern NUMTX clip_test_mtx;
extern f32 g_unk02995e4c;
extern NUMTX RndrStateTransform;
extern RndrTexState006ec890 *g_rndr_tex_state_cur;
extern Unk_VtObj2 *NuDebrisVertexBuffers[260];
extern u8 g_unk0299656c[32];
extern u32 g_rndr_299658c;
extern u32 NuRndrFxColour;
extern void *g_unk02996598;
extern "C" NUVEC4 PcGeometryDistanceOrigin;
extern u32 g_unk029965ac;
extern NUMTX g_unk029965b0;
extern NUVEC4 g_unk029be638[32];
extern i32 g_unk029d1040;
extern char *g_nuScreenDumpName;
extern i32 g_nuScreenDumpIndex;
extern i32 g_nuScreenDumpUnk029d1050;
extern i32 g_nuScreenDumpUnk029d1054;
extern u32 g_stream_max_used_29d1060;
extern void *g_unk029d1064;
extern void *g_unk029d106c;
extern i32 NuQFntScanX;
extern u8 g_unk029d1078[512];
extern f32 g_unk029d1278;
extern int g_unk00fd50a4;
extern numtx_s g_rndr_mtx_29dcac8;
extern unsigned int NuDebrisSystemBuffers[8];
extern u32 g_unk029dcb28[32];
extern void *g_unk029dcba8;
extern i32 g_unk029dcbb8;
extern f32 g_unk029dcbcc;
extern f32 g_unk029dcbd0;
extern int g_nutex_029dcbd4;
extern i32 g_unk029dcbd8;
extern int g_nutex_029dcbdc;
extern i32 g_nutex_029dcbe4;
extern void *g_nutex_029dcbec;
extern void *g_nutex_029dcbf0;
extern Unk006effa0Dev *g_rndr_29dcbf4;
extern i32 g_unk029dcbfc;
extern i32 g_unk029dcc00;
extern i32 g_unk029dcc04;
extern u8 g_pc_surface_registry_init;
extern char g_nuScreenDumpPending;
extern u8 g_unk029dcc12;
extern u8 g_unk029dcc13;
extern i32 g_unk029dcc14;
extern i32 g_unk029dcc18;
extern u32 g_unk029dcc1c;
extern i32 g_unk029dcc24;
extern i32 g_unk029dcc2c;
extern RndrV3 g_rndr_29dcc34;
extern void *g_unk029dcc40;
extern i32 g_unk029dcc50;
extern i32 g_stream_29dcc54;
extern i32 g_stream_29dcc58;
extern i32 g_rndr_29dcc5c;
extern i32 g_rndr_size_c;
extern i32 g_rndr_size_8;
extern i32 DwaBlockCount;
extern i32 g_rndr_29dcc70;
extern i32 g_rndr_29dcc74;
extern i32 g_unk029dcc9c;
extern i32 g_unk029dcca0;
extern i32 PCFogEnabled;
extern i32 g_unk029dccb8;
extern f32 NuRndrFxHeightOverride;
extern void *g_unk029dccf4;
extern i32 g_unk029dccf8;
extern void *g_unk00fd6ed4;
extern void (*g_unk029dcd08)(void);
extern NUMTX *g_unk029dcd0c;
extern i32 NuDebrisVertexBufferSize;

f32 g_unk009a195c = -1.0f;
i32 g_unk009a1960 = 1;
i32 DwaWeightCapacity = 16384;
i32 DwaPointerCapacity = 16384;
i32 DwaBlockCapacity = 8192;
i32 g_dwa_limit = 61184;
i32 g_dwa_count = 2048;
i32 DwaEnabled = 1;
i32 DwaStreamCapacity = 8192;
f32 NuRndrFxHeight = -10000.0f;
f32 NuRndrFxPreviousHeight = -10000.0f;
i32 g_unk009a19dc = 1;
RPV_PREFIX RenderPostViewportPrefix = {
    0.0f, 0.0f, 640.0f, 224.0f, 0.0f, 0.0f, 640.0f, 224.0f, 1.0f, 1.0f, 0.0f, 0.0f, {1.0f, 1.0f, 0.0f, 0.0f},
};
i32 g_unk00b05f88 = 0;
void *g_unk00b05ff0 = 0;
void *g_unk00b05ff8 = 0;
char g_unk00f221c8[4] = {0};
__declspec(align(16)) u32 clip_outcode_workspace_prefix[8] = {0};
void *g_dwa_pool[2048] = {0};
f32 g_unk00b097c0 = 0.0f;
NUMTX NuRndr_DebrisMtx = {0};
i32 PCDeviceSamplerInvalidation[16][2] = {0};
void *g_unk00b09888 = 0;
u8 g_unk00b09890[512] = {0};
u8 g_unk00b09a90[8192] = {0};
f32 g_unk00b0bab0 = 0.0f;
i32 g_unk00b0bab8[16] = {0};
f32 g_unk00b0baf8 = 0.0f;
RENDERER_CLEAR_RECORD RendererClearRecords[32] = {0};
NUGLOBALRNDRSTATE render_state = {0};
PC_EFFECT_SURFACE *PcSurfaceRegistry[256] = {0};
__declspec(align(16)) nuvec4_s g_rndr_b109c0 = {0};
RndrTexState006ec890 *g_rndr_tex_state_last = 0;
i32 dat_00b10a18[4][12] = {0};
DebrisPlane NuRndr_DebrisPlane = {0};
i32 NuQFntScanY = 0;
RndrMatView *g_rndr_mat_b1ba7c = 0;
VARIPTR g_stream_b1bf68 = {0};
f32 g_unk00b1bf6c = 0.0f;
char g_dwa_block_pool[7506528] = {0};
__declspec(align(16)) char g_unk012449d0[24309152] = {0};
char DwaBlockTable[0x400] = {0};
u8 g_unk02993f74 = 0;
u32 g_stream_used_2993f78 = 0;
u8 NuPortalVisibilityBits[632] = {0};
__declspec(align(16)) NUMTX clip_test_mtx = {0};
f32 g_unk02995e4c = 0.0f;
__declspec(align(16)) NUMTX RndrStateTransform = {0};
RndrTexState006ec890 *g_rndr_tex_state_cur = 0;
Unk_VtObj2 *NuDebrisVertexBuffers[260] = {0};
u8 g_unk0299656c[32] = {0};
u32 g_rndr_299658c = 0;
u32 NuRndrFxColour = 0;
void *g_unk02996598 = 0;
extern "C" NUVEC4 PcGeometryDistanceOrigin = {0};
u32 g_unk029965ac = 0;
__declspec(align(16)) NUMTX g_unk029965b0 = {0};
NUVEC4 g_unk029be638[32] = {0};
i32 g_unk029d1040 = 0;
char *g_nuScreenDumpName = 0;
i32 g_nuScreenDumpIndex = 0;
i32 g_nuScreenDumpUnk029d1050 = 0;
i32 g_nuScreenDumpUnk029d1054 = 0;
u32 g_stream_max_used_29d1060 = 0;
void *g_unk029d1064 = 0;
void *g_unk029d106c = 0;
i32 NuQFntScanX = 0;
u8 g_unk029d1078[512] = {0};
f32 g_unk029d1278 = 0.0f;
int g_unk00fd50a4 = 0;
numtx_s g_rndr_mtx_29dcac8 = {0};
unsigned int NuDebrisSystemBuffers[8] = {0};
u32 g_unk029dcb28[32] = {0};
void *g_unk029dcba8 = 0;
i32 g_unk029dcbb8 = 0;
f32 g_unk029dcbcc = 0.0f;
f32 g_unk029dcbd0 = 0.0f;
int g_nutex_029dcbd4 = 0;
i32 g_unk029dcbd8 = 0;
int g_nutex_029dcbdc = 0;
i32 g_nutex_029dcbe4 = 0;
void *g_nutex_029dcbec = 0;
void *g_nutex_029dcbf0 = 0;
Unk006effa0Dev *g_rndr_29dcbf4 = 0;
i32 g_unk029dcbfc = 0;
i32 g_unk029dcc00 = 0;
i32 g_unk029dcc04 = 0;
u8 g_pc_surface_registry_init = 0;
char g_nuScreenDumpPending = 0;
u8 g_unk029dcc12 = 0;
u8 g_unk029dcc13 = 0;
i32 g_unk029dcc14 = 0;
i32 g_unk029dcc18 = 0;
u32 g_unk029dcc1c = 0;
i32 g_unk029dcc24 = 0;
i32 g_unk029dcc2c = 0;
RndrV3 g_rndr_29dcc34 = {0};
void *g_unk029dcc40 = 0;
i32 g_unk029dcc50 = 0;
i32 g_stream_29dcc54 = 0;
i32 g_stream_29dcc58 = 0;
i32 g_rndr_29dcc5c = 0;
i32 g_rndr_size_c = 0;
i32 g_rndr_size_8 = 0;
i32 DwaBlockCount = 0;
i32 g_rndr_29dcc70 = 0;
i32 g_rndr_29dcc74 = 0;
i32 g_unk029dcc9c = 0;
i32 g_unk029dcca0 = 0;
i32 PCFogEnabled = 0;
i32 g_unk029dccb8 = 0;
f32 NuRndrFxHeightOverride = 0.0f;
void *g_unk029dccf4 = 0;
i32 g_unk029dccf8 = 0;
void *g_unk00fd6ed4 = 0;
void (*g_unk029dcd08)(void) = 0;
NUMTX *g_unk029dcd0c = 0; // NuRndr_DebrisRotMtxPtr
i32 NuDebrisVertexBufferSize = 0;
