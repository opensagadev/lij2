// from saga-pc gameapi/gamemenuall.cpp

#include "../nu2api/nucore/common.h"
struct menu_s;
extern "C" i32 MenuLoadOccurred;

typedef struct menu_s {
    u8 pad00[0x10];
    i16 last_column; // 0x10
    i16 last_row;    // 0x12
    i16 menu;        // 0x14
    u8 pad16[0xc6];
    i32 state; // 0xdc
} MENU;

#define MENU_NO_MEMORY_CARD 1004
#define MENU_NO_DATA 1005
#define MENU_FILE_CORRUPT 1020
MENU *NewMenuBatte(i32 menu_id, i32 remember, i32 argument);
extern "C" i32 Menu_InLoadFlow;
extern "C" i32 memcard_cardchanged;
extern "C" i32 memcard_slotsused;
extern "C" i32 MenuLoadStarted;
extern i32 g_unk0109b220;
void FUN_00a98bf0(MENU *);
extern "C" i32 SAVESLOTS;
extern "C" i32 saveload_cardtype;
extern "C" i32 saveload_cardformatted;
extern "C" i32 saveload_savepresent;
extern "C" i32 saveload_filecorrupt;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
extern i32 MenuLoadOccurred;
extern i32 MenuLoadStarted;
extern i32 Menu_InLoadFlow;
extern i32 lastslot;
extern i32 slideleft;
extern i32 slideright;

void FUN_00a98bf0(MENU *menu) {
    i32 last_column = SAVESLOTS;
    memcard_cardchanged = 0;
    if (last_column > 6) {
        last_column = memcard_slotsused;
    }
    menu->last_column = (i16)(last_column - 1);
    menu->state = 2;
    menu->last_row = 1;
    slideright = slideleft = lastslot = 0;
    Menu_InLoadFlow = 1;
    g_unk0109b220 = 3;
    MenuLoadOccurred = 0;
    MenuLoadStarted = 0;
    if (saveload_filecorrupt != 0) {
        NewMenuBatte(MENU_FILE_CORRUPT, -1, -1);
    } else if (saveload_cardtype != 2) {
        NewMenuBatte(MENU_NO_MEMORY_CARD, -1, -1);
    } else if (saveload_savepresent == 0 || saveload_cardformatted == 0) {
        NewMenuBatte(MENU_NO_DATA, -1, -1);
    }
}

extern i32 memcard_cardchanged;
extern i32 memcard_slotsused;
extern i32 SAVESLOTS;
