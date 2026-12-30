// from lb1 gameapi/menu_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdio.h>
#include <string.h>

static f32 FUN_009645b0(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

struct nuvec_s;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct GAMEMENU_s {
    u8 pad00[0x14];
    i16 menu; // 0x14
    u8 pad16[0xca];
};

extern f32 MenuAlpha;
extern i32 g_unk00ed45fc;
static f32 FUN_009645b0(i32 angle);
struct menu_s;
typedef void (*MENUFN)(struct menu_s *menu);

typedef struct MENUFNINFO {
    u8 pad00[0xc];
    MENUFN update_fn; // 0xc
    u8 pad10[0x8];
    u8 wrap_rows; // 0x18
    u8 pad19[0x3];
} MENUFNINFO;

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

extern MENUFNINFO MenuInfo[0x64];
extern i32 MenuFadeEnabled;
extern GAMEMENU_s GameMenu[10];
extern i32 MenuSFX;
extern f32 menu_pulsate_speed;
extern i32 MENUSFX_MENUMOVE;
extern i32 MenuA;
extern i32 MenuValidated;
MENU *NewMenuBatte(i32 menu_id, i32 menu_y, i32 unused);

void MenuRepeat(i32 *held, i32 *repeat, f32 *repeat_time, u8 *repeat_count, f32 interval, f32 elapsed);

extern i32 MenuResult;
extern i32 menu_pulsate_angle;
extern f32 menu_pulsate;
extern f32 sfx_wait;
extern f32 g_menuPromptAlphaMin;
extern i32 MenuSuppressUpHeld;
extern i32 MenuSuppressDownHeld;
extern i32 MenuSuppressLeftHeld;
extern i32 MenuSuppressRightHeld;
void lb1_fn_PlaySfxById(i32 sfx_id, nuvec_s *position);

i32 FUN_00a982b0(u32 primary_held, u32 primary_pressed, u32 alternate_held, u32 alternate_pressed, f32 elapsed, u32 confirm_mask,
                 u32 cancel_mask, u32 start_mask, u32 select_mask) {
    i32 previous_item = 0;
    MENU *menu;
    u32 held;
    u32 pressed;
    i32 up_pressed;
    i32 down_pressed;
    i32 left_pressed;
    i32 right_pressed;
    i32 up_held;
    i32 down_held;
    i32 left_held;
    i32 right_held;
    i32 confirm_pressed;
    i32 cancel_pressed;
    u32 start_pressed;
    u32 select_pressed;
    u32 action_04_pressed;
    u32 action_08_pressed;
    i32 output_up_pressed;
    i32 output_down_pressed;
    i32 column_count;
    i32 row_count;
    i32 row_clamped;
    i16 first_column;
    i16 last_column;
    i16 first_row;
    i16 last_row;

    MenuResult = 0;
    if (MenuValidated == 0) {
        return 0;
    }

    menu = (MENU *)&GameMenu[g_unk00ed45fc];
    if (MenuFadeEnabled != 0) {
        if (MenuAlpha < 1.0f) {
            MenuAlpha += elapsed + elapsed;
            if (MenuAlpha > 1.0f) {
                MenuAlpha = 1.0f;
            }
        }
    } else {
        MenuAlpha = 1.0f;
    }

    MenuA = (i32)(FUN_009645b0((i32)(MenuAlpha * 16384.0)) * 128.0);

    if (menu_pulsate_speed > 0.0f) {
        menu_pulsate_angle += (i32)(elapsed * 65536.0 * menu_pulsate_speed);
        menu_pulsate = (FUN_009645b0(menu_pulsate_angle) + 1.0) * 0.5;
    } else {
        menu_pulsate = 0.0f;
    }
    MenuSFX = -1;
    if (sfx_wait > 0.0f) {
        sfx_wait -= elapsed;
    }
    if (menu->menu == -1) {
        return 0;
    }

    held = primary_held;
    pressed = primary_pressed;
    if ((held & 0xf000) == 0) {
        held |= alternate_held;
    }
    if ((pressed & 0xf000) == 0) {
        pressed |= alternate_pressed;
    }

    if (MenuAlpha < g_menuPromptAlphaMin) {
        held = 0;
        pressed = 0;
    }

    up_pressed = pressed & 0x1000;
    down_pressed = pressed & 0x4000;
    left_pressed = pressed & 0x8000;
    right_pressed = pressed & 0x2000;
    up_held = held & 0x1000;
    if (MenuSuppressUpHeld != 0) {
        if (up_held != 0) {
            up_held = 0;
        } else {
            MenuSuppressUpHeld = 0;
        }
    }
    down_held = held & 0x4000;
    if (MenuSuppressDownHeld != 0) {
        if (down_held != 0) {
            down_held = 0;
        } else {
            MenuSuppressDownHeld = 0;
        }
    }
    left_held = held & 0x8000;
    if (MenuSuppressLeftHeld != 0) {
        if (left_held != 0) {
            left_held = 0;
        } else {
            MenuSuppressLeftHeld = 0;
        }
    }
    right_held = held & 0x2000;
    if (MenuSuppressRightHeld != 0) {
        if (right_held != 0) {
            right_held = 0;
        } else {
            MenuSuppressRightHeld = 0;
        }
    }

    action_04_pressed = pressed & 4;
    action_08_pressed = pressed & 8;
    confirm_pressed = pressed & confirm_mask;
    cancel_pressed = pressed & cancel_mask;
    start_pressed = pressed & start_mask;
    select_pressed = pressed & select_mask;
    if (menu->time_04 == 0.0f) {
        confirm_pressed = cancel_pressed = 0;
    }

    if (up_pressed != 0 && down_pressed != 0) {
        up_pressed = down_pressed = 0;
    }
    if (left_pressed != 0 && right_pressed != 0) {
        left_pressed = right_pressed = 0;
    }
    if (up_held != 0 && down_held != 0) {
        up_held = down_held = 0;
    }
    if (left_held != 0 && right_held != 0) {
        left_held = right_held = 0;
    }
    if (action_04_pressed != 0 && action_08_pressed != 0) {
        action_04_pressed = action_08_pressed = 0;
    }

    output_up_pressed = up_pressed;
    output_down_pressed = down_pressed;
    if (menu->input_disabled != 0) {
        up_pressed = 0;
        down_pressed = 0;
        start_pressed = 0;
        confirm_pressed = 0;
        cancel_pressed = 0;
    }

    MenuRepeat(&up_held, &up_pressed, &menu->repeat_up_time, &menu->repeat_up_count, 0.1f, elapsed);
    MenuRepeat(&down_held, &down_pressed, &menu->repeat_down_time, &menu->repeat_down_count, 0.1f, elapsed);
    MenuRepeat(&left_held, &left_pressed, &menu->repeat_left_time, &menu->repeat_left_count, 0.1f, elapsed);
    MenuRepeat(&right_held, &right_pressed, &menu->repeat_right_time, &menu->repeat_right_count, 0.1f, elapsed);

    first_column = menu->first_column;
    last_column = menu->last_column;
    column_count = last_column - first_column + 1;
    first_row = menu->first_row;
    last_row = menu->last_row;
    row_count = last_row - first_row + 1;
    if (menu->transition_time < menu->transition_duration) {
        confirm_pressed = cancel_pressed = 0;
        menu->transition_time += elapsed;
        if (menu->transition_time >= menu->transition_duration) {
            menu->transition_time = menu->transition_duration;
            if (menu->flags_17 != -1) {
                NewMenuBatte(menu->flags_17, -1, -1);
            }
        }
    } else {
        row_clamped = 0;
        previous_item = menu->selected_row;
        if (menu->selected_row < first_row) {
            menu->selected_row = first_row;
            row_clamped = 1;
        } else if (menu->selected_row > last_row) {
            menu->selected_row = last_row;
            row_clamped = 1;
        } else if (MenuInfo[menu->menu].wrap_rows != 0) {
            if (down_pressed != 0) {
                if (++menu->selected_row > last_row) {
                    menu->selected_row = first_row;
                }
            } else if (up_pressed != 0) {
                if (--menu->selected_row < first_row) {
                    menu->selected_row = last_row;
                }
            }
        } else if (down_pressed != 0 && menu->selected_row < last_row) {
            ++menu->selected_row;
        } else if (up_pressed != 0 && menu->selected_row > first_row) {
            --menu->selected_row;
        }
        if (menu->selected_row != previous_item) {
            menu->time_04 = 0.0f;
            if (row_clamped == 0) {
                MenuSFX = MENUSFX_MENUMOVE;
            }
        }
        if (menu->state == 1 || (menu->state == 2 && menu->selected_row == 0) || (menu->state == 3 && menu->selected_row != last_row)) {
            previous_item = menu->selected_column;
            if (menu->selected_column < menu->first_column) {
                menu->selected_column = menu->first_column;
            } else if (menu->selected_column > menu->last_column) {
                menu->selected_column = menu->last_column;
            }
            if (right_pressed != 0 && menu->selected_column < menu->last_column) {
                ++menu->selected_column;
            } else if (left_pressed != 0 && menu->selected_column > menu->first_column) {
                --menu->selected_column;
            }
            if (menu->selected_column != previous_item) {
                MenuSFX = MENUSFX_MENUMOVE;
                menu->time_04 = 0.0f;
            }
        }
    }
    menu->selected_item = menu->selected_row;
    menu->selected_item_column = menu->selected_column;
    menu->previous_item = previous_item;
    menu->buttons_held = held;
    menu->buttons_pressed = pressed;
    menu->column_count = column_count;
    menu->row_count = row_count;
    menu->up_pressed = output_up_pressed;
    menu->down_pressed = output_down_pressed;
    menu->left_pressed = left_pressed;
    menu->right_pressed = right_pressed;
    menu->confirm_pressed = confirm_pressed;
    menu->cancel_pressed = cancel_pressed;
    menu->up_held = up_held;
    menu->down_held = down_held;
    menu->left_held = left_held;
    menu->right_held = right_held;
    menu->start_pressed = start_pressed;
    menu->select_pressed = select_pressed;
    menu->action_04_pressed = action_04_pressed;
    menu->action_08_pressed = action_08_pressed;
    menu->menu_time += elapsed;
    menu->time_04 += elapsed;

    if (MenuInfo[menu->menu].update_fn != 0) {
        MenuInfo[menu->menu].update_fn(menu);
    }
    if (MenuSFX != -1 && menu->input_disabled == 0) {
        lb1_fn_PlaySfxById(MenuSFX, 0);
        MenuSFX = -1;
    }
    return MenuResult;
}
