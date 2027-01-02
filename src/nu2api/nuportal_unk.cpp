// from lb1 nu2api/nuportal_unk.cpp

#include "nucore/common.h"
#include <stddef.h>

#include "numath/numtx_api.h"
#include "numath/nuvec.h"

#include "nu2api_types.h"
#include "nu3d/nu3d_types.h"
#include "nucore/numem.h"
#include "nucore/nustring.h"
#include "numath/nufloat.h"
#include "numath/nuplane.h"
#include "numath/nutrig_unk.h"

enum { NUPORTAL_FLAG_ACTIVE = 1 };

typedef struct NUPORTAL { // size 0x20
    NUPLANE plane;        // 0x00
    NUVEC *vertices;      // 0x10
    i16 vertex_count;     // 0x14
    u16 front_room;       // 0x16
    u16 back_room;        // 0x18
    i8 id;                // 0x1a
    u8 unknown_1b[0x1];   // 0x1b
    u32 flags;            // 0x1c
} NUPORTAL;

#include "numath/numtx.h"

#include "numath/nuvec4.h"

#include "nu3d/nucamera.h"

// TCS layout, from saga-pc nu2api/nu3d_includes.cpp
typedef struct visibility_extent_scratch_s { // size 0x10
    NUVEC xyz;                               // 0x0
    f32 w;                                   // 0xc
} VISIBILITY_EXTENT_SCRATCH;

extern NUMTX VisibilityAlternateAbsoluteMatrix;

extern NUMTX VisibilityAlternateWorldMatrix;

extern NUMTX VisibilityPrimaryAbsoluteMatrix;

static void Unk_006fd8f0(NUVEC *output, const NUVEC *input, const NUMTX *matrix) {
    f32 x = input->x * matrix->m00 + input->y * matrix->m10 + input->z * matrix->m20;
    f32 y = input->x * matrix->m01 + input->y * matrix->m11 + input->z * matrix->m21;
    f32 z = input->x * matrix->m02 + input->y * matrix->m12 + input->z * matrix->m22;
    output->z = z;
    output->x = x;
    output->y = y;
}

// Keeps Unk_006fd8f0 alive and static until its caller is in this file.
void Unk_InlineUser_006fd8f0(NUVEC *output, const NUVEC *input, const NUMTX *matrix) {
    Unk_006fd8f0(output, input, matrix);
    Unk_006fd8f0(output + 1, input + 1, matrix + 1);
}

static void Unk_006fd950(NUMTX *out, NUMTX *left, NUMTX *right, i32 count) {
    NuMtxMulArrayVU0(out, left, right, count);
}

// Keeps Unk_006fd950 alive and static until its caller is in this file.
void Unk_InlineUser_006fd950(NUMTX *out, NUMTX *left, NUMTX *right, i32 count) {
    Unk_006fd950(out, left, right, count);
    Unk_006fd950(out + 1, left + 1, right + 1, count);
}

extern NUMTX VisibilityPrimaryWorldMatrix;

NUPLANE VisibilityDepthPlane;

NUPLANE VisibilityAbsoluteDepthPlane;

#include "nucore/nuapi_unk.h"

typedef struct NUTIMEBAR { // partial layout
    i32 *buffers[4];       // 0x00
    NUTIME *times;         // 0x10
    u8 unknown_14[0xc];    // 0x14
    i32 *current;          // 0x20: which buffer each slot writes to
    i32 *values;           // 0x24
} NUTIMEBAR;

extern i32 g_nuTimeBarEnabled;

void NuTimeGet(NUTIME *t);

struct TimeBarSet {
    i32 pad0;
    i32 slot_count;
    i32 *accumulators[2];
    char pad1[0x10];
    i32 *toggle_flags;
};

struct TbView {
    i32 uses_buffer;
    i32 slot_count;
    i32 *a[8];
    i32 visible;
};

extern "C" void *NuMemAllocFn(int size, const char *file, int line);
extern "C" void NuMemFreeFn(void *addr, const char *file, int line);
void AnimationDiagnosticNoOp(void);
static TbView *g_timeBarTable[16] = {0};
extern i32 g_timeBarEngineColours[];
extern i32 g_timeBarDefaultColours[];

void NuTimeSub(NUTIME *t, NUTIME *a, NUTIME *b);
f32 NuTimeMicroSeconds(NUTIME *t);

extern i32 g_unk029f3fd8;

extern "C" void NuTimeBarSetRender() {
}

#define NU_FABS_STORE(destination, source)                                                                                                 \
    do {                                                                                                                                   \
        union {                                                                                                                            \
            f32 value;                                                                                                                     \
            u32 bits;                                                                                                                      \
        } storage;                                                                                                                         \
        u32 bits;                                                                                                                          \
        storage.value = (source);                                                                                                          \
        bits = storage.bits;                                                                                                               \
        bits &= 0x7fffffff;                                                                                                                \
        storage.bits = bits;                                                                                                               \
        (destination) = storage.value;                                                                                                     \
    } while (0)

extern NUMTX vmtx;
extern NUMTX VisibilityPrimaryPlaneMatrix;
extern NUMTX VisibilityAlternatePlaneMatrix;

static __declspec(noinline) void VisibilityAbsoluteFour(NUVEC4 *destination, NUVEC4 *source) {
    NU_FABS_STORE(destination->x, source->x);
    NU_FABS_STORE(destination->y, source->y);
    NU_FABS_STORE(destination->z, source->z);
    NU_FABS_STORE(destination->w, source->w);
}

extern i32 TreeInitialised;
extern f32 zx;
extern f32 zy;
extern f32 g_unk029e3c6c;
extern f32 g_unk029edc9c;
void NuMtxSetZero(numtx_s *m);

// from lij1 nu2api/nu3d/nutexanm_gen.cpp
#include <xmmintrin.h>
#include <string.h>
extern NUVEC NuRndrDebRangeInv;
extern NUVEC NuRndrDebRange;
extern NUVEC NuRndrDebBase;

// from lij1 nu2api/nu3d/nutexanm_gen.cpp
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
struct NUANIM_TIME2;

typedef struct NUANIM_LEGACY_CURVELb1 {
    u8 pad00[0x10];
} NUANIM_LEGACY_CURVELb1;

struct DwaTime {
    i32 a, b, c, d, e, f;
};

union DwaCell {
    f32 constant;
    void *encoded;
};

struct DwaAnim {
    u8 pad00[0x6];
    i16 curve_count; // 0x6
    u8 pad08[0x4];
    DwaCell *curves;    // 0xc
    signed char *types; // 0x10
};

struct DwaAnimHeader {
    u32 magic;      // 0x0
    u16 node_count; // 0x4
    u8 pad06[0x2];
};

struct DwaWeightBlock {
    u8 pad00[0x8];
    f32 values[128]; // 0x8
};

void NuAnimData2CalcTime(struct NUANIMDATA2 *, float, struct NUANIM_TIME2 *);
typedef void (*NuAnimData2CalcTime_fn)(DwaAnim *anim, f32 frame, DwaTime *t);
float NuAnimCurve2CalcValEx(union DWA_CURVE_CELL *, struct NUANIM_TIME2 *, unsigned int);
typedef f32 (*NuAnimCurve2CalcValEx_fn)(void *cell, DwaTime *t, i32 type);
extern void *lij1_fn_NuRndrCreateBlendShapeDeformerWeightsArray(i32 count);
extern void **lij1_fn_NuRndrCreateBlendShapeDWAPointers(i32 count);
f32 (*Unk_CurveEvalUser_006eac00(void))(NUANIM_LEGACY_CURVELb1 *, NUANIM_TIME2 *);

namespace {
    int NuAnimNumNodes(void *animation) {
        DwaAnimHeader *header = (DwaAnimHeader *)animation;
        if ((header->magic & 0xffffff00) == 0x414e4900) {
            return header->node_count;
        }
        return *(i16 *)((unsigned char *)animation + 4);
    }
} // namespace

void **NuHGobjEvalDwaBlend2(i32 count, i16 *indices, DwaAnim *animation_a, f32 frame_a, DwaAnim *animation_b, f32 frame_b, f32 blend) {
    DwaTime time_a;
    DwaTime time_b;
    DwaWeightBlock **result = NULL;
    DwaCell *cells_a = NULL;
    DwaCell *cells_b = NULL;
    signed char *types_a = NULL;
    signed char *types_b = NULL;
    i32 render;
    if ((animation_a != NULL || animation_b != NULL) && count != 0) {
        if (animation_a != NULL) {
            ((NuAnimData2CalcTime_fn)NuAnimData2CalcTime)(animation_a, frame_a, &time_a);
        }
        if (animation_b != NULL) {
            ((NuAnimData2CalcTime_fn)NuAnimData2CalcTime)(animation_b, frame_b, &time_b);
        }
        if (indices == NULL) {
            count = 1;
        }
        result = (DwaWeightBlock **)lij1_fn_NuRndrCreateBlendShapeDWAPointers(count);
        memset(result, 0, ((u32)count * 4 + 15u) >> 4);
        if (result != NULL) {
            for (render = 0; render < count; ++render) {
                i32 node;
                i32 count_a;
                i32 count_b;
                i32 curves;
                i32 curve;
                DwaWeightBlock *weights;
                if (indices != NULL) {
                    node = indices[render];
                    if (node < 0) {
                        continue;
                    }
                } else {
                    node = 0;
                }
                if (animation_a != NULL && node < NuAnimNumNodes(animation_a)) {
                    count_a = animation_a->curve_count;
                    cells_a = &animation_a->curves[count_a * node];
                    types_a = &animation_a->types[count_a * node];
                } else {
                    count_a = 0;
                }
                if (animation_b != NULL && node < NuAnimNumNodes(animation_b)) {
                    count_b = animation_b->curve_count;
                    cells_b = &animation_b->curves[count_b * node];
                    types_b = &animation_b->types[count_b * node];
                } else {
                    count_b = 0;
                }
                curves = count_a > count_b ? count_a : count_b;
                weights = (DwaWeightBlock *)lij1_fn_NuRndrCreateBlendShapeDeformerWeightsArray(curves);
                result[render] = weights;
                if (weights == NULL) {
                    continue;
                }
                for (curve = 0; curve < curves; ++curve) {
                    f32 value_a;
                    f32 value_b;
                    if (curve < count_a) {
                        value_a = types_a[curve] == 0
                                      ? cells_a[curve].constant
                                      : ((NuAnimCurve2CalcValEx_fn)NuAnimCurve2CalcValEx)(&cells_a[curve], &time_a, types_a[curve]);
                    } else {
                        value_a = 0.0f;
                    }
                    if (curve < count_b) {
                        value_b = types_b[curve] == 0
                                      ? cells_b[curve].constant
                                      : ((NuAnimCurve2CalcValEx_fn)NuAnimCurve2CalcValEx)(&cells_b[curve], &time_b, types_b[curve]);
                    } else {
                        value_b = 0.0f;
                    }
                    weights->values[curve] = value_b * blend + value_a * (1.0f - blend);
                }
            }
        }
    }
    return (void **)result;
}

void NuRndrSetDebrisRange(NUVEC *base, NUVEC *range) {
    NuRndrDebBase = *base;
    NuRndrDebRange = *range;
    NuRndrDebRangeInv.x = 1.0f / NuRndrDebRange.x;
    NuRndrDebRangeInv.y = 1.0f / NuRndrDebRange.y;
    NuRndrDebRangeInv.z = 1.0f / NuRndrDebRange.z;
}

// from lij1 nu2api/nu3d/nutexanm_gen.cpp
extern i32 PCRndrGlobalId;

struct Blk8 {
    i32 v[8];
};

extern Blk8 g_unk00f8b918;
extern i32 g_unk00fc84f8;
extern i16 g_unk00f321a8;
extern i32 g_unk00f32364;

i32 SetRndrBlock(Blk8 *src, i32 value) {
    g_unk00f8b918 = *src;
    g_unk00fc84f8 = value;
    PCRndrGlobalId += 1;
    g_unk00f321a8 += 1;
    g_unk00f32364 = 0;
    return 1;
}

void Unk_005e2c00(void) {
}

extern i32 g_unk029f3fd0;

void Unk_005e2c50(i32 value) {
    g_unk029f3fd0 = value;
}

extern i32 g_unk029f3fd4;

// from lij1 nu2api/nu3d/nutexanm_gen.cpp
extern "C" f32 NuCeilf(f32 value) {
    f32 result = (i32)value;
    if (result < value) {
        result += 1.0f;
    }
    return result;
}

// from lij1 nu2api/nu3d/nutexanm_gen.cpp
extern "C" f32 NuRndrClampf(f32 value, f32 minimum, f32 maximum) {
    return value < minimum ? minimum : (value > maximum ? maximum : value);
}

// from lij1 nu2api/nu3d/nutexanm_gen.cpp
void OctreeSetClipResults(u8 *results, i32 *instances, i32 clip, i32 count) {
    i32 i;
    for (i = 0; i < count; ++i) {
        i32 instance = instances[i];
        results[instance >> 2] |= (u8)(clip << ((instance & 3) * 2));
    }
}

// from lb1 nu2api/nu3d/nu3dall_unk.cpp
#include <stdio.h>
#include <stdarg.h>
#include <float.h>
#pragma pack(push, 2)
#pragma pack(pop)

typedef struct NUTIMEBARLb1 {
    u8 pad00[0xc];
    // partial layout
    i32 *buffers[4];
    u8 pad1c[0x20];
    i32 *current; // 0x3c
    i32 *values;  // 0x40
} NUTIMEBARLb1;

// from lij1 nu2api/nuportal_unk.cpp

typedef struct NUTIMEBARLb1_5e34b0 {
    // partial layout
    i32 *buffers[4];
    u8 pad10[0x2c];
    i32 *current; // 0x3c
    i32 *values;  // 0x40
} NUTIMEBARLb1_5e34b0;

struct TbViewLb1_5e34b0 {
    u8 pad00[0x8];
    i32 *a[8]; // 0x8
    u8 pad28[0x4];
};

// from lsw2 nu2api/nu3d/nutimebar.c
typedef struct nutime_sLsw2 NUTIMELsw2;

static void NuErrorLsw2(const char *fmt, ...) {
}

typedef int NUCOLOUR32;

typedef struct nutimebarset_s {
    int bufferalloc;
    int maxslots;
    unsigned int *time[2];
    NUTIMELsw2 *start;
    unsigned int *peak;
    unsigned int *tmppeak;
    NUCOLOUR32 *colours;
    int *buf;
    char **txt;
    int renderreset;
} NUTIMEBARSET;

extern "C" int TimeBarAddSet(NUTIMEBARSET *timebar) {
    int index;
    for (index = 0; index < 24; ++index) {
        if (((NUTIMEBARSET **)&g_timeBarTable)[index] == NULL) {
            ((NUTIMEBARSET **)&g_timeBarTable)[index] = timebar;
            return index - 1;
        }
    }
    NuErrorLsw2("out of time bar set handles\n");
    return 0;
}

void NuTimeBarSlotSetEx(i32 bar, i32 slot, i32 a, i32 value) {
    NUTIMEBARLb1_5e34b0 *b;
    if (g_nuTimeBarEnabled != 0) {
        b = (NUTIMEBARLb1_5e34b0 *)g_timeBarTable[bar + 1];
        b->buffers[3 - b->current[slot]][slot] = a;
        b->values[slot] = value;
    }
}

// from saga-pc nu2api/nu3d_includes.cpp
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
struct numtx_sTcs;

typedef struct NUVEC4Tcs {
    // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0xc
} NUVEC4Tcs;

struct NUVEC4Tcs;
typedef struct VuVec VuVec;
static void VuVecSet(VuVec *output, f32 x, f32 y, f32 z, f32 w);

struct __declspec(align(16)) VuVec : NUVEC4Tcs { // size 0x10

    VuVec();

    VuVec(f32 x, f32 y, f32 z, f32 w);

    VuVec(const VuVec *v);

    VuVec(const NUVEC4Tcs &v);

    VuVec &SetPoint(const NUVEC &v);
    VuVec &SetPoint(const NUVEC *v);
    VuVec &Set(const VuVec &v);
    void SetXYZW(f32 new_x, f32 new_y, f32 new_z, f32 new_w);
    void NormaliseXYZ();
    f32 LengthSq() const;
    void Cross(const VuVec &a, const VuVec &b);
    f32 Dot(const VuVec &other) const;
    void Transform(VuVec *out, const struct numtx_sTcs *matrix) const;
    VuVec &operator=(const VuVec &other);
    f32 Length();
    void SetOrigin();
    void SetUnitX();
    void SetUnitY();
    void SetUnitZ();
    f32 &operator[](i32 index);
    f32 operator[](i32 index) const;
    VuVec DividedBy(f32 value) const;
    f32 DotPc(const VuVec &other) const;
    VuVec &operator*=(f32 scale);
    VuVec &operator/=(f32 scale);
    VuVec &operator+=(const VuVec &other);
    VuVec &operator-=(const VuVec &other);
    VuVec operator+(const VuVec &other) const;
    VuVec operator-(const VuVec &other) const;
    VuVec operator-() const;
    VuVec operator*(f32 scale) const;
    VuVec operator*(i32 scale) const;
};

typedef struct numtx_sTcs { // size 0x40

    union { // size 0x40

        struct {     // size 0x40
            f32 m00; // 0x00
            f32 m01; // 0x04
            f32 m02; // 0x08
            f32 m03; // 0x0c
            f32 m10; // 0x10
            f32 m11; // 0x14
            f32 m12; // 0x18
            f32 m13; // 0x1c
            f32 m20; // 0x20
            f32 m21; // 0x24
            f32 m22; // 0x28
            f32 m23; // 0x2c

            union { // size 0xc

                struct {     // size 0xc
                    f32 m30; // 0x30
                    f32 m31; // 0x34
                    f32 m32; // 0x38
                };

                NUVEC translation;
            }; // 0x30

            f32 m33; // 0x3c
        };

        NUVEC4Tcs rows[4];
    }; // 0x00
} NUMTXTcs;

static void VuVecSet(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

inline VuVec::VuVec(f32 x, f32 y, f32 z, f32 w) {
    VuVecSet(this, x, y, z, w);
}

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
struct VuVec;
#pragma pack(push, 1)
#pragma pack(pop)

inline VuVec::VuVec() {
}

struct VirtualStackAllocator { // size 0x10
    u8 owns_memory;            // 0x0
    u8 *cursor;                // 0x4
    u8 *end;                   // 0x8
    u8 *base;                  // 0xc
    VirtualStackAllocator();
    VirtualStackAllocator(i32);
    VirtualStackAllocator(void *, u32);
    VirtualStackAllocator(VirtualStackAllocator &, u32);
    ~VirtualStackAllocator();
    void setExternalMemoryPool(void *, u32);
    void TakeFrom(VirtualStackAllocator &parent, u32 size);
    i32 GetUsed2() const;

    void *Alloc(u32 size);

    void Reset();
};

inline VuVec::VuVec(const VuVec *v) {
    x = v->x;
    y = v->y;
    z = v->z;
    w = v->w;
}

inline VuVec::VuVec(const NUVEC4Tcs &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    w = v.w;
}

inline VuVec operator*(f32 scale, const VuVec &v) {
    VuVec result;
    result.x = v.x * scale;
    result.y = v.y * scale;
    result.z = v.z * scale;
    return result;
}

inline void *VirtualStackAllocator::Alloc(u32 size) {
    u8 *memory = cursor;
    cursor += size;
    return memory;
}

inline void *operator new(u32 size, VirtualStackAllocator &allocator) {
    return allocator.Alloc(size);
}

extern "C" f32 NuTimeBarMicrosecondsToLines(u32 microseconds) {
    return (f32)microseconds * 15734.0 / 1000000.0;
}

// from saga-pc nu2api/nu3d_includes.cpp
struct numtx_sTcs_5e3540;

typedef struct NUVEC4Tcs_5e3540 {
    // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0xc
} NUVEC4Tcs_5e3540;

struct NUVEC4Tcs_5e3540;
typedef struct VuVecTcs_5e3540 VuVecTcs_5e3540;

struct __declspec(align(16)) VuVecTcs_5e3540 : NUVEC4Tcs_5e3540 { // size 0x10

    VuVecTcs_5e3540();

    VuVecTcs_5e3540(f32 x, f32 y, f32 z, f32 w);

    VuVecTcs_5e3540(const VuVecTcs_5e3540 *v);

    VuVecTcs_5e3540(const NUVEC4Tcs_5e3540 &v);

    VuVecTcs_5e3540 &SetPoint(const NUVEC &v);
    VuVecTcs_5e3540 &SetPoint(const NUVEC *v);
    VuVecTcs_5e3540 &Set(const VuVecTcs_5e3540 &v);
    void SetXYZW(f32 new_x, f32 new_y, f32 new_z, f32 new_w);
    void NormaliseXYZ();
    f32 LengthSq() const;
    void Cross(const VuVecTcs_5e3540 &a, const VuVecTcs_5e3540 &b);
    f32 Dot(const VuVecTcs_5e3540 &other) const;
    void Transform(VuVecTcs_5e3540 *out, const struct numtx_sTcs_5e3540 *matrix) const;
    VuVecTcs_5e3540 &operator=(const VuVecTcs_5e3540 &other);
    f32 Length();
    void SetOrigin();
    void SetUnitX();
    void SetUnitY();
    void SetUnitZ();
    f32 &operator[](i32 index);
    f32 operator[](i32 index) const;
    VuVecTcs_5e3540 DividedBy(f32 value) const;
    f32 DotPc(const VuVecTcs_5e3540 &other) const;
    VuVecTcs_5e3540 &operator*=(f32 scale);
    VuVecTcs_5e3540 &operator/=(f32 scale);
    VuVecTcs_5e3540 &operator+=(const VuVecTcs_5e3540 &other);
    VuVecTcs_5e3540 &operator-=(const VuVecTcs_5e3540 &other);
    VuVecTcs_5e3540 operator+(const VuVecTcs_5e3540 &other) const;
    VuVecTcs_5e3540 operator-(const VuVecTcs_5e3540 &other) const;
    VuVecTcs_5e3540 operator-() const;
    VuVecTcs_5e3540 operator*(f32 scale) const;
    VuVecTcs_5e3540 operator*(i32 scale) const;
};

typedef struct numtx_sTcs_5e3540 { // size 0x40

    union { // size 0x40

        struct {     // size 0x40
            f32 m00; // 0x00
            f32 m01; // 0x04
            f32 m02; // 0x08
            f32 m03; // 0x0c
            f32 m10; // 0x10
            f32 m11; // 0x14
            f32 m12; // 0x18
            f32 m13; // 0x1c
            f32 m20; // 0x20
            f32 m21; // 0x24
            f32 m22; // 0x28
            f32 m23; // 0x2c

            union { // size 0xc

                struct {     // size 0xc
                    f32 m30; // 0x30
                    f32 m31; // 0x34
                    f32 m32; // 0x38
                };

                NUVEC translation;
            }; // 0x30

            f32 m33; // 0x3c
        };

        NUVEC4Tcs_5e3540 rows[4];
    }; // 0x00
} NUMTXTcs_5e3540;

static void VuVecSet(VuVecTcs_5e3540 *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

inline VuVecTcs_5e3540::VuVecTcs_5e3540(f32 x, f32 y, f32 z, f32 w) {
    VuVecSet(this, x, y, z, w);
}

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
struct VuVecTcs_5e3540;
#pragma pack(push, 1)
#pragma pack(pop)

inline VuVecTcs_5e3540::VuVecTcs_5e3540() {
}

struct VirtualStackAllocatorTcs_5e3540 { // size 0x10
    u8 owns_memory;                      // 0x0
    u8 *cursor;                          // 0x4
    u8 *end;                             // 0x8
    u8 *base;                            // 0xc
    VirtualStackAllocatorTcs_5e3540();
    VirtualStackAllocatorTcs_5e3540(i32);
    VirtualStackAllocatorTcs_5e3540(void *, u32);
    VirtualStackAllocatorTcs_5e3540(VirtualStackAllocatorTcs_5e3540 &, u32);
    ~VirtualStackAllocatorTcs_5e3540();
    void setExternalMemoryPool(void *, u32);
    void TakeFrom(VirtualStackAllocatorTcs_5e3540 &parent, u32 size);
    i32 GetUsed2() const;

    void *AllocTcs_5e3540(u32 size);

    void Reset();
};

inline VuVecTcs_5e3540::VuVecTcs_5e3540(const VuVecTcs_5e3540 *v) {
    x = v->x;
    y = v->y;
    z = v->z;
    w = v->w;
}

inline VuVecTcs_5e3540::VuVecTcs_5e3540(const NUVEC4Tcs_5e3540 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    w = v.w;
}

inline VuVecTcs_5e3540 operator*(f32 scale, const VuVecTcs_5e3540 &v) {
    VuVecTcs_5e3540 result;
    result.x = v.x * scale;
    result.y = v.y * scale;
    result.z = v.z * scale;
    return result;
}

inline void *VirtualStackAllocatorTcs_5e3540::AllocTcs_5e3540(u32 size) {
    u8 *memory = cursor;
    cursor += size;
    return memory;
}

inline void *operator new(u32 size, VirtualStackAllocatorTcs_5e3540 &allocator) {
    return allocator.AllocTcs_5e3540(size);
}

extern "C" f32 NuTimeBarMicrosecondsToFrames(u32 microseconds) {
    return (f32)microseconds * 60.0 / 1000000.0;
}

i32 FUN_005e35d0(i32 bar, i32 slot) {
    NUTIMEBARLb1 *b;
    if (g_nuTimeBarEnabled == 0) {
        return 0;
    }
    b = (NUTIMEBARLb1 *)g_timeBarTable[bar + 1];
    return b->buffers[b->current[slot] + 2][slot];
}

void Unk_005e3610(i32 value) {
    g_unk029f3fd4 = value;
}

void VisibilityTreeInitialise(void);

extern "C" VARIPTR fstack;

extern "C" u8 fstackmem[0x3000];

extern "C" VARIPTR fstack_top;

extern "C" VARIPTR fstack_limit;

struct VISIBILITY_TREE_NODE {
    u16 bounds_index;
    u16 subtree_instance_count;
    u16 child_count;
    u16 child_first;
    u16 instance_count;
    u16 instance_first;
};

struct VISIBILITY_TREE_BOUNDS {
    NUVEC center;
    f32 pad0c;
    NUVEC extent;
    f32 pad1c;
};

struct VISIBILITY_INSTANCE_TREE {
    u8 pad0[8];
    u16 *instance_ids;
    VISIBILITY_TREE_BOUNDS *instance_bounds;
    u8 pad10[4];
    VISIBILITY_TREE_NODE *nodes;
    VISIBILITY_TREE_BOUNDS *node_bounds;
    u16 root_count;
    u8 pad1e[2];
    u16 *root_indices;
    f32 *root_far_distance;
};

struct VisiClip {
    u8 pad0[0x20];
    u8 *clip_results;
};

extern VisiClip *myvisi;

struct Unk7183e0Result {
    u8 pad0[0x14];
    VISIBILITY_INSTANCE_TREE *instance_tree;
    u8 pad18[0x10];

    union {
        u32 flags;

        struct {
            u32 low : 4;
            u32 instance_tree_bit : 1;
        } bits;
    };
};

extern i32 do_InstTree;
extern i32 TreeInitialised;
void VisibilityTreeInitialise(void);

extern i32 g_unk009a7214;

i32 Unk_005e3670(i32 enabled) {
    i32 previous = g_unk009a7214;
    g_unk009a7214 = enabled;
    return previous;
}

// from saga nu2api/nu3d/nu3d_includes.cpp
void NuPortalInit(void) {
    fstack.void_ptr = fstackmem;
    fstack_top.addr = (((size_t)fstackmem) + 15) & ~(size_t)15;
    fstack_limit.void_ptr = fstackmem + 0x3000;
}

#include "nu3d/nugscn_unk.h"

// The portal fields of NUGSCN (0x6c), the nugscn_s::portal_info of saga-pc.
struct NUPORTALINFO {
    i32 max_portals;
    NUPORTAL *portals;
    i32 num_rooms;
    struct NUGSCNROOM_s *rooms;
};

// from saga-pc nu2api/nu3d_includes.cpp
void NuPortalSetActive(NUGSCN *scene, i32 portal_id, i32 active) {
    NUPORTALINFO *info = (NUPORTALINFO *)&scene->max_portals;
    u32 index;
    for (index = 0; index < (u32)info->max_portals; ++index) {
        if (info->portals[index].id == portal_id) {
            if (active != 0) {
                info->portals[index].flags |= NUPORTAL_FLAG_ACTIVE;
            } else {
                info->portals[index].flags &= 0;
            }
        }
    }
}

// from saga-pc nu2api/nu3d_includes.cpp
void NuPortalSetActiveDirect(NUPORTAL *portal, i32 active) {
    if (portal != NULL) {
        if (active != 0) {
            portal->flags |= NUPORTAL_FLAG_ACTIVE;
        } else {
            portal->flags = 0;
        }
    }
}

// from saga-pc nu2api/nu3d_includes.cpp
void NuPortalResetActive(NUGSCN *scene) {
    NUPORTALINFO *info = (NUPORTALINFO *)&scene->max_portals;
    u32 index;
    for (index = 0; index < (u32)info->max_portals; ++index) {
        info->portals[index].flags |= 2;
        if (info->portals[index].flags != 0) {
            info->portals[index].flags |= NUPORTAL_FLAG_ACTIVE;
        } else {
            info->portals[index].flags = 0;
        }
    }
}

#include "numath/nuvec4.h"

#include "nu3d/nugscn_unk.h"

// TCS layout, from saga-pc nu2api/nu3d/nuportal.h
typedef struct NUPORTALSPHERE { // size 0x10
    NUVEC center;               // 0x0
    f32 radius;                 // 0xc
} NUPORTALSPHERE;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NUPORTAL_FRUSTUM { // size 0xa0
    f32 transposed_planes[32];    // 0x00
    NUPLANE *planes;              // 0x80
    NUVEC minimum;                // 0x84
    NUVEC maximum;                // 0x90
    i16 plane_count;              // 0x9c
    i16 room_id;                  // 0x9e
} NUPORTAL_FRUSTUM;

NUPLANE NuPortalCameraPlane;

extern "C" i32 *NuPortalFrustumCount;
static NUPORTAL_FRUSTUM **NuPortalFrusta;

static void Hook_006fceb0(...) {
}

void Unk_HookUser_006fceb0_nuportal(void *p) {
    Hook_006fceb0(p);
}

static NUPORTAL_FRUSTUM *allocateFrustrum(i32 plane_count) {
    NUPORTAL_FRUSTUM *frustum = (NUPORTAL_FRUSTUM *)fstack_top.void_ptr;
    u32 limit = fstack_limit.addr;
    u32 top = ((fstack_top.addr + 15) & ~15U) + sizeof(*frustum);
    if (top >= limit) {
        Hook_006fceb0();
    }
    frustum->planes = (NUPLANE *)top;
    top += plane_count * sizeof(NUPLANE);
    fstack_top.addr = top;
    if (top >= limit) {
        Hook_006fceb0();
    }
    i32 *count = NuPortalFrustumCount;
    frustum->plane_count = plane_count;
    NuPortalFrusta[*count] = frustum;
    ++*count;
    if (*count >= 16) {
        Hook_006fceb0();
    }
    return frustum;
}

// from lsw2 nu2api/nu3d/nuportal_gen.c
static void NuError(const char *fmt, ...) {
}

typedef struct nuvec_sLsw2 {
    float x;
    float y;
    float z;
} NUVECLsw2;

typedef struct nuvec4_sLsw2 {
    float x;
    float y;
    float z;
    float w;
} NUVEC4Lsw2;

typedef struct numtx_sLsw2 {
    float _00, _01, _02, _03;
    float _10, _11, _12, _13;
    float _20, _21, _22, _23;
    float _30, _31, _32, _33;
} NUMTXLsw2;

typedef struct nufrustrum_s {
    NUMTXLsw2 clip_planes[2]; /* the planes transposed, four per matrix */
    NUVEC4Lsw2 *planes;
    NUVECLsw2 min;
    NUVECLsw2 max;
    i16 nplanes;
    i16 roomid;
} NUFRUSTRUM;

extern "C" NUMTXLsw2 clip_planes;
extern "C" VARIPTR fstack_top;
extern "C" VARIPTR fstack_limit;
extern "C" int *nfrustra;
extern "C" NUFRUSTRUM **frustra;

extern "C" NUFRUSTRUM *NuFrustrumAllocate(int nplanes) {
    NUFRUSTRUM *f = (NUFRUSTRUM *)fstack_top.void_ptr;

    fstack_top.addr = ((fstack_top.addr + 15) & ~15) + sizeof(NUFRUSTRUM);
    if (fstack_top.addr > fstack_limit.addr) {
        NuError("Portal frustrum stack overflow.");
    }
    f->planes = (NUVEC4Lsw2 *)fstack_top.void_ptr;
    fstack_top.addr += nplanes * sizeof(NUVEC4Lsw2);
    if (fstack_top.addr > fstack_limit.addr) {
        NuError("Portal frustrum stack overflow.");
    }
    f->nplanes = nplanes;
    if (*nfrustra >= 16) {
        NuError("Portal max frustra exceeded.");
    }
    frustra[(*nfrustra)++] = f;
    return f;
}

NUPORTAL_FRUSTUM *copyFrustrum(NUPORTAL_FRUSTUM *source) {
    NUPORTAL_FRUSTUM *copy = allocateFrustrum(source->plane_count);
    i32 i;
    *copy = *source;
    for (i = 0; i < source->plane_count; ++i) {
        copy->planes[i] = source->planes[i];
    }
    return copy;
}

struct NUGSCNROOM_s {
    i16 *instance_indices; // 0x00
    NUPLANE *planes;       // 0x04
    i16 *portal_indices;   // 0x08
    i16 instance_count;    // 0x0c
    u8 plane_count;        // 0x0e
    u8 portal_count;       // 0x0f
    u8 flags;              // 0x10
    char pad11[3];
    u8 priority; // 0x14
    char pad15[3];
};

typedef NUGSCNROOM_s NUGSCNROOM;

static i16 PortalPointInRoom(NUGSCNROOM *room, NUVEC *position) {
    f32 distance = 0.0f;
    i16 plane_index;

    for (plane_index = 0; plane_index < room->plane_count; plane_index++) {
        NUPLANE *plane = &room->planes[plane_index];
        distance = plane->a * position->x + plane->b * position->y + plane->c * position->z + plane->d;
        if (distance > 0.0f) {
            break;
        }
    }
    if (distance <= 0.0f) {
        return 1;
    }
    return 0;
}

i16 NuPortalWhichRoom(NUGSCN *scene, NUVEC *position);

// from lij1 nu2api/nuportal_unk.cpp
struct nuvec_s;

typedef struct NUPORTALLij1 {
    // size 0x20
    NUPLANE plane;
    u8 pad10[0x6];
    u16 front_room; // 0x16
    u16 back_room;  // 0x18
    u8 pad1a[0x2];
    u32 flags; // 0x1c
} NUPORTALLij1;

typedef struct NUGSCN_sLij1 {
    u8 pad_pad00[0xc];
    u8 pad00[0x6c];
    i32 max_portals;                // 0x6c
    struct NUPORTALLij1 *portals;   // 0x70
    i32 num_rooms;                  // 0x74
    struct NUGSCNROOM_sLij1 *rooms; // 0x78
    u8 pad7c[0x190];
} NUGSCNLij1;

struct NUPORTALINFOLij1 {
    i32 max_portals;                // 0x0
    NUPORTALLij1 *portals;          // 0x4
    i32 num_rooms;                  // 0x8
    struct NUGSCNROOM_sLij1 *rooms; // 0xc
};

static void Hook_006d46c0(...) {
}

struct NUGSCNROOM_sLij1 {
    u8 pad00[0x4];
    NUPLANE *planes;     // 0x4
    i16 *portal_indices; // 0x8
    u8 pad0c[0x2];
    u8 plane_count;  // 0xe
    u8 portal_count; // 0xf
    u8 flags;        // 0x10
    u8 pad11[0x3];
    u8 priority; // 0x14
    u8 pad15[0x3];
};

typedef NUGSCNROOM_sLij1 NUGSCNROOMLij1;

static i16 PortalPointInRoom(NUGSCNROOMLij1 *room, NUVEC *position) {
    f32 distance = 0.0f;
    i16 plane_index;

    for (plane_index = 0; plane_index < room->plane_count; plane_index++) {
        NUPLANE *plane = &room->planes[plane_index];
        distance = plane->a * position->x + plane->b * position->y + plane->c * position->z + plane->d;
        if (distance > 0.0f) {
            break;
        }
    }
    if (distance <= 0.0f) {
        return 1;
    }
    return 0;
}

i16 NuPortalWhichRoom(struct NUGSCN_s *scene_, struct nuvec_s *position_) {
    NUGSCNLij1 *scene = (NUGSCNLij1 *)scene_;
    NUVEC *position = (NUVEC *)position_;
    i16 candidates[2];
    i16 candidate_count = 0;
    i16 room_index;
    NUGSCNROOMLij1 *first;
    NUGSCNROOMLij1 *second;

    if (scene == NULL || position == NULL) {
        return -1;
    }

    NUPORTALINFOLij1 *info = (NUPORTALINFOLij1 *)&scene->max_portals;
    candidates[0] = 0;
    candidates[1] = 0;
    for (room_index = 0; room_index < info->num_rooms; room_index++) {
        if (!PortalPointInRoom(&info->rooms[room_index], position)) {
            continue;
        }
        first = &info->rooms[candidates[0]];
        second = &info->rooms[candidates[1]];
        if (candidate_count == 2) {
            if (first->priority == second->priority) {
                Hook_006d46c0();
            }
            if (first->priority < second->priority) {
                if ((first->flags & 1) == 0) {
                    Hook_006d46c0();
                }
                candidates[0] = room_index;
            } else {
                if ((second->flags & 1) == 0) {
                    Hook_006d46c0();
                }
                candidates[1] = room_index;
            }
        }
        candidates[candidate_count] = room_index;
        candidate_count++;
        if (candidate_count == 2 && (first->flags & 1) == 0 && (second->flags & 1) == 0) {
            break;
        }
    }

    if (candidate_count == 1) {
        return candidates[0];
    }
    if (candidate_count == 0) {
        return -1;
    }

    {
        i16 first_portal;

        for (first_portal = 0; first_portal < info->rooms[candidates[0]].portal_count; first_portal++) {
            i16 portal_index = info->rooms[candidates[0]].portal_indices[first_portal];
            i16 second_portal;

            for (second_portal = 0; second_portal < info->rooms[candidates[1]].portal_count; second_portal++) {
                if (portal_index == info->rooms[candidates[1]].portal_indices[second_portal]) {
                    NUPLANE *plane = &info->portals[portal_index].plane;
                    NUPORTALLij1 *portal = &info->portals[portal_index];
                    f32 side = plane->a * position->x + plane->b * position->y + plane->c * position->z + plane->d;
                    if (side < 0.0f) {
                        return portal->front_room;
                    }
                    return portal->back_room;
                }
            }
        }
    }
    return -1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
i32 clipTestSphere(NUPORTALSPHERE *sphere, NUPORTAL_FRUSTUM *frustum) {
    i32 fully_inside = 0;
    i32 i;
    f32 camera_distance;
    for (i = 0; i < frustum->plane_count; ++i) {
        NUPLANE *plane = &frustum->planes[i];
        f32 distance = plane->a * sphere->center.x + plane->b * sphere->center.y + plane->c * sphere->center.z + plane->d;
        if (distance < -sphere->radius) {
            return 0;
        }
        if (distance > sphere->radius) {
            ++fully_inside;
        }
    }
    camera_distance = NuPortalCameraPlane.a * sphere->center.x + NuPortalCameraPlane.b * sphere->center.y +
                      NuPortalCameraPlane.c * sphere->center.z + NuPortalCameraPlane.d;
    if (camera_distance < -sphere->radius) {
        return 0;
    }
    if (camera_distance > sphere->radius) {
        ++fully_inside;
    }
    return fully_inside == frustum->plane_count + 1 ? 1 : 2;
}

extern numtx_s NuPortalProjectionInverse;
extern numtx_s NuPortalProjectionScratch;
extern numtx_s vpc_vport_mtx;
extern NUVEC NuPortalBoundsOne;
extern NUVEC NuPortalBoundsMinusOne;

struct Unk718ba0Plane {
    f32 a, b, c, d;
};

struct Unk718ba0Obj {
    char pad0[0x80];
    Unk718ba0Plane *planes;
    char pad84[0x9c - 0x84];
    i16 count;
};

static f32 Fabs718ba0(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
}

static f32 NuPlaneDist718ba0(const Unk718ba0Plane *p, const f32 *v) {
    const NUVEC *n = (const NUVEC *)p;
    return n->x * v[0] + n->y * v[1] + n->z * v[2] + p->d;
}

static f32 NuPlaneRadius718ba0(const Unk718ba0Plane *p, const f32 *v) {
    const NUVEC *u = (const NUVEC *)v;
    return Fabs718ba0(p->a) * u->x + Fabs718ba0(p->b) * u->y + Fabs718ba0(p->c) * u->z;
}

extern NUMTX NuPortalLocalView;
static NUCAMERA *NuPortalCamera = 0;
void NuVec4MtxTransformH(NUVEC4 *out, const NUVEC4 *v, const NUMTX *m);

static void Nu3dIncludesVecMax(NUVEC *result, NUVEC *a, NUVEC *b) {
    NuVecMax(result, a, b);
}

// from lij1 nu2api/nu3d/unk_0070acb0.cpp
#include <stdarg.h>
struct nuvec_s;

// from lsw2 nu2api/nu3d/nuportal_gen.c
typedef struct nuvec_sLsw2_5e3dc0 {
    float x;
    float y;
    float z;
} NUVECLsw2_5e3dc0;

typedef struct nuvec4_sLsw2_5e3dc0 {
    float x;
    float y;
    float z;
    float w;
} NUVEC4Lsw2_5e3dc0;

typedef struct numtx_sLsw2_5e3dc0 {
    float _00, _01, _02, _03;
    float _10, _11, _12, _13;
    float _20, _21, _22, _23;
    float _30, _31, _32, _33;
} NUMTXLsw2_5e3dc0;

typedef struct nufrustrum_sLsw2_5e3dc0 {
    NUMTXLsw2_5e3dc0 clip_planes[2]; /* the planes transposed, four per matrix */
    NUVEC4Lsw2_5e3dc0 *planes;
    NUVECLsw2_5e3dc0 min;
    NUVECLsw2_5e3dc0 max;
    i16 nplanes;
    i16 roomid;
} NUFRUSTRUMLsw2_5e3dc0;

extern "C" void transposeClipPlanes(NUFRUSTRUMLsw2_5e3dc0 *f) {
    f->clip_planes[0]._03 = (*(NUVEC4Lsw2_5e3dc0 *)&(*(struct nuplane_s *)&NuPortalCameraPlane)).x;
    f->clip_planes[0]._13 = (*(NUVEC4Lsw2_5e3dc0 *)&(*(struct nuplane_s *)&NuPortalCameraPlane)).y;
    f->clip_planes[0]._23 = (*(NUVEC4Lsw2_5e3dc0 *)&(*(struct nuplane_s *)&NuPortalCameraPlane)).z;
    f->clip_planes[0]._33 = (*(NUVEC4Lsw2_5e3dc0 *)&(*(struct nuplane_s *)&NuPortalCameraPlane)).w;
    f->clip_planes[1]._00 = (*(NUVEC4Lsw2_5e3dc0 *)&(*(struct nuplane_s *)&NuPortalCameraPlane)).x;
    f->clip_planes[1]._10 = (*(NUVEC4Lsw2_5e3dc0 *)&(*(struct nuplane_s *)&NuPortalCameraPlane)).y;
    f->clip_planes[1]._20 = (*(NUVEC4Lsw2_5e3dc0 *)&(*(struct nuplane_s *)&NuPortalCameraPlane)).z;
    f->clip_planes[1]._30 = (*(NUVEC4Lsw2_5e3dc0 *)&(*(struct nuplane_s *)&NuPortalCameraPlane)).w;
    f->clip_planes[1]._01 = (*(NUVEC4Lsw2_5e3dc0 *)&(*(struct nuplane_s *)&NuPortalCameraPlane)).x;
    f->clip_planes[1]._11 = (*(NUVEC4Lsw2_5e3dc0 *)&(*(struct nuplane_s *)&NuPortalCameraPlane)).y;
    f->clip_planes[1]._21 = (*(NUVEC4Lsw2_5e3dc0 *)&(*(struct nuplane_s *)&NuPortalCameraPlane)).z;
    f->clip_planes[1]._31 = (*(NUVEC4Lsw2_5e3dc0 *)&(*(struct nuplane_s *)&NuPortalCameraPlane)).w;
    f->clip_planes[1]._02 = (*(NUVEC4Lsw2_5e3dc0 *)&(*(struct nuplane_s *)&NuPortalCameraPlane)).x;
    f->clip_planes[1]._12 = (*(NUVEC4Lsw2_5e3dc0 *)&(*(struct nuplane_s *)&NuPortalCameraPlane)).y;
    f->clip_planes[1]._22 = (*(NUVEC4Lsw2_5e3dc0 *)&(*(struct nuplane_s *)&NuPortalCameraPlane)).z;
    f->clip_planes[1]._32 = (*(NUVEC4Lsw2_5e3dc0 *)&(*(struct nuplane_s *)&NuPortalCameraPlane)).w;
    f->clip_planes[1]._03 = (*(NUVEC4Lsw2_5e3dc0 *)&(*(struct nuplane_s *)&NuPortalCameraPlane)).x;
    f->clip_planes[1]._13 = (*(NUVEC4Lsw2_5e3dc0 *)&(*(struct nuplane_s *)&NuPortalCameraPlane)).y;
    f->clip_planes[1]._23 = (*(NUVEC4Lsw2_5e3dc0 *)&(*(struct nuplane_s *)&NuPortalCameraPlane)).z;
    f->clip_planes[1]._33 = (*(NUVEC4Lsw2_5e3dc0 *)&(*(struct nuplane_s *)&NuPortalCameraPlane)).w;
    f->clip_planes[0]._00 = f->planes[0].x;
    f->clip_planes[0]._10 = f->planes[0].y;
    f->clip_planes[0]._20 = f->planes[0].z;
    f->clip_planes[0]._30 = f->planes[0].w;
    f->clip_planes[0]._01 = f->planes[1].x;
    f->clip_planes[0]._11 = f->planes[1].y;
    f->clip_planes[0]._21 = f->planes[1].z;
    f->clip_planes[0]._31 = f->planes[1].w;
    f->clip_planes[0]._02 = f->planes[2].x;
    f->clip_planes[0]._12 = f->planes[2].y;
    f->clip_planes[0]._22 = f->planes[2].z;
    f->clip_planes[0]._32 = f->planes[2].w;
    if (f->nplanes < 4) {
        return;
    }
    f->clip_planes[0]._03 = f->planes[3].x;
    f->clip_planes[0]._13 = f->planes[3].y;
    f->clip_planes[0]._23 = f->planes[3].z;
    f->clip_planes[0]._33 = f->planes[3].w;
    if (f->nplanes < 5) {
        return;
    }
    f->clip_planes[1]._00 = f->planes[4].x;
    f->clip_planes[1]._10 = f->planes[4].y;
    f->clip_planes[1]._20 = f->planes[4].z;
    f->clip_planes[1]._30 = f->planes[4].w;
    if (f->nplanes < 6) {
        return;
    }
    f->clip_planes[1]._01 = f->planes[5].x;
    f->clip_planes[1]._11 = f->planes[5].y;
    f->clip_planes[1]._21 = f->planes[5].z;
    f->clip_planes[1]._31 = f->planes[5].w;
    if (f->nplanes < 7) {
        return;
    }
    f->clip_planes[1]._02 = f->planes[6].x;
    f->clip_planes[1]._12 = f->planes[6].y;
    f->clip_planes[1]._22 = f->planes[6].z;
    f->clip_planes[1]._32 = f->planes[6].w;
    if (f->nplanes < 8) {
        return;
    }
    f->clip_planes[1]._03 = f->planes[7].x;
    f->clip_planes[1]._13 = f->planes[7].y;
    f->clip_planes[1]._23 = f->planes[7].z;
    f->clip_planes[1]._33 = f->planes[7].w;
}

// from lsw2 nu2api/nu3d/nuportal_gen.c
typedef struct nudisplaylistitem_s NUDISPLAYLISTITEM;
typedef struct nuclipobject_sLsw2_5e3f70 NUCLIPOBJECT;
typedef struct nudisplaylist_sLsw2_5e3f70 NUDISPLAYLIST;
typedef struct nugobj_s NUGOBJ;
typedef struct nugspline_sLsw2_5e3f70 NUGSPLINELsw2_5e3f70;
typedef struct nuinstance_sLsw2_5e3f70 NUINSTANCE;
typedef struct nuinstanim_sLsw2_5e3f70 NUINSTANIM;
typedef struct numtlgeomref_s NUMTLGEOMREF;
typedef struct nuprelight_s NUPRELIGHT;
typedef struct nurndritem_s NURNDRITEM;
typedef struct nusortpri_s NUSORTPRI;
typedef struct nuspecial_sLsw2_5e3f70 NUSPECIAL;
typedef struct nuspecialobject_s NUSPECIALOBJECT;

typedef struct nuvec_sLsw2_5e3f70 {
    float x;
    float y;
    float z;
} NUVECLsw2_5e3f70;

typedef struct nuvec4_sLsw2_5e3f70 {
    float x;
    float y;
    float z;
    float w;
} NUVEC4Lsw2_5e3f70;

typedef struct numtx_sLsw2_5e3f70 {
    float _00, _01, _02, _03;
    float _10, _11, _12, _13;
    float _20, _21, _22, _23;
    float _30, _31, _32, _33;
} NUMTXLsw2_5e3f70;

typedef struct numtl_s NUMTL;
typedef struct nugscn_sLsw2_5e3f70 NUGSCNLsw2_5e3f70;
typedef struct nudisplayscene_s NUDISPLAYSCENE;
typedef struct nuglobalrndrstate_s NUGLOBALRNDRSTATE;

typedef struct nucolour3_s {
    float r;
    float g;
    float b;
} NUCOLOUR3;

typedef struct nurndrstate_s {
    int gs_bot;
    int gs_top;
    NUMTL *mtl;
    u16 unused;
    unsigned char *mpg;
    int tid;
    int gs_ptr;
    u16 texture_slots;
    i16 konst_id;
    int global_id;
    i16 lights_id;
    i16 lights_type;
    i16 lights_specular_id;
    i16 lights_fx_id;
    i16 camera_id;
    i16 fog_id;
    i16 vertexgroups_id;
    i16 reflection_id;
} NURNDRSTATE;

struct nuglobalrndrstate_s {
    NURNDRSTATE state;
    void *light_state;
    NUCOLOUR3 ambient_intensity;
    NUVECLsw2_5e3f70 light_direction[3];
    NUCOLOUR3 light_intensity[3];
    float global_specular;
    NUMTXLsw2_5e3f70 specular_mtx;
    NUVECLsw2_5e3f70 specular_intensity;
    void *lights_state_diffuse;
    void *lights_state_specular;
    void *lights_state_fx;
    unsigned int const_alpha_enabled;
    float const_alpha;
    NUMTL *const_alpha_mtl;
    unsigned int const_tint_enabled;
    NUCOLOUR3 const_tint;
    void *camera_state;
    NUMTXLsw2_5e3f70 view;
    float proj_00;
    float proj_11;
    float proj_22;
    float proj_23;
    float proj_32;
    void *fog_state;
    int fog_enabled;
    float fog_near;
    float fog_far;
    unsigned int fog_rgba;
    float fog_density;
    void *konst_state;
    float vpx;
    float vpy;
    float vpw;
    float vph;
    int reflection;
    void *reflection_state;
    int pad[2];
};

typedef struct nubounds_s {
    int nspheres;
    int nbounds;
    NUVEC4Lsw2_5e3f70 *spheres;
    NUVEC4Lsw2_5e3f70 *boxes;
} NUBOUNDS;

struct nudisplayscene_s {
    char *name;
    int nitems;
    NUDISPLAYLISTITEM *items;
    int CRC;
    int nclip_objects;
    NUCLIPOBJECT *clip_objects;
    u16 *nclip_items;
    u16 *cliptags;
    int *tagoffset;
    unsigned int *mtl_clip;
    float *clip_range;
    float *farclip;
    unsigned char *clip_used[2];
    NUBOUNDS bounds; /* boxes: a min/max (or centre/extents) pair per special */
    char *visibility_flags;
    unsigned int nmtls;
    NUMTL **mtls;
    NUDISPLAYLIST **dlist_mtls;
    unsigned char *mtl_used[2];
    int nsort_pris;
    NUSORTPRI *sort_pris;
    unsigned int nstaticinstances;
    int nspecials;
    NUSPECIALOBJECT *specials;
    unsigned int used_this_frame : 1;
    unsigned int dynamic_used_this_frame : 1;
    unsigned int scene_used_this_frame : 1;
    unsigned int sorted_this_frame : 1;
    unsigned int scene_supports_instancing : 1;
    unsigned int mtl_layer_mask : 8;
    unsigned int is_a_clone : 1;
    unsigned int bounds_version : 1;
    unsigned int buffer : 1;
    unsigned int scene_specials : 1;
    unsigned int pad : 15;
    NUGSCNLsw2_5e3f70 *gscene;
    void *ps;
    NUGLOBALRNDRSTATE *local_state;
    unsigned int NumInstances;
    unsigned char *SpecialFlags;
    struct numtlanimset_s *mtl_anims;
};

typedef struct nuroom_s {
    i16 *instances;
    NUVEC4Lsw2_5e3f70 *plane_eqns;
    i16 *portals;
    i16 ninstances;
    unsigned char nplanes;
    unsigned char nportals;
    unsigned int contains_room : 1;
    unsigned int is_nested : 1;
    unsigned int is_visible : 1;
    unsigned int padbits : 29;
    unsigned char depth;
    unsigned char pad[3];
} NUROOM;

typedef struct nuportal_s {
    NUVEC4Lsw2_5e3f70 plane_eqn;
    NUVECLsw2_5e3f70 *points;
    i16 npoints;
    i16 left_room;
    i16 right_room;
    char id;
    char pad;
    unsigned int flags;
} NUPORTALLsw2_5e3f70;

typedef struct nufrustrum_sLsw2_5e3f70 {
    NUMTXLsw2_5e3f70 clip_planes[2]; /* the planes transposed, four per matrix */
    NUVEC4Lsw2_5e3f70 *planes;
    NUVECLsw2_5e3f70 min;
    NUVECLsw2_5e3f70 max;
    i16 nplanes;
    i16 roomid;
} NUFRUSTRUMLsw2_5e3f70;

typedef struct nuportalinfo_s {
    int nportals;
    NUPORTALLsw2_5e3f70 *portals;
    int nrooms;
    NUROOM *rooms;
    int ninstances;
    i16 *instances;
    int nplanes;
    NUVEC4Lsw2_5e3f70 *planes;
    int npoints;
    NUVECLsw2_5e3f70 *points;
    int nportal_index;
    i16 *portal_index;
    NUFRUSTRUMLsw2_5e3f70 *frustra[16];
    int nfrustra;
    int camera_roomid;
    int max_depth;
    int version;
} NUPORTALINFOLsw2_5e3f70;

typedef struct nuprelightinfo_s {
    int ngobjs;
    int nfgeoms;
    int ngeoms;
    int nvtx;
    i16 *geommtl;
    i16 *gobjgeom;
    i16 *fgeommtl;
    i16 *fgobjgeom;
    unsigned int *gobjvtxindex;
    void *vtx; /* NUVTX_PRELIGHT, 0x20 bytes each */
    int nface;
    i16 *findex;
    void *face;
    struct nucolourref_s *indices;
    int nlights[4];
    NUPRELIGHT *lights[4];
    int nmtls;
    void *mtls; /* NUPRELIGHTMTL, 0x70 bytes each */
    unsigned int nlight_sets;
    float gamma;
    float brightness;
    float ambient;
    int pad;
} NUPRELIGHTINFO;

typedef struct nuvisibility_s {
    int nobjects;
    void *octree;
    void *boxtree;
    void *occlusion;
    void *shadows;
    void *InstTree;
    NUPORTALINFOLsw2_5e3f70 *portalsys;
    unsigned char *PortalVisiFlags; /* one bit per instance */
    unsigned char *visibuff;
    unsigned char *visiflags;
    unsigned int clipping_done : 1;
    unsigned int shadows_done : 1;
    unsigned int octree_done : 1;
    unsigned int boxtree_done : 1;
    unsigned int InstTree_done : 1;
    unsigned int portals_done : 1;
    unsigned int pad : 26;
} NUVISIBILITY;

typedef struct nucolourref_s {
    unsigned int *addr;
    int count;
    unsigned int cols;
} NUCOLOURREF;

struct nugscn_sLsw2_5e3f70 {
    int *tids;
    int numtid;
    NUMTL **mtls;
    int nummtl;
    int numgobj;
    NUGOBJ **gobjs;
    int numinstance;
    NUINSTANCE *instances;
    int numspecial;
    NUSPECIAL *specials;
    int numsplines;
    NUGSPLINELsw2_5e3f70 *splines;
    char *nametable;
    char unknown_034[0x40 - 0x34];
    int multirender_current; /* cleared each frame */
    NUINSTANIM *instanimblock;
    NUMTXLsw2_5e3f70 *prev_eval_mtx; /* one per instance animation */
    struct nuanimdata_s **instanimdata;
    i16 ninstanims;
    i16 ninstanimdata;
    int numinstanceixs;
    i16 *instanceixs;
    int unknown_5c;
    void **unknown_60;
    int unknown_64;
    void **unknown_68;
    i16 crossfade;
    i16 crossfaderate;
    int crossfadegobj;
    int crossfadefirst;
    NUCOLOURREF *crossfadecref;
    int do_crossfade;
    int use_crossfade_alpha;
    int crossfade_alpha;
    int crossfade_darken;
    int numtexanims;
    struct nutexanim_s *texanims;
    i16 *texanim_tids;
    int unknown_98;
    NUPORTALINFOLsw2_5e3f70 portalinfo;
    NUPRELIGHTINFO prelight_info;
    void *appvisi;
    NUBOUNDS bounds;
    char unknown_1a4[0x1b4 - 0x1a4];
    NUDISPLAYSCENE *display_list;
    int nbinary;
    char **binary_names;
    void **binary_blocks;

    int ntextures;
    void **textures; /* Direct3D textures, laid over the file's texture descriptions */
    int nvbs;
    void **vbs; /* vertex buffers, by the id in a NUGEOM */
    int nibs;
    void **ibs; /* index buffers */
    int owns_gobjs;
    NUVISIBILITY visibility; /* placed by PortalVisiFlags at 0x1fc */
    void *KdTerrainBlock;
    void *TerrainKd;
    void *DynoBlock;
    struct DynoSetData *DynoBlock2; /* gameapi/DynoSDK/Engine/DynoSetData.h */
};

extern "C" unsigned char PortalVisiFlags[625];

typedef struct numtlattrib_s {
    unsigned int alpha : 4;
    unsigned int filter : 2;
    unsigned int fx : 2;
    unsigned int utc : 2;
    unsigned int vtc : 2;
    unsigned int cull : 2;
    unsigned int zmode : 2;
    unsigned int lighting : 2;
    unsigned int colour : 1;
    unsigned int fill : 1;
    unsigned int atst : 3;
    unsigned int aref : 8;
    unsigned int afail : 2;
    unsigned int uvmode : 1;
    unsigned int ot : 1;
    unsigned int shade : 1;
    unsigned int date : 1;
    unsigned int datm : 1;
    unsigned int trackskin : 1;
    unsigned int only2d : 1;
    unsigned int fastblend : 1;
    unsigned int sortpri : 1;
    unsigned int stencil_shadows : 2;
    unsigned int sticky : 1;
    unsigned int mtl_layers : 8;
    unsigned int unknown_54 : 1;
    unsigned int pad : 9;
} NUMTLATTRIB;

struct numtl_s {
    i16 used : 1;
    i16 fromblock : 1;
    i16 intalloc : 1;
    i16 zupd : 1;
    i16 renderplane : 8;
    i16 pad : 4;
    i16 unknown_02;
    NURNDRITEM *rs;
    NUMTLGEOMREF *unknown_08;
    NUMTLGEOMREF *unknown_0c;
    NUMTLGEOMREF *unknown_10; /* a list of them */
    int unknown_14[(0x24 - 0x14) / 4];
    unsigned char unknown_24; /* copied to render items (NuMtlAddRndrItemEx) */
    unsigned char unknown_25;
    i16 unknown_26;
    struct numtl_s *snext;
    struct numtl_s *slast;
    struct numtl_s *next; /* the next pass of a multi-pass material */
    int unknown_34[2];
    NUDISPLAYLIST *dlist_mtl; /* the material's list in a dynamic scene */
    NUMTLATTRIB attrib;
    NUCOLOUR3 ambient;
    NUCOLOUR3 diffuse;
    float power;

    union {
        int unknown_64;
        float unknown_64f;
    };

    float unknown_68; /* scaled for "misc/things.nup" (NuGScnLoadFix) */
    float unknown_6c;
    void **anim_textures;
    float alpha;
    i16 tid;
    i16 sort_pri;
    i16 K;
    unsigned char L;
    unsigned char uanmmode;
    unsigned char vanmmode;
    unsigned char unknown_81[3];
    float du;
    float dv;
    float su;
    float sv;
    int unknown_94[(0x9c - 0x94) / 4];
    char context;
    unsigned char fxid;       /* the shader effect: 0x81 and 0x85 are specular */
    unsigned char special_id; /* index into nurndr_forced_mtl_table */
    unsigned char unknown_9f;
    unsigned int fb_mask;
    int unknown_a4[(0xac - 0xa4) / 4];
    float uoffset;
    float voffset;
};

extern "C" NUVECLsw2_5e3f70 world_campos;
extern "C" i16 camera_roomid;
extern "C" int *nfrustra;

extern "C" int checkPortalVisibility(NUPORTALLsw2_5e3f70 *portal, NUFRUSTRUMLsw2_5e3f70 *frust, NUGSCNLsw2_5e3f70 *gsc, i16 roomid,
                                     i16 next_room) {
    int i;
    int j;
    int inside;
    int outside;
    float dot;
    float test_sgn;

    if (gsc->portalinfo.rooms[roomid].depth < gsc->portalinfo.rooms[next_room].depth) {
        test_sgn = portal->plane_eqn.x * world_campos.x + portal->plane_eqn.y * world_campos.y + portal->plane_eqn.z * world_campos.z +
                   portal->plane_eqn.w;
        if (portal->right_room == roomid && test_sgn < 0.0f) {
            return 0;
        }
        if (portal->left_room == roomid && test_sgn > 0.0f) {
            return 0;
        }
    }
    inside = 0;
    for (i = 0; i < frust->nplanes; i++) {
        outside = 0;
        for (j = 0; j < portal->npoints; j++) {
            dot = frust->planes[i].x * portal->points[j].x + frust->planes[i].y * portal->points[j].y +
                  frust->planes[i].z * portal->points[j].z + frust->planes[i].w;
            if (dot >= 0.0f) {
                inside++;
            } else {
                outside++;
            }
        }
        if (outside == portal->npoints) {
            return 0;
        }
    }
    return inside == frust->nplanes * portal->npoints ? 1 : 2;
}

i32 intersectPortalExtents(NUVEC *minimum, NUVEC *maximum, NUVEC *first_minimum, NUVEC *first_maximum, NUVEC *second_minimum,
                           NUVEC *second_maximum) {
    if (first_maximum->x <= second_minimum->x || first_maximum->y <= second_minimum->y || first_minimum->x >= second_maximum->x ||
        first_minimum->y >= second_maximum->y) {
        return 0;
    }
    if (first_minimum->x > second_minimum->x) {
        minimum->x = first_minimum->x;
    } else {
        minimum->x = second_minimum->x;
    }
    if (first_minimum->y > second_minimum->y) {
        minimum->y = first_minimum->y;
    } else {
        minimum->y = second_minimum->y;
    }
    if (first_maximum->x < second_maximum->x) {
        maximum->x = first_maximum->x;
    } else {
        maximum->x = second_maximum->x;
    }
    if (first_maximum->y < second_maximum->y) {
        maximum->y = first_maximum->y;
    } else {
        maximum->y = second_maximum->y;
    }
    return 1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
i32 NuPortalRoomVisible(NUGSCN *scene, i16 room_id) {
    if (scene == NULL || scene->max_portals == 0) {
        return 1;
    }
    for (i32 i = 0; i < scene->num_portal_frusta; ++i) {
        if (scene->portal_frusta[i]->room_id == room_id) {
            return 1;
        }
    }
    return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
i32 NuPortalClipTest(NUGSCN *scene, NUVEC *position, f32 radius, i16 room_id) {
    i32 i;
    if (scene->max_portals == 0) {
        return 1;
    }
    if (room_id == scene->camera_room) {
        return 1;
    }
    for (i = 0; i < scene->num_portal_frusta; ++i) {
        NUPORTAL_FRUSTUM *frustum = scene->portal_frusta[i];
        if (frustum != NULL && frustum->room_id == room_id) {
            NUPORTALSPHERE sphere;
            i32 result;
            sphere.center.x = position->x;
            sphere.center.y = position->y;
            sphere.center.z = position->z;
            sphere.radius = radius;
            result = clipTestSphere(&sphere, frustum);
            if (result != 0) {
                return result;
            }
        }
    }
    return 0;
}

#include "../gameapi/ai/aisys_unk.h"

// TCS layout, from saga-pc nu2api/nucore/nuanimdata.h
typedef struct state_anim_s { // size 0xc
    u16 count;                // 0x0
    u16 unknown_0002;         // 0x2
    f32 *times;               // 0x4
    u8 *values;               // 0x8
} STATE_ANIM;

// the scaled index (add ecx, [esi+0x224]). Pointer/int/local shapes tried.
i32 Action_SetSide(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

extern i32 NuPortalDebugEnabled;

void Unk_005e43d0(i32 value) {
    NuPortalDebugEnabled = value;
}

extern NUVEC *NuPortalOverrideCamera;

void Unk_005e43e0(i32 value) {
    (*(i32 *)&NuPortalOverrideCamera) = value;
}

extern u8 g_unk029f3e03;

void Unk_005e43f0(u8 value) {
    g_unk029f3e03 = value;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
i32 StateAnimEvaluate2(STATE_ANIM *state, u8 *index, u8 *value, f32 frame) {
    i32 cursor = *index;
    i32 old_value;
    i32 new_value;
    if (cursor >= state->count) {
        cursor = state->count - 1;
    }
    if (cursor < 0) {
        cursor = 0;
    }
    old_value = state->values[cursor];
    if (frame >= state->times[cursor]) {
        while (cursor < state->count - 1) {
            ++cursor;
            if (state->times[cursor] > frame) {
                --cursor;
                break;
            }
        }
    } else {
        while (cursor > 0) {
            --cursor;
            if (state->times[cursor] <= frame) {
                break;
            }
        }
    }
    new_value = state->values[cursor];
    *value = (u8)new_value;
    *index = (u8)cursor;
    return old_value != new_value;
}

struct Unk719950Table {
    u16 count;
    f32 *times;
    u8 *values;
};

static void Hook_006fced0(...) {
}

void Unk_HookUser_006fced0_nuportal(void *p) {
    Hook_006fced0(p);
}

i32 StateAnimEvaluate(struct TfAnim *animation, u8 *idx, u8 *out, f32 t) {
    Unk719950Table *tbl = (Unk719950Table *)animation;
    i32 changed = 0;
    if (*idx < tbl->count) {
        while (tbl->times[*idx] <= t) {
            *out = tbl->values[*idx];
            *idx += 1;
            changed = 1;
            if (*idx >= tbl->count) {
                break;
            }
        }
    }
    if (!changed) {
        if (*idx != 0) {
            while (tbl->times[*idx - 1] > t) {
                *idx -= 1;
                if (*idx != 0) {
                    *out = tbl->values[*idx - 1];
                } else {
                    *out = tbl->values[0];
                }
                changed = 1;
                if (*idx == 0) {
                    break;
                }
            }
        }
    }
    return changed;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
STATE_ANIM *StateAnimFixPtrs(STATE_ANIM *state, i32 delta) {
    state = state ? (STATE_ANIM *)((u32)state + delta) : NULL;
    if (state != NULL) {
        state->times = state->times ? (f32 *)((u32)state->times + delta) : NULL;
        state->values = state->values ? (u8 *)((u32)state->values + delta) : NULL;
    }
    return state;
}

#include "nu3d/nuhgobj_unk.h"

// TCS layout, from saga-pc nu2api/nufile/nufile.h
typedef i32 NUFILE;

void *NuMemFileAddr(int file);

i32 NuFileReadInt(int file);

i32 Unk_006f04e0(void);

struct RiaAnim {
    numtx_s matrix;
    char pad40[0x1e];
    u16 instance_index;
};

struct RiaInstance {
    numtx_s matrix;
    char pad40[0x48 - 0x40];
    RiaAnim *anim;
    char pad4c[0x50 - 0x4c];
};

struct RiaSpecial {
    numtx_s matrix;
    char pad40[0xc4 - 0x40];
    RiaAnim *anim;
    char pad_c8[0xd0 - 0xc8];
};

struct RiaDlist {
    char pad0[0x6c];
    i32 special_count;
    RiaSpecial *specials;
};

struct RiaScene {
    u8 pad00[0x48 - 0x0];
    u16 num_instance_animations; // 0x48
    u8 pad4a[0x4c - 0x4a];
    RiaAnim *animations; // 0x4c
    void *matrices;      // 0x50
    u8 pad54[0x118 - 0x54];
    RiaDlist *display_list; // 0x118
};

extern volatile i32 g_unk029f4004;

struct PortalRefOut {
    RiaScene *scene;
    char *a;
    char *b;
};

void NuGScnGetSpecial(nuhspecial_s *out_, NUGSCN_s *scene_, i32 idx) {
    PortalRefOut *out = (PortalRefOut *)out_;
    RiaScene *scene = (RiaScene *)scene_;
    if (scene != NULL && out != NULL) {
        char *dl = (char *)scene->display_list;
        if (dl != NULL && idx < *(i32 *)(dl + 0x6c)) {
            out->scene = scene;
            out->a = NULL;
            out->b = (char *)(idx * 0xd0 + *(i32 *)(*(char **)((char *)scene + 0x118) + 0x70));
        } else if (idx < *(i32 *)((char *)scene + 0x28)) {
            out->scene = scene;
            out->a = (char *)(idx * 0x50 + *(i32 *)((char *)scene + 0x2c));
            out->b = NULL;
        }
    }
}

#include "nu3d/nuspecial.h"

static __forceinline nuinstanim_s *NuSpecialInstAnim(const nuhspecial_s *special) {
    if (special->special != NULL) {
        return special->special->instance->animation;
    }
    if (special->display_special != NULL) {
        nuinstanim_s *anim = special->display_special->instance_animation;
        if (anim != (nuinstanim_s *)-1 && anim != NULL) {
            return anim;
        }
    }
    return NULL;
}

void NuSpecialSetInstAnimTime(nuhspecial_s *special, f32 frame) {
    NUGSCN *scene = (NUGSCN *)special->scene;
    if (scene == NULL) {
        return;
    }
    nuinstanim_s *animation = NuSpecialInstAnim(special);
    if (animation != NULL) {
        animation->ltime = frame;
        u32 flags = *(u32 *)&animation->flags50;
        if ((flags >> 22) != 0 && scene->end_frame_lookup != NULL) {
            u8 index = (u8)(flags >> 14);
            u8 value;
            StateAnimEvaluate2((STATE_ANIM *)((char *)scene->end_frame_lookup + ((flags >> 22) - 1) * 0xc), &index, &value, frame);
            *(u32 *)&animation->flags50 = (flags & ~0x3fc000U) | (index << 14);
        }
    }
}

void Unk_00719d90Set(i32 v) {
    g_unk029f4004 = v;
}

i32 Unk_00719da0Get(void) {
    return g_unk029f4004;
}

i32 NuCameraClipTestExtents(nuvec_s *min, nuvec_s *max, numtx_s *m, f32 r, i32 z);
extern u8 g_unk_029f400c;
extern u8 g_unk_029f400d;

struct nudisplay_list_s { // partial layout
    u8 pad0[0x74];
    u32 flags_74 : 5;
    u32 material_layer_mask : 8; // 0x74 bit 5
};

extern i32 g_unk029f3ff4;

void Unk_005e4ab0(i32 value) {
    g_unk029f3ff4 = value;
}

extern i32 g_unk029f3ff8;

void Unk_005e4ac0(i32 value) {
    g_unk029f3ff8 = value;
}

extern i32 g_unk029f3ffc;

void Unk_005e4ad0(i32 value) {
    g_unk029f3ffc = value;
}

extern i32 g_unk029f4000;

void Unk_005e4ae0(i32 value) {
    g_unk029f4000 = value;
}

// TCS layout, from saga-pc nu2api/nuwin32/d3dCore.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

extern i32 vport_inval;

NUVPCURRENT vpCurrent_29e3ae0;

i32 FUN_005e4af0(i32 v) {
    i32 old = nuapi.force_shadows_on_characters;
    nuapi.force_shadows_on_characters = v;
    return old;
}

struct Unk0071a1c0Node {
    u8 pad0[0x1a4];
    f32 f1a4; // 0x1a4
    u8 pad1a8[4];
    NUVEC min; // 0x1ac
    NUVEC max; // 0x1b8
    u8 pad1c4[0x28];
    Unk0071a1c0Node *next; // 0x1ec
    u8 pad1f0[8];
    f32 value; // 0x1f8
};

static void Unk_006fcec0(...) {
}

void Unk_HookUser_006fcec0_nuportal(void *p) {
    Unk_006fcec0(p);
}

typedef struct NuPortalVisRoom { // size 0x18
    i16 *instance_indices;       // 0x00
    NUPLANE *planes;             // 0x04
    i16 *portal_indices;         // 0x08
    i16 instance_count;          // 0x0c
    u8 plane_count;              // 0x0e
    u8 portal_count;             // 0x0f
    u32 flags;                   // 0x10
    u8 priority;                 // 0x14
    u8 unknown_15[3];            // 0x15
} NuPortalVisRoom;

#include "nu3d/nurndr_dbg.h"

struct Cam716b20;
extern Cam716b20 g_cam29f2de0;

void NuRndrBoundingBox(NUVEC *minimum, NUVEC *maximum, NUMTX *matrix, u32 colour);

void NuCameraSet(i32 a);

struct Cam716b20;
extern Cam716b20 g_cam29f3d90;

struct Cam716b20;
extern Cam716b20 *g_cam29f3fb8;

void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);
f32 NuPlnLine3(NUPLANE *plane, NUVEC *pnt, NUVEC *v, NUVEC *out);
extern "C" void NuVecNorm(NUVEC *out, NUVEC *v);
extern i32 NuPortalDebugEnabled;

// Partial view of the scene (TCS NUGSCN layout, offsets checked against
// 0x731560, 0x731370 and 0x731140).
typedef struct PortalScene {
    char pad0[0x6c];
    i32 max_portals;        // 0x6c
    NUPORTAL *portals;      // 0x70
    i32 num_rooms;          // 0x74
    NuPortalVisRoom *rooms; // 0x78
    char pad7c[0x9c - 0x7c];
    NUPORTAL_FRUSTUM *portal_frusta[16]; // 0x9c
    i32 num_portal_frusta;               // 0xdc
    i32 camera_room;                     // 0xe0
    i32 portal_depth;                    // 0xe4
    char pade8[0xf0 - 0xe8];
    i32 sphere_count;          // 0xf0
    i32 portal_instance_count; // 0xf4
    char *spheres;             // 0xf8
} PortalScene;

void NuRndrSphere(nuvec_s *center, f32 radius, i32 colour, f32 a);

void NuVecMtxRotate(NUVEC *out, NUVEC *v, NUMTX *m);
void NuVecScale(NUVEC *out, NUVEC *v, float s);
void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
extern "C" NUCAMERA global_camera;

struct Unk00730b40Vert {
    f32 x, y, z, w;
    u32 col;
    f32 u, v;
};

i32 FUN_0071b1e0(f32 *p, void *material, i32 count);

extern "C" void NuVecCross(NUVEC *out, const NUVEC *left, const NUVEC *right);
extern NUMTX NuPortalLocalView;

struct PFR_ROOM;
struct PFR_SCN;
void PortalFlagRoomVisible(PFR_ROOM *room, PFR_SCN *scene);
void FUN_006ef5e0(PortalScene *scene, NUGSCNROOM *room, NUPORTAL_FRUSTUM *frustum);

extern i16 NuPortalRoomsVisited[16];
extern i16 NuPortalCameraRoom;

extern NUVEC *NuPortalOverrideCamera;
extern i32 g_unk009a7214;
extern NUMTX NuPortalLocalView;
NUPLANE NuPortalNearPlane;
extern NUVEC NuPortalBoundsMinusOne;
extern NUVEC NuPortalBoundsOne;
extern i32 NuPortalDebugDraw;
extern "C" void Initialise_PS(void *state);
struct SAIV_SCN;
void SetAllInstancesVisible(SAIV_SCN *scene);
void SetAllInstancesHidden(SAIV_SCN *scene);
struct NUGSCN_s;
struct nuvec_s;
i16 NuPortalWhichRoom(NUGSCN_s *scene, nuvec_s *position);

extern i32 g_timeBarEngineColours[10];
extern i32 g_timeBarDefaultColours[16];
extern i32 do_InstTree;
extern i32 g_unk009a7214;
extern i32 NuPortalDebugDraw;
extern i32 g_nuTimeBarEnabled;
extern i32 g_unk029f3fd0;
extern i32 g_unk029f3fd4;
extern i32 g_unk029f3fd8;
extern i32 TreeInitialised;
extern VisiClip *myvisi;
extern i32 NuPortalDebugEnabled;
extern NUVEC *NuPortalOverrideCamera;
extern i32 g_unk029f3ff4;
extern i32 g_unk029f3ff8;
extern i32 g_unk029f3ffc;
extern i32 g_unk029f4000;
extern volatile i32 g_unk029f4004;
extern unsigned char g_unk_029f400c;
extern unsigned char g_unk_029f400d;
extern i32 g_unk029f4530;
extern void *g_unk029f4534[24];
extern i32 g_unk029f45f4;
extern int g_unk029f45f8;
extern i32 g_unk029f4614;
extern i32 g_unk029f4618;
extern i32 PCShadowPacketSequence;
extern f32 g_rndr_29f4628;
extern f32 g_rndr_29f462c;
extern i32 PCShadowPacketCount;
extern i32 g_unk029f4634;
extern u32 g_unk029f4638;
extern u32 g_unk029f463c;
extern i32 numtl_renderplane;
extern f32 g_unk029f82b0[16];
extern f32 g_unk02a109d4;
extern f32 g_unk02a109d8;
extern NUMTX debris_box_camera_cache;
extern NUMTX g_unk02a10b60;
extern numtx_s NuPortalProjectionInverse;
extern numtx_s NuPortalProjectionScratch;

i32 g_timeBarEngineColours[10] = {2130706559, 2130738944, 2130739024, 2135981904, 2130706512, 2134917247, 2139029504, 2135949312};
i32 g_timeBarDefaultColours[16] = {64,      572662336, 17472,   34880,   1140850752, -2013265856, 1140868160, -2013231040,
                                   4456512, 8912960,   4473920, 8947776, 1145307200, -2004352960, 1145324608, -2004318144};
i32 do_InstTree = 1;
i32 g_unk009a7214 = 1;
i32 NuPortalDebugDraw = -1;
i32 g_nuTimeBarEnabled = 0;
i32 g_unk029f3fd0 = 0;
i32 g_unk029f3fd4 = 0;
i32 g_unk029f3fd8 = 0;
i32 TreeInitialised = 0;
VisiClip *myvisi = 0;
i32 NuPortalDebugEnabled = 0;
NUVEC *NuPortalOverrideCamera = 0;
i32 g_unk029f3ff4 = 0;
i32 g_unk029f3ff8 = 0;
i32 g_unk029f3ffc = 0;
i32 g_unk029f4000 = 0;
volatile i32 g_unk029f4004 = 0;
unsigned char g_unk_029f400c = 0;
unsigned char g_unk_029f400d = 0;
i32 g_unk029f4530 = 0;
void *g_unk029f4534[24] = {0};
i32 g_unk029f45f4 = 0;
int g_unk029f45f8 = 0;
i32 g_unk029f4614 = 0;
i32 g_unk029f4618 = 0;
i32 PCShadowPacketSequence = 0;
f32 g_rndr_29f4628 = 0.0f;
f32 g_rndr_29f462c = 0.0f;
i32 PCShadowPacketCount = 0;
i32 g_unk029f4634 = 0;
u32 g_unk029f4638 = 0;
u32 g_unk029f463c = 0;
i32 numtl_renderplane = 0;
f32 g_unk029f82b0[16] = {0};
f32 g_unk02a109d4 = 0.0f; // saga: PostBlurDirectOutputBias
f32 g_unk02a109d8 = 0.0f; // saga: PostBlurDirectInputBias
__declspec(align(16)) NUMTX debris_box_camera_cache = {0};
__declspec(align(16)) NUMTX g_unk02a10b60 = {0};
__declspec(align(16)) numtx_s NuPortalProjectionInverse = {0};
__declspec(align(16)) numtx_s NuPortalProjectionScratch = {0};

void NuTimeBarSlotReset(i32 set, i32 slot) {
    TimeBarSet *timebar;
    if (g_nuTimeBarEnabled == 0) {
        return;
    }

    if (set == -1 && slot == 0) {
        i32 index;
        timebar = (TimeBarSet *)g_timeBarTable[0];
        for (index = 0; index < timebar->slot_count; ++index) {
            timebar->toggle_flags[index] ^= 1;
            timebar->accumulators[timebar->toggle_flags[index] == 0][index] = 0;
        }
        return;
    }

    timebar = (TimeBarSet *)g_timeBarTable[set + 1];
    timebar->toggle_flags[slot] ^= 1;
    timebar->accumulators[timebar->toggle_flags[slot] == 0][slot] = 0;
}

i32 NuGScnNumSpecials(NUGSCN_s *scene_) {
    RiaScene *scene = (RiaScene *)scene_;
    if (scene != NULL) {
        if (scene->display_list != NULL) {
            return scene->display_list->special_count;
        }
        return *(i32 *)((char *)scene + 0x24);
    }
    return 0;
}

// from lij1 nu2api/nu3d/nutexanm_gen.cpp
typedef struct numtx_sLij1 {
    f32 m00; // 0x0
    f32 m01; // 0x4
    f32 m02; // 0x8
    u8 pad0c[0x4];
    f32 m10; // 0x10
    f32 m11; // 0x14
    f32 m12; // 0x18
    u8 pad1c[0x4];
    f32 m20; // 0x20
    f32 m21; // 0x24
    f32 m22; // 0x28
    u8 pad2c[0x4];
    f32 m30; // 0x30
    f32 m31; // 0x34
    f32 m32; // 0x38
    u8 pad3c[0x4];
} NUMTXLij1;

struct numtx_sLij1;
typedef struct numtx_sLij1 NUMTXLij1;

typedef struct nucamera_sLij1 {
    // size 0x6c
    NUMTXLij1 mtx;
    u8 pad40[0x2c];
} NUCAMERALij1;

extern NUVEC debris_box_corners[8];
extern i32 NuRndrStopUpdate;

void NuRndrSetDebBox(NUVEC *range) {
    NUVEC size;
    NUVEC corners[8];
    NUVEC minimum;
    NUVEC maximum;
    NUVEC base;
    i32 i;
    if (NuRndrStopUpdate == 0) {
        debris_box_camera_cache = global_camera.mtx;
    }
    size = *range;
    minimum.x = (f32)(((debris_box_corners[0].x * ((f64)size.x * debris_box_camera_cache.m00) + debris_box_camera_cache.m30) +
                       debris_box_corners[0].y * ((f64)size.y * debris_box_camera_cache.m10)) +
                      debris_box_corners[0].z * ((f64)size.z * debris_box_camera_cache.m20));
    maximum.x = minimum.x;
    minimum.y = (f32)(((debris_box_corners[0].x * ((f64)size.x * debris_box_camera_cache.m01) + debris_box_camera_cache.m31) +
                       debris_box_corners[0].y * ((f64)size.y * debris_box_camera_cache.m11)) +
                      debris_box_corners[0].z * ((f64)size.z * debris_box_camera_cache.m21));
    maximum.y = minimum.y;
    minimum.z = (f32)(((debris_box_corners[0].x * ((f64)size.x * debris_box_camera_cache.m02) + debris_box_camera_cache.m32) +
                       debris_box_corners[0].y * ((f64)size.y * debris_box_camera_cache.m12)) +
                      debris_box_corners[0].z * ((f64)size.z * debris_box_camera_cache.m22));
    maximum.z = minimum.z;
    for (i = 1; i < 8; ++i) {
        corners[i].x = (f32)(((debris_box_corners[i].x * ((f64)size.x * debris_box_camera_cache.m00) + debris_box_camera_cache.m30) +
                              debris_box_corners[i].y * ((f64)size.y * debris_box_camera_cache.m10)) +
                             debris_box_corners[i].z * ((f64)size.z * debris_box_camera_cache.m20));
        corners[i].y = (f32)(((debris_box_corners[i].x * ((f64)size.x * debris_box_camera_cache.m01) + debris_box_camera_cache.m31) +
                              debris_box_corners[i].y * ((f64)size.y * debris_box_camera_cache.m11)) +
                             debris_box_corners[i].z * ((f64)size.z * debris_box_camera_cache.m21));
        corners[i].z = (f32)(((debris_box_corners[i].x * ((f64)size.x * debris_box_camera_cache.m02) + debris_box_camera_cache.m32) +
                              debris_box_corners[i].y * ((f64)size.y * debris_box_camera_cache.m12)) +
                             debris_box_corners[i].z * ((f64)size.z * debris_box_camera_cache.m22));
        if (corners[i].x < minimum.x) {
            minimum.x = corners[i].x;
        }
        if (corners[i].y < minimum.y) {
            minimum.y = corners[i].y;
        }
        if (corners[i].z < minimum.z) {
            minimum.z = corners[i].z;
        }
        if (corners[i].x > maximum.x) {
            maximum.x = corners[i].x;
        }
        if (corners[i].y > maximum.y) {
            maximum.y = corners[i].y;
        }
        if (corners[i].z > maximum.z) {
            maximum.z = corners[i].z;
        }
    }
    base.x = (f32)((maximum.x + minimum.x) * 0.5 - size.x * 0.5);
    base.y = (f32)((maximum.y + minimum.y) * 0.5 - size.y * 0.5);
    base.z = (f32)((maximum.z + minimum.z) * 0.5 - size.z * 0.5);
    NuRndrDebBase = base;
    NuRndrDebRange = size;
    NuRndrDebRangeInv.x = 1.0f / size.x;
    NuRndrDebRangeInv.y = 1.0f / size.y;
    NuRndrDebRangeInv.z = 1.0f / size.z;
}
