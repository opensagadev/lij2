// from lb1 gameapi/saveload_unk.cpp

#include "../batman/pcsettings_unk.h"
#include "../nu2api/nu3d/pc/pc_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gameapi_types.h"
#include "menu_unk.h"
#include <stddef.h>
#include <stdio.h>
typedef void (*SAVE_VOID_FN)(void);

extern i32 MenuA;
typedef i32 (*SAVE_HASH_FN)(void);

#undef IS_BUTTON

void MenuDrawTextColoured(char *text, i32 red, i32 green, i32 blue);

void _DrawMenuEntryEx(MENU *menu, char *text, u8 alpha);

void _DrawMenuEntryEx(MENU *menu, char *text, u8 alpha);

extern const char *g_pcStringTable[40];
extern i32 g_pcStringsInit;
void PCInitStrings(void);

static inline const char *MenuSettingsString(i32 index) {
    if (!g_pcStringsInit) {
        PCInitStrings();
    }
    return g_pcStringTable[index];
}

void FUN_00a97cd0(MENU *menu) {
    MenuDrawTextColoured((char *)MenuSettingsString(28), 255, 255, 255);
    _DrawMenuEntryEx(menu, (char *)MenuSettingsString(13), (u8)MenuA);
}

void MenuDrawQuit(MENU *menu) {
    _DrawMenuEntryEx(menu, (char *)MenuSettingsString(3), (u8)MenuA);
    _DrawMenuEntryEx(menu, (char *)MenuSettingsString(1), (u8)MenuA);
}
