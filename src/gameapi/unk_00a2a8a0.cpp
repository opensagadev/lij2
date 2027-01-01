// from lij1 gameapi/unk_00581890.cpp

#include "../nu2api/nucore/common.h"
struct numtx_s;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

typedef struct nuvec4_s { // size 0x10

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

typedef struct numtx_s NUMTX;
extern f32 zx;
extern f32 zy;
struct nuvec_s;
typedef struct VuVec VuVec;
static void VuVecSet(VuVec *output, f32 x, f32 y, f32 z, f32 w);

struct __declspec(align(16)) VuVec : NUVEC4 { // size 0x10

    VuVec() {
    }

    VuVec(f32 x, f32 y, f32 z, f32 w) {
        VuVecSet(this, x, y, z, w);
    }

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
    f32 &Component(i32 index);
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

static void VuVecSet(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

typedef struct VuMtx VuMtx;

struct __declspec(align(16)) VuMtx { // size 0x40

    NUMTX matrix; // 0x00

    VuMtx() {
    }

    VuMtx(f32 xx, f32 xy, f32 xz, f32 xw, f32 yx, f32 yy, f32 yz, f32 yw, f32 zx, f32 zy, f32 zz, f32 zw, f32 tx, f32 ty, f32 tz, f32 tw) {
        VuVecSet(&GetRow(0), xx, xy, xz, xw);
        VuVecSet(&GetRow(1), yx, yy, yz, yw);
        VuVecSet(&GetRow(2), zx, zy, zz, zw);
        VuVecSet(&GetRow(3), tx, ty, tz, tw);
    }

    VuMtx(const NUMTX *other);

    VuMtx(const NUMTX &other) : matrix(other) {
    }

    VuMtx &Set(const NUMTX *other);
    VuMtx &operator=(const NUMTX &other);
    VuMtx &operator=(const VuMtx &other);
    void SetTranslation(const VuVec &translation);

    VuVec &GetRow(i32 row) {
        return reinterpret_cast<VuVec *>(&matrix)[row];
    }

    VuVec &operator[](i32 row) {
        return GetRow(row);
    }

    VuMtx operator*(const VuMtx &other) const;
    VuVec fun_005c1eb0(i32 column) const;
    void SetScale(const VuVec &scale);
};

static inline void RtlVuVecCopy(VuVec &destination, const VuVec &source) {
    destination.x = source.x;
    destination.y = source.y;
    destination.z = source.z;
    destination.w = source.w;
}

static void fun_00634150(VuMtx &matrix, const VuVec &translation) {
    RtlVuVecCopy(matrix.GetRow(3), translation);
    matrix.GetRow(3).w = 1.0f;
}

void VuMtx::SetTranslation(const VuVec &translation) {
    fun_00634150(*this, translation);
}
