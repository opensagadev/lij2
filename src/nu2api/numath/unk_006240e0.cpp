// from lij1 nu2api/numath/nuvec4_unk.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdarg.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
struct numtx_s;
struct nuvec_s;
typedef struct numtx_s NUMTX;
typedef struct nuvec_s NUVEC;

typedef struct nuvec_s {
    f32 x; // 0x0
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

typedef struct numtx_s {
    f32 m00;
    f32 m01;
    f32 m02;
    f32 m03;
    f32 m10;
    f32 m11;
    f32 m12;
    f32 m13;
    f32 m20;
    f32 m21;
    f32 m22;
    f32 m23;
    f32 m30;
    f32 m31;
    f32 m32;
    f32 m33;
} NUMTX;

void FUN_006240e0(NUVEC *out, NUVEC *v, NUMTX *m) {
    f32 y = m->m01 * v->x + m->m11 * v->y + m->m21 * v->z + m->m31;
    f32 z = m->m02 * v->x + m->m12 * v->y + m->m22 * v->z + m->m32;
    out->x = m->m10 * v->y + v->x * m->m00 + m->m20 * v->z + m->m30;
    out->y = y;
    out->z = z;
}
