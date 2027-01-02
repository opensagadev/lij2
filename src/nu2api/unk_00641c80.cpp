// from saga-pc nu2api/nu3d_includes.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>
#include <stdarg.h>
struct PCCurveBlock;
typedef i32 NUANG;
#define PC_NUANG_PER_RADIAN 10430.3779296875
struct numtx_s;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

extern "C" void NuVecSub(NUVEC *dst, NUVEC *a, NUVEC *b);
extern "C" void NuVecMtxRotate(NUVEC *dst, NUVEC *src, struct numtx_s *matrix);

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

typedef struct NUANGVEC {
    // size 0xc
    NUANG x;
    NUANG y; // 0x4
    NUANG z; // 0x8
} NUANGVEC;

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

extern "C" void NuMtxSetIdentity(NUMTX *matrix);
extern "C" void saga_fn_NuMtxSetRotateXYZVU0(NUMTX *matrix, struct NUANGVEC *angles);
extern "C" void NuMtxPreScaleVU0(NUMTX *matrix, NUVEC *scale);
extern "C" void NuMtxTranslate(NUMTX *matrix, NUVEC *translation);
extern "C" void saga_fn_NuMtxPreTranslate(NUMTX *matrix, NUVEC *translation);

void NuMtxSetRotateXYZUnk(struct numtx_s *, struct CutAngVec3 *);
typedef void (*NuMtxSetRotateXYZUnk_fn)(NUMTX *, NUMTX *, NUMTX *);

void NuMtxScale(NUMTX *, NUVEC *);

static inline void NuVecZero(NUVEC *v) {
    v->x = v->y = v->z = 0.0f;
}

static inline void NuMtxFlipZ(NUMTX *matrix) {
    matrix->m02 = -matrix->m02;
    matrix->m12 = -matrix->m12;
    matrix->m20 = -matrix->m20;
    matrix->m21 = -matrix->m21;
    matrix->m23 = -matrix->m23;
    matrix->m32 = -matrix->m32;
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

union DWA_CURVE_CELL;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)

typedef struct NUHGOBJ_JOINT_OVERRIDE {
    // size 0x34
    NUVEC rotation;
    NUVEC translation;   // 0xc
    NUVEC scale;         // 0x18
    i16 rotation_max[3]; // 0x24
    i16 rotation_min[3]; // 0x2a
    u8 pad30;
    u8 flags; // 0x31
    u8 pad32[0x2];
} NUHGOBJ_JOINT_OVERRIDE;

#define NUJOINT_OVERRIDE_ROTATE 0x1
#define NUJOINT_OVERRIDE_TRANSLATE 0x2
#define NUJOINT_OVERRIDE_SCALE 0x4
#define NUJOINT_OVERRIDE_LIMIT_X 0x8
#define NUJOINT_OVERRIDE_LIMIT_Y 0x10
#define NUJOINT_OVERRIDE_LIMIT_Z 0x20
#define ANI3_NODE_ROTATION 0x1
#define ANI3_NODE_SCALE 0x8
#define ANI3_NODE_SCALE_COMPENSATE 0x10
#define ANI3_NODE_BIND_ROTATION 0x20

typedef union DWA_CURVE_CELL { // size 0x4
    f32 constant;
    struct PCCurveBlock *encoded;
} DWA_CURVE_CELL;

typedef struct NUANIM_TIME2 {
    // size 0x18
    f32 time;
    u8 pad04[0x14];
} NUANIM_TIME2;

typedef struct NUANIM_LEGACY_CURVE {
    u8 pad00[0xc];
    u32 flags; // 0xc
} NUANIM_LEGACY_CURVE;

typedef struct NUANIM_LEGACY_SET {
    // size 0x10
    u32 flags;
    f32 *constants;               // 0x4
    NUANIM_LEGACY_CURVE **curves; // 0x8
    u8 pad0c[0x4];
} NUANIM_LEGACY_SET;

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

#pragma pack(push, 1)
#pragma pack(pop)

struct VuVec;
#pragma pack(push, 1)
#pragma pack(pop)

struct NUANIM_TIME2;

void PCBuildLegacySkeletalJoint(DWA_CURVE_CELL *, i8 *, u8, NUANIM_TIME2 *, NUHGOBJ_EVAL_JOINT *, NUVEC *, NUVEC *, NUMTX *,
                                NUHGOBJ_JOINT_OVERRIDE *, NUVEC *, NUVEC *);

inline VuVec::VuVec() {
}

f32 NuAnimCurve2CalcValEx(DWA_CURVE_CELL *, NUANIM_TIME2 *, u32);
f32 NuAnimCurveCalcVal2(NUANIM_LEGACY_CURVE *, NUANIM_TIME2 *);

void NuAnimCurveSetApplyBlendToJoint2(NUANIM_LEGACY_SET *, NUANIM_TIME2 *, NUANIM_LEGACY_SET *, NUANIM_TIME2 *, f32, NUHGOBJ_EVAL_JOINT *,
                                      NUVEC *, NUVEC *, NUMTX *, NUHGOBJ_JOINT_OVERRIDE *);

#define PC_LEGACY_LIMIT_ANGLE(destination, maximum, minimum)                                                                               \
    do {                                                                                                                                   \
        (destination) = (i32)((u32)(destination) & 0xffff);                                                                                \
        if ((destination) >= 0x8000)                                                                                                       \
            (destination) -= 0x10000;                                                                                                      \
        if ((destination) > (maximum))                                                                                                     \
            (destination) = (maximum);                                                                                                     \
        else if ((destination) < (minimum))                                                                                                \
            (destination) = (minimum);                                                                                                     \
    } while (0)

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

inline VuVec::VuVec(const NUVEC4 &v) {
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

f32 NuAnimCurveCalcVal2(NUANIM_LEGACY_CURVE *curve, NUANIM_TIME2 *time);
f32 NuAnimCurve2CalcValEx(DWA_CURVE_CELL *curve, NUANIM_TIME2 *time, u32 format);

void NuAnimCurveSetApplyBlendToJoint2(NUANIM_LEGACY_SET *first, NUANIM_TIME2 *first_time, NUANIM_LEGACY_SET *second,
                                      NUANIM_TIME2 *second_time, f32 blend, NUHGOBJ_EVAL_JOINT *joint, NUVEC *scale, NUVEC *parent_scale,
                                      NUMTX *matrix, NUHGOBJ_JOINT_OVERRIDE *override_anim) {
    f32 inverse_blend = 1.0f - blend;
    u8 flags = override_anim ? override_anim->flags : 0;
    NUANGVEC angles;
    f32 r[3];
    f32 r0[3];
    f32 r1[3];
    f32 s0[3];
    f32 s1[3];
    NUVEC translation;
    NUVEC negative_pivot;
    i32 component;
    if ((first->flags & ANI3_NODE_ROTATION) || (second->flags & ANI3_NODE_ROTATION) || (flags & NUJOINT_OVERRIDE_ROTATE)) {
        for (component = 3; component <= 5; ++component) {
            if (first->curves[component] != NULL) {
                r0[component - 3] = NuAnimCurveCalcVal2(first->curves[component], first_time);
            } else {
                r0[component - 3] = first->constants[component];
            }
            if (second->curves[component] != NULL) {
                r1[component - 3] = NuAnimCurveCalcVal2(second->curves[component], second_time);
            } else {
                r1[component - 3] = second->constants[component];
            }
        }
        r0[0] -= ((f64)r0[0] - r1[0] > 3.1415927410125732) * 6.2831854820251465;
        r1[0] -= ((f64)r1[0] - r0[0] > 3.1415927410125732) * 6.2831854820251465;
        r0[1] -= ((f64)r0[1] - r1[1] > 3.1415927410125732) * 6.2831854820251465;
        r1[1] -= ((f64)r1[1] - r0[1] > 3.1415927410125732) * 6.2831854820251465;
        r0[2] -= ((f64)r0[2] - r1[2] > 3.1415927410125732) * 6.2831854820251465;
        r1[2] -= ((f64)r1[2] - r0[2] > 3.1415927410125732) * 6.2831854820251465;
        r[0] = r0[0] * inverse_blend + r1[0] * blend;
        r[1] = r0[1] * inverse_blend + r1[1] * blend;
        r[2] = r0[2] * inverse_blend + r1[2] * blend;
        if (flags & NUJOINT_OVERRIDE_ROTATE) {
            r[0] += override_anim->rotation.x;
            r[1] += override_anim->rotation.y;
            r[2] += override_anim->rotation.z;
            angles.x = (i32)(r[0] * PC_NUANG_PER_RADIAN);
            angles.y = (i32)(r[1] * PC_NUANG_PER_RADIAN);
            angles.z = (i32)(r[2] * PC_NUANG_PER_RADIAN);
            if (flags & NUJOINT_OVERRIDE_LIMIT_X) {
                angles.x &= 0xffff;
                if (angles.x >= 32768) {
                    angles.x -= 65536;
                }
                if (angles.x > override_anim->rotation_max[0]) {
                    angles.x = override_anim->rotation_max[0];
                } else if (angles.x < override_anim->rotation_min[0]) {
                    angles.x = override_anim->rotation_min[0];
                }
            }
            if (flags & NUJOINT_OVERRIDE_LIMIT_Y) {
                angles.y &= 0xffff;
                if (angles.y >= 32768) {
                    angles.y -= 65536;
                }
                if (angles.y > override_anim->rotation_max[1]) {
                    angles.y = override_anim->rotation_max[1];
                } else if (angles.y < override_anim->rotation_min[1]) {
                    angles.y = override_anim->rotation_min[1];
                }
            }
            if (flags & NUJOINT_OVERRIDE_LIMIT_Z) {
                angles.z &= 0xffff;
                if (angles.z >= 32768) {
                    angles.z -= 65536;
                }
                if (angles.z > override_anim->rotation_max[2]) {
                    angles.z = override_anim->rotation_max[2];
                } else if (angles.z < override_anim->rotation_min[2]) {
                    angles.z = override_anim->rotation_min[2];
                }
            }
        } else {
            angles.x = (i32)(r[0] * PC_NUANG_PER_RADIAN);
            angles.y = (i32)(r[1] * PC_NUANG_PER_RADIAN);
            angles.z = (i32)(r[2] * PC_NUANG_PER_RADIAN);
        }
        saga_fn_NuMtxSetRotateXYZVU0(matrix, &angles);
    } else {
        NuMtxSetIdentity(matrix);
    }
    if ((first->flags & ANI3_NODE_BIND_ROTATION) || (second->flags & ANI3_NODE_BIND_ROTATION)) {
        ((NuMtxSetRotateXYZUnk_fn)NuMtxSetRotateXYZUnk)(matrix, matrix, &joint->bind_matrix);
    }
    if ((first->flags & ANI3_NODE_SCALE) || (second->flags & ANI3_NODE_SCALE) || (flags & NUJOINT_OVERRIDE_SCALE)) {
        for (component = 6; component <= 8; ++component) {
            if (first->curves[component] != NULL) {
                s0[component - 6] = NuAnimCurveCalcVal2(first->curves[component], first_time);
            } else {
                s0[component - 6] = first->constants[component];
            }
            if (second->curves[component] != NULL) {
                s1[component - 6] = NuAnimCurveCalcVal2(second->curves[component], second_time);
            } else {
                s1[component - 6] = second->constants[component];
            }
        }
        scale->x = blend * s0[0] + inverse_blend * s1[0];
        scale->y = blend * s0[1] + inverse_blend * s1[1];
        scale->z = blend * s0[2] + inverse_blend * s1[2];
        if (flags & NUJOINT_OVERRIDE_SCALE) {
            scale->x += override_anim->scale.x;
            scale->y += override_anim->scale.y;
            scale->z += override_anim->scale.z;
        }
        NuMtxPreScaleVU0(matrix, scale);
        scale->x *= parent_scale->x;
        scale->y *= parent_scale->y;
        scale->z *= parent_scale->z;
    } else {
        *scale = *parent_scale;
    }
    if ((first->flags | second->flags) & 0x10) {
        NUVEC inverse_scale;

        if (parent_scale->x != 0.0f && parent_scale->y != 0.0f && parent_scale->z != 0.0f) {
            inverse_scale.x = 1.0f / parent_scale->x;
            inverse_scale.y = 1.0f / parent_scale->y;
            inverse_scale.z = 1.0f / parent_scale->z;
        } else {
            inverse_scale.x = 0.0f;
            inverse_scale.y = 0.0f;
            inverse_scale.z = 0.0f;
        }
        NuMtxScale(matrix, &inverse_scale);
        scale->x *= inverse_scale.x;
        scale->y *= inverse_scale.y;
        scale->z *= inverse_scale.z;
    }
    for (component = 0; component <= 2; ++component) {
        if (first->curves[component] != NULL) {
            (&translation.x)[component] = NuAnimCurveCalcVal2(first->curves[component], first_time) * inverse_blend;
        } else {
            (&translation.x)[component] = first->constants[component] * inverse_blend;
        }
        if (second->curves[component] != NULL) {
            (&translation.x)[component] += NuAnimCurveCalcVal2(second->curves[component], second_time) * blend;
        } else {
            (&translation.x)[component] += second->constants[component] * blend;
        }
    }
    if (flags & NUJOINT_OVERRIDE_TRANSLATE) {
        translation.x += override_anim->translation.x;
        translation.y += override_anim->translation.y;
        translation.z += override_anim->translation.z;
    }
    NuMtxTranslate(matrix, &translation);
    if (joint->flags & 8) {
        saga_fn_NuMtxPreTranslate(matrix, &joint->pivot);
        negative_pivot.x = -joint->pivot.x;
        negative_pivot.y = -joint->pivot.y;
        negative_pivot.z = -joint->pivot.z;
        NuMtxTranslate(matrix, &negative_pivot);
    }
    NuMtxFlipZ(matrix);
}

void PCBuildLegacySkeletalJoint(DWA_CURVE_CELL *curves, i8 *formats, u8 node_flags, NUANIM_TIME2 *time, NUHGOBJ_EVAL_JOINT *joint,
                                NUVEC *scale, NUVEC *parent_scale, NUMTX *matrix, NUHGOBJ_JOINT_OVERRIDE *override, NUVEC *root_translation,
                                NUVEC *locator_translation) {
    NUVEC translation;
    NUANGVEC angles;
    NUVEC negative_pivot;
    u8 override_flags;
    if (root_translation != NULL) {
        root_translation->x = root_translation->y = root_translation->z = 0.0f;
    }
    if (locator_translation != NULL) {
        locator_translation->x = locator_translation->y = locator_translation->z = 0.0f;
    }
    override_flags = override != NULL ? override->flags : 0;

    if ((node_flags & ANI3_NODE_ROTATION) == 0 && (override_flags & 1) == 0) {
        NuMtxSetIdentity(matrix);
    } else {
        NUVEC rotation;
        if ((node_flags & ANI3_NODE_ROTATION) != 0) {
            rotation.x = formats[3] == 0 ? curves[3].constant : NuAnimCurve2CalcValEx(&curves[3], time, (u32)formats[3]);
            rotation.y = formats[4] == 0 ? curves[4].constant : NuAnimCurve2CalcValEx(&curves[4], time, (u32)formats[4]);
            rotation.z = formats[5] == 0 ? curves[5].constant : NuAnimCurve2CalcValEx(&curves[5], time, (u32)formats[5]);
        } else {
            rotation.x = rotation.y = rotation.z = 0.0f;
        }
        if ((override_flags & 1) != 0) {
            rotation.x = override->rotation.x + rotation.x;
            rotation.y = override->rotation.y + rotation.y;
            rotation.z = override->rotation.z + rotation.z;
            angles.x = (i32)(rotation.x * PC_NUANG_PER_RADIAN);
            angles.y = (i32)(rotation.y * PC_NUANG_PER_RADIAN);
            angles.z = (i32)(rotation.z * PC_NUANG_PER_RADIAN);
            if ((override_flags & 8) != 0) {
                PC_LEGACY_LIMIT_ANGLE(angles.x, override->rotation_max[0], override->rotation_min[0]);
            }
            if ((override_flags & 0x10) != 0) {
                PC_LEGACY_LIMIT_ANGLE(angles.y, override->rotation_max[1], override->rotation_min[1]);
            }
            if ((override_flags & 0x20) != 0) {
                PC_LEGACY_LIMIT_ANGLE(angles.z, override->rotation_max[2], override->rotation_min[2]);
            }
        } else {
            angles.x = (i32)(rotation.x * PC_NUANG_PER_RADIAN);
            angles.y = (i32)(rotation.y * PC_NUANG_PER_RADIAN);
            angles.z = (i32)(rotation.z * PC_NUANG_PER_RADIAN);
        }
        saga_fn_NuMtxSetRotateXYZVU0(matrix, &angles);
    }
    if ((node_flags & ANI3_NODE_BIND_ROTATION) != 0) {
        ((NuMtxSetRotateXYZUnk_fn)NuMtxSetRotateXYZUnk)(matrix, matrix, &joint->bind_matrix);
    }

    if ((node_flags & ANI3_NODE_SCALE) == 0 && (override_flags & 4) == 0) {
        /* Original three DWORD loads/stores: preserve all IEEE payload bits. */
        memcpy(scale, parent_scale, sizeof(*scale));
    } else {
        if ((node_flags & ANI3_NODE_SCALE) != 0) {
            scale->x = formats[6] == 0 ? curves[6].constant : NuAnimCurve2CalcValEx(&curves[6], time, (u32)formats[6]);
            scale->y = formats[7] == 0 ? curves[7].constant : NuAnimCurve2CalcValEx(&curves[7], time, (u32)formats[7]);
            scale->z = formats[8] == 0 ? curves[8].constant : NuAnimCurve2CalcValEx(&curves[8], time, (u32)formats[8]);
        } else {
            NuVecZero(scale);
        }
        if ((override_flags & 4) != 0) {
            scale->x = (f32)((f64)scale->x + override->scale.x);
            scale->y = scale->y + override->scale.y;
            scale->z = scale->z + override->scale.z;
        }
        NuMtxPreScaleVU0(matrix, scale);
        scale->x = scale->x * parent_scale->x;
        scale->y = scale->y * parent_scale->y;
        scale->z = scale->z * parent_scale->z;
    }
    if ((node_flags & ANI3_NODE_SCALE_COMPENSATE) != 0) {
        NUVEC reciprocal;
        /* Equality detects either signed zero; unordered values proceed to
         * reciprocal just as original x87 parity tests, no NaN safety guard. */
        if (parent_scale->x == 0.0f || parent_scale->y == 0.0f || parent_scale->z == 0.0f) {
            reciprocal.x = 0.0f;
            reciprocal.y = 0.0f;
            reciprocal.z = 0.0f;
        } else {
            reciprocal.x = (f32)(1.0 / parent_scale->x);
            reciprocal.y = (f32)(1.0 / parent_scale->y);
            reciprocal.z = (f32)(1.0 / parent_scale->z);
        }
        NuMtxScale(matrix, &reciprocal);
        scale->x = scale->x * reciprocal.x;
        scale->y = scale->y * reciprocal.y;
        scale->z = scale->z * reciprocal.z;
    }

    /* Translation is always evaluated, independent of node flag2. */
    translation.x = formats[0] == 0 ? curves[0].constant : NuAnimCurve2CalcValEx(&curves[0], time, (u32)formats[0]);
    translation.y = formats[1] == 0 ? curves[1].constant : NuAnimCurve2CalcValEx(&curves[1], time, (u32)formats[1]);
    translation.z = formats[2] == 0 ? curves[2].constant : NuAnimCurve2CalcValEx(&curves[2], time, (u32)formats[2]);
    if (root_translation != NULL) {
        root_translation->x = translation.x;
        root_translation->y = translation.y;
        root_translation->z = -translation.z;
    }
    if ((override_flags & 2) != 0) {
        translation.x = (f32)((f64)translation.x + override->translation.x);
        translation.y = translation.y + override->translation.y;
        translation.z = translation.z + override->translation.z;
    }
    NuMtxTranslate(matrix, &translation);
    if ((joint->flags & 8) != 0) {
        saga_fn_NuMtxPreTranslate(matrix, &joint->pivot);
        negative_pivot.x = -joint->pivot.x;
        negative_pivot.y = -joint->pivot.y;
        negative_pivot.z = -joint->pivot.z;
        NuMtxTranslate(matrix, &negative_pivot);
        if (locator_translation != NULL) {
            NuVecMtxRotate(locator_translation, &joint->pivot, matrix);
            NuVecSub(locator_translation, locator_translation, &joint->pivot);
            locator_translation->z = (f32)(locator_translation->z * -1.0);
        }
    }
    NuMtxFlipZ(matrix);
}
