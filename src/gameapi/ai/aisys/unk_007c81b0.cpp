// from lb1 gameapi/ai/aisys/AIBugPit.cpp

#include "../../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <string.h>
#include <float.h>
#include <stdio.h>
#include <stdlib.h>

struct __declspec(align(16)) AIVec {
    float x;
    float y;
    float z;
    float w;

    AIVec() {
    }

    AIVec(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {
    }

    void Set(f32 ix, f32 iy, f32 iz) {
        x = ix;
        y = iy;
        z = iz;
        w = 1.0f;
    }

    AIVec &operator=(const AIVec &o) {
        x = o.x;
        y = o.y;
        z = o.z;
        w = o.w;
        return *this;
    }
};

static inline AIVec operator*(const AIVec &a, f32 s) {
    AIVec r;
    r.x = a.x * s;
    r.y = a.y * s;
    r.z = a.z * s;
    return r;
}

struct BioVec4 {
    f32 x, y, z, w;
};

void VuVecTween(AIVec *out, const AIVec *a, const AIVec *b, f32 t) {
    __declspec(align(16)) BioVec4 d;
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
