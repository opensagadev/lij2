// from lij1 nu2api/nucore/unk_006ac490.cpp

#include "../../nu2api/nucore/common.h"
#include <stdarg.h>

struct NuPadUnkaedab0 {
    u8 pad00[0x4];
    int value; // 0x4
    int valid; // 0x8
};

extern NuPadUnkaedab0 g_unk00f07b10[3];

int FUN_004127b0(int port) {
    int i;
    for (i = 0; i < 3; i++) {
        if (g_unk00f07b10[i].valid && g_unk00f07b10[i].value == port) {
            return 1;
        }
    }
    return 0;
}
