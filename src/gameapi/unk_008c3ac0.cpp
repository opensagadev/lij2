// from lij1 gameapi/unk_00619a40.cpp

#include "../nu2api/nucore/common.h"

struct Slot00ad1c60 {
    u8 active; // 0x0
    u8 pad01[0x3];
};

extern Slot00ad1c60 g_unk0105f8b0[1];

Slot00ad1c60 *FUN_008c3ac0() {
    for (i32 i = 0; i < 1; i++) {
        if (!g_unk0105f8b0[i].active) {
            return &g_unk0105f8b0[i];
        }
    }
    return 0;
}
