// from lij1 gameapi/unk_0060ce20.cpp

#include "../nu2api/nucore/common.h"

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

struct nuvec_s;

struct Unk00637020Entry {
    u32 x, y, z; // 0x0
    f32 r, r2;   // 0xc
    i32 extra;   // 0x14
};

extern Unk00637020Entry g_unk0105fa4c[32];
extern i32 g_unk0105ff18;

void FUN_008c6cb0(f32 *pos, f32 r, i32 extra) {
    if (pos != 0 && g_unk0105ff18 < 32) {
        *(NUVEC *)&g_unk0105fa4c[g_unk0105ff18].x = *(NUVEC *)pos;
        g_unk0105fa4c[g_unk0105ff18].r = r;
        g_unk0105fa4c[g_unk0105ff18].r2 = r * r;
        g_unk0105fa4c[g_unk0105ff18].extra = extra;
        g_unk0105ff18++;
    }
}

void FUN_008c6cb0(f32 *pos, f32 r, i32 extra);
