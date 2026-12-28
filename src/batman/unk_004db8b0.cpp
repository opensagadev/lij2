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
