// from lij1 nu2api/nu3d/pc/nutex_pc.cpp

#include "../../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <d3d9.h>
#include <stdio.h>
#include <string.h>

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

struct numtx_s;
typedef struct numtx_s NUMTX;

void PCSpecialTransposeMatrix(NUMTX *out, NUMTX *matrix) {
    f32 saved;
    out->m00 = matrix->m00;
    saved = matrix->m01;
    out->m01 = matrix->m10;
    out->m10 = saved;
    saved = matrix->m02;
    out->m02 = matrix->m20;
    out->m20 = saved;
    saved = matrix->m03;
    out->m03 = matrix->m30;
    out->m30 = saved;
    out->m11 = matrix->m11;
    saved = matrix->m12;
    out->m12 = matrix->m21;
    out->m21 = saved;
    saved = matrix->m13;
    out->m13 = matrix->m31;
    out->m31 = saved;
    out->m22 = matrix->m22;
    saved = matrix->m23;
    out->m23 = matrix->m32;
    out->m32 = saved;
    out->m33 = matrix->m33;
}
