// from lij1 nu2api/numaths.c

#include "../nu2api/nucore/common.h"
#include <stdarg.h>

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)

f32 FUN_00541590(NUVEC *v) {
    return v->x * v->x + v->y * v->y + v->z * v->z;
}
