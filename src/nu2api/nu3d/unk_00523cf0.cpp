// from lij1 nu2api/nu3d/numainfilter_gen_unk.cpp

#include "../../nu2api/nucore/common.h"

struct Vec4Copy {
    f32 v[4]; // 0x0
    Vec4Copy *assign(const Vec4Copy *o);
};

Vec4Copy *Vec4Copy::assign(const Vec4Copy *o) {
    f32 y = o->v[1];
    f32 z = o->v[2];
    f32 w = o->v[3];
    v[0] = o->v[0];
    v[1] = y;
    v[2] = z;
    v[3] = w;
    return this;
}
