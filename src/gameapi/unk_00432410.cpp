// from saga-pc legogame/hub.cpp

#include "../nu2api/nucore/common.h"
#include <new>
#define MENU_MISSIONS 8
#define MENU_CUSTOMISER 12
#define MENU_SHOP 13
#define MENU_MINIKIT 14
#define MENU_SELECT_MODE 15
#define MENU_BONUS_MODE 16
#define MENU_FREE_PLAY 17
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
extern "C" i32 GetMenuID(void);
extern "C" i32 Hub_InMenu(void);

extern "C" i32 Hub_InMenu(void) {
    i32 id = GetMenuID();
    return id == MENU_SHOP || id == MENU_CUSTOMISER || id == MENU_MINIKIT || id == MENU_SELECT_MODE || id == MENU_BONUS_MODE ||
           id == MENU_FREE_PLAY || id == MENU_MISSIONS;
}
