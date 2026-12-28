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
extern i32 SAVESLOTS;
typedef void (*SAVE_VOID_FN)(void);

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
extern unsigned short *g_txt_GEN_NEWSAVE;
extern i32 MenuA;
extern f32 MenuTextScale;
extern i32 memcard_slotsused;
extern void (*drawslotinfofn)(f32, f32, i32, i32);
typedef i32 (*SAVE_HASH_FN)(void);

void Text3DExLimit(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green, u8 blue,
                   u8 alpha, i32 limit, u8 a14);

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
typedef struct vufnt_s VUFNT;

void UpdateSaveSlots(void);

typedef struct vufnt_s VUFNT;

extern struct vufnt_s *QFont2D;
extern void *g_unk0109b380;
extern f32 g_unk00ed59a8;
void Text3DExLimit(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green, u8 blue,
                   u8 alpha, i32 limit, u8 a14);

#undef IS_BUTTON

void Text3DEx2(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);

VUFNT *NuQFntLoadPtr(char *, char *, i32, i32, VARIPTR *, VARIPTR *);

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
typedef struct vufnt_s VUFNT;

struct FntEnt006c3f10 {
    u16 id;
    u16 idx;
};

struct FntGlyph006c3f10 {
    char pad0[8];
    f32 f8;
};

struct Fnt006c3f10 {
    char pad0[0xc];
    i32 count;
    char pad10[4];
    f32 f14;
    char pad18[0x34 - 0x18];
    FntGlyph006c3f10 *tab34;
    FntEnt006c3f10 *list38;
};

extern void *g_unk0109b380;
extern f32 g_unk00ed59a8;
void FUN_006c3f10(Fnt006c3f10 *dst, Fnt006c3f10 *src);

extern i32 MenuDrawDropShadows;

void MenuText3DShadow(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u8 red, u8 green, u8 blue, u8 alpha) {
    if (MenuDrawDropShadows != 0) {
        f32 shadow_x = (f32)((f64)x + (f64)sx * (f64)0.015f);
        f32 shadow_y = y - sy * 0.015f;
        Text3DEx2(text, shadow_x, shadow_y, z, sx, sy, sz, alignment, 0, 0, 0, (u8)alpha >> 2);
    }
    Text3DExLimit(text, x, y, z, sx, sy, sz, alignment, red, green, blue, alpha, -1, 0);
}

extern f32 g_unk00ed59a8;
void saveloadASCallEachFrame(void);

void UpdateSaveSlots(void);

extern i32 saveload_cardchanged;
extern i32 saveload_slotused[];
static i32 slideleft = 0;

static i32 slideright = 0;

static i32 lastslot = 0;

// from saga gameapi/gamemenuall.cpp
void APIMenuDrawMemCardSlots(MENU *menu, f32 y) {
    i32 count;
    i32 first;
    i32 last;
    i32 slot;
    i32 highlight;
    i32 red;
    i32 green;
    i32 blue;
    f32 x;
    f32 scale;
    if (slideleft > 0) {
        --slideleft;
    }
    if (slideright > 0) {
        --slideright;
    }
    if (SAVESLOTS > 3) {
        if (menu->selected_column != lastslot) {
            if (lastslot > menu->selected_column) {
                slideleft = 10;
            } else {
                slideright = 10;
            }
            lastslot = menu->selected_column;
        }
    }
    if (SAVESLOTS <= 3) {
        first = 0;
        last = SAVESLOTS - 1;
    } else {
        first = menu->selected_column - 1;
        if (slideright != 0) {
            --first;
        }
        last = menu->selected_column + 1;
        if (slideleft != 0) {
            ++last;
        }
    }
    if (SAVESLOTS <= 6) {
        count = SAVESLOTS;
    } else {
        count = memcard_slotsused;
    }
    if (SAVESLOTS <= 3) {
        x = (SAVESLOTS - 1) * -0.25;
    } else {
        x = 0.0 - (menu->selected_column - first) * 0.5 - slideleft * 0.5 / 10.0 + slideright * 0.5 / 10.0;
    }
    for (slot = first; slot <= last; ++slot, x += 0.5) {
        highlight = menu->selected_row == menu->first_row && menu->selected_column == slot && slideright == 0 && slideleft == 0;
        if (slot < 0 || slot > menu->last_column) {
            continue;
        }
        if (slot < count) {
            drawslotinfofn(x, y, highlight, slot);
        } else {
            if (menu->selected_column == count && menu->selected_row == 0) {
                if (menu_flash != 0) {
                    red = MENUFLASH0R;
                    green = MENUFLASH0G;
                    blue = MENUFLASH0B;
                } else {
                    red = MENUFLASH1R;
                    green = MENUFLASH1G;
                    blue = MENUFLASH1B;
                }
                if (menu_pulsate > 0.0f) {
                    red = (i32)(MENUFLASH0R * (f64)menu_pulsate + MENUFLASH1R * (1.0 - menu_pulsate));
                    green = (i32)(MENUFLASH0G * (f64)menu_pulsate + MENUFLASH1G * (1.0 - menu_pulsate));
                    blue = (i32)(MENUFLASH0B * (f64)menu_pulsate + MENUFLASH1B * (1.0 - menu_pulsate));
                }
            } else {
                red = MENUENTRYR;
                green = MENUENTRYG;
                blue = MENUENTRYB;
            }
            MenuText3DShadow((char *)g_txt_GEN_NEWSAVE, x, y, 1.0f, (f32)(MenuTextScale * (f64)0.85f), (f32)(MenuTextScale * (f64)0.85f),
                             MenuTextScale, 0, red, green, blue, (u8)MenuA);
        }
    }
    if (menu->selected_row == 0) {
        if (menu_flash != 0) {
            red = MENUFLASH0R;
            green = MENUFLASH0G;
            blue = MENUFLASH0B;
        } else {
            red = MENUFLASH1R;
            green = MENUFLASH1G;
            blue = MENUFLASH1B;
        }
        if (menu_pulsate > 0.0f) {
            red = (i32)(MENUFLASH0R * (f64)menu_pulsate + MENUFLASH1R * (1.0 - menu_pulsate));
            green = (i32)(MENUFLASH0G * (f64)menu_pulsate + MENUFLASH1G * (1.0 - menu_pulsate));
            blue = (i32)(MENUFLASH0B * (f64)menu_pulsate + MENUFLASH1B * (1.0 - menu_pulsate));
        }
    } else {
        red = MENUENTRYR;
        green = MENUENTRYG;
        blue = MENUENTRYB;
    }
    scale = MenuTextScale + MenuTextScale;
    if (slideright == 0 && slideleft == 0) {
        if (first > 0) {
            MenuText3DShadow("<", -0.8f, y, 1.0f, scale, scale, scale, 0, red, green, blue, (u8)MenuA);
        }
        if (last < menu->last_column) {
            MenuText3DShadow(">", 0.8f, y, 1.0f, scale, scale, scale, 0, red, green, blue, (u8)MenuA);
        }
    }
}

extern i32 memcard_cardchanged;

void loadsaveCallEachFrame(void) {
    saveloadASCallEachFrame();
    if (saveload_cardchanged != 0) {
        memcard_cardchanged = 1;
    }
    UpdateSaveSlots();
    memcard_slotsused = 0;
    if (saveload_savepresent != 0) {
        i32 i;
        for (i = 0; i < SAVESLOTS; ++i) {
            if (saveload_slotused[i] != 0) {
                ++memcard_slotsused;
            }
        }
    }
}

// Text3DExLimit takes two more arguments than saga's Text3DEx.
extern "C" void Text3D(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green, u8 blue) {
    Text3DExLimit(text, x, y, z, x_scale, y_scale, z_scale, alignment, red, green, blue, 128, -1, 0);
}

VUFNT *FUN_009ed4e0(char *path, char *name, variptr_u *buf, variptr_u *buf_end, i32 render_plane, f32 scale) {
    g_unk00ed59a8 = scale;
    VUFNT *r = (VUFNT *)g_unk0109b380;
    if (r == NULL) {
        r = NuQFntLoadPtr(path, name, 4, render_plane, buf, buf_end);
        g_unk0109b380 = r;
        if (r != NULL) {
            FUN_006c3f10((Fnt006c3f10 *)(*(void **)&QFont2D), (Fnt006c3f10 *)r);
            r = (VUFNT *)g_unk0109b380;
        }
    }
    return r;
}

VUFNT *LoadButtonFont(char *path, char *name, variptr_u *buf, variptr_u *buf_end, i32 render_plane) {
    g_unk00ed59a8 = 1.0f;
    VUFNT *r = (VUFNT *)g_unk0109b380;
    if (r == NULL) {
        r = NuQFntLoadPtr(path, name, 4, render_plane, buf, buf_end);
        g_unk0109b380 = r;
        if (r != NULL) {
            FUN_006c3f10((Fnt006c3f10 *)(*(void **)&QFont2D), (Fnt006c3f10 *)r);
            r = (VUFNT *)g_unk0109b380;
        }
    }
    return r;
}

extern u8 MENUFLASH0R;
extern u8 MENUFLASH0G;
extern u8 MENUFLASH0B;
extern u8 MENUFLASH1R;
extern u8 MENUFLASH1G;
extern u8 MENUFLASH1B;
extern u8 MENUENTRYR;
extern u8 MENUENTRYG;
extern u8 MENUENTRYB;
extern i32 MenuDrawDropShadows;
void MenuText3DShadow(char *, f32, f32, f32, f32, f32, f32, u32, u8, u8, u8, u8);

extern void (*drawslotinfofn)(f32, f32, i32, i32);
extern unsigned short *g_txt_GEN_NEWSAVE;
extern f32 g_unk00ed59a8;
extern i32 memcard_cardchanged;
extern struct vufnt_s *QFont2D;
extern void *g_unk0109b380;
extern f32 g_unk00ed59a8;
extern i32 memcard_cardchanged;
extern struct vufnt_s *QFont2D;
extern void *g_unk0109b380;
