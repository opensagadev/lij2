// from lij1 legogame/pcgame.cpp

#include "../nu2api/nucore/common.h"

struct Unk00403f30 {
    float f0;  // 0x0
    float f4;  // 0x4
    float f8;  // 0x8
    float fc;  // 0xc
    float f10; // 0x10
    float f14; // 0x14
    float f18; // 0x18
    float f1c; // 0x1c
    float f20; // 0x20
    float f24; // 0x24
    float f28; // 0x28
    float f2c; // 0x2c
    float f30; // 0x30
    float f34; // 0x34
    float f38; // 0x38
    float f3c; // 0x3c
    Unk00403f30 *Set(float a, float b, float c, float d, float e, float f, float g, float h, float i, float j, float k, float l, float m,
                     float n, float o, float p);
};

Unk00403f30 *Unk00403f30::Set(float a, float b, float c, float d, float e, float f, float g, float h, float i, float j, float k, float l,
                              float m, float n, float o, float p) {
    f0 = a;
    f4 = b;
    f8 = c;
    fc = d;
    f10 = e;
    f14 = f;
    f18 = g;
    f1c = h;
    f20 = i;
    f24 = j;
    f28 = k;
    f2c = l;
    f30 = m;
    f34 = n;
    f38 = o;
    f3c = p;
    return this;
}
