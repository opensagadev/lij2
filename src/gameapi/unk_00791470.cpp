// from lij1 gameapi/unk_00636440.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>

struct Unk636440Inner {
    u8 pad00[0x18];
    f32 f20, f24, f28, f2c; // 0x18
};

struct Unk636440Mid {
    u8 pad00[0x2c];
    Unk636440Inner *inner; // 0x2c
};

struct Unk636440Obj {
    u8 pad00[0x64 - 0x0];
    u16 rot;
    u8 pad66[0x1fd0 - 0x66];
    Unk636440Mid *mid;
    u8 pad1fd4[0x20f0 - 0x1fd4];
    f32 pos[3];
    u8 pad20fc[0x219c - 0x20fc]; // 0x219a
};

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

void FUN_00791470(Unk636440Obj *obj, f32 *m, nuvec_s *out) {
    f32 local[12];
    i32 i;
    if (m == 0) {
        m = local;
    }
    m[0] = -obj->mid->inner->f20;
    m[1] = 0.0f;
    m[2] = obj->mid->inner->f24;
    m[3] = obj->mid->inner->f20;
    m[4] = 0.0f;
    m[5] = obj->mid->inner->f24;
    m[6] = obj->mid->inner->f28;
    m[7] = 0.0f;
    m[8] = obj->mid->inner->f2c;
    m[9] = -obj->mid->inner->f28;
    m[10] = 0.0f;
    m[11] = obj->mid->inner->f2c;
    if (out != 0) {
        for (i = 0; i < 4; i++) {
            NuVecRotateY(&out[i], &((nuvec_s *)m)[i], obj->rot);
            NuVecAdd(&out[i], &out[i], (nuvec_s *)obj->pos);
        }
    }
}

struct nuvec_s;
