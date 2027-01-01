// from lij1 gameapi/ai/aisys/AIBugPit.cpp

#include "../../../nu2api/nucore/common.h"
f32 NuPowCached(f32 base, f32 exponent);

f32 FUN_005974e0(f32 period, f32 time) {
    time /= period;
    return 1.0f - 1.0f / NuPowCached(2.0f, time);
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
