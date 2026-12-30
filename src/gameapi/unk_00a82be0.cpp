// from lb1 gameapi/saveload_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdio.h>
struct menu_s;

typedef struct menu_s {
    u8 pad00[0x14];
    i16 menu; // 0x14
    u8 pad16[0x76];
    i32 draw_item; // 0x8c
    u8 pad90[0x4];
    f32 draw_x; // 0x94
    f32 draw_y; // 0x98
    f32 draw_z; // 0x9c
    u8 pada0[0x24];
    f32 *item_offsets;     // 0xc4
    f32 item_offset_scale; // 0xc8
    u8 padcc[0x4];
    f32 item_scale_x; // 0xd0
    f32 item_spacing; // 0xd4
    u8 padd8[0x8];
} MENU;

extern i32 menu_flash;
extern u8 MENUFLASH0R;
extern u8 MENUFLASH0G;
extern u8 MENUFLASH0B;
extern u8 MENUFLASH1R;
extern u8 MENUFLASH1G;
extern u8 MENUFLASH1B;
extern f32 menu_pulsate;
extern u8 MENUENTRYR;
extern u8 MENUENTRYG;
extern u8 MENUENTRYB;
extern f32 MenuTextScale;

void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);

void Text3DEx2(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);

extern f32 MENUDY;

void MenuSmartTextEx(char *, f32, f32, f32, f32, f32, f32, u32, u8, u8, u8, f32, i32, void *, i32, i32);

void MenuSmartTextEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u8 red, u8 green, u8 blue, f32 max_width,
                     i32 max_lines, void *box, i32 suppress, i32 alpha);

extern "C" f32 dme_sx;
extern "C" f32 dme_sy;
extern f32 g_unk00ed465c;
extern "C" i32 dme_align;
extern "C" i32 dme_rgb;
extern "C" u8 dme_b;
extern "C" u8 dme_r;
extern "C" u8 dme_g;

void _DrawMenuEntryEx(MENU *menu, char *text, u8 alpha) {
    MENU *view = menu;
    f32 scale;
    f32 spacing;

    union {
        u8 byte;
        u32 slot;
    } red, green, blue;

    alpha = alpha > 128 ? 128 : alpha;
    scale = (view->item_scale_x == 0.0f ? MenuTextScale : view->item_scale_x) * dme_sy;
    spacing = (view->item_spacing == 0.0f ? MENUDY : view->item_spacing) * dme_sy;
    if (view->item_offsets != NULL) {
        f32 *offs = view->item_offsets;
        Text3DEx2(text, (f32)(view->draw_x + (f64)(offs[0] * view->item_offset_scale)),
                  (f32)(view->draw_y + (f64)offs[1] * view->item_offset_scale), view->draw_z, (f32)((f64)scale * dme_sx), scale, scale,
                  dme_align, 0, 0, 0, alpha >> 2);
    }
    if (view->draw_item >= *(i16 *)((u8 *)view + 0xe) && view->draw_item <= *(i16 *)((u8 *)view + 0x12)) {
        if (view->draw_item == *(i16 *)((u8 *)menu + 0xa)) {
            if (menu_flash != 0) {
                red.byte = MENUFLASH0R;
                green.byte = MENUFLASH0G;
                blue.byte = MENUFLASH0B;
            } else {
                red.byte = MENUFLASH1R;
                green.byte = MENUFLASH1G;
                blue.byte = MENUFLASH1B;
            }
            if (menu_pulsate > 0.0f) {
                red.byte = (u8)(MENUFLASH0R * (f64)menu_pulsate + MENUFLASH1R * (1.0 - menu_pulsate));
                green.byte = (u8)(MENUFLASH0G * (f64)menu_pulsate + MENUFLASH1G * (1.0 - menu_pulsate));
                blue.byte = (u8)(MENUFLASH0B * (f64)menu_pulsate + MENUFLASH1B * (1.0 - menu_pulsate));
            }
        } else if (dme_rgb != 0) {
            red.byte = dme_r;
            green.byte = dme_g;
            blue.byte = dme_b;
        } else {
            red.byte = MENUENTRYR;
            green.byte = MENUENTRYG;
            blue.byte = MENUENTRYB;
        }
        if (view->item_offsets != NULL) {
            Text3DEx(text, view->draw_x, view->draw_y, view->draw_z, (f32)((f64)scale * dme_sx), scale, scale, dme_align, red.slot,
                     green.slot, blue.slot, alpha);
        } else {
            MenuSmartTextEx(text, view->draw_x, view->draw_y, view->draw_z, (f32)((f64)scale * dme_sx), scale, scale, dme_align, red.slot,
                            green.slot, blue.slot, g_unk00ed465c, 1, NULL, 0, alpha);
        }
    }
    ++view->draw_item;
    view->draw_y += spacing;
    dme_rgb = 0;
    dme_align = 0;
    dme_sx = 1.0f;
    dme_sy = 1.0f;
}

void _DrawMenuEntryEx(MENU *menu, char *text, u8 alpha);
