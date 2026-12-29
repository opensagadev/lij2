// from lij1 gameapi/menu_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdio.h>
#include <string.h>
i32 NuStrCpy(char *dst, const char *src);
extern i32 memcard_cardchanged;
extern i32 saveload_savepresent;

typedef struct menu_s {
    // size 0xe0
    f32 menu_time;
    f32 time_04;         // 0x4
    i16 selected_column; // 0x8
    i16 selected_row;    // 0xa
    i16 first_column;    // 0xc
    i16 first_row;       // 0xe
    i16 last_column;     // 0x10
    i16 last_row;        // 0x12
    i16 menu;            // 0x14
    u8 pad16;
    i8 flags_17;             // 0x17
    f32 transition_time;     // 0x18
    f32 transition_duration; // 0x1c
    f32 repeat_up_time;      // 0x20
    f32 repeat_down_time;    // 0x24
    f32 repeat_left_time;    // 0x28
    f32 repeat_right_time;   // 0x2c
    u8 repeat_up_count;      // 0x30
    u8 repeat_down_count;    // 0x31
    u8 repeat_left_count;    // 0x32
    u8 repeat_right_count;   // 0x33
    i32 selected_item;       // 0x34
    u8 pad38[0x4];
    i32 selected_item_column; // 0x3c
    i32 previous_item;        // 0x40
    u32 buttons_held;         // 0x44
    u32 buttons_pressed;      // 0x48
    i32 column_count;         // 0x4c
    i32 row_count;            // 0x50
    u8 pad54[0x4];
    i32 up_pressed;        // 0x58
    i32 down_pressed;      // 0x5c
    i32 left_pressed;      // 0x60
    i32 right_pressed;     // 0x64
    i32 confirm_pressed;   // 0x68
    i32 cancel_pressed;    // 0x6c
    i32 up_held;           // 0x70
    i32 down_held;         // 0x74
    i32 left_held;         // 0x78
    i32 right_held;        // 0x7c
    u32 start_pressed;     // 0x80
    u32 select_pressed;    // 0x84
    u32 action_04_pressed; // 0x88
    u32 action_08_pressed; // 0x8c
    u8 pad90[0x48];
    i32 input_disabled; // 0xd8
    i32 state;          // 0xdc
} MENU;

extern u8 MENUHEADERR;
extern i32 header_r;
extern char MenuHeader[];
extern u8 MENUHEADERG;
extern u8 MENUHEADERB;
extern i32 header_g;
extern i32 header_b;
struct menu_s;
extern i32 saveload_slotused[];
extern i32 memcard_slot;
extern i32 SAVESLOTS;
extern i32 Menu_InHeaderSave;
MENU *NewMenuBatte(i32 menu_id, i32 menu_y, i32 unused);
extern i32 SAVESIZE_ADDITIONAL;
extern i32 saveload_freespace;
extern i32 saveload_cardtype;
extern i32 saveload_cardformatted;
extern i32 saveload_filecorrupt;
extern i32 memcard_slotsused;
extern i32 MenuSaveOccurred;
extern i32 Menu_DisableCancel;
extern i32 Menu_InSaveFlow;
extern i32 Menu_LastFlow;
extern "C" i32 lastslot;
extern "C" i32 slideright;
extern "C" i32 slideleft;
extern unsigned short *g_txt_GEN_SAVEGAME;

void MenuEnterSave(MENU *menu) {
    MenuSaveOccurred = 0;
    memcard_cardchanged = 0;
    Menu_DisableCancel = 0;
    Menu_InSaveFlow = 1;
    Menu_LastFlow = 2;
    lastslot = 0;
    if (SAVESLOTS <= 6) {
        menu->last_column = (i16)(SAVESLOTS - 1);
        for (i32 i = 0; i < SAVESLOTS; i++) {
            if (saveload_slotused[i] == 0) {
                menu->selected_column = (i16)i;
                lastslot = menu->selected_column;
                break;
            }
        }
    } else {
        menu->last_column = (i16)memcard_slotsused;
        if (memcard_slotsused == SAVESLOTS || saveload_freespace < SAVESIZE_ADDITIONAL) {
            --menu->last_column;
        }
        menu->selected_column = menu->last_column;
        lastslot = menu->selected_column;
    }
    menu->state = 2;
    slideleft = slideright = 0;
    NuStrCpy(MenuHeader, (*(char **)&g_txt_GEN_SAVEGAME));
    menu->last_row = 1;
    header_r = MENUHEADERR;
    header_g = MENUHEADERG;
    header_b = MENUHEADERB;
    if (saveload_cardtype != 2) {
        NewMenuBatte(0x3ea, -1, -1);
    } else if (saveload_filecorrupt != 0) {
        NewMenuBatte(0x3fd, -1, -1);
    } else if (saveload_cardformatted == 0) {
        NewMenuBatte(0x3ee, 1, -1);
    } else if (saveload_savepresent == 0 && saveload_freespace < SAVESIZE_ADDITIONAL) {
        NewMenuBatte(0x3eb, -1, -1);
    } else if (Menu_InHeaderSave != 0) {
        memcard_slot = -1;
        NewMenuBatte(0x3f0, 1, -1);
    }
}
