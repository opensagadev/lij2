// from lij1 gameapi/unk_00619a40.cpp

#include "../nu2api/nucore/common.h"

struct Slot00ad1c60 {
    u8 active; // 0x0
    u8 pad01[0xf];
    void *ptr; // 0x10
    u8 pad14[0xc];
};

extern Slot00ad1c60 lij1_var_00ad1c60[1];

Slot00ad1c60 *FUN_004127e0(void *p) {
    if (!p) {
        return 0;
    }
    for (i32 i = 0; i < 1; i++) {
        if (lij1_var_00ad1c60[i].active && lij1_var_00ad1c60[i].ptr == p) {
            return &lij1_var_00ad1c60[i];
        }
    }
    return 0;
}
