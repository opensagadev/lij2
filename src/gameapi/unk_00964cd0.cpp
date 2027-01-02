// from saga-pc editor/edlevelall.cpp

#include "../nu2api/nucore/common.h"
#include <new>
struct nuvec_s;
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

struct NUVEC4;
struct VuVec;
struct VuMtx;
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

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

static void VuVecSet(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

inline VuVec::VuVec(f32 x, f32 y, f32 z, f32 w) {
    VuVecSet(this, x, y, z, w);
}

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

void VuMtxSetScale(VuMtx &matrix, const VuVec &scale) {
    f32 value;
    matrix.matrix.m00 = scale.x;
    matrix.matrix.m01 = 0.0f;
    matrix.matrix.m02 = 0.0f;
    matrix.matrix.m03 = 0.0f;
    value = scale.y;
    matrix.matrix.m10 = 0.0f;
    matrix.matrix.m11 = value;
    matrix.matrix.m12 = 0.0f;
    matrix.matrix.m13 = 0.0f;
    value = scale.z;
    matrix.matrix.m20 = 0.0f;
    matrix.matrix.m21 = 0.0f;
    matrix.matrix.m22 = value;
    matrix.matrix.m23 = 0.0f;
    value = scale.w;
    matrix.matrix.m30 = 0.0f;
    matrix.matrix.m31 = 0.0f;
    matrix.matrix.m32 = 0.0f;
    matrix.matrix.m33 = value;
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
