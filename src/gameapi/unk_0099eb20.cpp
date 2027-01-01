// from lij1 gameapi/parts_unk.cpp

#include "../nu2api/nucore/common.h"

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

struct nuvec_s;
extern "C" i32 NewRayCastScaleYMask(NUVEC *, NUVEC *, f32, f32, i32, u32);

extern "C" i32 NewRayCastScaleY(NUVEC *position, NUVEC *movement, f32 radius, f32 scale_y, i32 scan_flags) {
    return NewRayCastScaleYMask(position, movement, radius, scale_y, scan_flags, 0);
}
