// from lij1 nu2api/nu3d/unk_006ca660.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <math.h>
#include <stdio.h>
#include <xmemory>
#include <stddef.h>
#include <string.h>

static void PCGraphicsError(...) {
}

extern u8 PCGraphicsRenderTextureActive[32];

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

struct numtx_s;
typedef struct numtx_s NUMTX;
typedef struct GRAPHICS_RENDER_TEXTURE GRAPHICS_RENDER_TEXTURE;
void PCGraphicsResetRenderTexture(GRAPHICS_RENDER_TEXTURE *texture);

struct GRAPHICS_RENDER_TEXTURE {
    u8 pad00[0xa4];
};

extern GRAPHICS_RENDER_TEXTURE PCGraphicsRenderTextures[32];

void PCGraphicsInitRenderTexturePool(VARIPTR *buffer, VARIPTR end) {
    i32 index;
    // NOLINTNEXTLINE(clang-diagnostic-fortify-source)
    memset(PCGraphicsRenderTextures, 0, 2 * sizeof(PCGraphicsRenderTextures));
    for (index = 0; index != 64; ++index) {
        PCGraphicsRenderTextureActive[index] = 0;
        PCGraphicsResetRenderTexture(&PCGraphicsRenderTextures[index]);
    }
}

void PCGraphicsRenderTextureFromTexture(GRAPHICS_RENDER_TEXTURE *texture, i32 id);
void PCGraphicsError(...);

static GRAPHICS_RENDER_TEXTURE *PCGraphicsAllocRenderTexture(void) {
    for (i32 i = 0; i != 64; ++i) {
        if (PCGraphicsRenderTextureActive[i] == 0) {
            PCGraphicsRenderTextureActive[i] = 1;
            return &PCGraphicsRenderTextures[i];
        }
    }
    PCGraphicsError();
    return NULL;
}

GRAPHICS_RENDER_TEXTURE *PCGraphicsRenderTextureFromId(i32 texture_id) {
    GRAPHICS_RENDER_TEXTURE *texture = PCGraphicsAllocRenderTexture();
    PCGraphicsRenderTextureFromTexture(texture, texture_id);
    return texture;
}
