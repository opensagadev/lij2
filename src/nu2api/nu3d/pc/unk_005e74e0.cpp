// from lij1 nu2api/nu3d/pc/nutex_pc.cpp

#include "../../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <d3d9.h>
#include <stdio.h>
#include <string.h>

static i32 PCGraphicsAddressMode(i32 mode) {
    switch (mode) {
        case 0:
            return 1;
        case 1:
            return 2;
        case 2:
            return 3;
        case 3:
            return 4;
        default:
            return -1;
    }
}

struct UnkGraphicsRenderTexture {
    u8 pad00[0x94];
    u32 flags; // 0x94
    u8 pad98[0x4];
};

void PCGraphicsEffectTextureSetLowNibbles(UnkGraphicsRenderTexture *texture, u32 low, u32 high) {
    texture->flags = (texture->flags & 0xffffff00) | ((high & 0xf) << 4) | (low & 0xf);
}

struct UnkRenderTexWrap {
    u8 pad00[0x94];
    u32 low : 8;       // 0x94
    u32 address_u : 3; // 0x94
    u32 address_v : 3; // 0x94
    u32 address_w : 3; // 0x94
};

void PCGraphicsEffectTextureSetWrapFields(UnkRenderTexWrap *texture, i32 first, i32 second) {
    texture->address_u = PCGraphicsAddressMode(first);
    texture->address_v = PCGraphicsAddressMode(second);
}
