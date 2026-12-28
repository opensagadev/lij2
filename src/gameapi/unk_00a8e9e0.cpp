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
extern f32 MenuTextScale;
extern u8 MENUNORMALB;
extern u8 MENUNORMALR;
extern u8 MENUNORMALG;
typedef i32 (*SAVE_HASH_FN)(void);

#undef IS_BUTTON

void MenuText3DShadow(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u8 red, u8 green, u8 blue, u8 alpha);

extern f32 MENUDY;
extern char MenuHeader[];
void MenuSmartTextEx(char *, f32, f32, f32, f32, f32, f32, u32, u8, u8, u8, f32, i32, void *, i32, i32);

void MenuSmartTextEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u8 red, u8 green, u8 blue, f32 max_width,
                     i32 max_lines, void *box, i32 suppress, i32 alpha);

static i32 header_b = 0;

static i32 header_g = 0;

static i32 header_r = 0;

void MenuDrawTextColoured(char *text, i32 red, i32 green, i32 blue);

void _DrawMenuEntryEx(MENU *menu, char *text, u8 alpha);

void Unk_00a1b070(void);

extern i32 Menu_Overwriteflag;
void Unk_006c7300(void);

static u8 MENUHEADERB = 0xff;

static u8 MENUHEADERG = 0x7f;

static u8 MENUHEADERR = 0;

extern char MenuHeader[];
extern char MenuHeader[64];

extern unsigned short *g_txt_GEN_SAVEGAME;
extern unsigned short *apitxt_LOADGAME;
extern unsigned short *g_txt_GEN_CANCEL;
void _DrawMenuEntryEx(MENU *menu, char *text, u8 alpha);

extern unsigned short *apitxt_RETRY;
extern f32 MENUBOTY;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
extern "C" void DrawMenuEntry(MENU *menu, char *text) {
    _DrawMenuEntryEx(menu, text, MenuA);
}

extern unsigned short *g_txt_GEN_OK;

void DrawMenuEntryCancel(MENU *menu) {
    menu->draw_y = MENUBOTY;
    _DrawMenuEntryEx(menu, (char *)g_txt_GEN_CANCEL, (u8)MenuA);
}

// from saga-pc gameapi/gamemenuall.cpp
void MenuDrawNoMemoryCard(MENU *menu) {
    menu->draw_y = MENUBOTY - MENUDY;
    _DrawMenuEntryEx(menu, (char *)apitxt_RETRY, (u8)MenuA);
    _DrawMenuEntryEx(menu, (char *)g_txt_GEN_CANCEL, (u8)MenuA);
}

void MenuDrawWarningCancel(MENU *menu) {
    Unk_00a1b070();
    menu->draw_y = MENUBOTY;
    _DrawMenuEntryEx(menu, (char *)g_txt_GEN_CANCEL, (u8)MenuA);
}

extern unsigned short *apitxt_NO;
extern unsigned short *apitxt_YES;
extern unsigned short *apitxt_CONFIRMDELETE;

// from saga-pc gameapi/gamemenuall.cpp
void MenuDrawDeleteConfirm(MENU *menu) {
    MenuSmartTextEx((char *)apitxt_CONFIRMDELETE, 0.0f, 0.0f, 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 0, MENUNORMALR,
                    MENUNORMALG, MENUNORMALB, 1.2f, 2, NULL, 0, MenuA);
    menu->draw_y = MENUBOTY - MENUDY;
    _DrawMenuEntryEx(menu, (char *)apitxt_YES, (u8)MenuA);
    _DrawMenuEntryEx(menu, (char *)apitxt_NO, (u8)MenuA);
}

extern unsigned short *g_txt_GEN_OVERWRITEWARNING;
extern unsigned short *g_txt_GEN_CONFIRMSAVE;
extern unsigned short *g_txt_GEN_CONFIRMOVERWRITE;

// from saga-pc gameapi/gamemenuall.cpp
void MenuDrawSaveConfirm(MENU *menu) {
    NuStrCpy(MenuHeader, (char *)g_txt_GEN_SAVEGAME);
    header_r = MENUHEADERR;
    header_g = MENUHEADERG;
    header_b = MENUHEADERB;
    if (Menu_Overwriteflag != 0) {
        MenuDrawTextColoured((char *)g_txt_GEN_OVERWRITEWARNING, MENUNORMALR, MENUNORMALG, MENUNORMALB);
        MenuSmartTextEx((char *)g_txt_GEN_CONFIRMOVERWRITE, 0.0f, -0.3f, 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 0, MENUNORMALR,
                        MENUNORMALG, MENUNORMALB, 1.2f, 2, NULL, 0, MenuA);
    } else {
        MenuSmartTextEx((char *)g_txt_GEN_CONFIRMSAVE, 0.0f, -0.3f, 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 0, MENUNORMALR,
                        MENUNORMALG, MENUNORMALB, 1.2f, 2, NULL, 0, MenuA);
    }
    menu->draw_y = MENUBOTY - MENUDY;
    _DrawMenuEntryEx(menu, (char *)apitxt_YES, (u8)MenuA);
    _DrawMenuEntryEx(menu, (char *)apitxt_NO, (u8)MenuA);
}

void MenuDrawWarningOk(MENU *menu) {
    Unk_006c7300();
    menu->draw_y = MENUBOTY;
    _DrawMenuEntryEx(menu, (char *)g_txt_GEN_OK, (u8)MenuA);
}

extern i32 MenuASCancelFinished;

void MenuDrawAutoSaveCancel(MENU *menu) {
    if (!MenuASCancelFinished) {
        menu->draw_y = MENUBOTY;
        _DrawMenuEntryEx(menu, (char *)g_txt_GEN_OK, (u8)MenuA);
    }
}

void MenuText3DShadow(char *, f32, f32, f32, f32, f32, f32, u32, u8, u8, u8, u8);

extern unsigned short *apitxt_CONFIRMLOAD;

// from saga-pc gameapi/gamemenuall.cpp
void MenuDrawLoadConfirm(MENU *menu) {
    NuStrCpy(MenuHeader, (char *)apitxt_LOADGAME);
    header_r = MENUHEADERR;
    header_g = MENUHEADERG;
    header_b = MENUHEADERB;
    MenuText3DShadow((char *)apitxt_CONFIRMLOAD, 0.0f, -0.3f, 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 0, MENUNORMALR,
                     MENUNORMALG, MENUNORMALB, (u8)MenuA);
    menu->draw_y = MENUBOTY - MENUDY;
    _DrawMenuEntryEx(menu, (char *)apitxt_YES, (u8)MenuA);
    _DrawMenuEntryEx(menu, (char *)apitxt_NO, (u8)MenuA);
}

extern unsigned short *g_txt_GEN_DOYOUWANTTOABORTLOAD;

// from saga-pc gameapi/gamemenuall.cpp
void MenuDrawLoadCancel(MENU *menu) {
    NuStrCpy(MenuHeader, (char *)apitxt_LOADGAME);
    header_r = MENUHEADERR;
    header_g = MENUHEADERG;
    header_b = MENUHEADERB;
    MenuSmartTextEx((char *)g_txt_GEN_DOYOUWANTTOABORTLOAD, 0.0f, -0.3f, 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 0, MENUNORMALR,
                    MENUNORMALG, MENUNORMALB, 1.5f, 2, NULL, 0, MenuA);
    menu->draw_y = MENUBOTY - MENUDY;
    _DrawMenuEntryEx(menu, (char *)apitxt_YES, (u8)MenuA);
    _DrawMenuEntryEx(menu, (char *)apitxt_NO, (u8)MenuA);
}

extern unsigned short *apitxt_DOYOUWANTTOABORTFORMAT;

// from saga-pc gameapi/gamemenuall.cpp
void MenuDrawFormatCancel(MENU *menu) {
    MenuSmartTextEx((char *)apitxt_DOYOUWANTTOABORTFORMAT, 0.0f, -0.3f, 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 0, MENUNORMALR,
                    MENUNORMALG, MENUNORMALB, 1.5f, 2, NULL, 0, MenuA);
    menu->draw_y = MENUBOTY - MENUDY;
    _DrawMenuEntryEx(menu, (char *)apitxt_YES, (u8)MenuA);
    _DrawMenuEntryEx(menu, (char *)apitxt_NO, (u8)MenuA);
}

extern unsigned short *apitxt_YES;
extern unsigned short *apitxt_NO;
extern unsigned short *g_txt_GEN_OK;
extern unsigned short *g_txt_GEN_CANCEL;
extern unsigned short *apitxt_RETRY;
extern unsigned short *g_txt_GEN_SAVEGAME;
extern unsigned short *apitxt_LOADGAME;
extern unsigned short *apitxt_CONFIRMLOAD;
extern unsigned short *g_txt_GEN_CONFIRMSAVE;
extern unsigned short *g_txt_GEN_CONFIRMOVERWRITE;
extern unsigned short *g_txt_GEN_DOYOUWANTTOABORTLOAD;
extern unsigned short *apitxt_DOYOUWANTTOABORTFORMAT;
extern unsigned short *apitxt_CONFIRMDELETE;
extern unsigned short *g_txt_GEN_OVERWRITEWARNING;
