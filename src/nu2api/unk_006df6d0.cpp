// from lij1 nu2api/nuvp_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
struct NuAngVecUnk;
struct numtx_s;
struct nuvec_s;
typedef struct numtx_s NUMTX;
typedef struct nuvec_s NUVEC;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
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

extern numtx_s numtx_identity;
void NuMtxPreScale(numtx_s *m, nuvec_s *v);
extern "C" void FUN_006daf00(numtx_s *m, nuvec_s *s);
void NuRndrSphereMtx(void *matrix, u32 colour, i32 segments, void *material);
struct NuAngVecUnk;

void NuMtxSetRotateXYZUnk(struct numtx_s *, struct CutAngVec3 *);
typedef void (*NuMtxSetRotateXYZUnk_fn)(numtx_s *m, NuAngVecUnk *a);

extern "C" void NuRndrSphereTRS(nuvec_s *translation, NuAngVecUnk *rotation, nuvec_s *scale, u32 colour, i32 segments, void *material) {
    numtx_s matrix;
    if (rotation != NULL) {
        ((NuMtxSetRotateXYZUnk_fn)NuMtxSetRotateXYZUnk)(&matrix, rotation);
    } else {
        matrix = numtx_identity;
    }
    if (translation != NULL) {
        NuMtxPreScale(&matrix, translation);
    }
    if (scale != NULL) {
        FUN_006daf00(&matrix, scale);
    }
    NuRndrSphereMtx(&matrix, colour, segments, material);
}
