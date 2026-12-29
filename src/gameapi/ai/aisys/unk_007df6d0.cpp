// from lij1 gameapi/ai/aisys/AIBugPit.cpp

#include "../../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <float.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern "C" f32 NuFsqrt(f32 f);

static f32 NuVecMagSqrInline(f32 *v) {
    return v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
}

static void NuVecSubInline(f32 *out, f32 *a, f32 *b) {
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

struct __declspec(align(16)) AiVecXZ {
    f32 x, y, z;
};

f32 FUN_007df6d0(f32 *a, f32 *b) {
    AiVecXZ d;
    NuVecSubInline(&d.x, a, b);
    f32 squared = NuVecMagSqrInline(&d.x);
    return NuFsqrt(squared);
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
