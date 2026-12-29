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

struct BugPitPoly4 {
    f32 x, y, z, w;
};

void BugPitVecLerp(BugPitLerpVec *out, BugPitLerpVec *a, BugPitLerpVec *b, f32 t);

static inline void BugPitAdd3(BugPitPoly4 &d, const BugPitPoly4 &a, const BugPitPoly4 &b) {
    d.x = a.x + b.x;
    d.y = a.y + b.y;
    d.z = a.z + b.z;
}

static inline void BugPitScale3(BugPitPoly4 &d, f32 s) {
    f32 k = s;
    d.x *= k;
    d.y *= k;
    d.z *= k;
}

static inline void BugPitSub3(BugPitPoly4 &d, const BugPitPoly4 &a, const BugPitPoly4 &b) {
    d.x = a.x - b.x;
    d.y = a.y - b.y;
    d.z = a.z - b.z;
}

static inline void BugPitScaleTo3(BugPitPoly4 &d, const BugPitPoly4 &a, f32 s) {
    d.x = a.x * s;
    d.y = a.y * s;
    d.z = a.z * s;
}

static inline f32 BugPitSq(f32 t) {
    return t * t;
}

static inline f32 BugPitCube(f32 t) {
    return t * t * t;
}

#define BugPitMul3(d, s)                                                                                                                   \
    {                                                                                                                                      \
        d.x *= s;                                                                                                                          \
        f64 k = s;                                                                                                                         \
        d.y *= k;                                                                                                                          \
        d.z *= k;                                                                                                                          \
    }

void FUN_009c15e0(BugPitLerpVec *out, BugPitPoly4 *p, f32 t, int c) {
    __declspec(align(16)) BugPitPoly4 vv[4];
    BugPitPoly4 &v40 = vv[3];
    BugPitPoly4 &v30 = vv[2];
    BugPitPoly4 &v10 = vv[1];
    BugPitPoly4 &v20 = vv[0];
    f32 f;
    if (c) {
        BugPitVecLerp(out, (BugPitLerpVec *)&p[1], (BugPitLerpVec *)&p[2], t);
        return;
    }
    BugPitAdd3(v40, p[1], p[1]);
    BugPitSub3(v30, p[2], p[0]);
    BugPitScale3(v30, t);
    BugPitAdd3(v20, p[0], p[0]);
    BugPitScaleTo3(v10, p[1], 5.0);
    BugPitSub3(v20, v20, v10);
    BugPitScaleTo3(v10, p[2], 4.0);
    BugPitAdd3(v20, v20, v10);
    BugPitSub3(v20, v20, p[3]);
    BugPitMul3(v20, BugPitSq(t));
    BugPitSub3(v10, p[1], p[2]);
    BugPitScale3(v10, 3.0);
    BugPitSub3(v10, v10, p[0]);
    BugPitAdd3(v10, v10, p[3]);
    BugPitMul3(v10, BugPitCube(t));
    f = v30.x + v40.x;
    f += v20.x;
    f += v10.x;
    out->x = f * 0.5;
    f = v30.y + v40.y;
    f += v20.y;
    f += v10.y;
    out->y = f * 0.5;
    f = v30.z + v40.z;
    f += v20.z;
    f += v10.z;
    out->z = f * 0.5;
    ((BugPitPoly4 *)out)->w = 1.0f;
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
