// from lb1 batman/unk_0059d680.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

struct MENU_s {
    u8 pad00[0xa];
    i16 selected_row; // 0xa
    u8 pad0c[0x2];
    i16 first_row; // 0xe
    u8 pad10[0x2];
    i16 last_row; // 0x12
    u8 pad14[0x20];
    i32 selected_item; // 0x34
    u8 pad38[0x30];
    i32 cancel_pressed; // 0x68
    i32 up_held;        // 0x6c
    i32 down_held;      // 0x70
    u8 pad74[0x34];
};

extern u32 g_unk00ec6410;

struct TextViewPad {
    u8 pad00[0x4];
    u32 buttons_held; // 0x4
};

struct TextViewPlayer {
    u8 pad00[0x1730];
    TextViewPad *pad; // 0x1730
};

struct GameObject_s;
extern GameObject_s *Player[8];
void BackupMenu(void);

void MenuUpdateViewTextStrings(MENU_s *menu) {
    if (menu->cancel_pressed != 0) {
        BackupMenu();
        return;
    }
    if ((Player[0] == NULL || (((TextViewPlayer *)Player[0])->pad->buttons_held & g_unk00ec6410) == 0) &&
        (Player[1] == NULL || (((TextViewPlayer *)Player[1])->pad->buttons_held & g_unk00ec6410) == 0)) {
        return;
    }
    if (menu->up_held != 0) {
        menu->selected_row -= 5;
        if (menu->selected_row < menu->first_row) {
            menu->selected_row = menu->last_row;
        }
        menu->selected_item = menu->selected_row - menu->first_row;
    } else if (menu->down_held != 0) {
        menu->selected_row += 5;
        if (menu->selected_row > menu->last_row) {
            menu->selected_row = menu->first_row;
        }
        menu->selected_item = menu->selected_row - menu->first_row;
    }
}
