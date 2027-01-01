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
extern u16 *g_txt_GEN_NEWSAVE;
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

// from lb1 gameapi/saveload_unk.cpp
#include <xmmintrin.h>
extern f32 MenuTextScale;
int PcInput_GetCtrlStringPlayer();
extern f32 g_unk00ed59a8;
int NuPadGetPort(int i);
void DrawMenuButtonPromptsEx(i32, i32, i32, i32, u8, u8, u8, u8);

void MenuText3DShadow(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u8 red, u8 green, u8 blue, u8 alpha);

extern u16 *g_txt_GEN_SELECT;
extern u16 *g_txt_GEN_BACK;
extern f32 MENUDY;
extern "C" i32 PcInput_PortIsKeyboard(i32 port);
extern "C" i32 PcInput_PortIsUC(i32 port);
extern "C" i32 PcInput_GetValue_006310c0();

void DrawMenuButtonPromptsEx(i32 confirm, i32 cancel, i32 flags, i32 enabled, u8 red, u8 green, u8 blue, u8 alpha) {
    char accept_text[128];
    char cancel_text[128];
    char axes_text[128];
    char *accept = "[[accept]]";
    char *back = "[[back]]";
    char *left = "[[padleft]]";
    char *right = "[[padright]]";
    char **keys;
    i32 device;
    f64 row_delta;
    f32 y;
    f32 scale;
    f64 x;
    device = NuPadGetPort(PcInput_GetCtrlStringPlayer());
    if (PcInput_PortIsKeyboard(device)) {
        keys = (char **)PcInput_GetValue_006310c0();
        accept = keys[0x70 / 4];
        back = keys[1];
        left = keys[0x32c / 4];
        right = keys[0x334 / 4];
    }
    if (enabled) {
        sprintf(accept_text, "%s ~0%s", (char *)g_txt_GEN_SELECT, accept);
        sprintf(cancel_text, "%s ~0%s", (char *)g_txt_GEN_BACK, back);
    } else {
        sprintf(accept_text, "~0$s~~ %s", accept, g_txt_GEN_SELECT);
        sprintf(cancel_text, "~0%s~~ %s", back, (char *)g_txt_GEN_BACK);
    }
    if (!PcInput_PortIsUC(device)) {
        sprintf(axes_text, "%s ~0%s~~ / ~0$s", (char *)g_txt_GEN_SELECT, left, right);
    } else {
        sprintf(axes_text, "~0$s~~ %s ~0$s", left, g_txt_GEN_SELECT, right);
    }

    row_delta = (f64)MENUDY * (f64)0.8f * g_unk00ed59a8;
    y = (f32)(row_delta - (f64)0.85f);
    y = y + row_delta;
    y = y - 0.05f;
    if (confirm) {
        y = (f32)((f64)y - row_delta);
    }
    if (cancel) {
        y = (f32)((f64)y - row_delta);
    }
    if (flags) {
        y = (f32)((f64)y - row_delta);
    }
    if (confirm) {
        x = enabled ? 0.85f : -0.85f;
        scale = 0.8f * MenuTextScale;
        MenuText3DShadow(accept_text, x, y, 1, scale, scale, scale, enabled ? 12 : 6, red, green, blue, alpha);
        row_delta = (f64)MENUDY * (f64)0.8f * g_unk00ed59a8;
        y = y + row_delta;
    }
    if (cancel) {
        x = enabled ? 0.85f : -0.85f;
        scale = 0.8f * MenuTextScale;
        MenuText3DShadow(cancel_text, x, y, 1, scale, scale, scale, enabled ? 12 : 6, red, green, blue, alpha);
        row_delta = (f64)MENUDY * (f64)0.8f * g_unk00ed59a8;
        y = y + row_delta;
    }
    if (flags) {
        x = enabled ? 0.85f : -0.85f;
        scale = 0.8f * MenuTextScale;
        MenuText3DShadow(axes_text, x, y, 1, scale, scale, scale, enabled ? 12 : 6, red, green, blue, alpha);
    }
}

void MenuText3DShadow(char *, f32, f32, f32, f32, f32, f32, u32, u8, u8, u8, u8);

// from lij1 gameapi/saveload_unk.cpp

struct GAMEMENU_sLb1 {
    u8 pad00[0x14];
    i16 menu; // 0x14
    u8 pad16[0xca];
};

extern f32 MenuAlpha;
extern i32 g_unk00ed45fc;
extern f32 memcard_autosavepredelay;
extern f32 memcard_autosavepostdelay;
extern i32 memcard_autosavestarted;
extern u8 MENUNORMALB;
extern u8 MENUNORMALR;
extern u8 MENUNORMALG;
extern i32 g_unk0109b350;

typedef struct menu_sLb1 {
    u8 pad00[0xe];
    i16 first_row; // 0xe
    u8 pad10[0x2];
    i16 last_row; // 0x12
    i16 menu;     // 0x14
    u8 pad16[0x76];
    i32 draw_item;     // 0x8c
    f32 item_scale;    // 0x90
    f32 draw_x;        // 0x94
    f32 draw_y;        // 0x98
    f32 draw_z;        // 0x9c
    f32 draw_offset;   // 0xa0
    f32 centre_offset; // 0xa4
    u8 pada8[0x4];
    i32 paused; // 0xac
    u8 padb0[0x30];
} MENULb1;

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

extern f32 MENUDY;
extern char MenuHeader[];
void DrawMenuButtonPrompts(i32 confirm, i32 cancel, i32 enabled, u8 red, u8 green, u8 blue, u8 alpha);
extern struct GAMEMENU_s GameMenu[];
extern i32 MenuValidated;
extern void (*predrawfn)(MENULb1 *menu);
typedef void (*MENUFNLb1)(struct menu_sLb1 *menu);

typedef struct MENUFNINFOLb1 {
    u8 pad00[0x4];
    MENUFNLb1 draw_fn; // 0x4
    u8 pad08[0xd];
    i8 confirm_prompt; // 0x15
    i8 cancel_prompt;  // 0x16
    u8 pad17;
} MENUFNINFOLb1;

extern MENUFNINFOLb1 g_unk00ed4754[0x64];
extern void (*headerdrawfn)(void);
extern f32 g_menuPromptAlphaMin;
extern i32 g_enableButtonPrompts;

void DrawMenu(i32 paused) {
    MENULb1 *menu;
    f32 centre;
    if (memcard_autosavestarted != 0 || memcard_autosavepostdelay > 0.0f || memcard_autosavepredelay > 0.0f) {
        if (g_unk0109b350 != 0) {
            ((void (*)(void))g_unk0109b350)();
        }
        return;
    }
    if (g_unk00ed45fc < 0) {
        return;
    }
    menu = &((MENULb1 *)((GAMEMENU_sLb1 *)&GameMenu))[g_unk00ed45fc];
    if (menu->menu == -1) {
        return;
    }
    menu->item_scale = 1.0f;
    menu->draw_offset = 0.0f;
    menu->draw_item = menu->first_row;
    MenuValidated = 1;
    centre = (f32)((f64)(menu->last_row - menu->first_row) * MENUDY * 0.5);
    menu->paused = paused;
    MenuHeader[0] = 0;
    menu->centre_offset = centre;
    menu->draw_x = 0.0f;
    menu->draw_y = -centre;
    menu->draw_z = 1.0f;
    if (predrawfn != 0) {
        predrawfn(menu);
    }
    if (g_unk00ed4754[menu->menu].draw_fn != 0) {
        g_unk00ed4754[menu->menu].draw_fn(menu);
    }
    if (headerdrawfn != 0) {
        headerdrawfn();
    }
    if (MenuAlpha >= g_menuPromptAlphaMin && g_enableButtonPrompts != 0) {
        DrawMenuButtonPrompts(
            g_unk00ed4754[menu->menu].confirm_prompt, g_unk00ed4754[menu->menu].cancel_prompt, 1, MENUNORMALR, MENUNORMALG, MENUNORMALB,
            (i32)(FUN_009645b0((i32)((MenuAlpha - g_menuPromptAlphaMin) / (1.0f - g_menuPromptAlphaMin) * 16384.0)) * 128.0) & 0xff);
    }
}

extern char MenuHeader[64];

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
extern u16 *g_txt_GEN_NEWSAVE;
extern f32 g_unk00ed59a8;
extern i32 memcard_cardchanged;
extern struct vufnt_s *QFont2D;
extern void *g_unk0109b380;
extern f32 g_unk00ed59a8;
extern i32 memcard_cardchanged;
extern struct vufnt_s *QFont2D;
extern void *g_unk0109b380;

extern struct vufnt_s *QFont2DLower;

void Text3DStringEncodeEx(unsigned char *source, u16 *destination, void *font);

extern VUFNT *SmartTextFont;

void Text3DStringEncode(char *source, u16 *destination);

extern VUFNT *SmartTextFont;

extern f32 QFONTSCALEY;

extern f32 QFONTSCALEX;

void NuQFntSet(VUFNT *font);

void NuQFntSetScale(VUFNT *font, f32 x, f32 y);

void Text3DStringEncodeEx(unsigned char *source, u16 *destination, void *font);

f32 NuQFntPrintLenW(vufnt_s *font_, u16 *str);

void TextDecode(char *text, u8 *destination);

extern VUFNT *SmartTextFont;

extern VUFNT *SmartTextFont;

extern f32 TextScaleX;

extern f32 TextScaleY;

enum { TEXT_ALIGN_TOP = 1, TEXT_ALIGN_BOTTOM = 4 };

extern i32 followon_line;

f32 NuQFntHeight(VUFNT *font);

f32 NuQFntBaseline(VUFNT *font);

i32 NuStrLen(const char *text);

i32 FindNextBreak(u8 *text, i32 index);

i32 FindNearestBreak(u8 *text, i32 index);

void NuQFntSet(VUFNT *font);

extern f32 STCOORDSCALE;

void TextDecode(char *text, u8 *destination);

extern int NuStrLenU(u8 *str);

int TextTrueCharLength(void *src);

void NuQFntSet(VUFNT *font);

void NuQFntSetScale(VUFNT *font, f32 x, f32 y);

f32 NuQFntHeight(VUFNT *font);

void DrawMenuButtonPromptsEx(i32, i32, i32, i32, u8, u8, u8, u8);

void DrawMenuButtonPromptsEx(i32 confirm, i32 cancel, i32 flags, i32 enabled, u8 red, u8 green, u8 blue, u8 alpha);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
void DrawMenuButtonPrompts(i32 confirm, i32 cancel, i32 enabled, u8 red, u8 green, u8 blue, u8 alpha) {
    DrawMenuButtonPromptsEx(confirm, cancel, 0, enabled, red, green, blue, alpha);
}

extern "C" void SmartTextExLimit(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                                 u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, u32 alpha, i32 limit, u8 a18);

extern f32 SmartTextDefaultWidth;

extern f32 SmartTextLongestWidth;

i32 NuStrFindPosU(u8 *, i32);

extern "C" void SmartTextExLimit(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                                 u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, u32 alpha, i32 limit,
                                 u8 a18) {
    typedef struct box_geometry_s {
        f32 reserved;
        f32 x; // 0x4
        f32 y; // 0x8
        f32 z;
        f32 width;  // 0x10
        f32 height; // 0x14
    } BOX_GEOMETRY;

    BOX_GEOMETRY *box = (BOX_GEOMETRY *)message_box;
    i32 widest_line = -1;
    f32 saved_x_scale;
    f32 saved_y_scale;
    f32 draw_x_scale;
    f32 width;
    f32 longest;
    f32 line_height;
    f32 line_y;
    i32 explicit_breaks;
    i32 last_line;
    i32 constrained;
    i32 characters;
    i32 bytes;
    i32 begin;
    i32 line;
    i32 end;
    i32 length;
    i32 next;
    i32 pos;
    unsigned char decoded[512];
    u16 encoded[512];
    unsigned char candidate[512];
    unsigned char lines[15][512];
    if (limit == 0 || (SmartTextFont != NULL ? SmartTextFont : QFont2D) == NULL || text == NULL || text[0] == '\0' || MenuStopDraw != 0) {
        return;
    }

    lines[0][0] = '\0';
    x_scale = TextScaleX * x_scale;
    y_scale = TextScaleY * y_scale;
    saved_x_scale = TextScaleX;
    saved_y_scale = TextScaleY;

    TextScaleX = 1.0f;
    TextScaleY = 1.0f;
    x = STCOORDSCALE * x;
    max_width = STCOORDSCALE * max_width;
    TextDecode((char *)text, decoded);
    Text3DStringEncode((char *)decoded, encoded);
    NuQFntSet((SmartTextFont != NULL ? SmartTextFont : QFont2D));
    NuQFntSetScale((SmartTextFont != NULL ? SmartTextFont : QFont2D), QFONTSCALEX * x_scale, QFONTSCALEY * y_scale);
    width = NuQFntPrintLenW((vufnt_s *)((SmartTextFont != NULL ? SmartTextFont : QFont2D)), encoded);
    line_height = NuQFntHeight((SmartTextFont != NULL ? SmartTextFont : QFont2D));
    NuQFntBaseline((SmartTextFont != NULL ? SmartTextFont : QFont2D));

    if (max_width <= 0.0f) {
        max_width = SmartTextDefaultWidth;
    }

    explicit_breaks = 0;
    for (line = 0; decoded[line] != '\0';) {
        if (decoded[line] == '\\') {
            ++line;
            if (decoded[line] == 'n') {
                ++explicit_breaks;
            }
        }
        ++line;
        while (decoded[line] >= 0x80 && decoded[line] <= 0xbf) {
            ++line;
        }
    }
    last_line = (i32)(width / max_width);
    if (width / (last_line + 1) > max_width * (f64)0.9f) {
        ++last_line;
    }
    constrained = 0;
    if (max_lines > 15) {
        max_lines = 15;
    }
    if (max_lines > 0 && last_line + 1 > max_lines) {
        last_line = max_lines - 1;
        constrained = 1;
    }
    characters = NuStrLenU(decoded);
    bytes = NuStrLen((char *)(decoded));
    longest = 0.0f;
    if (explicit_breaks > 0) {
        for (line = 0, end = 0; line <= explicit_breaks; ++line) {
            begin = line == 0 ? 0 : end + 3;
            while (decoded[begin] == ' ') {
                ++begin;
            }
            for (end = begin; end < bytes; ++end) {
                if (decoded[end] == '\\' && decoded[end + 1] == 'n') {
                    break;
                }
            }
            --end;
            length = end - begin + 1;
            if (length > 511) {
                length = 511;
            }
            NuMemCpy(lines[line], decoded + begin, length);
            lines[line][length] = '\0';
            Text3DStringEncodeEx((u8 *)lines[line], encoded, (SmartTextFont != NULL ? SmartTextFont : QFont2D));
            width = NuQFntPrintLenW((vufnt_s *)((SmartTextFont != NULL ? SmartTextFont : QFont2D)), encoded);
            if (width > longest) {
                longest = width;
                widest_line = line;
            }
        }
        last_line = explicit_breaks;
    } else if (last_line > 0) {
        if ((alignment & 10) != 0 && constrained == 0) {
            for (line = 0, end = 0; line <= last_line; ++line) {
                f64 break_width = 0.0;
                begin = line == 0 ? 0 : end + 1;
                while (decoded[begin] == ' ') {
                    ++begin;
                }
                next = begin;
                if (line == last_line) {
                    end = bytes - 1;
                } else {
                    while (break_width < max_width) {
                        end = next;
                        ++next;
                        while (decoded[next] == ' ') {
                            ++next;
                        }
                        if (next == bytes) {
                            end = next - 1;
                            break;
                        }
                        next = FindNextBreak(decoded, next);
                        if (decoded[next] != '-' && decoded[next] != '.' && decoded[next] != ',' && decoded[next] != '_') {
                            --next;
                        }
                        while (decoded[next] == ' ') {
                            --next;
                        }
                        length = next - begin + 1;
                        if (length > 511) {
                            length = 511;
                        }
                        NuMemCpy(candidate, decoded + begin, length);
                        candidate[length] = '\0';
                        Text3DStringEncodeEx((u8 *)candidate, encoded, (SmartTextFont != NULL ? SmartTextFont : QFont2D));
                        break_width = NuQFntPrintLenW((vufnt_s *)((SmartTextFont != NULL ? SmartTextFont : QFont2D)), encoded);
                    }
                }
                if (begin == end) {
                    end = next;
                }
                length = end - begin + 1;
                if (length > 511) {
                    length = 511;
                }
                NuMemCpy(lines[line], decoded + begin, length);
                lines[line][length] = '\0';
                Text3DStringEncode((char *)(lines[line]), encoded);
                width = NuQFntPrintLenW((vufnt_s *)((SmartTextFont != NULL ? SmartTextFont : QFont2D)), encoded);
                if (width > longest) {
                    longest = width;
                    widest_line = line;
                }
            }
        } else {
            for (line = 0; line <= last_line; ++line) {
                if (line == 0) {
                    begin = 0;
                } else {
                    begin = FindNearestBreak(decoded, NuStrFindPosU(decoded, characters / (last_line + 1) * line));
                }
                if (line == last_line) {
                    end = bytes;
                } else {
                    end = FindNearestBreak(decoded, NuStrFindPosU(decoded, characters / (last_line + 1) * (line + 1)));
                }
                if (decoded[end] >= 0xc0) {
                    ++end;
                    while (decoded[end] >= 0x80 && decoded[end] <= 0xbf) {
                        ++end;
                    }
                }
                if (decoded[end] != '-' && decoded[end] != '.' && decoded[end] != ',') {
                    --end;
                }
                while (decoded[end] == ' ') {
                    --end;
                }
                while (decoded[begin] == ' ' || decoded[begin] == '-' || decoded[begin] == '.' || decoded[begin] == ',') {
                    ++begin;
                }
                if (end > begin) {
                    length = end - begin + 1;
                    if (length > 511) {
                        length = 511;
                    }
                    NuMemCpy(lines[line], decoded + begin, length);
                    lines[line][length] = '\0';
                } else {
                    lines[line][0] = '\0';
                }
                Text3DStringEncode((char *)(lines[line]), encoded);
                width = NuQFntPrintLenW((vufnt_s *)((SmartTextFont != NULL ? SmartTextFont : QFont2D)), encoded);
                if (width > longest) {
                    longest = width;
                    widest_line = line;
                }
            }
        }
    } else {
        longest = width;
    }
    if (last_line > 0 && lines[last_line][0] == '\0') {
        --last_line;
    }
    SmartTextLongestWidth = longest;
    if (max_width < longest) {
        draw_x_scale = max_width / longest * x_scale;
        SmartTextLongestWidth = max_width;
    } else {
        draw_x_scale = x_scale;
    }
    if (box != NULL) {
        NuQFntSetScale((SmartTextFont != NULL ? SmartTextFont : QFont2D), draw_x_scale, y_scale);
        if (widest_line > -1) {
            Text3DStringEncode((char *)(lines[widest_line]), encoded);
            width = NuQFntPrintLenW((vufnt_s *)((SmartTextFont != NULL ? SmartTextFont : QFont2D)), encoded);
        } else {
            width = longest;
        }
        box->x = x;
        box->y = y;
        box->width = width;
        box->height = (f32)((last_line + 1) * line_height * -1.0);
    }
    followon_line = 0;
    if (suppress_draw == 0) {
        if (last_line > 0) {
            for (line = 0; line <= last_line; ++line) {
                if ((alignment & TEXT_ALIGN_TOP) != 0) {
                    line_y = y + line_height * line;
                } else if ((alignment & TEXT_ALIGN_BOTTOM) != 0) {
                    line_y = y - last_line * line_height + line_height * line;
                } else {
                    line_y = y - last_line * 0.5f * line_height + line_height * line;
                }
                if (line != 0) {
                    followon_line = 1;
                }
                Text3DExLimit((char *)(lines[line]), x, line_y, z, draw_x_scale, y_scale, z_scale, alignment, red, green, blue, alpha,
                              limit, a18);
                if (limit != -1) {
                    limit -= TextTrueCharLength(lines[line]);
                    if (limit < 0) {
                        limit = 0;
                    }
                }
            }
        } else {
            Text3DExLimit((char *)(decoded), x, y, z, draw_x_scale, y_scale, z_scale, alignment, red, green, blue, alpha, limit, a18);
        }
    }
    TextScaleX = saved_x_scale;
    followon_line = 0;
    TextScaleY = saved_y_scale;
}

extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha) {
    SmartTextExLimit(text, x, y, z, x_scale, y_scale, z_scale, alignment, red, green, blue, max_width, max_lines, message_box,
                     suppress_draw, alpha, -1, 0);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
void SmartTextEx2(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u8 red, u8 green, u8 blue, f32 max_width,
                  i32 max_lines, void *box, i32 suppress, u32 alpha) {
    VUFNT *saved_font = SmartTextFont;
    if (QFont2DLower != NULL) {
        SmartTextFont = QFont2DLower;
    }
    SmartTextEx(text, x, y, z, sx, sy, sz, alignment, red, green, blue, max_width, max_lines, box, suppress, alpha);
    SmartTextFont = saved_font;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
extern "C" void SmartTextExDrop(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                                u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, u32 alpha) {
    SmartTextEx2(text, x - x_scale * 0.007f, y - y_scale * 0.01f, z, x_scale, y_scale, z_scale, alignment, 0, 0, 0, max_width, max_lines,
                 message_box, suppress_draw, alpha);
    SmartTextEx(text, x, y, z, x_scale, y_scale, z_scale, alignment, red, green, blue, max_width, max_lines, message_box, suppress_draw,
                alpha);
}

void SmartTextEx2(char *, f32, f32, f32, f32, f32, f32, u32, u8, u8, u8, f32, i32, void *, i32, u32);

extern VUFNT *SmartTextFont;

extern f32 TextScaleX;

extern f32 TextScaleY;

extern f32 QFONTSCALEX;

extern f32 QFONTSCALEY;

extern f32 SmartTextDefaultWidth;

extern f32 STCOORDSCALE;

extern struct vufnt_s *QFont2DLower;

extern VUFNT *SmartTextFont;

extern i32 followon_line;

extern f32 TextScaleX;

extern f32 TextScaleY;

extern f32 QFONTSCALEX;

extern f32 QFONTSCALEY;

extern f32 SmartTextDefaultWidth;

extern f32 STCOORDSCALE;

extern struct vufnt_s *QFont2DLower;

extern VUFNT *SmartTextFont;

extern i32 followon_line;
