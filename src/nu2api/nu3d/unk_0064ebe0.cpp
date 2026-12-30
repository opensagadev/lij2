// from lij1 nu2api/nu3d/unk_006ca660.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <math.h>
#include <stdio.h>
#include <xmemory>
#include <stddef.h>
#include <string.h>
extern i32 NuLgtArcLaserCnt;
extern i32 NuLgtStateEnabled;
extern i32 lij1_var_029ddea8;
extern "C" void PCDeviceSetGammaRamp(const void *ramp);

extern void *g_unk0103eb94;
// IDirect3DDevice9::SetGammaRamp, slot 21 of its table
typedef void(__stdcall *GammaRampFn)(void *device, u32 chain, u32 flags, const void *ramp);

// from lb1 nu2api/nu3d/nu3d_pc_includes.cpp
#include <d3d9.h>
#include <vector>
#include <stdlib.h>
#include <windows.h>
#include <float.h>
#include <stdarg.h>

#pragma pack(push, 1)
#pragma pack(pop)

struct MtlShaderDescBlob {
    u8 pad00[0x1f98];
    u32 diffuse_colours[4]; // 0x1f98
};

struct MtlColourView {
    u8 pad00[0x4a8];
    f32 r, g, b; // 0x4a8
    u8 pad4b4[0x21c];
    MtlShaderDescBlob desc; // 0x6d0
};

void NuMtlSetShaderDesc(MtlColourView *mtl, MtlShaderDescBlob *src);

void NuMtlSetShaderDesc(MtlColourView *mtl, MtlShaderDescBlob *src) {
    mtl->desc = *src;
    f64 k = 255.0;
    f64 r = mtl->desc.diffuse_colours[0] & 0xff;
    f64 g = (mtl->desc.diffuse_colours[0] >> 8) & 0xff;
    f64 b = (mtl->desc.diffuse_colours[0] >> 16) & 0xff;
    mtl->r = (f32)(r / k);
    mtl->g = (f32)(g / k);
    mtl->b = (f32)(b / k);
}

void PCSetGammaRamp(f32 gamma) {
    u16 ramp[3][256];
    for (i32 i = 0; i < 256; ++i) {
        i32 value = i * gamma * 255.0;
        i32 entry = 0;
        if (value > 0x7fff) {
            value -= 0x7fff;
            entry = 1;
            if (value > 0x7fff) {
                value = 0x7fff;
            }
        }
        entry = entry * -0x8000 | value;
        ramp[0][i] = entry;
        ramp[1][i] = entry;
        ramp[2][i] = entry;
    }
    (*(GammaRampFn **)g_unk0103eb94)[0x54 / 4](g_unk0103eb94, 0, 1, ramp);
}

typedef struct numtx_s {
    f32 m00;
    f32 m01;
    f32 m02;
    f32 m03;
    f32 m10;
    f32 m11;
    f32 m12;
    f32 m13;
    f32 m20;
    f32 m21;
    f32 m22;
    f32 m23;
    f32 m30;
    f32 m31;
    f32 m32;
    f32 m33;
} NUMTX;

typedef struct NUHGOBJ_EVAL_JOINT {
    u8 pad00[0x60];
} NUHGOBJ_EVAL_JOINT;

typedef struct NUHGOBJ_POI {
    // size 0x50
    NUMTX matrix;
    u8 pad40[0x4];
    u8 joint_index; // 0x44
    u8 pad45[0xb];
} NUHGOBJ_POI;

struct numtx_s;
typedef struct numtx_s NUMTX;

typedef struct NUHGOBJ_EVAL {
    u8 pad00[0x16c];
    NUHGOBJ_EVAL_JOINT *joints; // 0x16c
    u8 pad170[0x1c];
    NUHGOBJ_POI *points; // 0x18c
    u8 pad190[0x3c];
} NUHGOBJ_EVAL;

#define NUHGOBJ_POI_NO_JOINT 0xff
extern "C" void __stdcall D3DXMatrixMultiply(NUMTX *result, NUMTX *left, NUMTX *right);

void NuHGobjPOILocalMtxFromIX(NUHGOBJ_EVAL *object, u8 index, NUMTX *joints, NUMTX *result) {
    NUHGOBJ_POI *poi = &object->points[index];
    if (poi->joint_index == NUHGOBJ_POI_NO_JOINT) {
        *result = poi->matrix;
    } else {
        D3DXMatrixMultiply(result, &poi->matrix, &joints[poi->joint_index]);
    }
}

struct NUMTL_PS {
    u8 pad00[0x74];
    i16 texture_id; // 0x74
    u8 pad76[0x42];
    i32 diffuse_map_id0; // 0xb8
    u8 padbc[0xc];
    u32 diffuse_colour0; // 0xc8
    u8 padcc[0x1b0];
    char shader[4]; // 0x27c
    u8 pad280[0xa8];
    u8 texture_unit_count; // 0x328
    u8 pad329[0x93];
    u32 vertex_format; // 0x3bc
    u8 pad3c0[0xe8];
    f32 diffuse_r, diffuse_g, diffuse_b; // 0x4a8
};

void NuShaderMtlDescInit(char *shader);

void NuMtlCreatePS(NUMTL_PS *mtl, i32 is_3d) {
    NuShaderMtlDescInit(mtl->shader);
    if (mtl->texture_id > 0) {
        mtl->diffuse_map_id0 = mtl->texture_id;
        if (mtl->texture_unit_count <= 0) {
            mtl->texture_unit_count = 1;
        }
        if ((mtl->vertex_format & 0x3800) <= 0) {
            mtl->vertex_format = (mtl->vertex_format & 0xffffcfff) | 0x800;
        }
    } else {
        u32 colour = static_cast<u8>(mtl->diffuse_b * 255.0) | 0xffffff00;
        colour = (colour << 8) | static_cast<u8>(mtl->diffuse_g * 255.0);
        colour = (colour << 8) | static_cast<u8>(mtl->diffuse_r * 255.0);
        mtl->diffuse_colour0 = colour;
    }
    if (is_3d == 0) {
        mtl->vertex_format |= 0x40000;
    }
}

extern i32 NuLgtStateFreeHead;
extern i32 NuLgtArcLaserOldCnt;
extern i32 NuLgtStateActiveCount;

typedef struct PC_LIGHT_STATE_SLOT {
    u8 pad00[0x94];
    i32 next;     // 0x94
    i32 previous; // 0x98
} PC_LIGHT_STATE_SLOT;

extern PC_LIGHT_STATE_SLOT NuLgtStateSlots[8];
extern i32 NuLgtStateCapacity;

void NuLgtInitializeState(void) {
    i32 i;
    lij1_var_029ddea8 = 0;
    NuLgtStateCapacity = 8;
    memset(NuLgtStateSlots, 0, sizeof(NuLgtStateSlots));
    for (i = 0; i < 8; ++i) {
        NuLgtStateSlots[i].previous = i - 1;
        NuLgtStateSlots[i].next = i + 1;
    }
    NuLgtStateSlots[7].next = -1;
    NuLgtStateActiveCount = 0;
    NuLgtArcLaserCnt = 0;
    NuLgtArcLaserOldCnt = 0;
    NuLgtStateFreeHead = -1;
    NuLgtStateEnabled = 1;
}
