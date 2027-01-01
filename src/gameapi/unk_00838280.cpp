// from lij1 legoapi/ripples.cpp

#include "../nu2api/nucore/common.h"
#include <new>
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
i32 NuStrICmp(const char *a, const char *b);
extern const char *g_unk00eca4dc[2];

i32 FUN_00838280(char *name) {
    i32 i;
    for (i = 0; i < 2; ++i) {
        if (NuStrICmp(g_unk00eca4dc[i], name) == 0) {
            return i;
        }
    }
    return -1;
}
