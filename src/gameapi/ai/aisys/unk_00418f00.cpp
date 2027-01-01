// from lij1 gameapi/ai/aisys/AIBugPit.cpp

#include "../../../nu2api/nucore/common.h"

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

AIVec BugPitScaleXZ(const AIVec *a, f32 s) {
    AIVec r;
    r.x = a->x * s;
    r.z = a->z * s;
    return r;
}
