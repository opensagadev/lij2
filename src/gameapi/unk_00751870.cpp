// from lsw2 legogame/gizmopickup.cpp

#include "../nu2api/nucore/common.h"
extern "C" int FUN_0074dad0(void);

typedef struct pickup_s {
    u8 pad00[0x2c];
    unsigned char variation; /* 0x2c */ // 0x2c
    u8 pad2d[0x7];
} PICKUP;

extern "C" void SetCoinVariations(PICKUP *pickups, int count);

extern "C" void SetCoinVariations(PICKUP *pickups, int count) {
    int i;
    if (pickups) {
        for (i = 0; i < count; i++) {
            pickups[i].variation = FUN_0074dad0() / 0x4000;
        }
    }
}
