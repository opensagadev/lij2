// from lij1 nu2api/nuvp_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>

struct __declspec(align(16)) BoxCorner {
    f32 x, y, z, w;
};

void ScaleCornerTo(BoxCorner *out, const BoxCorner *v, f32 s) {
    BoxCorner t;
    t.x = v->x * s;
    t.y = v->y * s;
    t.z = v->z * s;
    out->x = t.x;
    out->y = t.y;
    out->z = t.z;
    out->w = t.w;
}
