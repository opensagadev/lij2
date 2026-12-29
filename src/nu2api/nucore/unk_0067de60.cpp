// from lij1 nu2api/nucore/unk_006ac490.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

struct NuPad {
    unsigned char connected; // 0x0
    u8 pad01[0x8f];
};

extern NuPad g_nuPads[16];

struct NuPadUnk0aecb64 {
    int pad;   // 0x0
    int value; // 0x4
    u8 pad08[0x4];
};

extern NuPadUnk0aecb64 g_nuPadUnk0aecb64[4];
void FUN_0065f030(int);
extern int g_unk00fd7170;

void NuPadSetMotors(int *slot) {
    if (g_unk00fd7170) {
        int pad = *slot;
        if (g_nuPads[pad].connected) {
            FUN_0065f030(pad);
            return;
        }
    }
    int pad = g_nuPadUnk0aecb64[*slot].value;
    if (pad != -1) {
        FUN_0065f030(pad);
    }
}
