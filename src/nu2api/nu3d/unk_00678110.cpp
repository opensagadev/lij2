// from lij1 nu2api/nu3d/nurndrstat_android_unk.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <string.h>

struct RndrVtx2d {
    f32 x, y, z, rhw; // 0x0
    u32 colour;       // 0x10
    f32 uv[2];        // 0x14
};

extern void *g_unk0103eb94;
extern "C" void PCDeviceSetVertexDeclaration(void *decl);
extern "C" void PCDeviceDrawPrimitiveUPPc(i32 type, u32 count, const void *vertices, u32 stride);

void NuRndrRect2dUV(f32 x, f32 y, f32 z, f32 width, f32 height, f32 u0, f32 v0, f32 u1, f32 v1, u32 colour) {
    RndrVtx2d vertices[6];
    f32 right;
    f32 bottom;
    vertices[0].x = x;
    vertices[0].y = y;
    vertices[0].z = z;
    vertices[0].rhw = 1.0f;
    vertices[0].colour = colour;
    vertices[0].uv[0] = u0;
    vertices[0].uv[1] = v0;
    right = x + width;
    vertices[1].x = right;
    vertices[1].y = y;
    vertices[1].z = z;
    vertices[1].rhw = 1.0f;
    vertices[1].colour = colour;
    vertices[1].uv[0] = u1;
    vertices[1].uv[1] = v0;
    vertices[2].x = x;
    bottom = y + height;
    vertices[2].y = bottom;
    vertices[2].z = z;
    vertices[2].rhw = 1.0f;
    vertices[2].colour = colour;
    vertices[2].uv[0] = u0;
    vertices[2].uv[1] = v1;
    vertices[3].x = right;
    vertices[3].y = y;
    vertices[3].z = z;
    vertices[3].rhw = 1.0f;
    vertices[3].colour = colour;
    vertices[3].uv[0] = u1;
    vertices[3].uv[1] = v0;
    vertices[4].x = right;
    vertices[4].y = bottom;
    vertices[4].z = z;
    vertices[4].rhw = 1.0f;
    vertices[4].colour = colour;
    vertices[4].uv[0] = u1;
    vertices[4].uv[1] = v1;
    vertices[5].x = x;
    vertices[5].y = bottom;
    vertices[5].z = z;
    vertices[5].rhw = 1.0f;
    vertices[5].colour = colour;
    vertices[5].uv[0] = u0;
    vertices[5].uv[1] = v1;
    PCDeviceSetVertexDeclaration(g_unk0103eb94);
    PCDeviceDrawPrimitiveUPPc(4, 2, vertices, sizeof(RndrVtx2d));
}
