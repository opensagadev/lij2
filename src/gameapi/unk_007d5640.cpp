// from lij1 gameapi/unk_005a7ef0.cpp

#include "../nu2api/nucore/common.h"
typedef struct GAMEANIMSET_s GAMEANIMSET;
struct nuvec_s;
typedef i32 NUANG;

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

extern "C" void NuVecRotateY(NUVEC *out, NUVEC *input, NUANG angle);
void NuVecSub(NUVEC *dst, NUVEC *a, NUVEC *b);

typedef struct GIZOBSTACLE_s {
    u8 pad00[0x7c];
    nuvec_s position;  // 0x7c
    nuvec_s position2; // 0x88
    u8 pad94[0xc];
    GAMEANIMSET *parts; // 0xa0
    u8 pada4[0x3c];
    f32 control; // 0xe0
    u8 pade4[0x4];
    f32 f60; // 0xe8
    f32 f64; // 0xec
    u8 padf0[0x1c];
    nuvec_s v84; // 0x10c
    u8 pad118[0x28];
    i16 sb4; // 0x140
    u8 pad142[0x1a];
    u8 bc4;  // 0x15c
    u8 mode; // 0x15d
    u8 pad15e[0x2];

    union {
        u32 flags; // 0xc4

        struct {
            u32 active : 1;            // bit 0
            u32 visible : 1;           // bit 1
            u32 techno_controlled : 1; // bit 2
            u32 push_controlled : 1;   // bit 3
            u32 b4 : 7;
            u32 b11 : 1; // bit 11
            u32 b12 : 1;
            u32 stay_open : 1; // bit 13
            u32 stay_shut : 1; // bit 14
            u32 b15 : 1;       // bit 15
            u32 b16 : 1;       // bit 16
            u32 b17 : 1;       // bit 17
            u32 b18 : 1;       // bit 18
            u32 b19 : 1;       // bit 19
            u32 b20 : 1;       // bit 20
            u32 b21 : 1;
            u32 b22 : 1; // bit 22
        };
    };
} GIZOBSTACLE;

i32 FUN_007d5640(GIZOBSTACLE *obstacle, nuvec_s *position) {
    nuvec_s local;
    if (obstacle->mode != 5 && obstacle->mode != 6) {
        return 1;
    }
    NuVecSub(&local, position, &obstacle->position2);
    NuVecRotateY(&local, &local, -(u16)obstacle->sb4);
    if (local.x > obstacle->v84.x) {
        return 0;
    }
    if (local.x < -obstacle->v84.x) {
        return 0;
    }
    if (local.y > obstacle->v84.y) {
        return 0;
    }
    if (local.y < 0.0f) {
        return 0;
    }
    if (local.z > obstacle->v84.z) {
        return 0;
    }
    if (local.z < -obstacle->v84.z) {
        return 0;
    }
    return 1;
}
