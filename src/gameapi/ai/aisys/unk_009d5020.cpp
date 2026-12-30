// from lij1 gameapi/ai/aisys/AIBugPit.cpp

#include "../../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <float.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct __declspec(align(16)) AIVec {
    float x;
    float y;
    float z;
    float w;

    AIVec() {
    }

    AIVec(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {
    }
};

struct BugPitLerpVec {
    f32 x, y, z;
};

struct BugPitPoly4 {
    f32 x, y, z, w;
};

i32 FUN_006b00e0(BugPitPoly4 *v, i32 n, BugPitLerpVec *p);

struct Unk688960 {
    f32 f[12];
    int a;
    u8 pad_b[0x4];
    int b;
    unsigned int bit0 : 1;
    unsigned int bits1 : 15;
    unsigned int bits2 : 16;
    int c;
    char blob[0x40];
    int d[6];
    Unk688960 &operator=(const Unk688960 &o);
};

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

i32 BugPitBoxHas(Unk688960 *box, AIVec *p) {
    if (p->x > box->f[0] && p->x < box->f[4] && p->y > box->f[1] && p->y < box->f[5] && p->z > box->f[2] && p->z < box->f[6]) {
        return FUN_006b00e0((BugPitPoly4 *)box->d[0], box->b, (BugPitLerpVec *)p);
    }
    return 0;
}
