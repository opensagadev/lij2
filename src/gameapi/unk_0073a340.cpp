// from lij1 gameapi/unk_005df180.cpp

#include "../nu2api/nucore/common.h"
i32 NuStrICmp(const char *a, const char *b);
extern char g_unk0104db50[], g_unk009359b8[];

i32 FUN_0073a340(const char *name) {
    for (i32 i = 0; i < 32; i++) {
        if (NuStrICmp(g_unk0104db50 + i * 0x280, name) == 0) {
            return i;
        }
    }
    return -1;
}
