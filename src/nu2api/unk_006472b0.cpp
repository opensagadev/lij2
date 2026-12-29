// from lij1 nu2api/nulgt_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
extern "C" f32 NuFsqrt(f32 f);
extern "C" float _ftol2_sse(float a, float b);

typedef struct nuvec_s {
    f32 x; // 0x0
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

typedef struct nuwind_s {
    u8 pad00[0x54];
    f32 phase;                   // 0x54
    f32 phase_speed_scale;       // 0x58
    f32 accumulated_time;        // 0x5c
    f32 scaled_accumulated_time; // 0x60
    f32 scale64;                 // 0x64
} NUWIND;

const f64 nu_wind_phase_scale = 1.0 / 256.0;

void NuWindAnimate(NUWIND *wind, f32 frame_time) {
    if (wind != NULL) {
        f32 phase = (f32)(nu_wind_phase_scale * wind->phase_speed_scale * frame_time + wind->phase);
        wind->phase = phase;
        if (phase >= 1.0f) {
            wind->phase = _ftol2_sse(phase, 1.0f);
        }
        wind->accumulated_time += frame_time;
        wind->scaled_accumulated_time += wind->scale64 * frame_time;
    }
}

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

typedef struct nuvec4_s {
    f32 x; // 0x0
    f32 y; // 0x4
    f32 z; // 0x8
    f32 w; // 0xc
} NUVEC4;

struct numtx_s;
struct nuvec_s;
extern "C" void NuVec4MtxTransformVU0(nuvec4_s *out, nuvec4_s *in, numtx_s *m);
extern u32 g_unk00fd6d38;
extern u32 g_unk00fd6d34;
extern void *lij1_var_029ef2f4;

struct Unk6fcc10Vtx {
    f32 x, y, z;
};

extern u32 g_unk00fd6d3c;
extern NUVEC g_unk00f8c2c8[8];
extern i32 lij1_var_029f2794;

static f32 Unk726b80Fdiv(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) {
        return 0.0f;
    }
    return a / b;
}

void FUN_0064adc0(NUVEC *axes, NUMTX *matrix, NUVEC *offset, f32 near_value, f32 far_value) {
    NUVEC4 v[32];
    NUVEC4 centre;
    NUVEC axis[8];
    i32 i;

    v[4].x = axes[0].x;
    v[4].y = axes[0].y;
    v[4].z = axes[0].z;
    v[4].w = 1.0f;
    NuVec4MtxTransformVU0(&centre, &v[4], matrix);
    v[0].x = axes[2].x + axes[0].x;
    v[0].y = axes[2].y + axes[0].y;
    v[0].z = axes[2].z + axes[0].z;
    v[0].w = 1.0f;
    NuVec4MtxTransformVU0(&v[0], &v[0], matrix);
    axis[0].x = v[0].x - centre.x;
    axis[0].y = v[0].y - centre.y;
    axis[0].z = v[0].z - centre.z;
    v[1].x = axes[1].x + axes[0].x;
    v[1].y = axes[1].y + axes[0].y;
    v[1].z = axes[1].z + axes[0].z;
    v[1].w = 1.0f;
    NuVec4MtxTransformVU0(&v[1], &v[1], matrix);
    axis[1].x = v[1].x - centre.x;
    axis[1].y = v[1].y - centre.y;
    axis[1].z = v[1].z - centre.z;
    v[2].x = axes[3].x + axes[0].x;
    v[2].y = axes[3].y + axes[0].y;
    v[2].z = axes[3].z + axes[0].z;
    v[2].w = 1.0f;
    NuVec4MtxTransformVU0(&v[2], &v[2], matrix);
    axis[2].x = v[2].x - centre.x;
    axis[2].y = v[2].y - centre.y;
    axis[2].z = v[2].z - centre.z;
    axis[4].x = Unk726b80Fdiv(1.0f, NuFsqrt(axis[0].x * axis[0].x + axis[0].y * axis[0].y + axis[0].z * axis[0].z));
    axis[4].y = Unk726b80Fdiv(1.0f, NuFsqrt(axis[1].x * axis[1].x + axis[1].y * axis[1].y + axis[1].z * axis[1].z));
    axis[4].z = Unk726b80Fdiv(1.0f, NuFsqrt(axis[2].x * axis[2].x + axis[2].y * axis[2].y + axis[2].z * axis[2].z));
    if (g_unk00fd6d3c < 250) {
        ((u32 *)g_unk00fd6d34)[g_unk00fd6d3c] = g_unk00fd6d34;
        ((u32 *)lij1_var_029ef2f4)[g_unk00fd6d3c] = 8;
        g_unk00fd6d3c++;
    }
    for (i = 0; i < 8; i++) {
        NUVEC4 *second = &v[1];
        lij1_var_029f2794 += 2;
        axis[3].x = (g_unk00f8c2c8[i].x * axis[0].x + g_unk00f8c2c8[i].y * axis[0].y + g_unk00f8c2c8[i].z * axis[0].z) * axis[4].x;
        axis[3].y = (g_unk00f8c2c8[i].x * axis[1].x + g_unk00f8c2c8[i].y * axis[1].y + g_unk00f8c2c8[i].z * axis[1].z) * axis[4].y;
        axis[3].z = (g_unk00f8c2c8[i].x * axis[2].x + g_unk00f8c2c8[i].y * axis[2].y + g_unk00f8c2c8[i].z * axis[2].z) * axis[4].z;
        v[0].x = axis[0].x * axis[3].x + axis[1].x * axis[3].y + axis[2].x * axis[3].z;
        v[0].y = axis[0].y * axis[3].x + axis[1].y * axis[3].y + axis[2].y * axis[3].z;
        v[0].z = axis[0].z * axis[3].x + axis[1].z * axis[3].y + axis[2].z * axis[3].z;
        axis[3].x = (g_unk00f8c2c8[(i + 1) & 7].x * axis[0].x + g_unk00f8c2c8[(i + 1) & 7].y * axis[0].y +
                     g_unk00f8c2c8[(i + 1) & 7].z * axis[0].z) *
                    axis[4].x;
        axis[3].y = (g_unk00f8c2c8[(i + 1) & 7].x * axis[1].x + g_unk00f8c2c8[(i + 1) & 7].y * axis[1].y +
                     g_unk00f8c2c8[(i + 1) & 7].z * axis[1].z) *
                    axis[4].y;
        axis[3].z = (g_unk00f8c2c8[(i + 1) & 7].x * axis[2].x + g_unk00f8c2c8[(i + 1) & 7].y * axis[2].y +
                     g_unk00f8c2c8[(i + 1) & 7].z * axis[2].z) *
                    axis[4].z;
        second->x = axis[0].x * axis[3].x + axis[1].x * axis[3].y + axis[2].x * axis[3].z;
        second->y = axis[0].y * axis[3].x + axis[1].y * axis[3].y + axis[2].y * axis[3].z;
        second->z = axis[0].z * axis[3].x + axis[1].z * axis[3].y + axis[2].z * axis[3].z;
        v[0].x += centre.x;
        v[0].y += centre.y;
        v[0].z += centre.z;
        second->x += centre.x;
        second->y += centre.y;
        second->z += centre.z;
        v[2].x = v[0].x + offset->x * 5.0;
        v[2].y = v[0].y + offset->y * 5.0;
        v[2].z = v[0].z + offset->z * 5.0;
        v[3].x = second->x + offset->x * 5.0;
        v[3].y = second->y + offset->y * 5.0;
        v[3].z = second->z + offset->z * 5.0;
        (*(Unk6fcc10Vtx **)&g_unk00fd6d38)[g_unk00fd6d34].x = v[0].x;
        (*(Unk6fcc10Vtx **)&g_unk00fd6d38)[g_unk00fd6d34].y = v[0].y;
        (*(Unk6fcc10Vtx **)&g_unk00fd6d38)[g_unk00fd6d34].z = v[0].z;
        (*(Unk6fcc10Vtx **)&g_unk00fd6d38)[g_unk00fd6d34 + 1].x = v[2].x;
        (*(Unk6fcc10Vtx **)&g_unk00fd6d38)[g_unk00fd6d34 + 1].y = v[2].y;
        (*(Unk6fcc10Vtx **)&g_unk00fd6d38)[g_unk00fd6d34 + 1].z = v[2].z;
        (*(Unk6fcc10Vtx **)&g_unk00fd6d38)[g_unk00fd6d34 + 2].x = v[3].x;
        (*(Unk6fcc10Vtx **)&g_unk00fd6d38)[g_unk00fd6d34 + 2].y = v[3].y;
        (*(Unk6fcc10Vtx **)&g_unk00fd6d38)[g_unk00fd6d34 + 2].z = v[3].z;
        (*(Unk6fcc10Vtx **)&g_unk00fd6d38)[g_unk00fd6d34 + 3].x = v[0].x;
        (*(Unk6fcc10Vtx **)&g_unk00fd6d38)[g_unk00fd6d34 + 3].y = v[0].y;
        (*(Unk6fcc10Vtx **)&g_unk00fd6d38)[g_unk00fd6d34 + 3].z = v[0].z;
        (*(Unk6fcc10Vtx **)&g_unk00fd6d38)[g_unk00fd6d34 + 4].x = v[3].x;
        (*(Unk6fcc10Vtx **)&g_unk00fd6d38)[g_unk00fd6d34 + 4].y = v[3].y;
        (*(Unk6fcc10Vtx **)&g_unk00fd6d38)[g_unk00fd6d34 + 4].z = v[3].z;
        (*(Unk6fcc10Vtx **)&g_unk00fd6d38)[g_unk00fd6d34 + 5].x = second->x;
        (*(Unk6fcc10Vtx **)&g_unk00fd6d38)[g_unk00fd6d34 + 5].y = second->y;
        (*(Unk6fcc10Vtx **)&g_unk00fd6d38)[g_unk00fd6d34 + 5].z = second->z;
        g_unk00fd6d34 += 6;
    }
}
