// from lb1 nu2api/nu3d/pc/nutex_pc.cpp

#include <xmmintrin.h>
#include "../../../batman/pcsettings_unk.h"
#include "../../nucore/nuapi_unk.h"
#include "../../nucore/nufile.h"
#include "../../nucore/nustring.h"
#include "../../nucore/nustub.h"
#include "../../numath/nuinline_unk.h"
#include "../../numath/numtx_inline_unk.h"
#include "../../numath/nutrig_unk.h"
#include "../../numath/nuvec4.h"
#include "../../numath/nuvec4_state.h"
#include "../nu3d_types.h"
#include "../nuqfnt.h"
#include "devicestatecache_unk.h"
#include "pc_types.h"
#include <d3d9.h>
#include <stdio.h>
#include <string.h>
#include "../../numath/numtx.h"
#include "../../numath/numtx_api.h"
#include "../nucamera.h"
// The fields of NUMTL the font material set-up writes.
#include "../numtl.h"

// Bits per pixel by texture format; case bodies are in source order, the
// jump table is by case value.
int NuTexFormatBpp(int format) {
    switch (format) {
        case 0:
        case 1:
            return 16;
        case 2:
            return 24;
        case 3:
            return 32;
        case 5:
        case 20:
            return 8;
        case 4:
            return 4;
        default:
            return 0;
    }
}

i32 NuTexFormatBpp(i32 type);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
i32 NuTexImageSize(i32 type, i32 width, i32 height) {
    return NuTexFormatBpp(type) * width * height / 8;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
i32 NuTexImageSizeMips(i32 type, i32 width, i32 height, i32 mips) {
    i32 bits = NuTexFormatBpp(type);
    i32 size = (bits * width * height) >> 3;
    i32 level;

    for (level = 0; level < mips;) {
        level++;
        size += ((width >> level) * (height >> level) * bits) >> 3;
    }
    return size;
}

// TCS layout, from saga-pc nu2api/nustencilshadows_PC.h
typedef struct nutexbmp_s { // size 0x24
    i32 type;               // 0x00
    i32 width;              // 0x04
    i32 height;             // 0x08
    i32 mips;               // 0x0c
    u8 *data;               // 0x10
    u8 *palette;            // 0x14
    u32 unknown_18[3];      // 0x18
} NUTEXBMP;

extern i32 NuQFntScanY;
extern i32 NuQFntScanX;
u16 UnicodeToIndexFast(VUCHARIDX *map, i32 count, u16 unicode);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
void NuQFntAsciiToQCode(VUFNT *font, u16 *encoded, const char *text) {
    while (*text != '\0') {
        *encoded = UnicodeToIndexFast(font->unicode_map, font->unicode_count, (u16)(i16)*text);
        text++;
        encoded++;
    }
    *encoded = 0;
}

static i32 NuQFntColumnDiffers8(NUTEXBMP *bitmap, i32 x, i32 y, i32 count, i32 value) {
    i32 width = bitmap->width;
    u8 *texel = bitmap->data + width * y + x;
    i32 i;

    for (i = 0; i < count; i++) {
        if (*texel != value) {
            return 1;
        }
        texel += width;
    }
    return 0;
}

static i32 NuQFntColumnOpaque32(NUTEXBMP *bitmap, i32 x, i32 y, i32 count) {
    i32 width = bitmap->width;
    u8 *alpha = bitmap->data + (width * y + x) * 4 + 3;
    i32 i;

    for (i = 0; i < count && y + i < bitmap->height; i++) {
        if (*alpha != 0) {
            return 1;
        }
        alpha += width * 4;
    }
    return 0;
}

static i32 NuQFntFindGlyphEnd8(NUTEXBMP *bitmap, i32 count, i32 *x, i32 *y, i32 value) {
    while (1) {
        if (!NuQFntColumnDiffers8(bitmap, *x, *y, count, value)) {
            return 1;
        }
        (*x)++;
        if (*x >= bitmap->width) {
            *x = 0;
            *y += count;
            if (*y + count >= bitmap->height) {
                return 0;
            }
        }
    }
}

static i32 NuQFntFindGlyphStart8(NUTEXBMP *bitmap, i32 count, i32 *x, i32 *y, i32 value) {
    while (1) {
        if (NuQFntColumnDiffers8(bitmap, *x, *y, count, value)) {
            return 1;
        }
        (*x)++;
        if (*x >= bitmap->width) {
            *x = 0;
            *y += count;
            if (*y + count >= bitmap->height) {
                return 0;
            }
        }
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
i32 NuQFntNextGlyph8(NUTEXBMP *bitmap, i32 count, i32 value, f32 *x, f32 *y, f32 *width) {
    i32 exhausted = 0;
    i32 start;

    if (!NuQFntFindGlyphStart8(bitmap, count, &NuQFntScanX, &NuQFntScanY, value)) {
        exhausted = 1;
        NuQFntScanX = 0;
        NuQFntScanY = 0;
    }
    *x = (f32)NuQFntScanX;
    *y = (f32)NuQFntScanY;
    start = NuQFntScanX;
    if (!NuQFntFindGlyphEnd8(bitmap, count, &NuQFntScanX, &NuQFntScanY, value)) {
        exhausted = 1;
        NuQFntScanX = bitmap->width;
        NuQFntScanY = bitmap->height;
    }
    *width = (f32)(NuQFntScanX - start);
    return exhausted;
}

static i32 NuQFntFindGlyphEnd32(NUTEXBMP *bitmap, i32 count, i32 *x, i32 *y) {
    while (1) {
        if (!NuQFntColumnOpaque32(bitmap, *x, *y, count)) {
            return 1;
        }
        (*x)++;
        if (*x >= bitmap->width) {
            *x = 0;
            *y += count;
            if (*y + count >= bitmap->height) {
                return 0;
            }
        }
    }
}

static i32 NuQFntFindGlyphStart32(NUTEXBMP *bitmap, i32 count, i32 *x, i32 *y) {
    while (1) {
        if (NuQFntColumnOpaque32(bitmap, *x, *y, count)) {
            return 1;
        }
        (*x)++;
        if (*x >= bitmap->width) {
            *x = 0;
            *y += count;
            if (*y + count >= bitmap->height) {
                return 0;
            }
        }
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
i32 NuQFntNextGlyph32(NUTEXBMP *bitmap, i32 count, f32 *x, f32 *y, f32 *width) {
    i32 exhausted = 0;
    i32 start;

    if (!NuQFntFindGlyphStart32(bitmap, count, &NuQFntScanX, &NuQFntScanY)) {
        exhausted = 1;
        NuQFntScanY = 0;
        NuQFntScanX = 0;
    }
    *x = (f32)NuQFntScanX;
    *y = (f32)NuQFntScanY;
    start = NuQFntScanX;
    if (!NuQFntFindGlyphEnd32(bitmap, count, &NuQFntScanX, &NuQFntScanY)) {
        exhausted = 1;
        NuQFntScanX = bitmap->width;
        NuQFntScanY = bitmap->height;
    }
    *width = (f32)(NuQFntScanX - start);
    return exhausted;
}

extern IUnknown *g_nutex_029dcbe8;

extern D3DVIEWPORT9 g_nutex_viewport;

void NuTexUnk005e8050() {
    if (g_nutex_029dcbe8) {
        g_nutex_029dcbe8->Release();
        g_nutex_029dcbe8 = 0;
    }
}

void FUN_005e82b0(i32 *x, i32 *y, i32 *width, i32 *height) {
    *x = g_nutex_viewport.X;
    *y = g_nutex_viewport.Y;
    *width = g_nutex_viewport.Width;
    *height = g_nutex_viewport.Height;
}

struct Unk_006e5ff0_Target {
    u8 unk_00[0x1c];
};

struct Unk_006e5ff0_Frame {
    Unk_006e5ff0_Target targets[5];
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
Unk_006e5ff0_Target *PCGraphicsFramebufferTarget(Unk_006e5ff0_Frame *frame, i32 index) {
    return &frame->targets[index];
}

// from lij1 nu2api/nu3d/pc/nutex_pc.cpp
u16 NuQFntMapFind(VUCHARIDX *map, i32 count, u16 unicode) {
    for (u16 i = 0; i < count; i++) {
        if (map[i].unicode == unicode) {
            return map[i].index;
        }
    }
    return 0xffff;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
int NuQFntMapCompare(const void *a, const void *b) {
    u16 left = ((const VUCHARIDX *)a)->unicode;
    u16 right = ((const VUCHARIDX *)b)->unicode;

    if (left < right) {
        return -1;
    }
    return left != right;
}
