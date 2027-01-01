// from lij1 nu2api/numath_includes.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
struct nuquat_s;

typedef struct nuquat_s { // size 0x10
    f32 x;                // 0x0
    f32 y;                // 0x4
    f32 z;                // 0x8
    f32 w;                // 0xc
} NUQUAT;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)

NUQUAT FUN_005d28a0(const __m128 *left, const __m128 *right, f32 left_scale, f32 right_scale) {
    __declspec(align(16)) NUQUAT result;
    _mm_store_ps(&result.x, _mm_add_ps(_mm_mul_ps(_mm_load1_ps(&left_scale), *left), _mm_mul_ps(_mm_load1_ps(&right_scale), *right)));
    return result;
}
