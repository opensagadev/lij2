// from lb1 batman/gameai_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

struct GameObject_s {
    u8 pad00[0x1648];
};

extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;
struct GameObject_s;
struct Unk449f70Obj;

struct Unk449f70Inner {
    u8 pad00[0x204];
    u8 f13c; // 0x204
    u8 pad205[0xd3];
    u16 f1d8; // 0x2d8
    u8 pad2da[0x2];
};

struct Unk449f70Mid {
    u8 pad00[0x2c];
    Unk449f70Inner *inner; // 0x2c
};

struct Unk449f70Obj {
    u8 pad00[0x48];
    u32 f1f8; // 0x48
    u8 f1fc;  // 0x4c
    u8 pad4d[0x19b];
    u8 f3c8; // 0x1e8
    u8 pad1e9[0x1de7];
    Unk449f70Mid *mid; // 0x1fd0
    u8 pad1fd4[0x2fc];
};

i32 FUN_00787560() {
    i32 sum = 0;
    Unk449f70Obj *o = (Unk449f70Obj *)Obj;
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++, o++) {
        if ((o->f1fc & 1) && (o->f1f8 & 0x400) && o->f3c8 != 0xff && (o->mid->inner->f13c & 0x40) == 0) {
            sum += o->mid->inner->f1d8;
        }
    }
    return sum;
}
