// from lij1 gameapi/unk_0060ce20.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>

struct Unk006370f0Ent {
    u32 x, y, z; // 0x0
    f32 r, r2;   // 0xc
};

extern i32 g_unk0105ff14;
extern Unk006370f0Ent g_unk0105fdc8[];

struct Unk0060ce80Info {
    u8 pad00[0x232];
    u8 b232; // 0x232
};

struct Unk0060ce80Mid {
    u8 pad00[0x24];
    Unk0060ce80Info *info24; // 0x24
};

struct Unk0060ce80Obj {
    u8 pad00[0x54];
    Unk0060ce80Mid *mid54; // 0x54
    u8 pad58[0x1f7];
    i8 b24f; // 0x24f
    u8 pad250[0x11c8];
    u32 flags1418; // 0x1418
};

extern u32 lij1_var_009359cc[][7];

static i32 Unk_0060ce80(Unk0060ce80Obj *o) {
    if (!(o->flags1418 & 0x100)) {
        u8 b = o->mid54->info24->b232;
        if (b) {
            u32 m = lij1_var_009359cc[o->b24f][0];
            if (m & 0x700000) {
                if ((m & 0x100000) && (b & 1)) {
                    return 1;
                }
                if ((m & 0x200000) && (b & 2)) {
                    return 1;
                }
                if ((m & 0x400000) && (b & 4)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

extern u32 ClimbTypes[][7];
extern i32 g_unk00ec6730;
void Hint_SetComplete(i32 id);

i32 FUN_008c6dd0(f32 *pos, Unk0060ce80Obj *o) {
    i32 n = g_unk0105ff14;
    if (n != 0) {
        i32 i;
        Unk006370f0Ent *e = g_unk0105fdc8;
        for (i = 0; i < n; i++, e++) {
            f32 dx = pos[0] - *(f32 *)&e->x;
            f32 dz = pos[2] - *(f32 *)&e->z;
            f32 d = dx * dx + dz * dz;
            if (d < e->r2) {
                if (o != 0 && Unk_0060ce80(o)) {
                    if (*(i8 *)((char *)o + 0x251) >= 0 && *(i8 *)((char *)o + 0x251) < 0x20 &&
                        (ClimbTypes[*(i8 *)((char *)o + 0x251)][0] & 0x80000)) {
                        Hint_SetComplete(g_unk00ec6730);
                    }
                }
                return 1;
            }
        }
    }
    return 0;
}
