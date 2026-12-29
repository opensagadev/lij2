// from lij1 gameapi/ai/aisys/AIBugPit.cpp

#include "../../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <float.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct BugPitV3;
struct nuvec_s;

typedef struct nuvec_s {
    f32 x; // 0x0
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

float NuAtan2(float, float);
typedef i32 (*NuAtan2_fn)(f32 dx, f32 dy);

void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
i32 NuAngAdd(i32 a, i32 b);
i32 NuAngSub(i32 a, i32 b);

struct Unk686060Tgt {
    u8 pad00[0x14];
    nuvec_s pos; // 0x14
};

struct Unk685b00Self {
    u8 pad00[0x104];
    nuvec_s dest; // 0x104
    f32 destw;    // 0x110
    u8 pad114[0xb0];
    nuvec_s pos; // 0x1c4
    u8 pad1d0[0x4];
    f32 f1c4; // 0x1d4
    f32 f1c8; // 0x1d8
    u8 pad1dc[0x28];
    u32 flags; // 0x204
};

void FUN_00a3ec00(void *unused, Unk685b00Self *self, Unk686060Tgt *target, f32 dist) {
    nuvec_s diff;
    nuvec_s tmp;
    f32 m;
    if (self->f1c8 < self->f1c4) {
        m = self->f1c4;
    } else {
        m = self->f1c8;
    }
    dist = m;
    NuVecSub(&diff, &target->pos, &self->pos);
    i32 ang = ((NuAtan2_fn)NuAtan2)(diff.x, diff.z);
    diff.x = 0.0f;
    diff.z = dist;
    NuVecRotateY(&diff, &diff, ang);
    NuVecAdd(&tmp, &self->pos, &diff);
    i32 ang2;
    if (self->flags & 0x200) {
        ang2 = NuAngSub(ang, 0x4000);
    } else {
        ang2 = NuAngAdd(ang, 0x4000);
    }
    diff.x = 0.0f;
    diff.y = 0.0f;
    diff.z = 0.5f;
    NuVecRotateY(&diff, &diff, ang2);
    NuVecAdd(&self->dest, &tmp, &diff);
    self->destw = 0.0f;
    self->flags |= 0x400;
}

struct __declspec(align(16)) BugPitFrP {
    f32 x, y, z, w;

    void Set(f32 ix, f32 iy, f32 iz) {
        x = ix;
        y = iy;
        z = iz;
        w = 1.0f;
    }

    BugPitFrP &operator=(const BugPitFrP &o) {
        x = o.x;
        y = o.y;
        z = o.z;
        w = o.w;
        return *this;
    }
};

static inline BugPitFrP operator*(const BugPitFrP &a, f32 s) {
    BugPitFrP r;
    r.x = a.x * s;
    r.y = a.y * s;
    r.z = a.z * s;
    return r;
}

void NuVecAdd(BugPitV3 *out, BugPitV3 *a, BugPitV3 *b);
