// from lij1 nu2api/nu3d/nucamera_gen.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <float.h>
#include <stddef.h>
#include <string.h>
struct numtx_s;
struct nuvec_s;
typedef struct numtx_s NUMTX;
typedef struct nuvec_s NUVEC;
extern NUMTX vmtx;
extern f32 lij1_var_029f39cc;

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
void NuMtxMul(numtx_s *m, numtx_s *m0, numtx_s *m1);
void NuVecMtxTransform(nuvec_s *out, nuvec_s *v, numtx_s *m);
typedef struct numtx_s NUMTX;
extern f32 zx;
extern f32 zy;
extern f32 lij1_var_029f39d0;
void NuVecMtxTransform(struct nuvec_s *out, struct nuvec_s *v, struct numtx_s *m);
extern f32 lij1_var_029e7298;
extern f32 lij1_var_029ef270;

#define NUCAMERA_CLIP_CODE_EX(code, v, near_enabled, far_clip, horizontal, vertical)                                                       \
    {                                                                                                                                      \
        if ((v).z < lij1_var_029f39cc && (near_enabled))                                                                                   \
            (code) |= 0x20;                                                                                                                \
        if ((v).z > (far_clip))                                                                                                            \
            (code) |= 0x10;                                                                                                                \
        if ((v).x < -(v).z * (horizontal))                                                                                                 \
            (code) |= 1;                                                                                                                   \
        if ((v).x > (v).z * (horizontal))                                                                                                  \
            (code) |= 2;                                                                                                                   \
        if ((v).y < -(v).z * (vertical))                                                                                                   \
            (code) |= 8;                                                                                                                   \
        if ((v).y > (v).z * (vertical))                                                                                                    \
            (code) |= 4;                                                                                                                   \
    }

i32 FUN_00645110(NUVEC *min, NUVEC *max, NUMTX *world_mtx, f32 far_clip, i32 flags, f32 *min_depth) {
    NUMTX transform;
    NUVEC corners[8];
    NUVEC view[8];
    char results[8];
    i32 i;
    if (far_clip == 0.0f) {
        far_clip = lij1_var_029f39d0;
    }
    if (world_mtx == NULL || world_mtx == &numtx_identity) {
        transform = vmtx;
    } else {
        NuMtxMul(&transform, world_mtx, &vmtx);
    }
    corners[0].x = min->x;
    corners[0].y = min->y;
    corners[0].z = min->z;
    corners[1].x = max->x;
    corners[1].y = max->y;
    corners[1].z = max->z;
    corners[2].x = min->x;
    corners[2].y = min->y;
    corners[2].z = max->z;
    corners[3].x = max->x;
    corners[3].y = max->y;
    corners[3].z = min->z;
    corners[4].x = min->x;
    corners[4].y = max->y;
    corners[4].z = min->z;
    corners[5].x = min->x;
    corners[5].y = max->y;
    corners[5].z = max->z;
    corners[6].x = max->x;
    corners[6].y = min->y;
    corners[6].z = min->z;
    corners[7].x = max->x;
    corners[7].y = min->y;
    corners[7].z = max->z;
    NuVecMtxTransform(&view[0], &corners[0], &transform);
    NuVecMtxTransform(&view[1], &corners[1], &transform);
    NuVecMtxTransform(&view[2], &corners[2], &transform);
    NuVecMtxTransform(&view[3], &corners[3], &transform);
    NuVecMtxTransform(&view[4], &corners[4], &transform);
    NuVecMtxTransform(&view[5], &corners[5], &transform);
    NuVecMtxTransform(&view[6], &corners[6], &transform);
    NuVecMtxTransform(&view[7], &corners[7], &transform);
    *min_depth = FLT_MAX;
    ((i32 *)results)[0] = 0;
    ((i32 *)results)[1] = 0;
    for (i = 0; i < 8; ++i) {
        if (view[i].z < *min_depth) {
            *min_depth = view[i].z;
        }
        NUCAMERA_CLIP_CODE_EX(results[i], view[i], (flags & 2) == 0, far_clip, zx, zy);
    }
    if ((results[0] & results[1] & results[2] & results[3] & results[4] & results[5] & results[6] & results[7]) != 0) {
        return 0;
    }
    if ((results[0] | results[1] | results[2] | results[3] | results[4] | results[5] | results[6] | results[7]) == 0) {
        return 1;
    }
    if ((flags & 1) != 0) {
        return 2;
    }
    ((i32 *)results)[0] = 0;
    ((i32 *)results)[1] = 0;
    for (i = 0; i < 8; i += 4) {
        NUCAMERA_CLIP_CODE_EX(results[i], view[i], (flags & 2) == 0, far_clip, lij1_var_029e7298, lij1_var_029ef270);
        NUCAMERA_CLIP_CODE_EX(results[i + 1], view[i + 1], (flags & 2) == 0, far_clip, lij1_var_029e7298, lij1_var_029ef270);
        NUCAMERA_CLIP_CODE_EX(results[i + 2], view[i + 2], (flags & 2) == 0, far_clip, lij1_var_029e7298, lij1_var_029ef270);
        NUCAMERA_CLIP_CODE_EX(results[i + 3], view[i + 3], (flags & 2) == 0, far_clip, lij1_var_029e7298, lij1_var_029ef270);
    }
    if ((results[0] & results[1] & results[2] & results[3] & results[4] & results[5] & results[6] & results[7]) != 0 ||
        (results[0] | results[1] | results[2] | results[3] | results[4] | results[5] | results[6] | results[7]) == 0) {
        return 1;
    }
    return 2;
}
