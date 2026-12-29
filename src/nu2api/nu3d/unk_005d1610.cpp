// from lij1 nu2api/nu3d/numainfilter_gen_unk.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <math.h>
#include <string.h>

i32 FUN_005d1610(const u8 *a, const u8 *b) {
    for (i32 i = 0; i < 16; i++) {
        if (a[i] != b[i]) {
            return 0;
        }
    }
    return 1;
}

static void AnimQuatNegate(f32 *q) {
    _mm_store_ps(q, _mm_sub_ps(_mm_setzero_ps(), _mm_load_ps(q)));
}

static f32 Vec4Dot(const f32 *a, const f32 *o) {
    __m128 b = _mm_mul_ps(_mm_load_ps(o), _mm_load_ps(a));
    __m128 t = _mm_add_ps(_mm_shuffle_ps(b, b, 0x4e), b);
    t = _mm_add_ss(_mm_shuffle_ps(t, t, 0xb1), t);
    return t.m128_f32[0];
}

void AnimQuatAlign(f32 *quat, const f32 *reference) {
    if (Vec4Dot(reference, quat) < 0.0f) {
        AnimQuatNegate(quat);
    }
}
