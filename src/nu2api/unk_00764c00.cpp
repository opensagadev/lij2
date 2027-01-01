// from lij1 nu2api/nulgt_unk.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>

struct Unk007213b0Data {
    u8 pad00[0x12c];
    u8 *bits; // 0x12c
};

struct Unk006f8d00Obj {
    u8 pad00[0x4];
    i32 count;             // 0x4
    Unk007213b0Data *data; // 0x8
    u8 pad0c[0x70];
};

void __fastcall FUN_00764c00(Unk006f8d00Obj *o) {
    memset(o->data->bits, 0, (o->count + 7) / 8);
}
