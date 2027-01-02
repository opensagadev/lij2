// from saga-pc nu2api/nu3d_includes.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
#include <stdarg.h>
struct numtx_s;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

void NuVecMtxTransform(struct nuvec_s *, struct nuvec_s *, struct numtx_s *);
typedef void (*NuVecMtxTransform_fn)(NUVEC *dst, const NUVEC *src, const struct numtx_s *matrix);

typedef struct NUVEC4 {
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
} NUVEC4;

struct NUVEC4;
typedef struct VuVec VuVec;
static void VuVecSet(VuVec *output, f32 x, f32 y, f32 z, f32 w);

struct __declspec(align(16)) VuVec : NUVEC4 { // size 0x10

    VuVec();

    VuVec(f32 x, f32 y, f32 z, f32 w);

    VuVec(const VuVec *v);

    VuVec(const NUVEC4 &v);

    VuVec &SetPoint(const NUVEC &v);
    VuVec &SetPoint(const NUVEC *v);
    VuVec &Set(const VuVec &v);
    void SetXYZW(f32 new_x, f32 new_y, f32 new_z, f32 new_w);
    void NormaliseXYZ();
    f32 LengthSq() const;
    void Cross(const VuVec &a, const VuVec &b);
    f32 Dot(const VuVec &other) const;
    void Transform(VuVec *out, const struct numtx_s *matrix) const;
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

struct nuquat_s;

typedef struct numtx_s { // size 0x40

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

        NUVEC4 rows[4];
    }; // 0x00
} NUMTX;

void NuMtxPreScaleVU0(NUMTX *matrix, NUVEC *scale);
void NuMtxToQuat(NUMTX *matrix, struct nuquat_s *out);
extern "C" NUVEC saga_fn_NuMtxGetScale(NUMTX *matrix);
extern "C" NUMTX vumtx_identity;

static void NuError(const char *format, ...) {
}

static void VuVecSet(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

inline VuVec::VuVec(f32 x, f32 y, f32 z, f32 w) {
    VuVecSet(this, x, y, z, w);
}

typedef struct nuquat_s { // size 0x10
    f32 x;                // 0x0
    f32 y;                // 0x4
    f32 z;                // 0x8
    f32 w;                // 0xc
} NUQUAT;

void NuQuatToMtx(NUQUAT *quat, struct numtx_s *out);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#define ANI3_NODE_ROTATION 0x1
#define ANI3_NODE_TRANSLATION 0x2
#define ANI3_NODE_SCALE 0x8
#define ANI3_NODE_SCALE_COMPENSATE 0x10
#define ANI3_NODE_ROOT_UNSCALED 0x40

typedef struct ANI3_HEADER {
    u8 pad00[0x4];
    u16 node_count; // 0x4
    u8 pad06[0x16];
    f32 minimum; // 0x1c
    f32 scale;   // 0x20
    u8 pad24[0x4];
    i16 *constants; // 0x28
    u8 pad2c[0x8];
    u8 *node_flags; // 0x34
    u8 pad38[0x4];
} ANI3_HEADER;

typedef struct ANI3_JOINT {
    u8 pad00[0x4];
    // size 0x30
    NUVEC4 translation;
    NUVEC4 rotation; // 0x14
    NUVEC4 scale;    // 0x24
} ANI3_JOINT;

typedef struct ANI3_BUFFER {
    u8 pad00[0x1f7c];
    // size 0x10
    i32 joint_count;
    u8 pad1f80[0x4];

    union { // size 0x4
        ANI3_JOINT *joints;
        f32 *animation_values;
    }; // 0x8

    u8 *joint_flags; // 0x1f88
} ANI3_BUFFER;

typedef void (*ANI3_ROOT_CALLBACK)(NUMTX *, void *, NUVEC *, NUVEC *, NUVEC *, f32);
typedef void (*ANI3_EVAL_CALLBACK)(NUMTX *, void *, NUQUAT *);

typedef struct NUHGOBJ_EVAL_JOINT {
    u8 pad00[0x1f7c];
    // size 0x60
    NUMTX bind_matrix;
    NUVEC pivot; // 0x1fbc
    u8 pad1fc8[0x4];
    u8 parent_index; // 0x1fcc
    u8 flags;        // 0x1fcd
    u8 pad1fce[0x2];
} NUHGOBJ_EVAL_JOINT;

typedef struct NUHGOBJ_EVAL {
    u8 pad00[0x170];
    i32 joint_count;            // 0x170
    NUHGOBJ_EVAL_JOINT *joints; // 0x174
    u8 pad178[0x8];
    i32 joint_override_map_count; // 0x180
    u8 *joint_override_map;       // 0x184
    u8 pad188[0x3c];
} NUHGOBJ_EVAL;

struct NUHGOBJ_EVAL;
struct ANI3_HEADER;
#pragma pack(push, 1)
#pragma pack(pop)

struct VuVec;
struct VuMtx;
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct VuMtx VuMtx;

struct __declspec(align(16)) VuMtx { // size 0x40

    NUMTX matrix; // 0x00
    VuMtx();

    NUMTX *GetMtx();

    VuMtx(const NUMTX *other);

    VuMtx(const NUMTX &other);

    VuMtx &Set(const NUMTX *other);
    VuMtx &operator=(const NUMTX &other);
    void SetTranslation(const VuVec &translation);

    VuVec &GetRow(i32 row);

    VuVec &operator[](i32 row);

    VuMtx operator*(const VuMtx &other) const;
    VuVec GetColumn(i32 column) const;
    void SetScale(const VuVec &scale);
};

inline VuVec::VuVec() {
}

extern "C" ANI3_EVAL_CALLBACK AnimBuffEvalCB;
extern "C" void **AnimBuffEvalData;
extern "C" i32 *AnimBuffEvalJoint;
extern "C" ANI3_BUFFER *globalbuffer;
extern "C" void NuAnimBuffEvaluate_3_QuatB(NUMTX *, ANI3_BUFFER *, NUHGOBJ_EVAL *, NUMTX *, ANI3_HEADER *, ANI3_ROOT_CALLBACK, NUVEC *,
                                           void *);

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

extern "C" void *NuScratchAlloc32(i32);
extern "C" void NuScratchRelease(void);

static void saga_fn_NuQuatMulAligned(NUQUAT *out, const NUQUAT *parent, const NUQUAT *rotation) {
    __m128 p = _mm_load_ps(&parent->x);
    __m128 q = _mm_load_ps(&rotation->x);
    __m128 a = _mm_mul_ps(q, p);
    q = _mm_shuffle_ps(q, q, 0x1b);
    __m128 b = _mm_mul_ps(q, p);
    q = _mm_shuffle_ps(q, q, 0xb1);
    __m128 c = _mm_mul_ps(q, p);
    a = _mm_sub_ps(_mm_setzero_ps(), a);
    q = _mm_shuffle_ps(q, q, 0x1b);
    __m128 d = _mm_mul_ps(q, p);
    c = _mm_shuffle_ps(c, c, 0x36);
    d = _mm_shuffle_ps(d, d, 0x6c);
    b = _mm_shuffle_ps(b, b, 0xb4);
    __m128 t0 = _mm_unpacklo_ps(b, c);
    __m128 t1 = _mm_unpacklo_ps(d, a);
    b = _mm_unpackhi_ps(b, c);
    d = _mm_unpackhi_ps(d, a);
    c = _mm_movelh_ps(b, d);
    a = _mm_movelh_ps(t0, t1);
    a = _mm_add_ps(a, _mm_movehl_ps(t1, t0));
    a = _mm_add_ps(a, c);
    d = _mm_movehl_ps(d, b);
    _mm_store_ps(&out->x, _mm_sub_ps(a, d));
}

static inline void NuMtxCopyElements(NUMTX *destination, const NUMTX *source);

static inline void NuMtxSetIdentityInline(VuMtx *matrix) {
    NuMtxCopyElements((NUMTX *)matrix, &vumtx_identity);
}

static inline void NuMtxSetIdentityInline(NUMTX *matrix) {
    NuMtxCopyElements(matrix, &vumtx_identity);
}

static inline void NuMtxCopyElements(NUMTX *destination, const NUMTX *source) {
    destination->m00 = source->m00;
    destination->m01 = source->m01;
    destination->m02 = source->m02;
    destination->m03 = source->m03;
    destination->m10 = source->m10;
    destination->m11 = source->m11;
    destination->m12 = source->m12;
    destination->m13 = source->m13;
    destination->m20 = source->m20;
    destination->m21 = source->m21;
    destination->m22 = source->m22;
    destination->m23 = source->m23;
    destination->m30 = source->m30;
    destination->m31 = source->m31;
    destination->m32 = source->m32;
    destination->m33 = source->m33;
}

inline VuVec::VuVec(const VuVec *v) {
    x = v->x;
    y = v->y;
    z = v->z;
    w = v->w;
}

inline VuVec::VuVec(const NUVEC4 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    w = v.w;
}

inline VuMtx::VuMtx() {
}

inline VuMtx::VuMtx(const NUMTX &other) : matrix(other) {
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

extern "C" void NuAnimBuffEvaluate_3_QuatB(NUMTX *base, ANI3_BUFFER *buffer, NUHGOBJ_EVAL *object, NUMTX *matrices, ANI3_HEADER *animation,
                                           ANI3_ROOT_CALLBACK root_fn, NUVEC *root_translation, void *root_data) {
    void *callback_data[256];
    NUQUAT *quaternions;
    NUQUAT *rotation;
    __declspec(align(16)) NUQUAT identity;
    NUVEC *scales;
    NUVEC *scale;
    NUVEC *parent_scale;
    NUVEC root_scale;
    NUVEC root_values;
    ANI3_JOINT *joint;
    NUMTX *matrix;
    i32 count;
    i32 index;
    i32 parent;
    u8 flags;
    ANI3_BUFFER *evaluated;
    u8 *joint_flags;
    NUHGOBJ_EVAL_JOINT *nodes;

    count = object->joint_count;
    if (animation->node_count < count) {
        count = animation->node_count;
    }
    quaternions = (NUQUAT *)NuScratchAlloc32((count + 1) * sizeof(NUQUAT));
    scales = (NUVEC *)NuScratchAlloc32(count * sizeof(NUVEC));
    if (quaternions == NULL || scales == NULL) {
        NuError(__FUNCTION__);
    }
    identity.x = identity.y = identity.z = 0.0f;
    quaternions = (NUQUAT *)(((u32)quaternions + 15u) & ~15u);
    rotation = quaternions;
    identity.w = 1.0f;
    evaluated = buffer != NULL ? buffer : globalbuffer;
    if (AnimBuffEvalData != NULL && AnimBuffEvalJoint != NULL) {
        memset(callback_data, 0, object->joint_count * sizeof(void *));
        for (index = 0; AnimBuffEvalData[index] != NULL; ++index) {
            if (AnimBuffEvalJoint[index] >= 0 && AnimBuffEvalJoint[index] < object->joint_override_map_count) {
                parent = object->joint_override_map[AnimBuffEvalJoint[index]];
                if (parent != 255) {
                    callback_data[parent] = AnimBuffEvalData[index];
                }
            }
        }
    }
    if (base != NULL) {
        root_scale = saga_fn_NuMtxGetScale(base);
        NuMtxToQuat(base, &quaternions[255]);
    } else {
        root_scale.x = root_scale.y = root_scale.z = 1.0f;
        quaternions[255] = identity;
    }
    matrix = matrices;
    joint = evaluated->joints;
    nodes = object->joints;
    scale = scales;
    root_values.x = root_values.y = root_values.z = 0.0f;
    joint_flags = evaluated->joint_flags;
    for (index = 0; index < count; ++index, ++matrix, ++scale, ++rotation, ++nodes, ++joint) {
        parent = nodes->parent_index;
        flags = *joint_flags++;
        if ((flags & ANI3_NODE_ROTATION) != 0) {
            *rotation = *(NUQUAT *)&joint->rotation;
        } else {
            *rotation = identity;
        }
        if (parent != 255) {
            saga_fn_NuQuatMulAligned(rotation, &quaternions[parent], rotation);
            parent_scale = &root_scale;
        } else {
            parent_scale = &scales[255];
        }
        NuQuatToMtx(rotation, matrix);
        if ((flags & ANI3_NODE_SCALE) != 0) {
            scale->x = joint->scale.x * parent_scale->x;
            scale->y = parent_scale->y * joint->scale.y;
            scale->z = parent_scale->z * joint->scale.z;
            NuMtxPreScaleVU0(matrix, scale);
        } else {
            *scale = *parent_scale;
        }
        if ((flags & ANI3_NODE_SCALE_COMPENSATE) != 0) {
            scale->x = scale->y = scale->z = 1.0f;
        }
        if ((flags & ANI3_NODE_TRANSLATION) != 0) {
            root_values.x = joint->translation.x;
            root_values.y = joint->translation.y;
            root_values.z = -joint->translation.z;
            if (parent != 255) {
                ((NuVecMtxTransform_fn)NuVecMtxTransform)(&matrix->translation, &joint->translation.xyz, &matrices[parent]);
            } else if (base != NULL) {
                ((NuVecMtxTransform_fn)NuVecMtxTransform)(&matrix->translation, &joint->translation.xyz, base);
            } else {
                matrix->translation = joint->translation.xyz;
            }
        } else if (parent != 255) {
            matrix->m30 = matrices[parent].m30;
            matrix->m31 = matrices[parent].m31;
            matrix->m32 = matrices[parent].m32;
            matrix->m33 = matrices[parent].m33;
        } else if (base != NULL) {
            matrix->m30 = base->m30;
            matrix->m31 = base->m31;
            matrix->m32 = base->m32;
            matrix->m33 = base->m33;
        }
        if (parent == 255) {
            if (root_fn != NULL) {
                root_fn(matrix, root_data, &root_values, &root_values, root_translation, 0.0f);
                root_fn = NULL;
            }
            if ((flags & ANI3_NODE_ROOT_UNSCALED) != 0) {
                scale->x = scale->y = scale->z = 1.0f;
            }
        }
        if (AnimBuffEvalCB != NULL && callback_data[index] != NULL) {
            AnimBuffEvalCB(matrix, callback_data[index], rotation);
        }
    }
    matrix -= count;
    for (index = 0; index < count; ++index, ++matrix) {
        matrix->m02 = -matrix->m02;
        matrix->m12 = -matrix->m12;
        matrix->m20 = -matrix->m20;
        matrix->m21 = -matrix->m21;
        matrix->m23 = -matrix->m23;
        matrix->m32 = -matrix->m32;
    }
    for (; index < object->joint_count; ++index, ++matrix) {
        NuMtxSetIdentityInline(matrix);
    }
    AnimBuffEvalCB = NULL;
    AnimBuffEvalData = NULL;
    AnimBuffEvalJoint = NULL;
    NuScratchRelease();
    NuScratchRelease();
}
