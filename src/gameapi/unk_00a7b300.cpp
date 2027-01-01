// from lij1 gameapi/menu_unk.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>

struct GAMEMENU_s {
    u8 pad00[0x14];
    i16 menu; // 0x14
    u8 pad16[0xca];
};

extern i32 g_unk00ed45fc;
void Unk_00630ea0(i32 unk);
extern GAMEMENU_s GameMenu[10];
extern i32 MenuSFX;

void MenuReset(void) {
    memset(GameMenu, 0, sizeof(GameMenu));
    GameMenu[0].menu = -1;
    MenuSFX = -1;
    g_unk00ed45fc = 0;
    Unk_00630ea0(-1);
}
