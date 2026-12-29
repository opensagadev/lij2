// from lij1 nu2api/nuportal_unk.cpp

#include "../nu2api/nucore/common.h"
#include <stddef.h>
#include <xmmintrin.h>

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

void NuVecMax(nuvec_s *v, nuvec_s *v0, nuvec_s *v1);
void NuVecMin(nuvec_s *v, nuvec_s *v0, nuvec_s *v1);
f32 NuVecMtxTransformH(nuvec_s *out, nuvec_s *v, numtx_s *m);
extern "C" void NuMtxInvH(numtx_s *mi, const numtx_s *m0);
struct numtx_s;
struct nuvec_s;
typedef struct numtx_s NUMTX;
typedef struct nuvec_s NUVEC;

typedef struct NUPORTAL {
    u8 pad00[0x10];
    NUVEC *vertices;  // 0x10
    i16 vertex_count; // 0x14
    u8 pad16[0xa];
} NUPORTAL;

extern numtx_s NuPortalProjectionInverse;
extern numtx_s NuPortalProjectionScratch;
extern numtx_s vpc_vport_mtx;
extern NUVEC g_unk00f23e7c;
extern NUVEC g_unk00fd5124;

static void Nu3dIncludesVecMin(NUVEC *result, NUVEC *a, NUVEC *b) {
    NuVecMin(result, a, b);
}

static void Nu3dIncludesVecMax(NUVEC *result, NUVEC *a, NUVEC *b) {
    NuVecMax(result, a, b);
}

void computePortalExtents(NUPORTAL *portal, NUVEC *maximum, NUVEC *minimum) {
    i32 i;
    NuPortalProjectionScratch = vpc_vport_mtx;
    NuMtxInvH(&NuPortalProjectionInverse, &NuPortalProjectionScratch);
    NuVecMtxTransformH(maximum, &portal->vertices[0], &NuPortalProjectionScratch);
    *minimum = *maximum;
    for (i = 1; i < portal->vertex_count; ++i) {
        NUVEC point;
        NuVecMtxTransformH(&point, &portal->vertices[i], &NuPortalProjectionScratch);
        Nu3dIncludesVecMax(maximum, maximum, &point);
        Nu3dIncludesVecMin(minimum, minimum, &point);
    }
    NuVecMin(maximum, maximum, &g_unk00f23e7c);
    NuVecMax(maximum, maximum, &g_unk00fd5124);
    NuVecMin(minimum, minimum, &g_unk00f23e7c);
    NuVecMax(minimum, minimum, &g_unk00fd5124);
}

typedef struct numtx_s NUMTX;
