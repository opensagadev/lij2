// from lij1 nu2api/nu3d/unk_006ca660.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <math.h>
#include <stdio.h>
#include <xmemory>
#include <stddef.h>
#include <string.h>
struct DWA_WEIGHT_BLOCK;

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

struct numtx_s;
typedef struct numtx_s NUMTX;

typedef struct NUHGOBJ_EVAL {
    u8 pad00[0x1c4];
} NUHGOBJ_EVAL;

int NuHGobjRndrMtxDwa(struct NUHGOBJ_EVAL *, struct numtx_s *, int, short *, struct numtx_s *, struct DWA_WEIGHT_BLOCK **, int, int, int);
typedef i32 (*NuHGobjRndrMtxDwa_fn)(NUHGOBJ_EVAL *, struct numtx_s *, i32, i16 *, struct numtx_s *, DWA_WEIGHT_BLOCK **, i32);

void NuHGobjEval(NUHGOBJ_EVAL *, i32, void *, numtx_s *);

i32 NuHGobjRndr(NUHGOBJ_EVAL *object, NUMTX *matrix, i32 count, i16 *layers) {
    __declspec(align(16)) NUMTX matrices[256];
    NuHGobjEval(object, 0, NULL, matrices);
    return ((NuHGobjRndrMtxDwa_fn)NuHGobjRndrMtxDwa)(object, matrix, count, layers, matrices, NULL, 0);
}
