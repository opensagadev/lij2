// from saga-pc nu2api/nu3d_includes.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>
#include <stdarg.h>
typedef i32 NUANG;
struct numtx_s;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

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

void NuMtxSetRotateXYZUnk(struct numtx_s *, struct CutAngVec3 *);
typedef void (*NuMtxSetRotateXYZUnk_fn)(NUMTX *matrix, struct NUANGVEC *angles);

void NuMtxPreScaleVU0(NUMTX *matrix, NUVEC *scale);
extern "C" void NuMtxTranslate(NUMTX *matrix, NUVEC *translation);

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

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#define ANI3_NODE_ROTATION 0x1
#define ANI3_NODE_SCALE 0x8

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

#pragma pack(push, 1)
#pragma pack(pop)
struct VuVec;
#pragma pack(push, 1)
#pragma pack(pop)
struct NUANIM_TIME2;

inline VuVec::VuVec() {
}

f32 NuAnimCurveCalcVal2(NUANIM_LEGACY_CURVE *, NUANIM_TIME2 *);
extern "C" void NuAnimCurveSetApplyToMatrix(NUANIM_LEGACY_SET *, NUANIM_TIME2 *, NUMTX *);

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

extern "C" void NuAnimCurveSetApplyToMatrix(NUANIM_LEGACY_SET *set, NUANIM_TIME2 *time, NUMTX *matrix) {
    NUVEC rotation;
    NUVEC translation;
    NUVEC scale;
    NUANGVEC angles;
    if (set->flags & ANI3_NODE_ROTATION) {
        if (set->curves[3] != NULL) {
            rotation.x = NuAnimCurveCalcVal2(set->curves[3], time);
        } else {
            rotation.x = set->constants[3];
        }
        if (set->curves[4] != NULL) {
            rotation.y = NuAnimCurveCalcVal2(set->curves[4], time);
        } else {
            rotation.y = set->constants[4];
        }
        if (set->curves[5] != NULL) {
            rotation.z = NuAnimCurveCalcVal2(set->curves[5], time);
        } else {
            rotation.z = set->constants[5];
        }
        angles.x = (i32)(rotation.x * 10430.378f);
        angles.y = (i32)(rotation.y * 10430.378f);
        angles.z = (i32)(rotation.z * 10430.378f);
        ((NuMtxSetRotateXYZUnk_fn)NuMtxSetRotateXYZUnk)(matrix, &angles);
    } else {
        NuMtxSetIdentity(matrix);
    }
    if (set->flags & ANI3_NODE_SCALE) {
        if (set->curves[6] != NULL) {
            scale.x = NuAnimCurveCalcVal2(set->curves[6], time);
        } else {
            scale.x = set->constants[6];
        }
        if (set->curves[7] != NULL) {
            scale.y = NuAnimCurveCalcVal2(set->curves[7], time);
        } else {
            scale.y = set->constants[7];
        }
        if (set->curves[8] != NULL) {
            scale.z = NuAnimCurveCalcVal2(set->curves[8], time);
        } else {
            scale.z = set->constants[8];
        }
        NuMtxPreScaleVU0(matrix, &scale);
    }
    if (set->curves[0] != NULL) {
        translation.x = NuAnimCurveCalcVal2(set->curves[0], time);
    } else {
        translation.x = set->constants[0];
    }
    if (set->curves[1] != NULL) {
        translation.y = NuAnimCurveCalcVal2(set->curves[1], time);
    } else {
        translation.y = set->constants[1];
    }
    if (set->curves[2] != NULL) {
        translation.z = NuAnimCurveCalcVal2(set->curves[2], time);
    } else {
        translation.z = set->constants[2];
    }
    NuMtxTranslate(matrix, &translation);
    NuMtxFlipZ(matrix);
}
