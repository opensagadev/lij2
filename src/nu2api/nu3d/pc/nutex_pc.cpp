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

// from lb1 nu2api/nu3d/nu3d_pc_includes.cpp
#include <vector>
#include <math.h>
#include <stdlib.h>
#include <windows.h>
#include <stddef.h>
#include <xmemory>
#include <float.h>
#include <stdarg.h>

template <class T, int N> struct NuStaticPool {
    T items[N];
    i8 occupied[(N + 7) / 8];
    i32 cursor;

    NuStaticPool();
    bool Contains(const T *item) const;
    bool IsOccupied(i32 index) const;
    void SetOccupied(i32 index, bool set);
    void Free(T *item);
    T *Alloc();
};

template <class T, int N> NuStaticPool<T, N>::NuStaticPool() {
    memset(occupied, 0, sizeof(occupied));
    cursor = 0;
}

template <class T, int N> bool NuStaticPool<T, N>::Contains(const T *item) const {
    i32 index = item - items;
    return index >= 0 && index < N;
}

template <class T, int N> bool NuStaticPool<T, N>::IsOccupied(i32 index) const {
    return (occupied[index >> 3] >> (index & 7)) & 1;
}

template <class T, int N> void NuStaticPool<T, N>::SetOccupied(i32 index, bool set) {
    i32 bit = index & 7;
    if (set) {
        occupied[index >> 3] |= 1 << bit;
    } else {
        occupied[index >> 3] &= ~(1 << bit);
    }
}

template <class T, int N> void NuStaticPool<T, N>::Free(T *item) {
    i32 index = item - items;
    SetOccupied(index, false);
    cursor = index;
}

template <class T, int N> T *NuStaticPool<T, N>::Alloc() {
    i32 i;
    for (i = cursor; i < N; i++) {
        if (!IsOccupied(i)) {
            SetOccupied(i, true);
            cursor = (i + 1) % N;
            return &items[i];
        }
    }
    for (i = 0; i < cursor; i++) {
        if (!IsOccupied(i)) {
            SetOccupied(i, true);
            cursor = (i + 1) % N;
            return &items[i];
        }
    }
    return 0;
}

template <class T, int N> inline void *operator new(size_t size, NuStaticPool<T, N> &pool) {
    return pool.Alloc();
}

struct nunativetex_s *NuTextureGetDimensions(i32 tex_id);
struct NuTexUnk006e6880Tex;
struct nunativetex_s;

struct NuTexUnk006e6880Tex {
    u8 pad00[0x7c];
    IDirect3DTexture9 *d3dtex; // 0x7c
};

static inline void *Alloc(u32 *p, i32 size) {
    void *r = (void *)((*p + 0x7f) & ~0x7f);
    *p = ((*p + 0x7f) & ~0x7f) + size;
    return r;
}

u32 FUN_005e7f70(u32 *offset, i32 unused, i32 tex_id, i32 w, i32 h, i32 mode) {
    u32 ret = 0;
    IDirect3DTexture9 *tex = ((NuTexUnk006e6880Tex * (*)(i32)) NuTextureGetDimensions)(tex_id)->d3dtex;
    D3DLOCKED_RECT lr;
    tex->LockRect(0, &lr, 0, 0x10);
    switch (mode) {
        case 0: {
            void *dst = Alloc(offset, w * h * 4);
            memcpy(dst, lr.pBits, w * h * 4);
            ret = (u32)dst;
            break;
        }
        case 1: {
            void *dst = Alloc(offset, w * h * 16);
            memcpy(dst, lr.pBits, w * h * 16);
            ret = (u32)dst;
            break;
        }
    }
    tex->UnlockRect(0);
    return ret;
}

#pragma pack(push, 1)
#pragma pack(pop)

typedef struct nunativetex_s {
    u8 pad00[0x20];
    u32 size; // 0x20
    u8 pad24[0x4];
} NUNATIVETEX;

nunativetex_s *NuTextureGetDimensions(i32 tex_id);

// from lij1 nu2api/nucore/unk_006ac490.cpp

struct NuPad {
    u8 pad00[0x10];
    int i10; // 0x10
    int i14; // 0x14
    u8 pad18[0x4];
    int i1c; // 0x1c
    u8 pad20[0x64];
};

extern NuPad g_nuPads[16];

struct NuPadUnkaedab0 {
    u8 pad00[0x4];
    int value; // 0x4
    u8 pad08[0x4];
};

extern NuPadUnkaedab0 g_unk00f2c938[3];
extern int lij1_var_9707b8;
extern int lij1_var_b03840;

void NuPadResetState(int keep) {
    lij1_var_b03840 = 0;
    lij1_var_9707b8 = -1;
    g_unk00f2c938[0].value = -1;
    g_unk00f2c938[1].value = -1;
    if (!keep) {
        g_nuPads[0].i14 = 0;
        g_nuPads[0].i1c = 0;
        g_nuPads[0].i10 = 0;
        g_nuPads[1].i14 = 0;
        g_nuPads[1].i1c = 0;
        g_nuPads[1].i10 = 0;
        g_nuPads[2].i14 = 0;
        g_nuPads[2].i1c = 0;
        g_nuPads[2].i10 = 0;
        g_nuPads[3].i14 = 0;
        g_nuPads[3].i1c = 0;
        g_nuPads[3].i10 = 0;
    }
}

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
