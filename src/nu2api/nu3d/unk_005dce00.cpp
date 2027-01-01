// from lij1 nu2api/nu3d/nuinstsurfgeom_gen.cpp

#include "../../nu2api/nucore/common.h"

struct InstSurfEntry44 {
    void *key; // 0x0
    u8 pad04[0x70];
};

extern i32 g_unk00fd64d4;
extern InstSurfEntry44 *g_unk00fd64d8;

InstSurfEntry44 *FUN_005dce40(void *key) {
    for (i32 i = 0; i < g_unk00fd64d4; i++) {
        if (key == g_unk00fd64d8[i].key) {
            return &g_unk00fd64d8[i];
        }
    }
    return 0;
}

InstSurfEntry44 *FUN_005dce00(void *key) {
    for (i32 i = 0; i < g_unk00fd64d4; i++) {
        if (key == g_unk00fd64d8[i].key) {
            return &g_unk00fd64d8[i];
        }
    }
    return 0;
}
