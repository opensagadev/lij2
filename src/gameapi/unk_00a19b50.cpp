// from lb1 batman/unk_0067b780.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>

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

extern "C" f32 NuFsqrt(f32 f);

struct nuvec_s;
struct numtx_s;

void NuMtxRotateX(NUMTX *m, i32 a);
void NuMtxRotateZ(NUMTX *m, i32 a);

float NuAtan2(float, float);
typedef i32 (*NuAtan2_fn)(f32 dx, f32 dy);

extern nuvec_s g_unk01084150;
extern "C" f32 NewShadowEx(void *position, f32 a, f32 height, i32 terrain_mask);

extern "C" f32 *FUN_00a19b50(f32 *out, void *pos) {
    out[1] = NewShadowEx(pos, 0.0f, 5.0f, 0);
    out[0] = (f32)((NuAtan2_fn)NuAtan2)(g_unk01084150.z, g_unk01084150.y);
    out[2] = -(f32)((NuAtan2_fn)NuAtan2)(g_unk01084150.x, NuFsqrt(g_unk01084150.z * g_unk01084150.z + g_unk01084150.y * g_unk01084150.y));
    return out;
}

void FUN_00a19c30(f32 *m) {
    f32 *pos = m + 12;
    m[13] = NewShadowEx(pos, 0.0f, 5.0f, 0);
    f32 rot[4];
    rot[0] = (f32)((NuAtan2_fn)NuAtan2)(g_unk01084150.z, g_unk01084150.y);
    rot[2] = -(f32)((NuAtan2_fn)NuAtan2)(g_unk01084150.x, NuFsqrt(g_unk01084150.z * g_unk01084150.z + g_unk01084150.y * g_unk01084150.y));
    f32 saved[4];
    saved[0] = pos[0];
    saved[1] = m[13];
    saved[2] = m[14];
    m[14] = 0.0f;
    m[13] = 0.0f;
    pos[0] = 0.0f;
    NuMtxRotateZ((numtx_s *)m, (i32)rot[2]);
    NuMtxRotateX((numtx_s *)m, (i32)rot[0]);
    pos[0] = saved[0];
    m[13] = saved[1];
    m[14] = saved[2];
}
