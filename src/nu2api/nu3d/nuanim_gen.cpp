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

typedef struct nuanimcurveset_s NUANIMCURVESET;

typedef struct nuanimdatachunk_s {
    int curve_set_count;         // 0x00
    int unk04;                   // 0x04
    NUANIMCURVESET **curve_sets; // 0x08
    void *curve_data;            // 0x0c
    void *shared_data;           // 0x10
} NUANIMDATACHUNK;

extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);
extern "C" void *NuMemAllocFn(int size, const char *file, int line);

typedef struct nuanimcurve_s {
    void *unk00; // 0x00
    void *data;  // 0x04
} NUANIMCURVE;

struct nuanimcurveset_s {
    void *unk00;          // 0x00
    void *curve_flags;    // 0x04
    NUANIMCURVE **curves; // 0x08
    signed char count;    // 0x0c
    unsigned char pad0d[3];
};

int NuFileRead(int file, void *dst, int size);

typedef struct nuanimdata_s {
    unsigned int pad00[2];
    int chunk_count;                // 0x08
    NUANIMDATACHUNK **chunks;       // 0x0c
    NUANIMDATACHUNK *chunk_data[1]; // 0x10
} NUANIMDATA;

struct Unk0072e970Buf;
struct Unk0072e970Obj;
extern void (*JointProcAnimFn)(Unk0072e970Buf *, Unk0072e970Obj *, void *, void *);

typedef struct nuanimbuff_s {
    int joint_count; // 0x00
    i16 max_joints;  // 0x04
    i16 pad06;
    void *joints;               // 0x08
    unsigned char *joint_flags; // 0x0c
} NUANIMBUFF;

struct ANI3_BUFFER;
extern ANI3_BUFFER *globalbuffer;

extern "C" void *NuScratchAlloc32(int size);
extern "C" void NuScratchRelease(void);

#include "../numath/nuvec4.h"

#include "../../gameapi/gameobject_unk.h"

#include "../nucore/common.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct ANI3_JOINT { // size 0x30
    NUVEC4 translation;     // 0x00
    NUVEC4 rotation;        // 0x10
    NUVEC4 scale;           // 0x20
} ANI3_JOINT;

// TCS layout, from saga-pc nu2api/numath/nuang.h
typedef i32 NUANG;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// height first (as it does for radius in collision_max.x/z). Swaps, locals,
// chained stores, declaration order and later statements don't move it.
void GameObjectOrigin(GameObject_s *object);

extern i32 MaxAnimJoints;

#include "nuhgobj_unk.h"

struct AnimBuffAngles {
    i32 x;
    i32 y;
    i32 z;
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
ANI3_BUFFER *NuAnimBuffCreate(i32 max_joints, VARIPTR *buffer, VARIPTR) {
    ANI3_BUFFER *anim_buffer = (ANI3_BUFFER *)((buffer->addr + 15) & ~15u);
    buffer->addr = ((buffer->addr + 15) & ~15u) + sizeof(ANI3_BUFFER);
    anim_buffer->joints = (ANI3_JOINT *)((buffer->addr + 15) & ~15u);
    buffer->addr = ((buffer->addr + 15) & ~15u) + max_joints * 48;
    anim_buffer->joint_flags = buffer->u8_ptr;
    buffer->addr += max_joints;
    anim_buffer->max_joints = max_joints;
    anim_buffer->joint_count = 0;
    return anim_buffer;
}

// from saga-pc nu2api/nu3d_includes.cpp
void NuAnimBuffInit(i32 max_joints, VARIPTR *buffer, VARIPTR end) {
    MaxAnimJoints = max_joints;
    globalbuffer = (ANI3_BUFFER *)((NUANIMBUFF *)NuAnimBuffCreate(max_joints, buffer, end));
}

extern unsigned char ForceEulerToQuat;

extern int NumQuatPushes;

extern unsigned char QuatPushes[4];

typedef void (*Unk0072d000JointFn)(NUMTX *matrix, void *data, void *extra);

// The joint callback set for the next buffer evaluation.
struct Unk029f3eecHook {
    Unk0072d000JointFn callback;
    void **data;
    i32 *joints;
};

extern Unk029f3eecHook g_unk029f3eec;

// from lsw2 nu2api/nucore/nufile.c
#include <stddef.h>
#include <stdarg.h>

extern "C" void FUN_005dec80(void *data) {
    unsigned char *src;
    unsigned int swapped;
    unsigned char *dst;

    src = (unsigned char *)data;
    dst = (unsigned char *)&swapped;
    dst[0] = src[3];
    dst[1] = src[2];
    dst[2] = src[1];
    dst[3] = src[0];
    *(unsigned int *)data = swapped;
}

void NuAnimBuffEvaluateCallback(Unk0072d000JointFn callback, void **data, i32 *joints) {
    g_unk029f3eec.callback = callback;
    g_unk029f3eec.data = data;
    g_unk029f3eec.joints = joints;
}

unsigned char NuAnimSetUseQuatsFlag(unsigned char enabled) {
    unsigned char previous = ForceEulerToQuat;
    ForceEulerToQuat = enabled;
    return previous;
}

unsigned char NuAnimGetUseQuatsFlag(void) {
    return ForceEulerToQuat;
}

unsigned char NuAnimPushSetUseQuatsFlag(unsigned char enabled) {
    unsigned char previous = ForceEulerToQuat;
    if (NumQuatPushes < 4) {
        QuatPushes[NumQuatPushes++] = ForceEulerToQuat;
        ForceEulerToQuat = enabled;
        return previous;
    }
    return 0;
}

unsigned char NuAnimPopUseQuatsFlag(void) {
    if (NumQuatPushes != 0) {
        ForceEulerToQuat = QuatPushes[--NumQuatPushes];
        return ForceEulerToQuat;
    }
    return 0;
}

typedef struct ani3_animheader_s {
    unsigned int magic; // 0x00
    u16 node_count;     // 0x04
    u16 key_count;      // 0x06
    u16 key_stride;     // 0x08
    u16 frame_count;    // 0x0a
    u16 curve_count;    // 0x0c
    u16 first_frame;    // 0x0e
} ANI3_ANIMHEADER;

struct AnimLODTable {
    i16 count;
    i16 pad2;
    void **lods;
};

void *_NuAnimGetAnimLOD(void *animation, i32 lod) {
    if (lod > 0 && animation != NULL) {
        u32 magic = *(u32 *)animation;
        if (magic >= 0x414e4936) {
            if (magic >= 0x414e4938) {
                AnimLODTable *table = *(AnimLODTable **)((char *)animation + 0x3c);
                if (table != NULL && lod < table->count) {
                    return table->lods[lod];
                }
            } else {
                do {
                    i32 offset = *(i32 *)((char *)animation + 0x3c);
                    if (offset == 0) {
                        return NULL;
                    }
                    animation = (char *)animation + offset;
                } while (--lod != 0);
            }
        }
    }
    return animation;
}

int NuAnimNumNodes(void *animation) {
    ANI3_ANIMHEADER *header = (ANI3_ANIMHEADER *)animation;
    if ((header->magic & 0xffffff00) == 0x414e4900) {
        return header->node_count;
    }
    return *(i16 *)((unsigned char *)animation + 4);
}

extern "C" float NuAnimEndFrame(void *animation_data) {
    ANI3_ANIMHEADER *animation = (ANI3_ANIMHEADER *)animation_data;
    if ((animation->magic & 0xffffff00) == 0x414e4900) {
        return (float)animation->first_frame + (float)animation->frame_count;
    }
    return *(float *)animation_data;
}

#include "nuspecial.h"

#include "../numath/nuvec.h"

#include "../numath/numtx.h"

#include "../nucore/common.h"

#include "nuhgobj_unk.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

extern "C" float NuAnimEndFrameOld(void *animation_data) {
    ANI3_ANIMHEADER *animation = (ANI3_ANIMHEADER *)animation_data;
    if ((animation->magic & 0xffffff00) == 0x414e4900) {
        u16 override_end = *(u16 *)((char *)animation + 0x16);
        if (override_end != 0) {
            return (float)override_end;
        }
        return (float)(animation->first_frame + animation->frame_count);
    }
    return *(float *)animation_data;
}

struct GScnEndFrameEntry {
    u16 pad0;
    u16 end_frame;
    char pad4[8];
};

struct GScnEndFrameView {
    u8 pad00[0x5c - 0x0];
    void **instance_animation_data; // 0x5c
    u8 pad60[0x1e8 - 0x60];
    GScnEndFrameEntry *end_frame_lookup; // 0x1e8
};

struct InstAnimEndFrameView {
    char pad0[0x50];
    u32 flags;
    char pad54[8];
    u16 animation_index;
};

f32 NuGScnInstanceAnimEndFrame(nugscn_s *scene_, nuinstanim_s *animation_instance_) {
    GScnEndFrameView *scene = (GScnEndFrameView *)scene_;
    InstAnimEndFrameView *animation_instance = (InstAnimEndFrameView *)animation_instance_;
    void *animation_data;
    if (animation_instance == NULL) {
        return 0.0f;
    }
    animation_data = scene->instance_animation_data[animation_instance->animation_index];
    if (animation_data != NULL) {
        return NuAnimEndFrameOld(animation_data);
    }
    if ((animation_instance->flags >> 22) == 0 || scene->end_frame_lookup == NULL) {
        return 0.0f;
    }
    return scene->end_frame_lookup[(animation_instance->flags >> 22) - 1].end_frame;
}

// from saga-pc nu2api/nu3d_includes.cpp
i32 findrange(NUHGOBJ_EVAL *object, i32 first_joint) {
    i32 joint_count = object->joint_count;
    NUHGOBJ_EVAL_JOINT *joints = object->joints;
    i32 parent_index = joints[first_joint].parent_index;
    i32 end_joint;
    for (end_joint = first_joint + 1; end_joint < joint_count; ++end_joint) {
        if (joints[end_joint].parent_index == parent_index) {
            return end_joint - 1;
        }
    }
    return end_joint - 1;
}

#include "../../gameapi/gameobject_unk.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// height first (as it does for radius in collision_max.x/z). Swaps, locals,
// chained stores, declaration order and later statements don't move it.
void GameObjectOrigin(GameObject_s *object);

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/numath/nuang.h
typedef i32 NUANG;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef union DWA_CURVE_CELL { // size 0x4
    f32 constant;
    void *encoded;
} DWA_CURVE_CELL;

static void Nu3dIncludesMtxFlipZ(NUMTX *matrix) {
    matrix->m02 = -matrix->m02;
    matrix->m12 = -matrix->m12;
    matrix->m20 = -matrix->m20;
    matrix->m21 = -matrix->m21;
    matrix->m23 = -matrix->m23;
    matrix->m32 = -matrix->m32;
}

void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);

void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);

void NuMtxPreTranslate(numtx_s *m, nuvec_s *t);

void NuMtxTranslate(numtx_s *m, nuvec_s *v);

void NuMtxScaleVU0(NUMTX *, NUVEC *);

void NuMtxPreScaleVU0(NUMTX *matrix, NUVEC *scale);

static void Nu3dIncludesVecZero(NUVEC *v) {
    v->x = v->y = v->z = 0.0f;
}

void NuMtxMulRVU0(NUMTX *, NUMTX *, NUMTX *);

void NuMtxSetRotateXYZVU0(NUMTX *matrix, struct NUANGVEC *angles);

f32 NuAnimCurve2CalcValEx(DWA_CURVE_CELL *, NUANIM_TIME2 *, u32);

void NuMtxSetIdentity(numtx_s *m);

struct GlobalBufView {
    char pad0[8];
    f32 *animation_values;
};

typedef struct ani3_playheader_s { // size 0x3c
    i32 magic;                     // 0x00
    u16 node_count;                // 0x04
    u16 key_count;                 // 0x06
    u16 key_stride;                // 0x08
    u16 frame_count;               // 0x0a
    u16 curve_count;               // 0x0c
    u16 first_frame;               // 0x0e
    u8 end_frame;                  // 0x10
    u8 constant_index;             // 0x11
    u8 fixed_up;                   // 0x12
    u8 format_flags;               // 0x13
    u16 next_block;                // 0x14
    u16 declared_end_frame;        // 0x16
    u32 pad18;                     // 0x18
    f32 minimum;                   // 0x1c
    f32 scale;                     // 0x20
    ANI3_SCALEMIN *scale_min;      // 0x24
    i16 *constants;                // 0x28
    u16 *curve_types;              // 0x2c
    u8 *keys;                      // 0x30
    u8 *node_flags;                // 0x34
    void *extra_data;              // 0x38
} ANI3_PLAYHEADER;

extern f32 NuFmax(f32 a, f32 b);
f32 CalcValue1648(char *data, i32 quarter, i32 stride, f32 fraction, ANI3_SCALEMIN *scale_min);
f32 FUN_0070bf70(char *data, i32 quarter, i32 stride, f32 fraction, ANI3_SCALEMIN *scale_min);
void ANI_Ani3ExtractAllNodeCurves(ANI3_PLAYHEADER *anim, f32 frame, f32 *values, i32 node, char *curve_mask);

static inline f32 Ani3GetBlend6(u32 bits, i32 sub_key) {
    return (f32)((bits >> (sub_key * 6)) & 0x3f) * 0.01587302f;
}

f32 CalcValue1648(char *data, i32 quarter, i32 stride, f32 fraction, ANI3_SCALEMIN *scale_min);

// from saga-pc nu2api/nu3d_includes.cpp
#include <stddef.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <float.h>
#include <stdarg.h>
#include <stdlib.h>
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

extern "C" void CalcValue1648Get2Values(char *, i32, i32, ANI3_SCALEMIN *, f32 *, f32 *);

#define NUANIM_1648_VALUE(scale_min, start, end, fraction)                                                                                 \
    (((f32)((i32)(end) - (i32)(start)) * (fraction) / 4095.0 + (start)) * (scale_min)->scale + (scale_min)->minimum)

#define NUANIM_1648_LAST_KEY(keys) ((u16)(((keys)[2] & 0xf000) >> 8 | ((keys)[3] & 0xf000) >> 4 | (keys)[1] >> 12))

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

extern "C" void CalcValue1648Get2Values(char *dataTcs, i32 quarter, i32 stride, ANI3_SCALEMIN *scale_min, f32 *first, f32 *second) {
    u16 *keys = (u16 *)dataTcs;
    u16 *next = (u16 *)(dataTcs + stride);
    f32 fraction;

    switch (quarter) {
        case 0:
            fraction = keys[1] & 0xfff;
            *first = NUANIM_1648_VALUE(scale_min, keys[0], next[0], fraction);
            fraction = keys[2] & 0xfff;
            *second = NUANIM_1648_VALUE(scale_min, keys[0], next[0], fraction);
            break;
        case 1:
            fraction = keys[2] & 0xfff;
            *first = NUANIM_1648_VALUE(scale_min, keys[0], next[0], fraction);
            fraction = keys[3] & 0xfff;
            *second = NUANIM_1648_VALUE(scale_min, keys[0], next[0], fraction);
            break;
        case 2:
            fraction = keys[3] & 0xfff;
            *first = NUANIM_1648_VALUE(scale_min, keys[0], next[0], fraction);
            fraction = NUANIM_1648_LAST_KEY(keys);
            *second = NUANIM_1648_VALUE(scale_min, keys[0], next[0], fraction);
            break;
        case 3:
            fraction = NUANIM_1648_LAST_KEY(keys);
            *first = NUANIM_1648_VALUE(scale_min, keys[0], next[0], fraction);
            fraction = next[1] & 0xfff;
            *second = NUANIM_1648_VALUE(scale_min, next[0], next[(u32)stride / sizeof(u16)], fraction);
            break;
    }
}

// from saga-pc nu2api/nu3d_includes.cpp
struct numtx_sTcs_5df540;

typedef struct NUVEC4Tcs_5df540 {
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
} NUVEC4Tcs_5df540;

struct NUVEC4Tcs_5df540;
typedef struct VuVecTcs_5df540 VuVecTcs_5df540;

struct __declspec(align(16)) VuVecTcs_5df540 : NUVEC4Tcs_5df540 { // size 0x10

    VuVecTcs_5df540();

    VuVecTcs_5df540(f32 x, f32 y, f32 z, f32 w);

    VuVecTcs_5df540(const VuVecTcs_5df540 *v);

    VuVecTcs_5df540(const NUVEC4Tcs_5df540 &v);

    VuVecTcs_5df540 &SetPoint(const NUVEC &v);
    VuVecTcs_5df540 &SetPoint(const NUVEC *v);
    VuVecTcs_5df540 &Set(const VuVecTcs_5df540 &v);
    void SetXYZW(f32 new_x, f32 new_y, f32 new_z, f32 new_w);
    void NormaliseXYZ();
    f32 LengthSq() const;
    void Cross(const VuVecTcs_5df540 &a, const VuVecTcs_5df540 &b);
    f32 Dot(const VuVecTcs_5df540 &other) const;
    void Transform(VuVecTcs_5df540 *out, const struct numtx_sTcs_5df540 *matrix) const;
    VuVecTcs_5df540 &operator=(const VuVecTcs_5df540 &other);
    f32 Length();
    void SetOrigin();
    void SetUnitX();
    void SetUnitY();
    void SetUnitZ();
    f32 &operator[](i32 index);
    f32 operator[](i32 index) const;
    VuVecTcs_5df540 DividedBy(f32 value) const;
    f32 DotPc(const VuVecTcs_5df540 &other) const;
    VuVecTcs_5df540 &operator*=(f32 scale);
    VuVecTcs_5df540 &operator/=(f32 scale);
    VuVecTcs_5df540 &operator+=(const VuVecTcs_5df540 &other);
    VuVecTcs_5df540 &operator-=(const VuVecTcs_5df540 &other);
    VuVecTcs_5df540 operator+(const VuVecTcs_5df540 &other) const;
    VuVecTcs_5df540 operator-(const VuVecTcs_5df540 &other) const;
    VuVecTcs_5df540 operator-() const;
    VuVecTcs_5df540 operator*(f32 scale) const;
    VuVecTcs_5df540 operator*(i32 scale) const;
};

typedef struct numtx_sTcs_5df540 { // size 0x40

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

        NUVEC4Tcs_5df540 rows[4];
    }; // 0x00
} NUMTXTcs_5df540;

static void VuVecSet(VuVecTcs_5df540 *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

inline VuVecTcs_5df540::VuVecTcs_5df540(f32 x, f32 y, f32 z, f32 w) {
    VuVecSet(this, x, y, z, w);
}

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)

typedef struct ANI3_SCALEMINTcs_5df540 {
    // size 0x8
    f32 scale;
    f32 minimumTcs_5df540; // 0x4
} ANI3_SCALEMINTcs_5df540;

#pragma pack(push, 1)
#pragma pack(pop)
struct VuVecTcs_5df540;
#pragma pack(push, 1)
#pragma pack(pop)

inline VuVecTcs_5df540::VuVecTcs_5df540() {
}

struct VirtualStackAllocatorTcs_5df540 { // size 0x10
    u8 owns_memory;                      // 0x0
    u8 *cursor;                          // 0x4
    u8 *end;                             // 0x8
    u8 *base;                            // 0xc
    VirtualStackAllocatorTcs_5df540();
    VirtualStackAllocatorTcs_5df540(i32);
    VirtualStackAllocatorTcs_5df540(void *, u32);
    VirtualStackAllocatorTcs_5df540(VirtualStackAllocatorTcs_5df540 &, u32);
    ~VirtualStackAllocatorTcs_5df540();
    void setExternalMemoryPool(void *, u32);
    void TakeFrom(VirtualStackAllocatorTcs_5df540 &parent, u32 size);
    i32 GetUsed2() const;

    void *AllocTcs_5df540(u32 size);

    void Reset();
};

inline VuVecTcs_5df540::VuVecTcs_5df540(const VuVecTcs_5df540 *v) {
    x = v->x;
    y = v->y;
    z = v->z;
    w = v->w;
}

inline VuVecTcs_5df540::VuVecTcs_5df540(const NUVEC4Tcs_5df540 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    w = v.w;
}

inline VuVecTcs_5df540 operator*(f32 scale, const VuVecTcs_5df540 &v) {
    VuVecTcs_5df540 result;
    result.x = v.x * scale;
    result.y = v.y * scale;
    result.z = v.z * scale;
    return result;
}

inline void *VirtualStackAllocatorTcs_5df540::AllocTcs_5df540(u32 size) {
    u8 *memory = cursor;
    cursor += size;
    return memory;
}

inline void *operator new(u32 size, VirtualStackAllocatorTcs_5df540 &allocator) {
    return allocator.AllocTcs_5df540(size);
}

extern "C" f32 CalcValue1648(char *dataTcs_5df540, i32 quarter, i32 stride, f32 fraction, ANI3_SCALEMINTcs_5df540 *scale_min) {
    u16 *keys;
    u16 *next;
    i32 start;
    i32 tangent;
    i32 next_value;
    f32 a;
    f32 b;
    f32 value;
    f32 result = 0.0f;

    keys = (u16 *)dataTcs_5df540;
    next = (u16 *)(dataTcs_5df540 + stride);
    switch (quarter) {
        case 0:
            start = keys[1] & 0xfff;
            tangent = (keys[2] & 0xfff) - start;
            value = (tangent * fraction + start) / 4095.0;
            result = (value * (*next - keys[0]) + keys[0]) * scale_min->scale + scale_min->minimumTcs_5df540;
            break;
        case 1:
            start = keys[2] & 0xfff;
            tangent = (keys[3] & 0xfff) - start;
            value = (tangent * fraction + start) / 4095.0;
            result = (value * (*next - keys[0]) + keys[0]) * scale_min->scale + scale_min->minimumTcs_5df540;
            break;
        case 2:
            start = keys[3] & 0xfff;
            tangent = (((keys[2] & 0xf000) >> 8) | ((keys[3] & 0xf000) >> 4) | (keys[1] >> 12)) - start;
            value = (tangent * fraction + start) / 4095.0;
            result = (value * (*next - keys[0]) + keys[0]) * scale_min->scale + scale_min->minimumTcs_5df540;
            break;
        case 3:
            next_value = *next;
            a = NUANIM_1648_LAST_KEY(keys) * (f32)(next_value - keys[0]) / 4095.0 + keys[0];
            b = (f32)(((u16 *)dataTcs_5df540)[stride] - next_value) * (f32)(next[1] & 0xfff) / 4095.0 + next_value;
            result = ((b - a) * fraction + a) * scale_min->scale + scale_min->minimumTcs_5df540;
            break;
    }
    return result;
}

// from saga-pc nu2api/nu3d_includes.cpp
static u32 ANI_GetKeyParts2(u8 *keys, u32 *blend_bits) {
    u32 v = *(u32 *)keys;
    *blend_bits = v >> 8;
    return (u8)v;
}

// Keeps ANI_GetKeyParts2 alive until its callers use it.
u32 Unk_InlineUser_005df770(u8 *keys, u32 *blend_bits) {
    return ANI_GetKeyParts2(keys, blend_bits);
}

// from saga-pc nu2api/nu3d_includes.cpp
static f32 ANI_GetBlend2(u32 bits, i32 sub_key) {
    return (f32)((bits >> (sub_key * 6)) & 0x3f) * 0.01587302f;
}

// Keeps ANI_GetBlend2 alive until its callers use it.
f32 Unk_InlineUser_005df780(u32 *bits, i32 sub_key) {
    return ANI_GetBlend2(bits[0], sub_key) + ANI_GetBlend2(bits[1], sub_key + 1) + ANI_GetBlend2(bits[2], sub_key + 2);
}

f32 FUN_0070bf70(char *data, i32 quarter, i32 stride, f32 fraction, ANI3_SCALEMIN *scale_min);

void FUN_0070c110(unsigned char *data, int quarter, int stride, float *scale, float *out0, float *out1);

extern u8 ForcePlayEndFrame;
extern u8 ForceEulerToQuat;
extern u8 CurveGroupMasks[4];
extern const u8 KeyStructSizes[16] = {3, 4, 4, 3, 4, 3, 4, 8, 4, 8, 4};

void NuEulerToQuatUnk(NUQUAT *q, i32 ax, i32 ay, i32 az);
void FUN_0070c110(unsigned char *data, int quarter, int stride, float *scale, float *out0, float *out1);
extern "C" struct numtx_s vumtx_identity;

void NuQuatHarmonize(NUQUAT *a, NUQUAT *b);
void VuQuatSlerpFast(NUQUAT *out, NUQUAT *a, NUQUAT *b, f32 blend);

void ANI_Ani3ExtractAllNodeCurves(ANI3_PLAYHEADER *anim, f32 frame, f32 *values, i32 node, char *curve_mask);

// from lij1 nu2api/nu3d/nuanim_gen.cpp
typedef void (*Unk00703010JointFn)(NUMTX *matrixLij1, void *dataLij1, void *extra);
f32 FUN_005df7b0(char *dataLij1, i32 quarter, i32 stride, f32 fraction, ANI3_SCALEMIN *scale_min);

f32 FUN_005df7b0(char *dataLij1, i32 quarter, i32 stride, f32 fraction, ANI3_SCALEMIN *scale_min) {
    u32 word = *(u32 *)dataLij1;
    u32 blend_bits = word >> 8;
    u32 value0 = (u8)word;
    u32 v = *(u32 *)(dataLij1 + stride);
    u32 value1 = (u8)v;
    f32 blend = Ani3GetBlend6(blend_bits, quarter);
    f32 start;
    if (quarter < 3) {
        start = (f32)value0;
        blend = (Ani3GetBlend6(blend_bits, quarter + 1) - blend) * fraction + blend;
        return (((f32)value1 - start) * blend + start) * scale_min->scale + scale_min->minimum;
    } else {
        f32 a;
        f32 b;
        f32 next = (f32)value1;
        start = (f32)value0;
        a = (next - start) * blend + start;
        b = ((f32)(u8)dataLij1[stride * 2] - next) * Ani3GetBlend6(v >> 8, 0) + next;
        return ((b - a) * fraction + a) * scale_min->scale + scale_min->minimum;
    }
}

void FUN_005df940(unsigned char *dataLij1, int quarter, int stride, float *scale, float *out0, float *out1) {
    unsigned int word;
    unsigned int bits;
    unsigned int w2;
    unsigned int ulo;
    unsigned int uhi;
    word = *(unsigned int *)dataLij1;
    bits = word >> 8;
    ulo = word & 0xff;
    uhi = w2 = *(unsigned int *)(dataLij1 + stride);
    uhi &= 0xff;
    w2 >>= 8;
    int sh = quarter * 6;
    word = uhi;
    float hi = (float)word;
    word = ulo;
    float lo = (float)word;
    float t = (float)((bits >> sh) & 0x3f) * (double)0.01587302f;
    *out0 = (t * (hi - lo) + lo) * scale[0] + scale[1];
    if (quarter < 3) {
        float t2 = (float)((bits >> (sh + 6)) & 0x3f) * (double)0.01587302f;
        *out1 = (t2 * (hi - lo) + lo) * scale[0] + scale[1];
    } else {
        float t3 = (float)(w2 & 0x3f) * (double)0.01587302f;
        *out1 = (t3 * ((float)dataLij1[stride * 2] - hi) + hi) * scale[0] + scale[1];
    }
}

typedef void (*Unk00703010RootFn)(NUMTX *matrixLij1, void *dataLij1, NUVEC *valuesLij1, NUVEC *outLij1, NUVEC *translationLij1, f32 blend);

f32 *NuAnimCurveExtractAllNodeCurves_3(void *anim, i32 node, f32 frame, char *curve_mask, f32 *values) {
    if (values == NULL) {
        values = ((GlobalBufView *)globalbuffer)->animation_values;
    }
    ANI_Ani3ExtractAllNodeCurves((ANI3_PLAYHEADER *)anim, frame - 1.0, values, node, curve_mask);
    return values;
}

extern u8 NuAnimDataBitCount[256];

// Stand-in for 0x005dd6a0 (lives in nuinstsurfgeom_gen.cpp): a visible callee
// body lets NuAnimCurveSetApplyBlendToJoint2 keep the sets' pointers across
// the calls.
static f32 NuAnimCurveCalcVal2(NUANIM_LEGACY_CURVE *curve, NUANIM_TIME2 *time) {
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

// Its address taken, the stand-in keeps the stack arguments of 0x005dd6a0.
f32 (*Unk_CurveEvalUser_0070e0a0(void))(NUANIM_LEGACY_CURVE *, NUANIM_TIME2 *) {
    return NuAnimCurveCalcVal2;
}

extern i32 special_debug;

// 0x006fced0: empty, but called with arguments, so a variadic static.
static void NuDebugUnk006fced0(...) {
}

struct Unk0070ed20Special { // size 0x50
    char pad0[0x44];
    char *name;
    char pad48[0x50 - 0x48];
};

struct Unk0070ed20Display { // size 0xd0
    char pad0[0xb4];
    char *name;
    char padb8[0xd0 - 0xb8];
};

struct Unk0070ed20List {
    char pad0[0x6c];
    i32 special_count;
    Unk0070ed20Display *specials;
};

struct Unk0070ed20Scene {
    char pad0[0x24];
    i32 special_count;
    Unk0070ed20Special *specials;
    char pad2c[0x110 - 0x2c];
    Unk0070ed20List *display_list;
};

void NuDisplayListUpdateSpecial(struct nuhspecial_s *special);

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct nuspecial_legacy_s { // size 0x4c
    NUMTX matrix;                   // 0x00
    struct nuinstance_s *instance;  // 0x40
    char *name;                     // 0x44
    u32 flags;                      // 0x48
} NUSPECIAL_LEGACY;

void NuDisplayListBurstRndrSpecial(struct nuhspecial_s *handle, u32 count, struct numtx_s *matrices, i32 clip);

void *NuRndrGobj(void *object, numtx_s *matrix);

struct SpecialEndInstance {
    char pad0[0x48];
    void *animation;
};

struct SpecialEndLegacy {
    char pad0[0x40];
    SpecialEndInstance *instance;
};

struct SpecialEndDisplay {
    char pad0[0xc4];
    void *instance_animation;
};

struct SpecialEndView {
    GScnEndFrameView *scene;
    SpecialEndLegacy *special;
    SpecialEndDisplay *display_special;
};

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
extern NUVEC g_unk02a10c68[256];
void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right);
void *NuScratchAlloc128(i32 size);
void NuMtxPreScale(NUMTX *m, NUVEC *s);
void AnimationDiagnosticNoOp(void);
NUVEC NuMtxGetScale(NUMTX *m);
void NuMtxToQuat(NUMTX *m, NUQUAT *out);
void NuQuatToMtx(NUQUAT *quat, NUMTX *out);
void NuVecMtxTransform(NUVEC *out, NUVEC *v, NUMTX *m);

// Stand-in for 0x006fd630 (lives in numainfilter_gen_unk.cpp): gives
// FUN_0072c870 its register convention.
static void NuQuatMulAligned(f32 *out, const f32 *parent, const f32 *rotation) {
    __m128 q = _mm_load_ps(rotation);
    __m128 p = _mm_load_ps(parent);
    __m128 a = q;
    __m128 b;
    __m128 c;
    __m128 d;
    __m128 lo0;
    __m128 lo1;
    __m128 hi1;
    __m128 sum;
    q = _mm_shuffle_ps(q, q, 0x1b);
    b = q;
    q = _mm_shuffle_ps(q, q, 0xb1);
    c = q;
    a = _mm_sub_ps(_mm_setzero_ps(), _mm_mul_ps(a, p));
    b = _mm_mul_ps(b, p);
    c = _mm_mul_ps(c, p);
    q = _mm_shuffle_ps(q, q, 0x1b);
    d = _mm_mul_ps(q, p);
    c = _mm_shuffle_ps(c, c, 0x36);
    d = _mm_shuffle_ps(d, d, 0x6c);
    b = _mm_shuffle_ps(b, b, 0xb4);
    lo0 = _mm_unpacklo_ps(d, a);
    d = _mm_unpackhi_ps(d, a);
    lo1 = _mm_unpacklo_ps(b, c);
    hi1 = _mm_unpackhi_ps(b, c);
    sum = _mm_add_ps(_mm_add_ps(_mm_movelh_ps(lo1, lo0), _mm_movehl_ps(lo0, lo1)), _mm_movelh_ps(hi1, d));
    _mm_store_ps(out, _mm_sub_ps(sum, _mm_movehl_ps(d, hi1)));
}

static __forceinline void NuMtxMirrorZ(NUMTX *matrix) {
    matrix->m02 = -matrix->m02;
    matrix->m12 = -matrix->m12;
    matrix->m20 = -matrix->m20;
    matrix->m21 = -matrix->m21;
    matrix->m23 = -matrix->m23;
    matrix->m32 = -matrix->m32;
}

struct Unk0072d640Anim {
    char pad0[0x34];
    unsigned char *node_flags;
};

struct Unk0072d640Vals {
    f32 translation[3];
    f32 rot[3];
    NUVEC scale;
};

struct Unk0072d640Ang {
    i32 x, y, z;
};

void NuMtxSetRotateXYZUnk(numtx_s *m, struct CutAngVec3 *angles);
void NuMtxPreScale(numtx_s *m, nuvec_s *s);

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

extern "C" void NuMtlUpdatePS(Mtl727b60 *material);

static inline void NuMtlUpdate(Mtl727b60 *material) {
    NuMtlUpdatePS(material);
    ++material->version;
}

struct Unk0072d730Clip {
    i32 material_count;
    i32 *material_ids;
};

struct Unk0072d730Display {
    char pad0[0xb0];
    Unk0072d730Clip *clip_objects;
};

struct Unk0072d730List {
    char pad0[0x50];
    Mtl727b60 **display_materials;
};

struct Unk0072d730Scene {
    char pad0[0x110];
    Unk0072d730List *display_list;
};

struct Unk0072d730Handle {
    Unk0072d730Scene *scene;
    void *special;
    Unk0072d730Display *display_special;
};

struct SetMtxM {
    f32 m[16];
};

struct SetMtxList {
    char p[0x76];
    u8 vis;
};

struct SetMtxScene {
    char p[0x110];
    SetMtxList *display_list;
};

struct SetMtxLegacy {
    char p[0x40];
    SetMtxM *matrix;
};

struct SetMtxDisplay {
    char p[0x40];
    SetMtxM draw_matrix;
    char p2[0xb8 - 0x80];
    u32 flags;
};

struct SetMtxSpecial {
    SetMtxScene *scene;
    SetMtxLegacy *special;
    SetMtxDisplay *display_special;
};

struct SetPosInstance {
    char pad0[0x30];
    f32 x, y, z;
};

struct SetPosLegacy {
    char pad0[0x40];
    SetPosInstance *instance;
};

struct SetPosDisplay {
    char pad0[0x70];
    f32 x, y, z;
    char pad1[0xb8 - 0x7c];
    u32 flags;
};

struct SetPosList {
    char pad0[0x76];
    u8 vis;
};

struct SetPosScene {
    char pad0[0x110];
    SetPosList *display_list;
};

struct SetPosSpecial {
    SetPosScene *scene;
    SetPosLegacy *special;
    SetPosDisplay *display_special;
};

struct vufnt_s;
typedef struct vufnt_s VUFNT;

void NuQFntMoveRS(void *stream, VUFNT *font, f32 x, f32 y, f32 z);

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

struct QFntDestroyView {
    char pad0[6];
    u8 flags;
    char pad1[0x39];
    char *material;
};

void NuMtlDestroy(struct MtlFlags *material);
void NuTexDestroy(int);

struct QFntLoadResult {
    char pad0[0x24];
    f32 scale;
};

extern char g_unk00e0e8f0[];
QFntLoadResult *FUN_0072db00(const char **path, i32 a, i32 b);

extern void *NuPtrBlockFix(void *block);
struct nunativetex_s;
i32 NuTexCreateNative(nunativetex_s *tex);
QFntLoadResult *NuQFntReadPS(void *a, i32 b, i32 c, i32 d, void *e, i32 f);

extern u8 *g_unk029ee864;
extern i32 g_unk029f189c;
extern i32 g_unk029f45f4;
struct NUMTL_PS;
#include "nudisplaylist_unk.h"
extern UnkAnimSceneList PCDisplaySceneList;
void NuMtlCreatePS(NUMTL_PS *mtl, i32 is_3d);
extern "C" void NuMtlUpdatePS(Mtl727b60 *material);

static void NuErrorUnk006fceb0(...) {
}

void Unk_HookUser_006fceb0_0072d980(void *p) {
    NuErrorUnk006fceb0(p);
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

struct QDesc {
    u32 flags;
    i32 diffuse_map_ids[1];
    char pad2[0x14 - 8];
    u32 diffuse_colours[1];
    char pad3[0x24 - 0x18];
    f32 default_scale;
    char pad4[0x13c - 0x28];
    u32 vertex_format;
    char pad5[0x1b8 - 0x140];
    u32 layer_flags;
    char pad6[0x208 - 0x1bc];
};

struct NUQFNT_RENDER_DATA {
    u32 colour;
    char pad0[0x50 - 4];
    f32 x_scale;
    f32 y_scale;
};

struct QFntW {
    char pad0[0x2c];
    f32 *x_scale;
    f32 *y_scale;
    char pad1[0x3c - 0x34];
    void *hdr;
    Mtl727b60 *material;
    u32 *color_abgr;
    NUQFNT_RENDER_DATA *platform_data;
};

struct QBuffer {
    u32 addr;
};
struct MtlColourView;
struct MtlShaderDescBlob;
void NuMtlSetShaderDesc(MtlColourView *mtl, MtlShaderDescBlob *src);

QFntLoadResult *NuQFntReadPS(void *font, i32 texture_id, i32 flags, i32 plane, void *buffer_in, i32 end);

__declspec(noinline) QFntLoadResult *FUN_0072db00(const char **path, i32 a, i32 b) {
    if (*path == NULL) {
        return NULL;
    }
    i32 *blk = (i32 *)NuPtrBlockFix((void *)*path);
    QFntLoadResult *font = (QFntLoadResult *)blk[0];
    i32 v = blk[1];
    char **pp = (char **)a;
    char *tex = *pp;
    *pp = tex + 0x80;
    *(i32 *)(tex + 0x74) = v;
    *(i32 *)(tex + 0x78) = 0x200000;
    i32 id = NuTexCreateNative((nunativetex_s *)tex);
    NuQFntReadPS(font, id, 4, 0, pp, b);
    return font;
}

extern i64 NuFileOpenSize(i32 id);

// Stand-in for 0x006fcec0 (lives in numainfilter_gen_unk.cpp): an empty
// report hook that clobbers nothing, so FUN_0072db50 keeps eax across it.
static void Unk_006fcec0(...) {
}

void Unk_HookUser_006fcec0(void *p) {
    Unk_006fcec0(p);
}

void NuVpGetPosition2(f32 *x, f32 *y);

extern NUVPCURRENT vpCurrent_29e3ae0;
extern i32 PS2_REZ_W;
extern i32 PS2_REZ_H;
extern i32 PS2_VREZ_W;
extern i32 PS2_VREZ_H;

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

struct QfGlyph {
    f32 u0, v0, u1, v1;
    u32 unk;
};

struct QfLegacy {
    char pad0[0xc];
    i16 height;
    char pad1[6];
    i16 baseline;
    i16 ic_gap;
    QfMtl *material;
    i32 glyph_count;
    u8 character_map[256];
    QfGlyph glyphs[256];
};

struct QfRender {
    u32 colour;
    f32 x, y, z;
    char pad[0x40];
    f32 x_scale, y_scale;
};

struct QfDim {
    i32 width;
    i32 height;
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

QfDim **g_unk00f829ac;
void Unk_006f01e0(QfMtl *mtl, i32 plane);
void _NuMtlUpdatePS(QfMtl *mtl);

#include "../numath/nuinline_fn_unk.h"

// The original calls this header static at every site in this TU.
static void NuPrim2DAddCLR(u32 c);

struct PrimMtl;
extern f32 nuqfnt_space_width;
void FUN_006ef3d0(i32 mode);
void FUN_006f5cc0(u32 primitive_type, u32 vertex_format, PrimMtl *material, struct DLMtx *world_matrix);
void FUN_006f5b20(u32 primitive_type, u32 vertex_format, PrimMtl *material);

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

void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);
void NuPrimFlushCount(void);
void NuPrimFlushCount2(void);

// from saga-pc nu2api/nu3d_includes.cpp (NuQFntPrintCharW)
// The font behind the opaque VUFNT. A cast to a QfVufnt local would add a
// symbol and change the order of the float operands.
struct vufnt_s : QfVufnt {};

extern i32 g_unk009a6ea8;
extern NUMTX g_unk02a11868;
extern NUMTX g_unk02a118a8;
extern NUMTX g_unk009a6f10;

NUMTX *NuCameraGetViewMtx(void);

extern "C" void NuVecNorm(NUVEC *out, NUVEC *input);

void NuMtxGetTranslation(NUMTX *matrix, NUVEC *translation);

NUMTX *NuCameraGetMtx(void);

extern "C" void NuVecCross(nuvec_s *out, const nuvec_s *left, const nuvec_s *right);

#include "nucamera.h"

void RenderPostViewportReset(void);

struct SCREENGRAB_TILE_PARAMS {
    i8 channels[4];
    u16 width; // 0x4
};

// The BMP headers, as in wingdi.h.
#pragma pack(push, 2)

struct ScreenGrabBmpFileHeader {
    u16 bfType;
    u32 bfSize;
    u16 bfReserved1;
    u16 bfReserved2;
    u32 bfOffBits;
};

#pragma pack(pop)

struct ScreenGrabBmpInfoHeader {
    u32 biSize;
    i32 biWidth;
    i32 biHeight;
    u16 biPlanes;
    u16 biBitCount;
    u32 biCompression;
    u32 biSizeImage;
    i32 biXPelsPerMeter;
    i32 biYPelsPerMeter;
    u32 biClrUsed;
    u32 biClrImportant;
};

extern "C" i32 dump_state;
extern i32 NuRndrDoingScreenGrab;

float NuFmod(float a, float b);
__int64 NuFileSize(char *filepath);
int NuFileWrite(int file, void *data, int size);
__int64 NuFileSeek(int file, __int64 offset, int whence);
void Unk_006ed650(SCREENGRAB_TILE_PARAMS *params, i32 tiles, f32 b, f32 a, f32 c);
void Unk_006ed660(SCREENGRAB_TILE_PARAMS *params);
void Unk_ClearOut_006ed670(i32 *out);
void Unk_006ed680(i32 *out);
void NuVpSetRegions(f32 source_x, f32 source_y, f32 source_right, f32 source_bottom, f32 dest_x, f32 dest_y, f32 dest_right,
                    f32 dest_bottom);

struct NUVISIOCTREENODE {
    NUVEC minimum;
    u32 pad0c;
    NUVEC maximum;
    u32 pad1c;
    NUVISIOCTREENODE *children[8];
    i32 child_count;
    i32 inside_count;       // 0x44
    i32 *inside_instances;  // 0x48
    i32 partial_count;      // 0x4c
    i32 *partial_instances; // 0x50
    i32 pad54;
    f32 far_clip;
};

struct OCTREE_STACK_ENTRY {
    NUVISIOCTREENODE *node;
    i32 next_child;
};

extern i32 OctreeDrawBounds;
i32 FUN_00715be0(NUVEC *, NUVEC *, NUMTX *, f32, i32, f32 *);

void NuRndrBoundingBox(NUVEC *, NUVEC *, NUMTX *, u32);

#include "../numath/nutrig_unk.h"

struct Unk0072fd50Octree {
    NUVISIOCTREENODE *root;
};

struct Unk0072fd50Result {
    i32 instance_count;        // 0x00
    Unk0072fd50Octree *octree; // 0x04
    char pad8[0x20 - 8];
    u8 *clip_results; // 0x20
    u32 pad24;
    u32 flags; // 0x28
};

extern i32 do_octree;

void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right);
extern f32 g_unk009a6ecc;
extern NUMTX g_unk009a7090;

struct Unk0072fd90Cam {
    NUMTX mtx;
    f32 f40;
    f32 f44;
    f32 f48;
    f32 f4c;
    f32 f50;
    f32 f54;
    f32 f58;
    char pad5c[4];
    NUVEC scale;
};

extern f32 g_unk02a11910[16];

struct Unk0072ffc0Occlusion {
    u8 initialized;
    u8 enabled;
    char pad2[0x152];

    struct Set {
        char pad0[0x14];
        u8 queries_prepared;
    } *current_set;
};

void Unk_006edfe0(void);
void NuVpUpdate(void);
void FUN_006239f0(NUMTX *m, NUMTX *m0);
void NuMtxInv(NUMTX *m, NUMTX *m0);
void NuMtxMul(NUMTX *m, NUMTX *m0, NUMTX *m1);
void NuMtxSetPerspectiveUnk(f32 *m, f32 fov, f32 aspect, f32 n, f32 f);
void NuMtxSetOrthoUnk(f32 *m, f32 a, f32 b, f32 n, f32 f);
NUMTX *NuMtxMulH(NUMTX *dst, const NUMTX *a, const NUMTX *b);
void FUN_00715310();
int Unk_ReturnZero_006edfd0(void);
i32 NuRndrSetSpecularLightPS(const NUVEC *direction, const NUVEC4 *intensity);
void FUN_006eb340(void);
extern NUMTX g_unk009a6f10;
extern NUMTX g_unk009a6f90;
extern numtx_s vpc_sci_mtx;
extern numtx_s vpc_vport_mtx;
extern NUMTX g_unk009a70d0;
extern NUMTX g_unk009a7110;
extern NUMTX g_unk009a7150;
extern NUMTX NuCameraScalingTemplate;

struct nucamerareflect_s { // size 0x84, as in nucamera_gen.cpp
    u32 unknown_00;
    NUMTX mtx; // 0x04
    u32 unknown_44[16];
};

extern nucamerareflect_s global_reflect;
extern i32 g_unk029f3fb0;
extern i32 g_unk029f3fbc;
extern i32 g_unk029f3fc0;
extern f32 zx;
extern f32 g_unk029e3c6c;
extern f32 g_unk029edc9c;
extern i32 g_unk009a1e48;
extern i32 g_unk009a1e4c;
extern i32 g_unk00fb4ba8;
extern i32 g_unk00fb4bbc;
struct OcclusionManager;
extern OcclusionManager g_OcclusionManager;

f32 NuVecDot(NUVEC *a, NUVEC *b);

struct TbView;
TbView *g_timeBarTable[16];
extern i32 g_nuTimeBarEnabled;
static Mtl727b60 *g_unk029f3fdc = 0;

struct TbView {
    i32 uses_buffer;
    i32 slot_count;
    i32 *a[8];
    i32 visible;
};

extern i32 g_timeBarEngineColours[10];
extern i32 g_timeBarDefaultColours[16];

#define TB_ALIGN(x) (((x) + 3) & ~3)
#define TB_FILE SOURCE_DIR "\\nu2api\\nu3d\\nutimebar_gen.cpp"

// Stand-in for 0x007173c0 (lives in nuportal_unk.cpp): gives NuTimeBarInitEx
// its register convention.
static i32 CreateTimeBar(VARIPTR *buffer, VARIPTR unused, i32 *colours, i32 slot_count) {
    TbView *timebar;
    i32 set;
    i32 i;

    if (buffer != NULL) {
        timebar = (TbView *)TB_ALIGN(buffer->addr);
        buffer->addr = TB_ALIGN(buffer->addr) + 0x2c;
        memset(timebar, 0, 0x2c);
        timebar->a[0] = (i32 *)TB_ALIGN(buffer->addr);
        buffer->addr = TB_ALIGN(buffer->addr) + slot_count * 4;
        timebar->a[1] = (i32 *)TB_ALIGN(buffer->addr);
        buffer->addr = TB_ALIGN(buffer->addr) + slot_count * 4;
        timebar->a[2] = (i32 *)TB_ALIGN(buffer->addr);
        buffer->addr = TB_ALIGN(buffer->addr) + slot_count * 8;
        timebar->a[3] = (i32 *)TB_ALIGN(buffer->addr);
        buffer->addr = TB_ALIGN(buffer->addr) + slot_count * 4;
        timebar->a[4] = (i32 *)TB_ALIGN(buffer->addr);
        buffer->addr = TB_ALIGN(buffer->addr) + slot_count * 4;
        timebar->a[5] = (i32 *)TB_ALIGN(buffer->addr);
        buffer->addr = TB_ALIGN(buffer->addr) + slot_count * 4;
        timebar->a[6] = (i32 *)TB_ALIGN(buffer->addr);
        buffer->addr = TB_ALIGN(buffer->addr) + slot_count * 4;
        timebar->a[7] = (i32 *)TB_ALIGN(buffer->addr);
        buffer->addr = TB_ALIGN(buffer->addr) + slot_count * 4;
        timebar->uses_buffer = 1;
    } else {
        timebar = (TbView *)NuMemAllocFn(0x2c, TB_FILE, 0xf0);
        memset(timebar, 0, 0x2c);
        timebar->a[0] = (i32 *)NuMemAllocFn(slot_count * 4, TB_FILE, 0xf3);
        timebar->a[1] = (i32 *)NuMemAllocFn(slot_count * 4, TB_FILE, 0xf4);
        timebar->a[2] = (i32 *)NuMemAllocFn(slot_count * 8, TB_FILE, 0xf5);
        timebar->a[3] = (i32 *)NuMemAllocFn(slot_count * 4, TB_FILE, 0xf6);
        timebar->a[4] = (i32 *)NuMemAllocFn(slot_count * 4, TB_FILE, 0xf7);
        timebar->a[5] = (i32 *)NuMemAllocFn(slot_count * 4, TB_FILE, 0xf8);
        timebar->a[6] = (i32 *)NuMemAllocFn(slot_count * 4, TB_FILE, 0xf9);
        timebar->a[7] = (i32 *)NuMemAllocFn(slot_count * 4, TB_FILE, 0xfa);
        timebar->uses_buffer = 0;
    }
    memset(timebar->a[0], 0, slot_count * 4);
    memset(timebar->a[1], 0, slot_count * 4);
    memset(timebar->a[2], 0, slot_count * 4);
    memset(timebar->a[3], 0, slot_count * 4);
    memset(timebar->a[4], 0, slot_count * 4);
    memset(timebar->a[5], 0, slot_count * 4);
    memset(timebar->a[6], 0, slot_count * 4);
    memset(timebar->a[7], 0, slot_count * 4);
    for (i = 0; i < 16; i++) {
        if (g_timeBarTable[i] == NULL) {
            g_timeBarTable[i] = timebar;
            set = i - 1;
            goto found;
        }
    }
    AnimationDiagnosticNoOp();
    set = 0;
found:
    if (colours != NULL) {
        memcpy(timebar->a[5], colours, slot_count * 4);
    } else if (set == -1) {
        memcpy(timebar->a[5], g_timeBarEngineColours, slot_count * 4);
    } else {
        memcpy(timebar->a[5], g_timeBarDefaultColours, slot_count * 4);
    }
    timebar->slot_count = slot_count;
    timebar->visible = set > 0;
    return set;
}

extern u8 CurveGroupMasks[4];
extern i32 MaxAnimJoints;
extern Unk029f3eecHook g_unk029f3eec;
extern ANI3_BUFFER *globalbuffer;
extern void (*JointProcAnimFn)(Unk0072e970Buf *, Unk0072e970Obj *, void *, void *);
extern int NumQuatPushes;
extern int special_debug;

u8 CurveGroupMasks[4] = {2, 1, 8};
i32 MaxAnimJoints = 0;
Unk029f3eecHook g_unk029f3eec = {0};
ANI3_BUFFER *globalbuffer = 0;
void (*JointProcAnimFn)(Unk0072e970Buf *, Unk0072e970Obj *, void *, void *) = 0;
int NumQuatPushes = 0;
int special_debug = 0;
