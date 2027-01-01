// from lb1 batman/unk_004db8b0.cpp

#include "../gameapi/emptystring_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include <string.h>
void *LevelHackData = 0;

i32 LevelHackDataSize = 0;

void *OldLevelHackData = 0;

f32 LevelHackSendTimer = 0.0f;

// from saga-pc legoapi/netplay.cpp
void *SetLevelHack(i32 size) {
    memset(OldLevelHackData, 0, 0x80);
    memset(LevelHackData, 0, 0x80);
    LevelHackSendTimer = 0.0f;
    LevelHackDataSize = size;
    return OldLevelHackData;
}

// from lij1 legogame/unk_005fa270.cpp

struct NetCharView {
    u8 pad00[0x848];
    i16 v9ba; // 0x848
    u8 pad84a[0x9];
    char v9c5; // 0x853
    u8 pad854[0x172];
};

extern i32 g_unk00ec6edc;

i32 FUN_00597250(struct GameObject_s *p_, i32 v) {
    NetCharView *p = (NetCharView *)p_;
    if (g_unk00ec6edc != -1 && p && p->v9c5 == g_unk00ec6edc && p->v9ba == v) {
        return 1;
    }
    return 0;
}

// from saga-pc legoapi/netplay.cpp
extern "C" i32 NetPlay_Pack8x4(i8 a, u8 b, u8 c, u8 d) {
    return (((((a << 8) | b) << 8) | c) << 8) | d;
}

// from saga-pc legoapi/netplay.cpp
extern "C" void NetPlay_Unpack16x2(u32 value, u16 *high, u16 *low) {
    *high = (value >> 16);
    *low = value;
}

extern "C" void NetPlay_Unpack8x4(i32 value, u8 *a, u8 *b, u8 *c, u8 *d) {
    *a = ((u32)value >> 26) & 0x3f;
    *b = value >> 16;
    *c = value >> 8;
    *d = value;
}
