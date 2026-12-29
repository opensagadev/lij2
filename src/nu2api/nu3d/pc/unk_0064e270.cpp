// from lij1 nu2api/nu3d/pc/NuMovieGrab_PC.cpp

#include "../../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdio.h>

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

struct numtx_s;
typedef struct numtx_s NUMTX;
extern i32 PCRndrGlobalId;
extern "C" float NuVecNorm(nuvec_s *out, nuvec_s *v);
void NuMtxPreScale(numtx_s *m, nuvec_s *s);
void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);
extern u16 PCRndrAmbientId;
extern i32 PCRndrAmbientFlag;
numtx_s *NuCameraGetViewportMtx(void);
extern nuvec_s g_unk00f321bc, g_unk00f321c8, g_unk00f321d4, g_unk00f321e0, g_unk00f321ec, g_unk00f321f8;

void NuRndrSetDirectionalLightsPS(nuvec_s *a0, nuvec_s *a1, nuvec_s *a2, nuvec_s *a3, nuvec_s *a4, nuvec_s *a5) {
    void *vp = NuCameraGetViewportMtx();
    g_unk00f321e0 = *a1;
    g_unk00f321ec = *a3;
    g_unk00f321f8 = *a5;
    NuVecMtxRotate(&g_unk00f321bc, a0, (numtx_s *)vp);
    NuVecMtxRotate(&g_unk00f321c8, a2, (numtx_s *)vp);
    NuVecMtxRotate(&g_unk00f321d4, a4, (numtx_s *)vp);
    NuVecNorm(&g_unk00f321bc, &g_unk00f321bc);
    NuVecNorm(&g_unk00f321c8, &g_unk00f321c8);
    NuVecNorm(&g_unk00f321d4, &g_unk00f321d4);
    ++PCRndrGlobalId;
    ++PCRndrAmbientId;
    PCRndrAmbientFlag = 0;
}

extern NUMTX RndrStateTransform;
extern NUMTX RndrStateScaledTransform;
extern f32 RndrStateTransformScale;

struct NuRndrStateMtl {
    u8 pad00[0x30 - 0x0];
    NuRndrStateMtl *next;
    u8 pad34[0x4b4 - 0x34];
    f32 transform_scale;
    u8 pad4b8[0x4d0 - 0x4b8];
    u8 material_kind;
    u8 pad4d1[0x4f0 - 0x4d1];
};

void NuRndrStateGetTransform(NUMTX *output, const NuRndrStateMtl *material) {
    const NuRndrStateMtl *selected = material;
    f32 scale;
    NUVEC scaling;

    if (selected->next != 0) {
        selected = selected->next;
    }
    if (selected->material_kind != 0x81 && selected->material_kind != 0x85) {
        *output = RndrStateTransform;
        return;
    }
    scale = selected->transform_scale != 0.0f ? selected->transform_scale : 1.0f;
    if (scale != RndrStateTransformScale) {
        RndrStateTransformScale = scale;
        RndrStateScaledTransform = RndrStateTransform;
        if (scale != 1.0f) {
            scaling.z = scale;
            scaling.y = scale;
            scaling.x = scale;
            NuMtxPreScale(&RndrStateScaledTransform, &scaling);
        }
    }
    *output = RndrStateScaledTransform;
}
