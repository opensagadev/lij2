// from lij1 gameapi/unk_00644c90.cpp

#include "../nu2api/nucore/common.h"

struct GameObject_s {
    u8 pad00[0x15b0];
};

struct ClearFlagInner {
    u8 pad00[0xb0];
    u8 low : 2;  // 0xb0
    u8 bit2 : 1; // 0xb0
};

struct ClearFlagObj {
    u8 pad00[0x834];
    ClearFlagInner *inner; // 0x834
    u8 pad838[0x19];
    char id; // 0x851
    u8 pad852[0x176];
};

extern i32 g_unk00ec6ee4;

void FUN_009465c0(GameObject_s *object) {
    ClearFlagObj *o = (ClearFlagObj *)object;
    if (g_unk00ec6ee4 != -1 && o->id == g_unk00ec6ee4) {
        if (o->inner && o->inner->bit2) {
            o->inner->bit2 = 0;
        }
    }
}
