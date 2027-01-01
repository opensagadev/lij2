// from lij1 nu2api/nu3d/unk_006ca660.cpp

#include "../../nu2api/nucore/common.h"
#include <xmemory>

struct nueffecttex_s {
    u8 pad[0x30];
};

static void PCGraphicsError(...) {
}

extern u8 PCGraphicsRenderTextureActive[32];

struct ColourTarget_6ca490 {
    u8 pad00[0x30];
};

extern struct GRAPHICS_RENDER_TEXTURE PCGraphicsRenderTextures[];

nueffecttex_s *NuEffectTexAlloc() {
    for (i32 i = 0; i != 64; i++) {
        if (!PCGraphicsRenderTextureActive[i]) {
            PCGraphicsRenderTextureActive[i] = 1;
            return (nueffecttex_s *)&((ColourTarget_6ca490 *)&PCGraphicsRenderTextures)[i];
        }
    }
    PCGraphicsError();
    return 0;
}

void PCGraphicsError(...);
