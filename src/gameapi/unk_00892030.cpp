// from saga-pc legoapi/menus.cpp

#include "../nu2api/nucore/common.h"
#include <new>
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct menu_s {
    u8 pad00[0x14];
    i16 menu; // 0x14
    u8 pad16[0x7e];
    f32 draw_x; // 0x94
    u8 pad98[0x48];
} MENU;

extern i32 MenuA;
void _DrawMenuEntryEx(MENU *, char *, u8);
extern "C" i32 dme_align;
struct menu_s;
extern unsigned int g_unk0105d46c;
extern "C" f32 PauseMenus_X;
#pragma pack(push, 1)
#pragma pack(pop)
extern i32 Paused;
extern "C" void GameDrawMenuEntry(MENU *menu, char *text);

extern "C" void GameDrawMenuEntry(MENU *menu, char *text) {
    if (Paused != 0) {
        dme_align = (*(i32 *)&g_unk0105d46c);
        menu->draw_x = PauseMenus_X;
    }
    _DrawMenuEntryEx(menu, text, (u8)MenuA);
}
