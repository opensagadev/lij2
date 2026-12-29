// from lij1 gameapi/unk_005e27d0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdlib.h>
#include <stddef.h>
typedef struct GIZMO_s GIZMO;

static f32 NuSinApprox(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

static f32 NuCosApprox(i32 angle) {
    return NuSinApprox(angle + 0x4000);
}

static void FUN_007c4a70(f32 *m, i32 a) {
    f32 cosx = NuCosApprox(a);
    f32 sinx = NuSinApprox(a);
    f32 m01 = m[1];
    f32 m11 = m[5];
    f32 m21 = m[9];
    f32 m31 = m[13];

    m[1] = -(m[2] * sinx) + m01 * cosx;
    m[2] = m01 * sinx + m[2] * cosx;
    m[5] = m11 * cosx - m[6] * sinx;
    m[6] = m11 * sinx + m[6] * cosx;
    m[9] = m21 * cosx - m[10] * sinx;
    m[10] = m21 * sinx + m[10] * cosx;
    m[13] = m31 * cosx - m[14] * sinx;
    m[14] = m31 * sinx + m[14] * cosx;
}

struct nuvec_s;
typedef struct nuvec_s *(*GIZMOGETPOSFN)(GIZMO *gizmo);
typedef void (*GIZMOADDLEVELSFXFN)(void *world, void *data, i32 *ids, i32 *count, i32 capacity);
extern f32 lij1_var_0093b7f0[8];

static void NuMtxSetRotationZInline(f32 *m, i32 a) {
    f32 cosx = NuSinApprox(a + 0x4000);
    f32 sinx = NuSinApprox(a);
    m[0] = cosx;
    m[1] = sinx;
    m[2] = 0.0f;
    m[3] = 0.0f;
    m[4] = -sinx;
    m[5] = cosx;
    m[6] = 0.0f;
    m[7] = 0.0f;
    m[8] = lij1_var_0093b7f0[0];
    m[9] = lij1_var_0093b7f0[1];
    m[10] = lij1_var_0093b7f0[2];
    m[11] = lij1_var_0093b7f0[3];
    m[12] = lij1_var_0093b7f0[4];
    m[13] = lij1_var_0093b7f0[5];
    m[14] = lij1_var_0093b7f0[6];
    m[15] = lij1_var_0093b7f0[7];
}

typedef struct nuvec_s {
    f32 x; // 0x0
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

f32 NuVecMag(NUVEC *v);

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

void NuMtxTranslate(numtx_s *m, nuvec_s *v);
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);

struct Unk5e2ae0Mtl {
    u8 pad00[0x78];
};

extern Unk5e2ae0Mtl *g_unk010598b0;

struct Unk5e2c10Vtx {
    f32 pos[3]; // 0x0
    f32 nrm[3]; // 0xc
    u32 col;    // 0x18
    f32 u, v;   // 0x1c
};

extern f32 g_unk00ec74c0;
extern u32 g_unk00ec74e4;
extern f32 g_unk0105991c;
i32 NuRndrTriStrip3dClip(void *vertices, i32 count, void *matrix, void *material);

void FUN_007c7da0(nuvec_s *start, nuvec_s *end, f32 scale, void *mtl, f32 t, f32 g, f32 spacing, f32 width) {
    f32 m[16];
    nuvec_s d;
    u16 ax;
    u16 az;
    Unk5e2c10Vtx vtx[10];

    g_unk0105991c = g_unk00ec74c0 * 4.0;
    g_unk00ec74e4 = 0xff505050;
    if (mtl == 0) {
        mtl = g_unk010598b0;
    }
    if (start == 0 || end == 0) {
        return;
    }
    scale = 0.0 > (1.0f < scale ? 1.0f : scale) ? 0.0f : (1.0f < scale ? 1.0f : scale);
    d.x = end->x - start->x;
    d.y = end->y - start->y;
    d.z = end->z - start->z;
    f32 len = NuVecMag(&d) * scale;
    f32 h = len / g_unk0105991c;
    f32 nk = -g_unk00ec74c0;
    u32 col = g_unk00ec74e4;

    // Square tube: four faces, corner normals on the diagonals, v = 0..4.
#define UNK5FFA50_VTX(I, PX, PY, PZ, NX, NZ, TU, TV)                                                                                       \
    vtx[I].pos[0] = PX;                                                                                                                    \
    vtx[I].pos[1] = PY;                                                                                                                    \
    vtx[I].pos[2] = PZ;                                                                                                                    \
    vtx[I].nrm[0] = NX;                                                                                                                    \
    vtx[I].nrm[1] = 0.0f;                                                                                                                  \
    vtx[I].nrm[2] = NZ;                                                                                                                    \
    vtx[I].u = TU;                                                                                                                         \
    vtx[I].v = TV;                                                                                                                         \
    vtx[I].col = col;
#define K g_unk00ec74c0
#define N 0.7071068f
    UNK5FFA50_VTX(0, nk, 0.0f, K, -N, N, 0.0f, 0.0f)
    UNK5FFA50_VTX(1, nk, len, K, -N, N, h, 0.0f)
    UNK5FFA50_VTX(2, K, 0.0f, K, N, N, 0.0f, 1.0f)
    UNK5FFA50_VTX(3, K, len, K, N, N, h, 1.0f)
    UNK5FFA50_VTX(4, K, 0.0f, nk, N, -N, 0.0f, 2.0f)
    UNK5FFA50_VTX(5, K, len, nk, N, -N, h, 2.0f)
    UNK5FFA50_VTX(6, nk, 0.0f, nk, -N, -N, 0.0f, 3.0f)
    UNK5FFA50_VTX(7, nk, len, nk, -N, -N, h, 3.0f)
    UNK5FFA50_VTX(8, nk, 0.0f, K, -N, N, 0.0f, 4.0f)
    UNK5FFA50_VTX(9, nk, len, K, -N, N, h, 4.0f)
    FindAnglesZX(&d, &ax, &az);
    NuMtxSetRotationZInline(m, az);
    FUN_007c4a70(m, ax);
    NuMtxTranslate((numtx_s *)m, start);
    NuRndrTriStrip3dClip(vtx, 10, m, mtl);
}
