// from lb1 nu2api/nu3d/nuinstsurfgeom_gen.cpp

#include "../../gameapi/gameobject_unk.h"
#include "../nucore/common.h"
#include "../nucore/nuapi_unk.h"
#include "../numath/numtx.h"
#include "../numath/numtx_api.h"
#include "nu3d_types.h"
#include <stddef.h>

struct Unk006f3fe0Out;
struct PC_GEOMETRY_OUTPUT;

struct InstSurfEntry44 {
    void *key;
    i32 x4; // element count
    i32 x8;
    void *xc;
    void *x10;
    void *x14;
    char pad18[0x24 - 0x18];
    i32 x24;
    char pad28[0x2c - 0x28];
};

i32 g_nuInstSurfGeomUnk029f3ebc = 0;
i32 g_unk029f3ec0 = 0;
InstSurfEntry44 *g_unk029f3ec4 = 0;
i32 g_unk029f3ec8 = 0;
Unk006f3fe0Out *g_nuInstSurfGeomUnk029f3ecc = 0;
void *g_nuInstSurfGeomUnk029f3ed0 = 0;
i32 g_unk029f3ed4 = 0;
PC_GEOMETRY_OUTPUT *g_nuInstSurfGeomUnk00fd64ec = 0;
void *g_nuInstSurfGeomUnk029f3edc = 0;
i32 NuAnimDataBitCountInitialized = 0;
// from saga nu2api/nu3d/nu3d_includes.cpp
f32 nu2api_paused = 0.0f;

extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);

extern i32 g_nuInstSurfGeomUnk009a2464;

i32 FUN_006f3f00(void);

struct RelHolder;
i32 FUN_006e92a0(RelHolder *h);
extern "C" void *NuMemAllocFn(int size, const char *file, int line);

struct IsgMesh {
    u32 skin_id;
    u32 element_count;
    char pad8[0x14 - 8];
    u8 f14;
    char pad15[0x78 - 0x15];
};

struct IsgSurf {
    u32 skin_id;
    i32 record_count;
    char pad8[0x1c - 8];
};

struct IsgKey {
    u32 kind;
    u32 record_count;
    u32 skin_ref_count;
    IsgMesh *records;
    IsgSurf *skin_refs;
};

struct GeomStrip;
i32 PcGeometryBackendAvailable(void);
i32 FUN_006e90b0(GeomStrip *g, i32 count);

extern u8 NuAnimDataBitCount[256];

struct InstSurfSlot {
    void *x0;
    char b4;
    char pad[0x12e4 - 5];
    i32 owner;
};

struct IsgEntry {
    IsgKey *format;
    i32 f4;
    char pad8[4];
    void *fc;
    char pad10[0x14];
    i32 f24;
};

extern i32 g_unk009a246c;
extern i32 g_unk009a2470;
extern i32 g_unk009a2474;
bool FUN_006f4920(struct Unk006f4920Arg *arg, void *b, void *c, bool d);
u8 FUN_006e9c90(i32 a, struct Unk006e9c90Arg *b, i32 *c);
i32 PcUpdateGeometryDistances(PC_GEOMETRY_OUTPUT *output, struct PC_GEOMETRY_SORT_ITEM *items, i32 count);
struct MovieSortElem;
int MovieQuickSort(MovieSortElem *arr, int unused, int lo, int hi);
i32 FUN_006e9250(char *p, i32 arg);
i32 NuMovieGrabCopyEntries(struct MovieGrabSrc *src, PC_GEOMETRY_OUTPUT *dest, i32 count);
i32 FUN_006e9280(char *p);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
void buildBitCountTable(void) {
    i32 value;
    for (value = 0; value < 256; ++value) {
        u32 bit;
        NuAnimDataBitCount[value] = 0;
        for (bit = 0; bit < 8; ++bit) {
            if ((value >> bit) & 1) {
                ++NuAnimDataBitCount[value];
            }
        }
    }
    NuAnimDataBitCountInitialized = 1;
}

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// height first (as it does for radius in collision_max.x/z). Swaps, locals,
// chained stores, declaration order and later statements don't move it.
void GameObjectOrigin(GameObject_s *object);

// from lij1 nu2api/nu3d/unk_00701d50.cpp
#include <xmmintrin.h>
#include <string.h>
#include <float.h>
void buildBitCountTable(void);
extern i32 NuAnimDataBitCountInitialized;

struct Fix0072c220C {
    u8 pad00[0x4];
    u32 w4;  // 0x4
    u32 *w8; // 0x8
    char c;  // 0xc
    u8 pad0d[0x3];
};

struct Fix0072c220B {
    int cnt; // 0x0
    u8 pad04[0x4];
    u32 *arr; // 0x8
};

struct Fix0072c220A {
    u8 pad00[0x4];
    u32 w4;   // 0x4
    i32 cnt;  // 0x8
    u32 *tab; // 0xc
};

Fix0072c220A *FUN_005dcf30(Fix0072c220A *a, u32 base) {
    if (NuAnimDataBitCountInitialized == 0) {
        buildBitCountTable();
    }
    if (a != NULL) {
        a = (Fix0072c220A *)((u32)a + base);
    } else {
        a = 0;
    }
    a->w4 = a->w4 ? a->w4 + base : 0;
    a->tab = a->tab ? (u32 *)((u32)a->tab + base) : 0;
    if (a->tab != NULL) {
        for (i32 i = 0; i < a->cnt; i++) {
            u32 *t = &a->tab[i];
            *t = a->tab[i] ? *t + base : 0;
            if (a->tab[i] != 0) {
                Fix0072c220B *b = (Fix0072c220B *)a->tab[i];
                b->arr = b->arr ? (u32 *)((u32)b->arr + base) : 0;
                if (b->arr != NULL) {
                    for (i32 j = 0; j < b->cnt; j++) {
                        u32 *u = &b->arr[j];
                        *u = b->arr[j] ? *u + base : 0;
                        if (b->arr[j] != 0) {
                            Fix0072c220C *c = (Fix0072c220C *)b->arr[j];
                            c->w4 = c->w4 ? c->w4 + base : 0;
                            c->w8 = c->w8 ? (u32 *)((u32)c->w8 + base) : 0;
                            if (c->w8 != NULL) {
                                for (i32 k = 0; k < c->c; k++) {
                                    u32 *v = &c->w8[k];
                                    *v = c->w8[k] ? *v + base : 0;
                                    if (c->w8[k] != 0) {
                                        u32 *d = (u32 *)c->w8[k];
                                        d[1] = d[1] ? d[1] + base : 0;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return a;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
f32 NuAnimCurveCalcVal2(NUANIM_LEGACY_CURVE *curve, NUANIM_TIME2 *time) {
    i32 key = 0;
    NUANIM_LEGACY_KEY *first;
    f32 t;
    f32 span;
    f32 tangent0;
    f32 tangent1;
    f32 polynomial;
    f32 result;
    f64 delta;
    switch (time->time_byte) {
        case 0:
            key = NuAnimDataBitCount[curve->key_mask[0] & time->time_mask];
            break;
        case 1:
            key = NuAnimDataBitCount[curve->key_mask[1] & time->time_mask] + NuAnimDataBitCount[curve->key_mask[0]];
            break;
        case 2:
            key = NuAnimDataBitCount[curve->key_mask[2] & time->time_mask] + NuAnimDataBitCount[curve->key_mask[1]] +
                  NuAnimDataBitCount[curve->key_mask[0]];
            break;
        case 3:
            key = NuAnimDataBitCount[curve->key_mask[3] & time->time_mask] + NuAnimDataBitCount[curve->key_mask[2]] +
                  NuAnimDataBitCount[curve->key_mask[1]] + NuAnimDataBitCount[curve->key_mask[0]];
            break;
    }
    first = &curve->keys[key - 1];
    if (curve->flags & 1) {
        if ((curve->flags & 2) && key - 1 < curve->key_count && (f64)time->time - first->time > (f64)first[1].time - time->time) {
            result = first[1].value;
        } else {
            result = first->value;
        }
        return result;
    }
    t = (time->time - first->time) * first->reciprocal_span;
    span = first[1].time - first->time;
    tangent0 = first->tangent * span;
    tangent1 = first[1].tangent * span;
    delta = first->value - first[1].value;
    polynomial = (delta * 2.0 + tangent0 + tangent1) * t - delta * 3.0 - tangent0 * 2.0 - tangent1;
    result = (polynomial * (f64)t + tangent0) * t + first->value;
    return result;
}

// TCS layout, from saga-pc nu2api/numath/nuang.h
typedef i32 NUANG;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

static void Nu3dIncludesMtxFlipZ(NUMTX *matrix) {
    matrix->m02 = -matrix->m02;
    matrix->m12 = -matrix->m12;
    matrix->m20 = -matrix->m20;
    matrix->m21 = -matrix->m21;
    matrix->m23 = -matrix->m23;
    matrix->m32 = -matrix->m32;
}

void NuMtxPreScaleVU0(NUMTX *matrix, NUVEC *scale);

void NuMtxSetRotateXYZVU0(NUMTX *matrix, struct NUANGVEC *angles);

f32 NuFloorF(f32 x);

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef union DWA_CURVE_CELL { // size 0x4
    f32 constant;
    struct PCCurveBlock *encoded;
} DWA_CURVE_CELL;

typedef struct PCCurveFullKey { // size 0x10
    f32 frame;                  // 0x00
    f32 inverse_duration;       // 0x04
    f32 value;                  // 0x08
    f32 tangent;                // 0x0c
} PCCurveFullKey;

typedef struct PCCurvePacked6Key { // size 0x6
    i16 value;                     // 0x0
    i8 tangent;                    // 0x2
    u8 unknown_3;                  // 0x3
    u16 frame;                     // 0x4
} PCCurvePacked6Key;

typedef struct PCCurvePacked4Key { // size 0x4
    i16 value;                     // 0x0
    i8 tangent;                    // 0x2
    u8 frame;                      // 0x3
} PCCurvePacked4Key;

typedef struct PCCurvePacked6 {
    f32 tangent_scale;         // 0x0
    f32 value_scale;           // 0x4
    f32 value_offset;          // 0x8
    PCCurvePacked6Key keys[1]; // 0xc
} PCCurvePacked6;

typedef struct PCCurveScaled4 {
    f32 tangent_scale;         // 0x0
    f32 value_scale;           // 0x4
    f32 value_offset;          // 0x8
    f32 time_scale;            // 0xc
    PCCurvePacked4Key keys[1]; // 0x10
} PCCurveScaled4;

typedef struct PCCurvePacked4 {
    f32 tangent_scale;         // 0x0
    f32 value_scale;           // 0x4
    PCCurvePacked4Key keys[1]; // 0x8
} PCCurvePacked4;

typedef struct PCCurveStepKey { // size 0x8
    f32 value;                  // 0x0
    f32 unknown_4;              // 0x4
} PCCurveStepKey;

typedef struct PCCurveBlock {
    u32 *chunk_bits;   // 0x0
    u16 *chunk_starts; // 0x4

    union {
        PCCurveFullKey *full;
        PCCurvePacked6 *packed6;
        PCCurveScaled4 *scaled4;
        PCCurvePacked4 *packed4;
        PCCurveStepKey *step;
    } values; // 0x8
} PCCurveBlock;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NUANIM_LEGACY_HEADER {    // size 0x10
    f32 duration;                        // 0x0
    u32 unknown_04;                      // 0x4
    i32 chunk_count;                     // 0x8
    struct NUANIM_LEGACY_CHUNK **chunks; // 0xc
} NUANIM_LEGACY_HEADER;

f32 NuFloorF(f32 x);

struct HdrView {
    u32 magic;
    u16 w4;
    char pad6[0x34 - 6];
    u32 f34;
    u32 pad38;
    i32 f3c;
};

struct SubView {
    i16 count;
    char pad2[2];
    char *base;
};

struct RelocHdr {
    u32 magic;
    char pad4[0x20];
    u32 f24, f28, f2c, f30, f34, f38;
    i32 f3c;
};

struct RelocSub {
    i16 count;
    char pad2[2];
    u32 *items;
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
void NuAnimDataCalcTime(NUANIM_LEGACY_HEADER *animation, f32 frame, NUANIM_TIME2 *time) {
    i32 chunk_frame;
    u32 shift;
    if (frame >= animation->duration) {
        if (animation->duration == 1.0f) {
            time->time = 1.0f;
            time->chunk = 0;
            time->time_byte = 0;
            time->time_mask = 1;
            return;
        }
        time->time = animation->duration - (f64)0.01f;
    } else if (frame < 1.0f) {
        time->time = 1.0f;
    } else {
        time->time = frame;
    }
    time->chunk = ((i32)time->time - 1) >> 5;
    if (time->chunk >= animation->chunk_count) {
        time->chunk = animation->chunk_count - 1;
    }
    time->time_offset = time->time - (i32)((u32)time->chunk << 5);
    chunk_frame = (i32)NuFloorF(time->time_offset) - 1;
    time->chunk_frame = chunk_frame;
    time->time_byte = (u8)(chunk_frame / 8);
    shift = (u32)(chunk_frame % 8 + 1);
    time->time_mask = (u8)((1 << shift) - 1);
}

struct AnimHdrView {
    f32 duration;
    u32 unknown_04;
    i16 chunk_count;
    u16 frames;
};

void NuAnimData2CalcTime(struct NUANIMDATA2 *anim, f32 frame, NUANIM_TIME2 *time) {
    AnimHdrView *animation = (AnimHdrView *)anim;
    i32 chunk_frame;
    u32 shift;
    if (((*(u32 *)animation) & 0xffffff00) == 0x414e4900) {
        if (frame < 1.0f) {
            time->time = 1.0f;
        } else if ((f32)animation->frames <= frame) {
            time->time = (f32)animation->frames - (f64)0.01f;
        } else {
            time->time = frame;
        }
        return;
    }
    if (frame >= animation->duration) {
        if (animation->duration == 1.0f) {
            time->time = 1.0f;
            time->chunk = 0;
            time->time_byte = 0;
            time->time_mask = 1;
            return;
        }
        time->time = animation->duration - (f64)0.01f;
    } else if (frame < 1.0f) {
        time->time = 1.0f;
    } else {
        time->time = frame;
    }
    time->chunk = ((i32)time->time - 1) >> 5;
    if (time->chunk >= animation->chunk_count) {
        time->chunk = animation->chunk_count - 1;
    }
    time->time_offset = time->time - (i32)((u32)time->chunk << 5);
    chunk_frame = (i32)NuFloorF(time->time_offset) - 1;
    time->chunk_frame = chunk_frame;
    time->time_byte = (u8)(chunk_frame / 8);
    shift = (u32)(chunk_frame % 8 + 1);
    time->time_mask = (u8)((1 << shift) - 1);
}

// name from saga-pc nu2api/nu3d_includes.cpp
f32 NuAnimCurve2CalcValEx(DWA_CURVE_CELL *curve, NUANIM_TIME2 *time, u32 format) {
    u32 *key_mask;
    const u8 *key_bytes;
    i32 key = 0;
    i32 key_offset;
    key_mask = curve->encoded->chunk_bits + time->chunk;
    if (format == 4) {
        i32 shift = (i32)NuFloorF(time->time_offset) - 1;
        return (f32)((*key_mask >> shift) & 1);
    }
    key_bytes = (const u8 *)key_mask;
    switch (time->time_byte) {
        case 0:
            key = NuAnimDataBitCount[key_bytes[0] & time->time_mask];
            break;
        case 1:
            key = NuAnimDataBitCount[key_bytes[1] & time->time_mask] + NuAnimDataBitCount[key_bytes[0]];
            break;
        case 2:
            key = NuAnimDataBitCount[key_bytes[2] & time->time_mask] + NuAnimDataBitCount[key_bytes[1]] + NuAnimDataBitCount[key_bytes[0]];
            break;
        case 3:
            key = NuAnimDataBitCount[key_bytes[3] & time->time_mask] + NuAnimDataBitCount[key_bytes[2]] + NuAnimDataBitCount[key_bytes[1]] +
                  NuAnimDataBitCount[key_bytes[0]];
            break;
    }
    key_offset = curve->encoded->chunk_starts[time->chunk];
    switch (format) {
        case 1: {
            PCCurveFullKey *first = &curve->encoded->values.full[key + key_offset - 1];
            f32 t = (time->time - first[0].frame) * first[0].inverse_duration;
            f32 span = first[1].frame - first[0].frame;
            f32 tangent0 = first[0].tangent * span;
            f32 tangent1 = first[1].tangent * span;
            f32 coefficient =
                (((first[0].value - first[1].value) * 2.0 + tangent0 + tangent1) * t - (first[0].value - first[1].value) * 3.0) -
                tangent0 * 2.0 - tangent1;
            return (coefficient * t + tangent0) * t + first[0].value;
        }
        case 5: {
            PCCurvePacked6 *data = curve->encoded->values.packed6;
            f32 tangent_scale = data->tangent_scale;
            f32 value_scale = data->value_scale;
            f32 value_offset = data->value_offset;
            PCCurvePacked6Key *first = &data->keys[key + key_offset];
            f32 first_time = (f32)first[0].frame;
            f32 span = (f32)first[1].frame - first_time;
            f32 tangent0 = (f32)first[0].tangent * tangent_scale * span;
            f32 tangent1 = (f32)first[1].tangent * tangent_scale * span;
            f32 value0 = (f32)first[0].value * value_scale + value_offset;
            f32 value1 = (f32)first[1].value * value_scale + value_offset;
            f32 inverse_span = 1.0f / span;
            f32 t = ((time->time - 1.0f) - first_time) * inverse_span;
            f32 coefficient = (((value0 - value1) * 2.0 + tangent0 + tangent1) * t - (value0 - value1) * 3.0) - tangent0 * 2.0 - tangent1;
            return (coefficient * t + tangent0) * t + value0;
        }
        case 6: {
            PCCurveScaled4 *data = curve->encoded->values.scaled4;
            PCCurvePacked4Key *first = &data->keys[key + key_offset - 1];
            PCCurvePacked4Key *next = first + 1;
            f32 tangent_scale = data->tangent_scale;
            f32 value_scale = data->value_scale;
            f32 value_offset = data->value_offset;
            f32 time_scale = data->time_scale;
            f32 first_time = (f32)first->frame * time_scale;
            f32 next_time = (f32)next->frame * time_scale;
            f32 span;
            f32 inverse_span;
            if (next_time == first_time) {
                next_time = first_time + 1.0f;
            }
            span = next_time - first_time;
            inverse_span = 1.0f / span;
            f32 tangent0 = (f32)first->tangent * tangent_scale * span;
            f32 tangent1 = (f32)next->tangent * tangent_scale * span;
            f32 value0 = (f32)first->value * value_scale + value_offset;
            f32 value1 = (f32)next->value * value_scale + value_offset;
            f32 t = ((time->time - 1.0f) - first_time) * inverse_span;
            f32 coefficient = (((value0 - value1) * 2.0 + tangent0 + tangent1) * t - (value0 - value1) * 3.0) - tangent0 * 2.0 - tangent1;
            return (coefficient * t + tangent0) * t + value0;
        }
        case 2: {
            PCCurvePacked4Key *first = &curve->encoded->values.packed4->keys[key + key_offset - 1];
            PCCurvePacked4Key *next = first + 1;
            f32 first_time = (f32)first->frame;
            f32 span = (f32)next->frame - first_time;
            f32 inverse_span;
            if (span == 0.0f) {
                inverse_span = 0.0f;
            } else {
                inverse_span = 1.0f / span;
            }
            f32 tangent_scale = curve->encoded->values.packed4->tangent_scale;
            f32 value_scale = curve->encoded->values.packed4->value_scale;
            f32 tangent0 = (f32)first->tangent * tangent_scale * span;
            f32 tangent1 = (f32)next->tangent * tangent_scale * span;
            f32 value0 = (f32)first->value * value_scale;
            f32 value1 = (f32)next->value * value_scale;
            f32 t = ((time->time - 1.0f) - first_time) * inverse_span;
            f32 coefficient = (((value0 - value1) * 2.0 + tangent0 + tangent1) * t - (value0 - value1) * 3.0) - tangent0 * 2.0 - tangent1;
            return (coefficient * t + tangent0) * t + value0;
        }
        case 3:
            return curve->encoded->values.step[key + key_offset - 1].value;
        case 0:
            return 0.0f;
        default:
            return 0.0f;
    }
}
