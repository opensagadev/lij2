// from lij1 nu2api/nu3d/numainfilter_gen_unk.cpp

#include "../../nu2api/nucore/common.h"

struct __declspec(align(16)) ScaleVec {
    f32 x, y, z, w;

    ScaleVec(f32 s) : w(s) {
    }
};

struct Vec3Scale {
    f32 x, y, z; // 0x0
    void scale(f32 *out, int n);
};

void Vec3Scale::scale(f32 *out, int n) {
    ScaleVec s((f32)n);
    out[0] = x * s.w;
    out[1] = y * s.w;
    out[2] = z * s.w;
}
