// from lij1 gameapi/unk_00581890.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>
extern void *g_unk00c933c0[];

struct Unk0057f830 {
    void **vtbl; // 0x0
    u8 pad04[0xc];
    i32 f4; // 0x10
    u8 pad14[0x8];
    char data[0x80]; // 0x1c
    Unk0057f830 *Init();
};

Unk0057f830 *Unk0057f830::Init() {
    f4 = 0;
    vtbl = g_unk00c933c0;
    memset(data, 0, 0x40);
    return this;
}
