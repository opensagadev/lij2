// from lij1 gameapi/ai/aisys/AIBugPit.cpp

#include "../../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <float.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct BugPitLerpVec {
    f32 x, y, z;
};

void FUN_0099ae00(BugPitLerpVec *out, BugPitLerpVec *a, BugPitLerpVec *b, f32 t) {
    __declspec(align(16)) BugPitLerpVec d;
    d.x = b->x - a->x;
    d.y = b->y - a->y;
    d.z = b->z - a->z;
    d.x *= t;
    d.y *= t;
    d.z *= t;
    out->x = a->x + d.x;
    out->y = d.y + a->y;
    out->z = a->z + d.z;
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
