// from lb1 nu2api/nu3d/nuspecial_unk.cpp

#include "../nu2api_types.h"
#include "../nucore/nufile.h"
#include "../nucore/nustring.h"
#include "../nucore/nuthread.h"
#include "../numath/nuvec_api.h"
#include "nu3d_types.h"
#include "nudynamiclight_unk.h"
#include "nuqfnt.h"
#include "nurndrstat.h"
#include "nuspecial.h"
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct NuTexAnmNode;

float nuspecial_const_alpha = 1.0f;
nuvec_s nuspecial_const_tint = {1.0f, 1.0f, 1.0f};
int nuspecial_clip_state = -1;
f32 qfnt_rezscale_w = 1.0f;
f32 qfnt_rezscale_h = 1.0f;
f32 qfnt_len_scale = 1.0f;
f32 qfnt_height_scale = 1.0f;
f32 qfnt_justify_squash = 1.0f;
f32 qfnt_justify_stretch = 1.0f;
int nuspecial_const_alpha_enabled = 0;
int nuspecial_const_tint_enabled = 0;
unsigned int nuspecial_draw_state = 0;
int nuspecial_vertex_noffsets = 0;
unsigned int nuspecial_vertex_offsets = 0;
void *nuspecial_vertex_states = 0;
i32 g_unk029f3f20 = 0;
f32 qfnt_offscale_x = 0.0f;
f32 qfnt_offscale_y = 0.0f;
f32 nuqfnt_space_width = 0.0f;
vufnt_s *system_qfont = 0;
i32 nuqfnt_cs_mode = 0;
u32 NuQFntMode = 0;
i32 NuQFntCSModeStackIndex = 0;
i32 g_unk00fd6554 = 0;
PC_TEXTURE_ANIM_LIST *ntal_first = 0;
NuTexAnmNode *g_nta_free = 0;

extern int special_debug;

// 0x006fced0 again: static and empty, but called with a pointer argument, so
// VC8 keeps the call and knows it clobbers nothing (matches the original's
// register allocation around the guard below).
static void NuDebugUnk006fced0(...) {
}

extern int special_debug;
void Unk_006fced0(void);
extern i32 NuStrICmpWC(char *pattern, char *name, char *wildcards);

void NuSpecialVertexStates(void *states) {
    nuspecial_vertex_states = states;
    ++render_state.global_id;
    ++render_state.vertex_groups_id;
}

void NuSpecialVertexOffsets(int count, unsigned int offsets) {
    nuspecial_vertex_offsets = offsets;
    nuspecial_vertex_noffsets = count;
}

int NuSpecialExistsFn(nuhspecial_s *sp) {
    if (sp && sp->display_special) {
        return 1;
    }
    return 0;
}

struct Unk73a000Material;
extern Unk73a000Material **nurndr_forced_mtl_table;

extern int nurndr_nforced_mtls;

void NuSpecialMtlMap(int count, void **materials) {
    if (count == 0) {
        (*(void ***)&nurndr_forced_mtl_table) = 0;
        nuspecial_draw_state &= ~4;
    } else {
        nuspecial_draw_state |= 4;
        (*(void ***)&nurndr_forced_mtl_table) = materials;
        nurndr_nforced_mtls = count;
    }
}

extern void *nurndr_forced_mtl;

void NuSpecialForceMtl(void *material) {
    if (material != 0) {
        nuspecial_draw_state |= 8;
        nurndr_forced_mtl = material;
    } else {
        nuspecial_draw_state &= ~8;
        nurndr_forced_mtl = 0;
    }
}

void NuSpecialMtl(void *material) {
    nurndr_forced_mtl = material;
}

void RndrStateSetConstAlphaTint(u8 a, u8 b, f32 c, nuvec_s *v_);

void RndrStateSetReflection(i32 reflection);

int NuSpecialGetCollision(nuhspecial_s *sp) {
    if (sp && sp->scene) {
        if (sp->display_special) {
            return sp->display_special->flags & 0x200;
        }
    }
    return 0;
}

int NuSpecialGetVisibilityFn(nuhspecial_s *sp) {
    if (sp->scene) {
        if (sp->display_special) {
            return (sp->display_special->flags >> 1) & 1;
        }
    }
    return 0;
}

// 0x006fced0 is a lone `ret` (debug report compiled out); extern here keeps
// the call (the static copy below is only seen after this function).
void Unk_006fced0(void);

int NuSpecialGetFirst(nugscn_s *scene, nuhspecial_s *special, int flags) {
    if (scene->specials != 0) {
        special->scene = scene;
        special->special = scene->specials;
        special->display_special = 0;
        return 1;
    }
    if (scene->display_list->nspecials != 0) {
        special->scene = scene;
        special->special = 0;
        special->display_special = scene->display_list->specials;
        return 1;
    }
    special->scene = 0;
    special->special = 0;
    special->display_special = 0;
    return 0;
}

i32 NuCameraClipTestExtents(nuvec_s *min, nuvec_s *max, numtx_s *world, f32 far_clip, i32 clip_screen);

void NuSpecialClear(nuhspecial_s *special) {
    special->scene = 0;
    special->special = 0;
    special->display_special = 0;
}

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct nuprim_vertex_group_source_s { // size 0x8
    u8 count;                                 // 0x0
    u8 block_count;                           // 0x1
    u8 flags;                                 // 0x2
    u8 unknown_03;                            // 0x3
    i8 *values;                               // 0x4
} NUPRIM_VERTEX_GROUP_SOURCE;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
NUPRIM_VERTEX_GROUP_SOURCE *NuVertexStatesCreate(VARIPTR *buffer, i32 count) {
    NUPRIM_VERTEX_GROUP_SOURCE *states;
    i32 blocks;
    i32 size;
    i32 i;
    states = (NUPRIM_VERTEX_GROUP_SOURCE *)((buffer->addr + 3) & ~3);
    buffer->addr = ((buffer->addr + 3) & ~3) + sizeof(NUPRIM_VERTEX_GROUP_SOURCE);
    states->count = (u8)count;
    states->flags = 0;
    blocks = count / 16;
    if (count % 16 != 0) {
        ++blocks;
    }
    states->block_count = (u8)blocks;
    states->values = (i8 *)((buffer->addr + 15) & ~15);
    size = blocks * 16;
    buffer->addr = ((buffer->addr + 15) & ~15) + size;
    for (i = 0; i < size; ++i) {
        states->values[i] = 0;
    }
    return states;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
void NuVertexStatesSetGroupState(NUPRIM_VERTEX_GROUP_SOURCE *states, i32 group, i32 value) {
    states->values[group] = (i8)value;
}

int NuSpecialSetClipping(int enabled, int state) {
    int previous = nuspecial_clip_state;
    if (enabled == 0) {
        nuspecial_clip_state = -1;
    } else {
        nuspecial_clip_state = state;
    }
    return previous;
}

struct nulight_s {
    unsigned char pad0[4];
    unsigned char enabled; // 0x04
    unsigned char pad5;
    unsigned char casts_shadow; // 0x06
    unsigned char pad7[0x12e0 - 7];
    int shadow_active; // 0x12e0
};

extern NuShadowLightManagerUnk nuspecial_shadow_manager;

extern int nuspecial_nshadowlights;

extern nulight_s *nuspecial_shadowlights[4];

extern int nuspecial_shadowLightHaveClipOverrides;

extern int nuspecial_shadowLightClipOverrides[4];

extern unsigned char g_dynamicLightUsed[20];

extern NuDynamicLight g_dynamicLights[20];

static inline nulight_s *Unk_GetDynamicLight(int i) {
    return g_dynamicLightUsed[i] ? (nulight_s *)&g_dynamicLights[i] : 0;
}

int NuStrNICmp(const char *a, const char *b, int n);

void Unk_005e08d0(i32 value) {
    NuQFntMode = value;
}

// from saga-pc nu2api/nu3d_includes.cpp
void NuQFntPushPrintMode(u32 mode) {
    if (g_unk00fd6554 < 16) {
        g_unk00f3c888[g_unk00fd6554++] = NuQFntMode;
    }
    NuQFntMode = mode;
}

// from saga-pc nu2api/nu3d_includes.cpp
void NuQFntPopPrintMode(void) {
    if (g_unk00fd6554 > 0) {
        NuQFntMode = g_unk00f3c888[--g_unk00fd6554];
    }
}

i32 Unk_005e0940(void) {
    return NuQFntMode;
}

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
int NuFileWrite(int file, void *data, int size);
__int64 NuFileOpenSize(int id);
int NuFileRead(int file, void *buf, int size);

// from saga-pc nu2api/nu3d_includes.cpp
void NuQFntSetICGap(VUFNT *font, f32 ic_gap) {
    if (font == NULL) {
        font = system_qfont;
    }
    if (font != NULL) {
        font->ic_gap = ic_gap;
    }
}

// from saga-pc nu2api/nu3d_includes.cpp
void NuQFntSetSpaceWidth(VUFNT *font, f32 width) {
    nuqfnt_space_width = width;
}

#define NUQFNT_CS_UNIT_Y_DOWN 4 /* unit scale, y down */

#define NUQFNT_CS_640X224                                                                                                                  \
    3 /* a 640 by 224 screen, y down from the top left                                                                                     \
       */

#define NUQFNT_CS_HALF_HEIGHT 2 /* unit width, half height */

float NuQFntGetLengthScale(void) {
    return qfnt_len_scale;
}

float NuQFntGetHeightScale(void) {
    return qfnt_height_scale;
}

// from saga-pc nu2api/nu3d_includes.cpp
i32 NuQFntSetCoordinateSystem(i32 mode) {
    i32 previous = nuqfnt_cs_mode;
    nuqfnt_cs_mode = mode;
    switch (mode) {
        case NUQFNT_CS_HALF_HEIGHT:
            qfnt_rezscale_w = 1.0f;
            qfnt_rezscale_h = 0.5f;
            qfnt_offscale_x = 1.0f;
            qfnt_offscale_y = 1.0f;
            qfnt_len_scale = 1.0f;
            qfnt_height_scale = 1.0f;
            break;
        case NUQFNT_CS_640X224:
            qfnt_rezscale_w = 320.0f;
            qfnt_rezscale_h = -112.0f;
            qfnt_offscale_x = 320.0f;
            qfnt_offscale_y = 112.0f;
            qfnt_len_scale = 0.003125f;
            qfnt_height_scale = -0.008928572f;
            break;
        case NUQFNT_CS_UNIT_Y_DOWN:
            qfnt_rezscale_w = 1.0f;
            qfnt_rezscale_h = 1.0f;
            qfnt_offscale_x = 0.0f;
            qfnt_offscale_y = 0.0f;
            qfnt_len_scale = 1.0f;
            qfnt_height_scale = -1.0f;
            break;
        default:
            qfnt_rezscale_w = 0.0625f;
            qfnt_rezscale_h = 0.0625f;
            qfnt_offscale_x = 0.0f;
            qfnt_offscale_y = 0.0f;
            qfnt_len_scale = 16.0f;
            qfnt_height_scale = 16.0f;
            break;
    }
    return previous;
}

extern i32 NuQFntCSModeStack[16];

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
void NuQFntPushCoordinateSystem(i32 mode) {
    if (NuQFntCSModeStackIndex < 16) {
        NuQFntCSModeStack[NuQFntCSModeStackIndex++] = nuqfnt_cs_mode;
    }
    NuQFntSetCoordinateSystem(mode);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
void NuQFntPopCoordinateSystem(void) {
    if (NuQFntCSModeStackIndex > 0) {
        NuQFntSetCoordinateSystem(NuQFntCSModeStack[--NuQFntCSModeStackIndex]);
    }
}

i32 Unk_005e0af0(void) {
    return nuqfnt_cs_mode;
}

// from saga-pc nu2api/nu3d_includes.cpp
u16 UnicodeToIndexFast(VUCHARIDX *map, i32 count, u16 unicode) {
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

// from saga-pc nu2api/nu3d_includes.cpp
u16 NuQFntEncodeUnicodeChar(VUFNT *font, u16 character) {
    if (font == NULL) {
        font = system_qfont;
    }
    if (font == NULL) {
        return 0xffff;
    }
    return UnicodeToIndexFast(font->unicode_map, font->unicode_count, character);
}

unsigned char *NuUnicodeCharFromUTF8(unsigned short *dst, unsigned char *src);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
void NuQFntEncodeUnicodeString(VUFNT *font, u16 *text) {
    if (font == NULL) {
        font = system_qfont;
    }
    if (font != NULL) {
        while (*text != 0) {
            *text = UnicodeToIndexFast(font->unicode_map, font->unicode_count, *text);
            if (*text == 0xffff) {
                *text = '?';
            }
            ++text;
        }
    }
}

struct vufnt_s;
u16 NuQFntEncodeUnicodeChar(VUFNT *font, u16 character);

struct QFntUtf8Unk {
    char pad0[0x10];
    i32 unicode_count; // 0x10
    char pad14[0x24 - 0x14];
    f32 spacing; // 0x24
    char pad28[4];
    f32 *x_scale; // 0x2c
    char pad30[4];
    VUFNTCHAR *glyphs;      // 0x34
    VUCHARIDX *unicode_map; // 0x38
};

// from saga-pc nu2api/nu3d_includes.cpp
f32 NuQFntHeight(VUFNT *font) {
    if (font == NULL) {
        font = system_qfont;
    }
    if (font == NULL) {
        return 0.0f;
    }
    return *font->y_scale * font->height * qfnt_height_scale;
}

// from saga-pc nu2api/nu3d_includes.cpp
f32 NuQFntBaseline(VUFNT *font) {
    if (font == NULL) {
        font = system_qfont;
    }
    if (font == NULL) {
        return 0.0f;
    }
    return *font->y_scale * font->baseline * qfnt_height_scale;
}

// from saga-pc nu2api/nu3d_includes.cpp
void NuQFntSetJustifiedTolerances(f32 squash, f32 stretch) {
    qfnt_justify_squash = 1.0f > squash ? 1.0f : squash;
    qfnt_justify_stretch = 1.0f > stretch ? 1.0f : stretch;
}

// from saga-pc nu2api/nu3d_includes.cpp
void NuQFntSetMtxRS(void *stream, VUFNT *font, NUMTX *matrix) {
    font->platform_data->matrix = *matrix;
}

// from saga-pc nu2api/nu3d_includes.cpp
void NuQFntSetScaleRS(void *stream, VUFNT *font, f32 x_scale, f32 y_scale) {
    *font->x_scale = x_scale;
    if ((NuQFntMode & 4) != 0) {
        *font->y_scale = y_scale;
        return;
    }
    *font->y_scale = (f32)(y_scale * 0.5);
}

// from saga-pc nu2api/nu3d_includes.cpp
void NuQFntSetColourRS(void *stream, VUFNT *font, u32 colour) {
    font->platform_data->colour = colour;
}

// from saga-pc nu2api/nu3d_includes.cpp
void NuQFntSetScale(VUFNT *font, f32 x_scale, f32 y_scale) {
    if (font == NULL) {
        font = system_qfont;
    }
    if (font != NULL) {
        *font->x_scale = x_scale;
        if ((NuQFntMode & 4) != 0) {
            *font->y_scale = y_scale;
        } else {
            *font->y_scale = (f32)(y_scale * 0.5);
        }
    }
}

typedef void NUQFNT;

typedef struct rndrstream_s RNDRSTREAM;

void NuQFntSetMtxRS(RNDRSTREAM *stream, NUQFNT *font, NUMTX *mtx);

// from saga-pc nu2api/nu3d_includes.cpp
void NuQFntSetMtx(VUFNT *font, NUMTX *mtx) {
    if (font == NULL) {
        font = system_qfont;
    }
    if (font != NULL) {
        font->platform_data->matrix = *mtx;
    }
}

// from saga-pc nu2api/nu3d_includes.cpp
void NuQFntSetColour(VUFNT *font, u32 colour) {
    if (font == NULL) {
        font = system_qfont;
    }
    if (font != NULL) {
        font->platform_data->colour = colour;
    }
}

// from saga-pc nu2api/nu3d_includes.cpp
void NuQFntMoveRS(void *stream, VUFNT *font, f32 x, f32 y, f32 z) {
    if (nuqfnt_cs_mode != 4) {
        x = x * qfnt_rezscale_w + qfnt_offscale_x;
        y = y * qfnt_rezscale_h + qfnt_offscale_y - font->baseline * *font->y_scale;
    }
    font->platform_data->x = x;
    font->platform_data->y = y;
    font->platform_data->z = z;
}

// TCS layout, from saga-pc nu2api/nu3d/nutexanm.h
struct TEXTURE_ANIM_PROGRAM {       // size 0x1bc
    TEXTURE_ANIM_PROGRAM *next;     // 0x000
    TEXTURE_ANIM_PROGRAM *previous; // 0x004
    char name[32];                  // 0x008
    i32 on_signal[32];              // 0x028
    i32 off_signal[32];             // 0x0a8
    u32 on_mask;                    // 0x128
    u32 off_mask;                   // 0x12c
    i16 label_ids[32];              // 0x130
    i16 label_offsets[32];          // 0x170
    i32 label_count;                // 0x1b0
    i16 instruction_count;          // 0x1b4
    i16 flags;                      // 0x1b6
    u16 mask;                       // 0x1b8
    i16 instructions[1];            // 0x1ba
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
void NuAccumulateDifference(i32 a, i32 b, i32 *total) {
    *total += a - b;
}

// TCS layout, from saga-pc nu2api/nu3d/nutexanm.h

void NuQFntSetMtx(VUFNT *font, NUMTX *mtx);

// TCS layout, from saga-pc nu2api/numath/nurand.h
typedef struct NURAND { // size 0x4
    i32 value;          // 0x0
} NURAND;

NURAND texanim_rand;

static u32 nta_sig_on = 0;

static u32 nta_sig_off = 0;

static u32 nta_sig_old = 0;

extern int g_texAnmNumVars;

extern "C" PC_TEXTURE_ANIM_LIST TextureAnimationListBuffer[64];

extern struct NuTexAnmProg *g_texAnmProgs;

void Unk_005e11b0(void) {
}

void Unk_005e11c0(void) {
}

u8 Unk_005e11d0(void) {
    return 32;
}

u8 Unk_005e11e0(void) {
    return 32;
}

void Unk_005e11f0(void) {
}

void Unk_005e1200(void) {
}

void Unk_005e1210(void) {
}

i32 Unk_005e1220(void) {
    return 1;
}

i32 Unk_005e1230(void) {
    return 1;
}

i32 Unk_005e1240(void) {
    return 1;
}

void Unk_005e1250(i32 unused) {
}

void Unk_005e1260(void) {
}

i32 Unk_005e1270(void) {
    return 1;
}

void Unk_005e1280(void) {
}

void Unk_005e1290(void) {
}

void Unk_005e12a0(void) {
}

void Unk_005e12b0(void) {
}

i32 Unk_005e12c0(void) {
    return 1;
}

i32 Unk_005e12d0(void) {
    return 1;
}

i32 Unk_005e12e0(void) {
    return 1;
}

i32 Unk_005e12f0(void) {
    return 1;
}

i32 Unk_005e1300(void) {
    return 1;
}

void Unk_005e1310(void) {
}

void Unk_005e1320(void) {
}

i32 Unk_005e1330(void) {
    return 0;
}

void Unk_005e1340(void) {
}

void Unk_005e1350(void) {
}

i32 Unk_005e1360(void) {
    return 0;
}

extern i32 nutexanm_critical_section;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
void NuTexAnimProgSysInit(void) {
    i32 i;
    g_texAnmProgs = NULL;
    for (i = 0; i < 63; i++) {
        TextureAnimationListBuffer[i].next = &TextureAnimationListBuffer[i + 1];
    }
    TextureAnimationListBuffer[63].next = NULL;
    g_nta_free = (NuTexAnmNode *)TextureAnimationListBuffer;
    ntal_first = NULL;
    g_texAnmNumVars = 0;
    nta_sig_old = 0;
    nta_sig_off = 0;
    nta_sig_on = 0;
    texanim_rand.value = 0;
}

void Unk_005e13d0(void) {
    g_texAnmProgs = 0;
}

extern "C" void NuMemFreeFn(void *addr, const char *file, int line);

// from saga-pc nu2api/nu3d_includes.cpp
void NuTexAnimProgInit(TEXTURE_ANIM_PROGRAM *program) {
    i32 i;
    if (program == NULL) {
        return;
    }
    for (i = 0; i < 32; ++i) {
        program->off_signal[i] = -1;
        program->on_signal[i] = -1;
    }
    program->instruction_count = 0;
    program->on_mask = 0;
    program->off_mask = 0;
    program->name[0] = 0;
    program->label_count = 0;
    program->flags &= ~1;
    program->mask = 1;
}

#define TEXANIM_OP_XREF 17

#define TEXANIM_OP_END 16

#define TEXANIM_OP_UNTILTEX 15

#define TEXANIM_OP_REPEND 14

#define TEXANIM_OP_REPEAT 13

#define TEXANIM_OP_RET 12

#define TEXANIM_OP_BTEX 11

#define TEXANIM_OP_GOSUB 10

#define TEXANIM_OP_GOTO 9

#define TEXANIM_OP_RATE 7

#define TEXANIM_OP_WAIT 4

#define TEXANIM_OP_TEXADJR 3

#define TEXANIM_OP_TEXADJ 2

#define TEXANIM_OP_TEXR 1

#define TEXANIM_OP_TEX 0

extern int g_texAnmNameOp[0x40];

// TCS layout, from saga-pc nu2api/nufile/nufile.h
typedef i32 NUFILE;

extern "C" void *NuMemAllocFn(int size, const char *file, int line);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
void NuTexAnimProgAssembleEnd(TEXTURE_ANIM_PROGRAM *program) {
    i16 index = 0;
    while (index < program->instruction_count) {
        switch (program->instructions[index]) {
            case TEXANIM_OP_TEX:
                index += 2;
                break;
            case TEXANIM_OP_TEXR:
                index += 2;
                break;
            case TEXANIM_OP_TEXADJ:
                index += 4;
                break;
            case TEXANIM_OP_TEXADJR:
                index += 5;
                break;
            case TEXANIM_OP_WAIT:
                index += 3;
                break;
            case TEXANIM_OP_RATE:
                index += 3;
                break;
            case TEXANIM_OP_GOTO:
                program->instructions[index + 1] = (i16)g_texAnmNameOp[program->instructions[index + 1]];
                index += 2;
                break;
            case TEXANIM_OP_GOSUB:
                program->instructions[index + 1] = (i16)g_texAnmNameOp[program->instructions[index + 1]];
                index += 2;
                break;
            case TEXANIM_OP_BTEX:
                program->instructions[index + 3] = (i16)g_texAnmNameOp[program->instructions[index + 3]];
                index += 4;
                break;
            case TEXANIM_OP_RET:
                ++index;
                break;
            case TEXANIM_OP_REPEAT:
                index += 3;
                break;
            case TEXANIM_OP_REPEND:
                ++index;
                break;
            case TEXANIM_OP_UNTILTEX:
                index += 3;
                break;
            case TEXANIM_OP_END:
                ++index;
                break;
            case TEXANIM_OP_XREF:
                index += 2;
                break;
        }
    }
}

// TCS PC_TEXTURE_ANIM_ENV: only the flags are used here.
struct PC_TEXTURE_ANIM_ENV {
    u8 pad0[0xe8];
    u8 flags;
};

void NuSpecialSetCollision(nuhspecial_s *sp, int on) {
    if (sp && sp->scene) {
        if (sp->special) {
            if (on) {
                sp->special->flags |= 0x200;
            } else {
                sp->special->flags &= ~0x200;
            }
        } else if (sp->display_special) {
            if (on) {
                sp->display_special->flags |= 0x200;
            } else {
                sp->display_special->flags &= ~0x200;
            }
        }
    }
}

int NuSpecialGetNoVisiTestFn(nuhspecial_s *special) {
    if (special->scene == 0) {
        return 0;
    }
    if (special->special != 0) {
        return special->special->instance->no_visibility_test;
    }
    NUDISPLAYSPECIAL *display = special->display_special;
    return display != 0 ? display->flags & 0x80 : 0;
}

int NuSpecialGetNumSpecials(nugscn_s *scene) {
    if (scene->numspecial != 0) {
        return scene->numspecial;
    }
    if (scene->display_list != 0 && scene->display_list->nspecials != 0) {
        return scene->display_list->nspecials;
    }
    return 0;
}

// from saga-pc nu2api/nu3d_includes.cpp
i32 NuSpecialGetInstanceix(nuhspecial_s *handle) {
    i32 i;
    if (handle->special != NULL) {
        for (i = 0; i < handle->scene->instance_count; ++i) {
            if (&handle->scene->instances[i] == ((nuspecial_s *)handle->special)->instance) {
                return i;
            }
        }
        return -1;
    }
    if (handle->display_special != NULL) {
        return handle->display_special->instance_ix;
    }
    return -1;
}

extern "C" void *NuSpecialGetMtl(nuhspecial_s *special, int index) {
    nuspecial_s *legacy = special->special;
    if (legacy != 0) {
        nugobject_s *object = special->scene->objects[legacy->instance->object_index];
        while (object->next != 0) {
            object = object->next;
        }
        numtllink_s *link = object->materials;
        while (index != 0) {
            if (link == 0) {
                return 0;
            }
            --index;
            link = link->next;
        }
        return link->material;
    } else if (special->display_special != 0) {
        NUDISPLAYSPECIAL *display = special->display_special;
        int level = 0;
        while (display->clip_range[level] != 0.0f) {
            ++level;
        }
        return special->scene->display_list->mtls[display->clip_objects[level].material_ids[index]];
    }
    return 0;
}

extern "C" void NuSpecialGetBounds(nuhspecial_s *special, nuvec_s *min, nuvec_s *max) {
    if (special->special != 0) {
        nugobject_s *object = special->scene->objects[special->special->instance->object_index];
        while (object->next != 0) {
            object = object->next;
        }
        *min = object->min;
        *max = object->max;
    } else if (special->display_special != 0) {
        min->x = special->display_special->min.x;
        min->y = special->display_special->min.y;
        min->z = special->display_special->min.z;
        max->x = special->display_special->max.x;
        max->y = special->display_special->max.y;
        max->z = special->display_special->max.z;
    }
}

void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, float *radius) {
    nuvec_s *c;
    if (sp->special) {
        *radius = sp->scene->objects[sp->special->instance->object_index]->radius;
        c = &sp->scene->objects[sp->special->instance->object_index]->center;
        *center = *c;
    } else {
        c = &sp->display_special->center;
        *center = *c;
        *radius = sp->display_special->radius;
    }
}

numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp) {
    nuinstanim_s *anim;
    if (sp->special) {
        anim = sp->special->instance->animation;
        if (anim) {
            return &anim->mtx;
        }
        return &sp->special->instance->mtx;
    }
    if (sp->display_special) {
        anim = sp->display_special->instance_animation;
        if (anim != (nuinstanim_s *)-1 && anim) {
            return &anim->mtx;
        }
        return &sp->display_special->draw_mtx;
    }
    return 0;
}

nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp) {
    nuinstanim_s *anim;
    if (sp->special) {
        return sp->special->instance->animation;
    }
    if (sp->display_special) {
        anim = sp->display_special->instance_animation;
        if (anim != (nuinstanim_s *)-1 && anim) {
            return anim;
        }
    }
    return 0;
}

// from saga-pc nu2api/nu3d_includes.cpp
void NuQFntSet(VUFNT *font) {
    if (font == NULL) {
        font = system_qfont;
    }
    if (font != NULL) {
        font->mode = 1;
        nuqfnt_space_width = font->space_width;
    }
}

#define NUQFNT_MODE_2D 0x2

// from saga-pc nu2api/nu3d_includes.cpp
void NuQFntSetMtx2d(VUFNT *font, NUMTX *matrix) {
    NuQFntPushPrintMode(NUQFNT_MODE_2D);
    NuQFntSetMtx(font, matrix);
    NuQFntPopPrintMode();
}
