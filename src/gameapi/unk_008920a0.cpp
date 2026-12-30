// from lb1 batman/unk_0060ce80.cpp

#include "../nu2api/nucore/common.h"
#include "menuinfo_unk.h"
#include <xmmintrin.h>
#include <string.h>

struct GAMEMENU_s {
    u8 pad00[0x14];
    i16 menu; // 0x14
    u8 pad16[0xca];
};

extern i32 g_unk00ed45fc;

extern GAMEMENU_s GameMenu[10];
extern MENUFNINFO MenuInfo[0x64];

i32 GetParentMenuID() {
    i32 i = g_unk00ed45fc;
    if (i <= 1) {
        return -1;
    }
    i--;
    i16 menu = GameMenu[i].menu;
    if (menu == -1) {
        return -1;
    }
    return MenuInfo[GameMenu[i].menu].id;
}

i32 MenuHasParentWithId(i32 id) {
    i32 i = g_unk00ed45fc - 1;
    if (i > 0) {
        do {
            i16 menu = GameMenu[i].menu;
            if (menu >= 0 && MenuInfo[menu].id == id) {
                return 1;
            }
            i--;
        } while (i > 0);
    }
    return 0;
}
