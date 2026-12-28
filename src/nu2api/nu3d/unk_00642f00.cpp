// from lb1 nu2api/nu3d/nuanim_gen.cpp

#include "../nucore/nuapi_unk.h"
#include "../nucore/nuthread.h"
#include "../numath/nutrig.h"
#include "nurndrlibscene.h"
#include <xmmintrin.h>
#include "../nu2api_types.h"
#include "../nucore/nufile.h"
#include "../nucore/nustring.h"
#include "../numath/numath_types.h"
#include "nu3d_types.h"
#include <stdio.h>
#include <string.h>
#include "../numath/nuvec4.h"
#include "../../gameapi/gameobject_unk.h"
#include "../nucore/common.h"
#include "nuhgobj_unk.h"
typedef void (*Unk0072d000JointFn)(NUMTX *matrix, void *data, void *extra);

#include "nuspecial.h"
#include "../numath/nuvec.h"
#include "../numath/numtx.h"
#include "../nucore/common.h"
#include "nuhgobj_unk.h"
#include "../../gameapi/gameobject_unk.h"
f32 (*Unk_CurveEvalUser_0070e0a0(void))(NUANIM_LEGACY_CURVE *, NUANIM_TIME2 *);

static __declspec(noinline) void NuMtxCopyRaw(f32 *dst, f32 *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    dst[8] = src[8];
    dst[9] = src[9];
    dst[10] = src[10];
    dst[11] = src[11];
    dst[12] = src[12];
    dst[13] = src[13];
    dst[14] = src[14];
    dst[15] = src[15];
}

typedef void (*Unk0072d000RootFn)(NUMTX *matrix, void *data, NUVEC *values, NUVEC *out, NUVEC *translation, f32 blend);

// Local view of the material at its used offsets.
struct Mtl727b60 {
    u16 in_use : 1;
    u16 unk_bit1 : 1;
    u16 flag_04 : 1;
    u16 unk_bit3 : 1;
    u16 sort_layer : 8;
    u16 unk_bits12 : 4;
    char pad0[0x30 - 2];
    Mtl727b60 *next;
    char pad1[0x3c - 0x34];
    void *display_list;

    union {
        u32 word;

        struct {
            u32 alpha_mode : 4;
        } attribs;
    };

    u32 word2;
    char pad2[0x54 - 0x48];
    f32 diffuse_r, diffuse_g, diffuse_b;
    char pad3[0x70 - 0x60];
    f32 opacity;
    i16 texture_id;
    char pad4[0x1f0 - 0x76];
    u32 flags1f0_lo : 18;
    u32 is_2d : 1;
    u32 flags1f0_hi : 13;
    char pad5[0x2c0 - 0x1f4];
    u16 version;
    u16 pad6;
};

struct vufnt_s;
typedef struct vufnt_s VUFNT;

struct QFntGlyphView {
    u32 a;
    u32 b;
    f32 width;
};

struct QFntView {
    u8 pad0[0x10];
    i32 count;
    f32 height;
    u8 pad18[0x2c - 0x18];
    f32 *scale_x;
    f32 *scale_y;
    QFntGlyphView *glyphs;
    void *unicode_map;
};

u16 UnicodeToIndexFast(vucharidx_s *map, i32 count, u16 unicode);

void NuQFntSetScale2d(VUFNT *font, f32 x_scale, f32 y_scale);

extern u32 NuQFntMode;
extern VUFNT *system_qfont;

static inline u16 QFntEncodeM(QFntView *font) {
    if (font == NULL) {
        font = (*(QFntView **)&system_qfont);
    }
    if (font == NULL) {
        return 0xffff;
    }
    return UnicodeToIndexFast((vucharidx_s *)font->unicode_map, font->count, 'M');
}

struct QFntLoadResult {
    char pad0[0x24];
    f32 scale;
};

QFntLoadResult *FUN_0072db00(const char **path, i32 a, i32 b);

extern u8 *g_unk029ee864;
extern i32 g_unk029f189c;
extern i32 g_unk029f45f4;
struct NUMTL_PS;
#include "nudisplaylist_unk.h"
extern UnkAnimSceneList PCDisplaySceneList;
void NuMtlCreatePS(NUMTL_PS *mtl, i32 is_3d);

static void NuErrorUnk006fceb0(...) {
}

// Stand-in for 0x00727b60 (lives in numtl_unk.cpp): gives the callers here its
// register convention (count in ecx, plane in eax).
static __declspec(noinline) Mtl727b60 *FUN_00727b60(i32 is_3d, i32 count, u32 plane) {
    Mtl727b60 *m = NULL;
    Mtl727b60 *prev = NULL;
    i32 i;
    if (count > 0) {
        i32 planebits = (plane & 0xff) << 4;
        i32 n = count;
        do {
            u8 *p = NULL;
            u8 *q = (u8 *)g_unk029ee864;
            for (i = 0; i < g_unk029f189c; i++) {
                if (!(*q & 1) && *(i32 *)(q + 0x3c) == 0) {
                    p = (u8 *)g_unk029ee864 + i * 0x2c4;
                    break;
                }
                q += 0x2c4;
            }
            if (p == NULL) {
                NuErrorUnk006fceb0();
            }
            m = (Mtl727b60 *)p;
            memset(p, 0, 0x2c4);
            *(f32 *)(p + 0x54) = 1.0f;
            *(f32 *)(p + 0x58) = 1.0f;
            *(f32 *)(p + 0x5c) = 1.0f;
            *(f32 *)(p + 0x70) = 1.0f;
            *(u32 *)(p + 0x44) |= 0x10;
            *(u16 *)p = (*(u16 *)p & 0xf00f) | planebits | 5;
            *(u32 *)(p + 0x40) = (*(u32 *)(p + 0x40) & 0xbf9e2fd0) | 0x3f962010;
            if (is_3d != 0) {
                NuThreadCriticalSectionBegin(g_unk029f45f4);
                if (PCDisplaySceneList.new_material_count == 0x80) {
                    NuErrorUnk006fceb0();
                } else {
                    ((Mtl727b60 **)PCDisplaySceneList.new_materials)[PCDisplaySceneList.new_material_count] = m;
                    PCDisplaySceneList.new_material_count++;
                    NuThreadCriticalSectionEnd(g_unk029f45f4);
                }
            } else {
                *(u32 *)(p + 0x44) |= 0x800000;
            }
            m->is_2d = is_3d == 0;
            *(Mtl727b60 **)(p + 0x30) = prev;
            prev = m;
        } while (--n != 0);
    }
    NuMtlCreatePS((NUMTL_PS *)m, is_3d);
    return m;
}

__declspec(noinline) QFntLoadResult *FUN_0072db00(const char **path, i32 a, i32 b);

void NuQFntSetPointSize(VUFNT *fontp, f32 width, f32 height) {
    u16 glyph_index;
    f32 x_scale;
    f32 y_scale;
    QFntView *font = (QFntView *)fontp;
    if (font == NULL) {
        font = (*(QFntView **)&system_qfont);
    }
    if (font == NULL) {
        return;
    }
    glyph_index = QFntEncodeM(font);
    if (glyph_index != 0xffff) {
        x_scale = (f32)(width * 7.0 / font->glyphs[glyph_index].width);
        y_scale = (f32)(height * 18.0 / font->height);
    } else {
        y_scale = (f32)(height * 18.0 / font->height);
        x_scale = y_scale / height;
    }
    *font->scale_x = x_scale;
    if (NuQFntMode & 4) {
        *font->scale_y = y_scale;
    } else {
        *font->scale_y = (f32)(y_scale * 0.5);
    }
    NuQFntSetScale2d((VUFNT *)font, x_scale, y_scale);
}

struct QfMtl {
    char pad0[0x40];
    u32 word;
    u32 word2;
    char pad1[0x74 - 0x48];
    i16 texture_id;
    i16 sort_priority;
    char pad2[0x2c0 - 0x78];
    u16 count;
    char pad3[2];
};

struct QfRender {
    u32 colour;
    f32 x, y, z;
    char pad[0x40];
    f32 x_scale, y_scale;
};

struct QfVucharidx {
    u16 unicode;
    u16 index;
};

struct QfVufntChar {
    f32 x, y, width;
};

struct QfVufnt {
    u8 unknown_0000[6];
    u16 flags;
    i32 size;
    i32 glyph_count;
    i32 unicode_count;
    f32 height;
    f32 baseline;
    f32 space_width;
    i32 mode;
    f32 ic_gap;
    void *legacy_font;
    f32 *x_scale;
    f32 *y_scale;
    QfVufntChar *glyphs;
    QfVucharidx *unicode_map;
    void *hdr;
    QfMtl *material;
    u32 *color_abgr;
    QfRender *platform_data;
};

#include "../numath/nuinline_fn_unk.h"
// The original calls this header static at every site in this TU.
static __declspec(noinline) void NuPrim2DAddCLR(u32 c);

// Stand-in for 0x005e0b00 (lives in nuspecial_unk.cpp): gives the copy below
// its x87 usage.
static __declspec(noinline) u16 UnicodeToIndexFast(QfVucharidx *map, i32 count, u16 unicode) {
    i32 middle = count / 2;
    i32 low;
    i32 high;
    if (unicode > map[count - 1].unicode) {
        return 0xffff;
    }
    low = 0;
    high = count - 1;
    while (map[middle].unicode != unicode) {
        if (high == low + 1) {
            if (map[high].unicode == unicode) {
                return map[high].index;
            }
            if (map[low].unicode == unicode) {
                return map[low].index;
            }
            return 0xffff;
        }
        if (map[middle].unicode > unicode) {
            high = middle;
            middle = (low + high) >> 1;
        } else if (map[middle].unicode < unicode) {
            low = middle;
            middle = (low + high) >> 1;
        } else if (high == low) {
            return 0xffff;
        }
    }
    return map[middle].index;
}

// Stand-in for 0x005e0ba0 (lives in nuspecial_unk.cpp): lets
// NuQFntPrintCharW keep its x87 registers live across the call. The namespace
// keeps the stack convention without a second NuQFntEncodeUnicodeChar symbol.
namespace {
    __declspec(noinline) u16 NuQFntEncodeUnicodeChar(VUFNT *fontp, u16 character) {
        QfVufnt *font = (QfVufnt *)fontp;
        if (font == NULL) {
            font = (QfVufnt *)system_qfont;
        }
        if (font == NULL) {
            return 0xffff;
        }
        return UnicodeToIndexFast(font->unicode_map, font->unicode_count, character);
    }
} // namespace

// from saga-pc nu2api/nu3d_includes.cpp (NuQFntPrintCharW)
// The font behind the opaque VUFNT. A cast to a QfVufnt local would add a
// symbol and change the order of the float operands.
struct vufnt_s : QfVufnt {};

#include "nucamera.h"
// The BMP headers, as in wingdi.h.
#pragma pack(push, 2)

#pragma pack(pop)

#include "../numath/nutrig_unk.h"
