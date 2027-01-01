// from lij1 nu2api/numath_includes.cpp

#include "../nu2api/nucore/common.h"

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

typedef struct nuvec4_s { // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0xc
} NUVEC4;

extern "C" void FUN_00738240(NUVEC4 *out, NUVEC4 *v, f32 scale);
struct nuvec4_s;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)

void FUN_00738240(NUVEC4 *out, NUVEC4 *v, f32 scale) {
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
    out->w += v->w * scale;
}
