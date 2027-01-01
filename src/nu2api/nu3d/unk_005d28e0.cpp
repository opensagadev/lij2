// from lij1 nu2api/nu3d/numainfilter_gen_unk.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <math.h>
#include <string.h>
struct nuvec_s;
struct numtx_s;

typedef struct nuvec_s {
    f32 x; // 0x0
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

typedef struct numtx_s {
    f32 m00; // 0x0
    f32 m01; // 0x4
    f32 m02; // 0x8
    f32 m03; // 0xc
    f32 m10; // 0x10
    f32 m11; // 0x14
    f32 m12; // 0x18
    f32 m13; // 0x1c
    f32 m20; // 0x20
    f32 m21; // 0x24
    f32 m22; // 0x28
    f32 m23; // 0x2c
    f32 m30; // 0x30
    f32 m31; // 0x34
    f32 m32; // 0x38
    f32 m33; // 0x3c
} NUMTX;

extern "C" struct numtx_s vumtx_identity;

typedef struct nuvec4_s {
    f32 x; // 0x0
    f32 y; // 0x4
    f32 z; // 0x8
    f32 w; // 0xc
} NUVEC4;

// from lij1 nu2api/numath_includes.cpp
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)

struct NuVec4Sse {
    __m128 v;
};

void AnimQuatLerp(float *out_, float const *left_, float const *right_, f32 factor) {
    NuVec4Sse *out = (NuVec4Sse *)out_;
    const __m128 *left = (const __m128 *)left_;
    const __m128 *right = (const __m128 *)right_;
    out->v = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(*right, *left), _mm_set1_ps(factor)), *left);
}

void VuVecNormaliseSse(f32 *out, f32 *src_) {
    __m128 v = _mm_load_ps(src_);
    __m128 sq = _mm_mul_ps(v, v);
    __m128 t = _mm_add_ps(_mm_shuffle_ps(sq, sq, 0x4e), sq);
    t = _mm_add_ps(_mm_shuffle_ps(t, t, 0xb1), t);
    __m128 inv = _mm_div_ss(_mm_load_ps((f32 *)&vumtx_identity), _mm_sqrt_ss(t));
    _mm_store_ps(out, _mm_mul_ps(_mm_shuffle_ps(inv, inv, 0), v));
}

void NuQuatMulAligned(f32 *out, const f32 *parent, const f32 *rotation) {
    __m128 p = _mm_load_ps(parent);
    __m128 q = _mm_load_ps(rotation);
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
    _mm_store_ps(out, _mm_sub_ps(a, d));
}

void VisibilityTransformFour(NUVEC4 *out, NUVEC *point, NUMTX *matrix) {
    out->x = matrix->m10 * point->y + point->x * matrix->m00 + matrix->m20 * point->z + matrix->m30;
    out->y = matrix->m01 * point->x + matrix->m11 * point->y + matrix->m21 * point->z + matrix->m31;
    out->z = matrix->m02 * point->x + matrix->m12 * point->y + matrix->m22 * point->z + matrix->m32;
    out->w = matrix->m03 * point->x + matrix->m13 * point->y + matrix->m23 * point->z + matrix->m33;
}
