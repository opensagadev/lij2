// from lij1 gameapi/customiser_unk.cpp

#include "../nu2api/nucore/common.h"

struct Vec3Add_5f2910 {
    float x, y, z; // 0x0
    Vec3Add_5f2910 *Add(const Vec3Add_5f2910 *o);
};

Vec3Add_5f2910 *Vec3Add_5f2910::Add(const Vec3Add_5f2910 *o) {
    x = o->x + x;
    y = o->y + y;
    z = o->z + z;
    return this;
}
