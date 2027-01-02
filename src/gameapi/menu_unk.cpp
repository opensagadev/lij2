// from lb1 gameapi/menu_unk.cpp

#include "../batman/pcsettings_unk.h"
#include "../nu2api/nu3d/pc/pc_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nuapi_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gameapi_types.h"
#include <stdio.h>
#include <string.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuSinApprox(i32 angle);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
static void NuPrim2DAddCLR(u32 c);
static void NuPrimPushCoordSystemInline(i32 cs);
static void NuPrimPopCoordSystemInline(void);

extern const char *g_pcStringTable[40];
extern i32 g_pcStringsInit;
void PCInitStrings(void);

static const char *Unk_006bed90(i32 id) {
    if (g_pcStringsInit == 0) {
        PCInitStrings();
    }
    return g_pcStringTable[id];
}

#include "../nu2api/nu3d/numtl.h"
#include "menu_unk.h"

void MenuEnterSave(MENU *menu);
void MenuDrawSave(MENU *menu);
extern "C" void MenuUpdateDoNotRemoveCard(MENU *menu);
void MenuUpdateNotEnoughSpace(MENU *menu);
void MenuDrawNoMemoryCard(MENU *menu);
void MenuUpdateNoMemoryCard(MENU *menu);
void MenuDrawNotEnoughSpace(MENU *menu);
void MenuDrawWarningCancel(MENU *menu);
void Unk_00a98f30(MENU *menu);
extern "C" void MenuDrawFormatting(MENU *menu);
void MenuUpdateFormatting(MENU *menu);
void MenuEnterSaveConfirm(MENU *menu);
void MenuDrawSaveConfirm(MENU *menu);
void MenuUpdateSaveConfirm(MENU *menu);
void MenuDrawSaving(MENU *menu);
void MenuUpdateSaving(MENU *menu);
void MenuDrawWarningOk(MENU *menu);
void FUN_00a99280(MENU *menu);
void MenuEnterAutoSaveCancel(MENU *menu);
void MenuDrawAutoSaveCancel(MENU *menu);
void FUN_00a992d0(MENU *menu);
void MenuDrawLoad(MENU *menu);
void MenuDrawLoadConfirm(MENU *menu);
void MenuUpdateLoadConfirm(MENU *menu);
void MenuDrawLoading(MENU *menu);
void MenuDrawDeleting(MENU *menu);
void MenuUpdateDeleting(MENU *menu);
void MenuDrawSaveCancel(MENU *menu);
void MenuDrawLoadCancel(MENU *menu);
void Unk_00a995f0(MENU *menu);
void MenuDrawFormatCancel(MENU *menu);
void FUN_00a996f0(MENU *menu);
void MenuDrawFileCorrupt(MENU *menu);
void MenuDrawDeleteConfirm(MENU *menu);
void MenuUpdateDeleteConfirm(MENU *menu);
extern "C" void MenuPCVideoSettingsDraw(MENU *menu);
extern "C" void MenuPCEffectsSettingsDraw(MENU *menu);
void MenuEnterVideoConfirm(MENU *menu);
extern "C" void MenuPCConfirmSettingsDraw(MENU *menu);
void MenuDrawQuit(MENU *menu);
extern "C" void MenuUpdateQuit(MENU *menu);

void FUN_00a8f130(MENU *menu);
void FUN_00a99590(MENU *menu);
void FUN_009aaab0(MENU *menu);
void Unk_009aaa60(void);
void Unk_00a98cd0(void);

void FUN_00a99330(MENU *menu);

void FUN_00a99640(MENU *menu);
void FUN_00a98f50(MENU *menu);

void FUN_00a98d20(struct menu_sLij1 *menu);
void FUN_009aaad0(MENU *menu);
void FUN_009aab40(MENU *menu);
void FUN_009aaa00(MENU *menu);
void FUN_00a1b7f0(MENU *menu);
void FUN_009aaa10(MENU *menu);
void FUN_009aab60(MENU *menu);
void FUN_00a98ef0(MENU *menu);
void FUN_009aab50(MENU *menu);
void FUN_00a98bf0(MENU *menu);
void FUN_009aaae0(MENU *menu);
void MenuUpdateLoading(struct menu_sLij1 *menu);
void FUN_009aaaa0(MENU *menu);
void FUN_00a99530(MENU *menu);
void FUN_009aaac0(MENU *menu);
void FUN_00a8f3c0(MENU *menu);
void FUN_00a313f0(MENU *menu);
void FUN_00a98d00(MENU *menu);
void FUN_009aa4c0(MENU *menu);
void FUN_00a9e180(MENU *menu);
void FUN_009aa4d0(MENU *menu);
void FUN_009aa540(MENU *menu);
void FUN_00a9e450(MENU *menu);
void FUN_009aa550(MENU *menu);
void FUN_00a9e6b0(MENU *menu);
void FUN_00a1aa00(MENU *menu);
void FUN_009aa5b0(MENU *menu);
void FUN_009aa5c0(MENU *menu);
void FUN_009aa5d0(MENU *menu);
void FUN_009aa5e0(MENU *menu);
void FUN_009aa5f0(MENU *menu);
void FUN_009aa600(MENU *menu);

MENUFNINFO MenuInfo[0x64] = {
    {1000, MenuEnterSave, MenuDrawSave, (MENUFN)FUN_00a98d20, FUN_009aaad0, -1, -1, 0, 1, 1, 0, 1},
    {1001, 0, FUN_009aab40, MenuUpdateDoNotRemoveCard, 0, -1, -1, 0, 0, 0, 0, 1},
    {1002, FUN_009aaa00, FUN_00a1b7f0, MenuUpdateNotEnoughSpace, 0, -1, -1, 0, 1, 1, 0, 1},
    {1004, FUN_009aaa10, MenuDrawNoMemoryCard, MenuUpdateNoMemoryCard, 0, -1, -1, 0, 1, 1, 0, 1},
    {1003, 0, MenuDrawNotEnoughSpace, FUN_009aab60, 0, -1, -1, 0, 1, 0, 0, 1},
    {1005, 0, MenuDrawWarningCancel, FUN_00a98ef0, 0, -1, -1, 0, 1, 1, 0, 1},
    {1006, 0, FUN_009aab50, Unk_00a98f30, 0, -1, -1, 0, 1, 0, 0, 1},
    {1007, 0, MenuDrawFormatting, MenuUpdateFormatting, 0, -1, -1, 0, 0, 0, 0, 1},
    {1008, MenuEnterSaveConfirm, MenuDrawSaveConfirm, MenuUpdateSaveConfirm, 0, -1, -1, 0, 1, 1, 0, 1},
    {1009, 0, MenuDrawSaving, MenuUpdateSaving, 0, -1, -1, 0, 0, 0, 0, 1},
    {1010, (MENUFN)Unk_009aaa60, MenuDrawWarningOk, FUN_00a99280, 0, -1, -1, 0, 1, 0, 0, 1},
    {1011, MenuEnterAutoSaveCancel, MenuDrawAutoSaveCancel, FUN_00a992d0, 0, -1, -1, 0, 1, 0, 0, 1},
    {1012, FUN_00a98bf0, MenuDrawLoad, FUN_00a99330, FUN_009aaae0, -1, -1, 0, 1, 1, 0, 1},
    {1013, 0, MenuDrawLoadConfirm, MenuUpdateLoadConfirm, 0, -1, -1, 0, 1, 1, 0, 1},
    {1014, 0, MenuDrawLoading, (MENUFN)MenuUpdateLoading, 0, -1, -1, 0, 0, 0, 0, 1},
    {1015, 0, MenuDrawDeleting, MenuUpdateDeleting, 0, -1, -1, 0, 0, 0, 0, 1},
    {1016, FUN_009aaaa0, MenuDrawSaveCancel, FUN_00a99530, 0, -1, -1, 0, 1, 1, 0, 1},
    {1017, 0, MenuDrawLoadCancel, Unk_00a995f0, 0, -1, -1, 0, 1, 1, 0, 1},
    {1018, FUN_009aaab0, FUN_00a8f130, FUN_00a99590, 0, -1, -1, 0, 1, 1, 0, 1},
    {1019, 0, MenuDrawFormatCancel, FUN_00a99640, 0, -1, -1, 0, 1, 1, 0, 1},
    {1020, FUN_009aaac0, FUN_00a8f3c0, FUN_00a996f0, FUN_00a313f0, -1, -1, 0, 1, 0, 0, 1},
    {1021, 0, MenuDrawFileCorrupt, FUN_00a98f50, 0, -1, -1, 0, 1, 0, 0, 1},
    {1022, (MENUFN)Unk_00a98cd0, 0, 0, 0, -1, -1, 0, 0, 0, 0, 1},
    {1023, FUN_00a98d00, 0, 0, 0, -1, -1, 0, 0, 0, 0, 1},
    {1024, 0, MenuDrawDeleteConfirm, MenuUpdateDeleteConfirm, 0, -1, -1, 0, 1, 1, 0, 1},
    {1026, FUN_009aa4c0, MenuPCVideoSettingsDraw, FUN_00a9e180, FUN_009aa4d0, -1, -1, 0, 0, 0, 0, 1},
    {1027, FUN_009aa540, MenuPCEffectsSettingsDraw, FUN_00a9e450, FUN_009aa550, -1, -1, 0, 0, 0, 0, 1},
    {1028, MenuEnterVideoConfirm, MenuPCConfirmSettingsDraw, FUN_00a9e6b0, FUN_00a1aa00, -1, -1, 0, 0, 0, 0, 1},
    {1030, FUN_009aa5b0, MenuDrawQuit, MenuUpdateQuit, FUN_009aa5c0, -1, -1, 0, 0, 0, 0, 1},
    {1031, FUN_009aa5d0, FUN_009aa5e0, FUN_009aa5f0, FUN_009aa600, -1, -1, 0, 0, 0, 0, 1},
};

extern i32 MenusUsed;
extern i32 MenuLanguages;
// MENUHEADERR/G/B and header_r/g/b are also static in saveload_unk.cpp,
// probably one file in the original: MenuEnterSave needs them static.
static u8 MENUHEADERR = 0;
extern u8 MENUNORMALB;
extern u8 MENUENTRYR;
extern u8 MENUWARNG;
extern u8 MENUWARNB;
extern u8 MENUFLASH0R;
extern u8 MENUFLASH1G;
static i32 header_r = 0;
extern char MenuHeader[];
static u8 MENUHEADERG = 0x7f;
static u8 MENUHEADERB = 0xff;
static i32 header_g = 0;
static i32 header_b = 0;
extern void (*drawslotinfofn)(f32, f32, i32, i32);
extern i32 MenuFadeEnabled;
extern i32 MenuDrawDropShadows;
extern NUMTL *MenuFadeMtl;

NUMTL *NuMtlCreate(i32 count);
void NuMtlUpdate(NUMTL *mtl);
void Unk_00630ea0(i32 unk);

struct MenuFlagsView {
    char pad0[0x471];
    char a;
    char b;
    int Check();
};

int MenuFlagsView::Check() {
    return b && a;
}

struct MenuFlagsView2 {
    char pad0[0x477];
    char a;
    char b;
    int Check();
};

int MenuFlagsView2::Check() {
    return b && a;
}

struct Unk6befa0 {
    i32 f0, f4, f8, fc, f10, f14, f18, f1c, f20, f24;
    void Fill();
    void Apply();
    bool Differs();
};

struct Unk_005329c0 {
    i32 FUN_005329c0();
};

struct Unk_006bedf0_s {
    u8 unk_00[0x47d];
    u8 value; // 0x47d
    u8 Get();
};

u8 Unk_006bedf0_s::Get() {
    return value;
}

struct Unk_006bee00_s {
    u8 unk_00[0x478];
    u8 value; // 0x478
    void Set(u8 v);
};

void Unk_006bee00_s::Set(u8 v) {
    value = v;
}

struct Unk_006bee10_s {
    u8 unk_00[0x480];
    i32 value; // 0x480
    void Set(i32 v);
};

void Unk_006bee10_s::Set(i32 v) {
    value = v;
}

struct PC_DISPLAY_MODE {
    u8 unk_00[0x10];
};

// TCS layout; only the fields the functions below read are kept.
struct PC_DEVICE_BACKEND {
    u8 unk_00[0x61c];
    PC_DISPLAY_MODE *display_modes; // 0x61c
    u8 unk_620[0x1c];
    u8 multisample_enabled;     // 0x63c
    u8 pad63d[3];               // 0x63d
    i32 multisample_quality[5]; // 0x640

    bool SupportsMultisample(i32 type) {
        return multisample_enabled && multisample_quality[type] != -1;
    }

    PC_DISPLAY_MODE *GetDisplayMode(i32 index);
    u8 SupportsAnyMultisample();
};

// name is a pairing hint (saga-pc-guess): verify
PC_DISPLAY_MODE *PC_DEVICE_BACKEND::GetDisplayMode(i32 index) {
    return &display_modes[index];
}

struct Unk_006bee30_s {
    u8 unk_00[0x638];
    i32 value; // 0x638
    i32 Get();
};

i32 Unk_006bee30_s::Get() {
    return value;
}

// name is a pairing hint (saga-pc-guess): verify

struct Unk_006bee70_s {
    u8 unk_00[0x668];
    i32 value; // 0x668
    i32 Get();
};

i32 Unk_006bee70_s::Get() {
    return value;
}

struct Unk_006bee80_s {
    u8 unk_00[0x66c];
    u8 value; // 0x66c
    u8 Get();
};

u8 Unk_006bee80_s::Get() {
    return value;
}

struct Unk_006bee90_s {
    u8 unk_00[0x670];
    i32 value; // 0x670
    i32 Get();
};

i32 Unk_006bee90_s::Get() {
    return value;
}

void Unk6befa0::Apply() {
    Unk6befa0 *s = this;
    g_PCSettings.SetV(s->f0);
    g_PCSettings.FUN_00524330();
    i32 t = g_PCSettings.widescreen;
    if (t == 3) {
        t = g_d3dCoreGrab.aspect_mode2;
    }
    nuapi.video_aspect = t;
    g_PCSettings.shadows_enabled = s->f4 == 1;
    g_PCSettings.f468 = s->f8;
    g_PCSettings.bloom_enabled = s->fc == 1;
    g_PCSettings.dof_enabled = s->f10 == 1;
    g_PCSettings.speed_blur_enabled = s->f14 == 1;
    g_PCSettings.use_hires_pending = s->f18 == 1;
    g_PCSettings.texture_quality = s->f1c;
    g_PCSettings.edge_aaenabled = s->f20 == 1;
    g_PCSettings.ssaoenabled = s->f24 == 1;
    g_PCSettings.FUN_00524330();
}

extern Unk6befa0 g_unk00ad7294;

extern f32 MenuVideoConfirmDuration;
extern i32 MenuVideoConfirmWait;

void MenuEnterVideoConfirm(MENU *menu);

extern GAMEMENU_s GameMenu[10];
extern i32 MenuSFX;
extern i32 g_unk00ed45fc;

// from saga-pc gameapi/gamemenuall.cpp
struct menu_s;

extern void (*drawslotsfn)(struct menu_s *, f32);

extern u8 MENUNORMALR;

extern u8 MENUNORMALG;

extern u8 MENUNORMALB;

extern u8 MENUENTRYR;

extern u8 MENUENTRYG;

extern u8 MENUENTRYB;

extern u8 MENUWARNR;

extern u8 MENUWARNG;

extern u8 MENUWARNB;

extern u8 MENUFLASH0R;

extern u8 MENUFLASH0G;

extern u8 MENUFLASH0B;

extern u8 MENUFLASH1R;

extern u8 MENUFLASH1G;

extern u8 MENUFLASH1B;

extern f32 menu_pulsate_speed;

extern f32 MenuTopY;
extern f32 MENUBOTY;

struct menu_s;

extern void (*predrawfn)(menu_s *menu);
extern void (*headerdrawfn)(void);

// Keeps Unk_006bed90 alive and static; no caller is recorded.
const char *Unk_InlineUser_006bed90(i32 *ids) {
    const char *a = Unk_006bed90(ids[0]);
    const char *b = Unk_006bed90(ids[1]);
    return a != 0 ? a : b;
}

extern i32 saveload_slotused[6];

extern i32 memcard_slot;

extern i32 MENUSFX_MENUNOENTRY;

extern i32 SAVESLOTS;

i32 Menu_InHeaderSave;

extern i32 MENUSFX_MENUMOVE;
extern i32 g_unk00ed460c;
extern i32 MENUSFX_MENUBACK;

extern i32 MenuA;
extern i32 MenuValidated;
extern i32 MenuStopDraw;
extern f32 MenuAlpha;
extern i32 CurrentMenuId;

MENU *NewMenuBatte(i32 menu_id, i32 menu_y, i32 unused);

void BackupMenu(void);

void BackupMenuNoFn(void);

extern i32 MenuResult;
extern i32 menu_pulsate_angle;
extern f32 menu_pulsate;
extern f32 sfx_wait;
extern f32 g_menuPromptAlphaMin;
extern i32 MenuSuppressUpHeld;
extern i32 MenuSuppressDownHeld;
extern i32 MenuSuppressLeftHeld;
extern i32 MenuSuppressRightHeld;

struct nuvec_s;
void PlaySfxById(i32 sfx_id, nuvec_s *position);

extern i32 memcard_loadcorrupt;

extern i32 memcard_loadfailed;

extern i32 memcard_loadstarted;

extern i32 memcard_loadneeded;

extern i32 MenuLoadStarted;

i32 SAVESIZE = 50;
i32 SAVESIZE_ADDITIONAL = 0;
extern i32 saveload_freespace;
extern i32 saveload_cardtype;
extern i32 saveload_cardformatted;
extern i32 saveload_filecorrupt;
extern i32 saveload_savepresent;
extern i32 memcard_slotsused;
i32 MenuSaveOccurred;
extern i32 memcard_cardchanged;
i32 Menu_DisableCancel;
i32 Menu_InSaveFlow;
i32 Menu_LastFlow;
i32 lastslot;
i32 slideright;
i32 slideleft;
extern u16 *g_txt_GEN_SAVEGAME;

void MenuEnterSave(MENU *menu);

extern i32 Menu_Overwriteflag;

void MenuEnterSaveConfirm(MENU *menu);

extern i32 memcard_autosavedisabled;

extern i32 memcard_autosaveenabled;

extern i32 MenuASCancelFinished;

void MenuEnterAutoSaveCancel(MENU *menu);

extern i32 saveload_autosave;
extern i32 MenuLoadOccurred;
extern i32 g_unk0109b220;

void BackupMenu(void);

extern i32 g_unk0109b210;

extern i32 g_unk0109b224;

// from lij1 gameapi/menu_unk.cpp
#include <xmmintrin.h>
extern i32 memcard_cardchanged;

typedef struct menu_sLij1 {
    u8 pad00[0x8];
    i16 selected_column; // 0x8
    i16 selected_row;    // 0xa
    i16 first_column;    // 0xc
    u8 pad0e[0x4];
    i16 last_row; // 0x12
    i16 menu;     // 0x14
    u8 pad16[0x4e];
    i32 confirm_pressed; // 0x64
    u8 pad68[0x78];
} MENULij1;

extern i32 MenuSFX;
struct menu_sLij1;
extern i32 saveload_slotused[];
extern i32 memcard_slot;
extern i32 MENUSFX_MENUNOENTRY;
extern int g_unk00ed460c;
extern int MENUSFX_MENUNOENTRY;
struct menu_s *NewMenuBatte(int, int, int);
typedef MENULij1 *(*NewMenuBatte_fn)(i32 menu_id, i32 menu_y, i32 unused);
void BackupMenu(void);
void BackupMenuNoFn(void);
extern i32 memcard_loadcorrupt;
extern i32 memcard_loadfailed;
extern i32 memcard_loadstarted;
extern i32 memcard_loadneeded;
extern i32 SAVESIZE_ADDITIONAL;
extern i32 saveload_freespace;
extern i32 saveload_cardtype;
extern i32 Menu_DisableCancel;
void MenuEnterSave(struct menu_s *);
typedef void (*MenuEnterSave_fn)(MENULij1 *menu);
extern i32 saveload_autosave;

void FUN_00a98d20(MENULij1 *menu) {
    if (memcard_cardchanged != 0 || saveload_cardtype != 2) {
        ((MenuEnterSave_fn)MenuEnterSave)(menu);
    }
    i32 slot = menu->selected_column - menu->first_column;
    if (menu->confirm_pressed != 0) {
        MenuSFX = g_unk00ed460c;
        if (menu->selected_row == 0) {
            if (saveload_slotused[slot] == 0 && saveload_freespace < SAVESIZE_ADDITIONAL) {
                MenuSFX = MENUSFX_MENUNOENTRY;
                return;
            }
            memcard_slot = slot;
            ((NewMenuBatte_fn)NewMenuBatte)(0x3f0, 1, -1);
        } else if (menu->selected_row == menu->last_row && Menu_DisableCancel == 0) {
            ((NewMenuBatte_fn)NewMenuBatte)(0x3f8, 1, -1);
        }
    }
}

extern i32 memcard_autosave;
extern f32 memcard_loadmessage_delay;
extern f32 memcard_loadresult_delay;

// from saga-pc gameapi/gamemenuall.cpp
#include <stddef.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <float.h>
#include <stdlib.h>
struct menu_sTcs;

typedef struct menu_sTcs {
    u8 pad00[0xa];
    i16 selected_row; // 0xa
    u8 pad0c[0x6];
    i16 last_row; // 0x12
    i16 menu;     // 0x14
    u8 pad16[0x4e];
    i32 confirm_pressed; // 0x64
    i32 cancel_pressed;  // 0x68
    u8 pad6c[0x74];
} MENUTcs;

#define MENU_SAVE_CANCEL 1016
struct menu_s *NewMenuBatte(int, int, int);
typedef MENUTcs *(*NewMenuBatte_fn_a98e20)(i32 menu_id, i32 remember, i32 argument);
void BackupMenu(void);
extern i32 MenuSFX;
extern i32 g_unk00ed460c;
void MenuUpdateNotEnoughSpace(struct menu_s *);
void FUN_00a98ef0(struct menu_s *);
void BackupMenuNoFn(void);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
extern i32 MenuSFX;
void BackupMenu(void);
void BackupMenuNoFn(void);

void MenuUpdateNotEnoughSpace(struct menu_s *menu_) {
    MENUTcs *menu = (MENUTcs *)menu_;
    if (menu->cancel_pressed != 0) {
        MenuSFX = g_unk00ed460c;
        BackupMenuNoFn();
        ((NewMenuBatte_fn_a98e20)NewMenuBatte)(MENU_SAVE_CANCEL, 1, -1);
    }
    if (menu->confirm_pressed != 0 && menu->selected_row == menu->last_row) {
        MenuSFX = g_unk00ed460c;
        BackupMenuNoFn();
        ((NewMenuBatte_fn_a98e20)NewMenuBatte)(MENU_SAVE_CANCEL, 1, -1);
    }
}

void FUN_00a98ef0(struct menu_s *menu_) {
    MENUTcs *menu = (MENUTcs *)menu_;
    if (menu->confirm_pressed != 0) {
        MenuSFX = g_unk00ed460c;
        BackupMenuNoFn();
        BackupMenu();
    }
    if (menu->cancel_pressed != 0) {
        MenuSFX = g_unk00ed460c;
        BackupMenuNoFn();
        BackupMenu();
    }
}

void MenuUpdateLoading(MENULij1 *menu) {
    if (memcard_loadneeded != 0) {
        memcard_loadmessage_delay = 1.5f;
    }
    if (memcard_loadneeded != 0 || memcard_loadstarted != 0 || memcard_loadmessage_delay > 0.0f) {
        memcard_loadresult_delay = 1.5f;
        if (memcard_loadneeded != 0 && (memcard_cardchanged != 0 || saveload_cardtype == -1)) {
            memcard_loadneeded = 0;
            memcard_loadfailed = 1;
        }
    }
    if (memcard_loadresult_delay <= 0.0f) {
        if (memcard_loadfailed == 0 && memcard_loadcorrupt == 0) {
            if (memcard_autosave != 0 && saveload_autosave != -1) {
                BackupMenuNoFn();
                BackupMenuNoFn();
                ((NewMenuBatte_fn)NewMenuBatte)(0x3f2, 1, -1);
                return;
            }
            BackupMenuNoFn();
        }
        BackupMenu();
    }
}

// from saga-pc gameapi/gamemenuall.cpp
extern "C" void MenuUpdateDoNotRemoveCard(MENU *menu) {
    if (menu->menu_time > 2.0f && saveload_status == 1) {
        BackupMenu();
    }
}

extern f32 memcard_formatresult_delay;

void MenuUpdateNotEnoughSpace(MENU *menu);

// from saga-pc gameapi/gamemenuall.cpp
void MenuUpdateNoMemoryCard(MENU *menu) {
    if (menu->confirm_pressed != 0) {
        MenuSFX = g_unk00ed460c;
        if (menu->selected_row == 0) {
            BackupMenu();
        } else {
            BackupMenuNoFn();
            NewMenuBatte(0x3f9, 1, -1);
        }
    }
    if (menu->cancel_pressed != 0) {
        MenuSFX = g_unk00ed460c;
        BackupMenuNoFn();
        NewMenuBatte(0x3f9, 1, -1);
    }
}

void Unk_00a98f30(MENU *menu) {
    if (menu->confirm_pressed != 0) {
        MenuSFX = g_unk00ed460c;
    }
}

void MenuUpdateFormatting(MENU *menu) {
    if (memcard_formatme != 0) {
        memcard_formatmessage_delay = 1.5f;
    }
    if (memcard_formatme != 0 || memcard_formatting != 0 || memcard_formatmessage_delay > 0.0f) {
        memcard_formatresult_delay = 1.5f;
        if (memcard_formatme != 0 && memcard_cardchanged != 0) {
            memcard_formatme = 0;
            memcard_formatfailed = 1;
        }
    }
    if (memcard_formatresult_delay <= 0.0f) {
        BackupMenu();
    }
}

extern i32 memcard_deletestarted;

// from saga-pc gameapi/gamemenuall.cpp
void MenuUpdateDeleteConfirm(MENU *menu) {
    if (menu->confirm_pressed != 0) {
        MenuSFX = g_unk00ed460c;
        if (menu->selected_row == 1) {
            BackupMenu();
        } else {
            memcard_slot = -1;
            memcard_deleteneeded = 1;
            memcard_deletestarted = 0;
            BackupMenuNoFn();
            BackupMenuNoFn();
            NewMenuBatte(0x3f7, 0, -1);
        }
    } else if (menu->cancel_pressed != 0) {
        MenuSFX = g_unk00ed460c;
        BackupMenu();
    }
}

extern f32 memcard_deleteresult_delay;

// from saga-pc gameapi/gamemenuall.cpp
void MenuUpdateDeleting(MENU *menu) {
    if (memcard_deleteneeded != 0 || memcard_deletemessage_delay > 0.0f) {
        memcard_deleteresult_delay = 1.5f;
        if (memcard_deleteneeded != 0 && memcard_cardchanged != 0) {
            memcard_deleteneeded = 0;
            memcard_deletefailed = 1;
        }
    }
    if (memcard_deleteresult_delay <= 0.0f) {
        BackupMenu();
    }
}

// from saga-pc gameapi/gamemenuall.cpp
void MenuUpdateSaveConfirm(MENU *menu) {
    if (menu->confirm_pressed != 0) {
        MenuSFX = g_unk00ed460c;
        if (menu->selected_row == 1) {
            BackupMenu();
        } else {
            memcard_saveneeded = 1;
            memcard_savestarted = 0;
            memcard_savefailed = 0;
            BackupMenuNoFn();
            NewMenuBatte(0x3f1, 0, -1);
        }
    } else if (menu->cancel_pressed != 0) {
        BackupMenu();
        MenuSFX = g_unk00ed460c;
    }
}

extern i32 memcard_savestarted;
extern f32 memcard_savemessage_delay;
extern f32 memcard_saveresult_delay;
extern i32 memcard_autosave;

// from saga-pc gameapi/gamemenuall.cpp
void MenuUpdateSaving(MENU *menu) {
    if (memcard_saveneeded != 0) {
        memcard_savemessage_delay = 1.5f;
    }
    if (memcard_saveneeded != 0 || memcard_savestarted != 0 || memcard_savemessage_delay > 0.0f) {
        memcard_saveresult_delay = 1.5f;
        if (memcard_saveneeded != 0 && (memcard_cardchanged != 0 || saveload_cardtype == -1)) {
            memcard_saveneeded = 0;
            memcard_savefailed = 1;
        }
    }
    if (memcard_saveresult_delay <= 0.0f) {
        if (memcard_savefailed != 0) {
            BackupMenu();
        } else if (memcard_autosave != 0 && saveload_autosave != -1) {
            BackupMenuNoFn();
            BackupMenuNoFn();
            NewMenuBatte(0x3f2, 1, -1);
        } else {
            BackupMenuNoFn();
            BackupMenu();
        }
    }
}

void FUN_00a99280(MENU *menu) {
    if (memcard_cardchanged != 0 || saveload_cardtype != 2) {
        BackupMenuNoFn();
        NewMenuBatte(0x3f3, 0, -1);
    }
    if (menu->confirm_pressed != 0) {
        MenuSFX = g_unk00ed460c;
        BackupMenu();
    }
}

void FUN_00a992d0(MENU *menu) {
    if (MenuASCancelFinished != 0) {
        MenuResult = 1;
        MenuASCancelFinished = 0;
        BackupMenu();
        return;
    }
    if (menu->confirm_pressed != 0) {
        if (memcard_savefailed != 0) {
            NewMenuBatte(0x3e8, -1, -1);
        }
        MenuSFX = g_unk00ed460c;
        MenuASCancelFinished = 1;
    }
}

extern i32 saveload_slotused[6];

// from saga-pc gameapi/gamemenuall.cpp
void MenuUpdateLoadConfirm(MENU *menu) {
    if (menu->confirm_pressed != 0) {
        MenuSFX = g_unk00ed460c;
        if (menu->selected_row == 1) {
            BackupMenu();
        } else {
            MenuLoadStarted = 1;
            memcard_loadneeded = 1;
            memcard_loadstarted = 0;
            memcard_loadfailed = 0;
            memcard_loadcorrupt = 0;
            BackupMenuNoFn();
            NewMenuBatte(0x3f6, 0, -1);
        }
    } else if (menu->cancel_pressed != 0) {
        MenuSFX = g_unk00ed460c;
        BackupMenu();
    }
}

extern f32 memcard_loadmessage_delay;
extern f32 memcard_loadresult_delay;

// from lij1 gameapi/menu_unk.cpp

typedef struct menu_sLb1 {
    u8 pad00[0xa];
    i16 selected_row; // 0xa
    u8 pad0c[0x6];
    i16 last_row; // 0x12
    i16 menu;     // 0x14
    u8 pad16[0x4e];
    i32 confirm_pressed; // 0x64
    i32 cancel_pressed;  // 0x68
    u8 pad6c[0x74];
} MENULb1;

extern i32 MenuSFX;
struct menu_sLb1;
extern int g_unk00ed460c;
void BackupMenu(void);
void BackupMenuNoFn(void);

void FUN_00a99590(struct menu_s *menu_) {
    MENULb1 *menu = (MENULb1 *)menu_;
    if (menu->confirm_pressed != 0) {
        if (menu->selected_row == 0) {
            BackupMenuNoFn();
            BackupMenu();
            MenuSFX = g_unk00ed460c;
        } else {
            BackupMenu();
            MenuSFX = g_unk00ed460c;
        }
    } else if (menu->cancel_pressed != 0) {
        BackupMenu();
        MenuSFX = g_unk00ed460c;
    }
}

void FUN_00a99530(struct menu_s *menu_) {
    MENULb1 *menu = (MENULb1 *)menu_;
    if (menu->confirm_pressed != 0) {
        if (menu->selected_row == 0) {
            BackupMenuNoFn();
            BackupMenu();
            MenuSFX = g_unk00ed460c;
        } else {
            BackupMenu();
            MenuSFX = g_unk00ed460c;
        }
    } else if (menu->cancel_pressed != 0) {
        BackupMenu();
        MenuSFX = g_unk00ed460c;
    }
}

void Unk_00a995f0(MENU *menu) {
    if (menu->confirm_pressed != 0) {
        if (menu->selected_row == 0) {
            BackupMenuNoFn();
            BackupMenu();
            MenuSFX = g_unk00ed460c;
        } else {
            BackupMenu();
            MenuSFX = g_unk00ed460c;
        }
    } else if (menu->cancel_pressed != 0) {
        BackupMenu();
        MenuSFX = g_unk00ed460c;
    }
}

extern i32 saveload_status;

void FUN_00a996f0(MENU *menu) {
    g_unk0109b210 = 3;
    menu->previous_item = g_unk0109b210;
    switch (g_unk0109b210) {
        case 7:
            if (menu->confirm_pressed != 0) {
                g_unk0109b210 = 3;
                MenuSFX = g_unk00ed460c;
                BackupMenu();
                return;
            }
            break;
        case 0:
            if (saveload_status == 1) {
                g_unk0109b224 = 1;
                Menu_LastFlow = 1;
            }
            break;
    }
    if (g_unk0109b210 == 3) {
        BackupMenu();
        return;
    }
    if (g_unk0109b210 != menu->previous_item) {
        if (g_unk0109b210 != 0) {
            MenuAlpha = 0.0f;
            MenuA = 0;
        }
        menu->time_04 = 0.0f;
    }
}

extern i32 memcard_autosaveinprogress;
extern i32 memcard_autosaveneeded;
extern f32 memcard_autosavepostdelay;

extern void NuStringTableSetBank(unsigned int value);
extern void NuStringTableSetFormat(int value);
extern int NuStringTableLoadCSV(char *filepath, VARIPTR *buf, VARIPTR buf_end, char *label, char *language);
extern u16 *NuStringTableGetByName(char *name);
extern u16 *g_txt_GAMENAME;
extern u16 *g_txt_GAMETITLE;
extern u16 *g_txt_GAMESUBTITLE;
extern u16 *apitxt_YES;
extern u16 *apitxt_NO;
extern u16 *g_txt_GEN_OK;
extern u16 *g_txt_GEN_CANCEL;
extern u16 *apitxt_RETRY;
extern u16 *g_txt_GEN_SLOT;
extern u16 *g_txt_GEN_PRESENT;
extern u16 *g_txt_GEN_EMPTY;
extern u16 *g_txt_GEN_NOSPACE;
extern u16 *g_txt_GEN_CONTINUE;

extern u16 *apitxt_LOADGAME;
extern u16 *apitxt_DELETEGAME;
extern u16 *g_txt_GEN_GAMESAVED;
extern u16 *g_txt_GEN_GAMEOVERWRITTEN;
extern u16 *g_txt_GEN_GAMELOADED;
extern u16 *g_txt_GEN_DELETING;
extern u16 *g_txt_GEN_FORMATTING;
extern u16 *g_txt_GEN_CORRUPTLOAD;
extern u16 *apitxt_CONFIRMLOAD;
extern u16 *g_txt_GEN_CONFIRMSAVE;
extern u16 *g_txt_GEN_CONFIRMOVERWRITE;
extern u16 *g_txt_GEN_DOYOUWANTTOSTART;
extern u16 *g_txt_GEN_DOYOUWANTTOABORT;
extern u16 *g_txt_GEN_DOYOUWANTTOABORTLOAD;
extern u16 *apitxt_DOYOUWANTTOABORTFORMAT;
extern u16 *g_txt_GEN_CONTINUEWITHOUTSAVING;
extern u16 *g_txt_GEN_GAMEOVERWRITING;
extern u16 *g_txt_GEN_NEWSAVE;
extern u16 *g_txt_GEN_CONTINUEWITHOUTLOADING;
extern u16 *g_txt_GEN_COMPLETED;
extern u16 *g_txt_GEN_SELECT;
extern u16 *g_txt_GEN_BACK;
extern u16 *g_txt_GEN_VIBRATION;
extern u16 *apitxt_CONFIRMDELETE;
extern u16 *g_txt_GEN_PROGRESS;
extern u16 *g_txt_GEN_TIMEPLAYED;
extern u16 *g_txt_GEN_PCPRESSSTART;
extern u16 *g_txt_GEN_PCPRESSSTARTFE;
extern u16 *g_txt_GEN_PCPRESSSTARTP1;
extern u16 *g_txt_GEN_PCPRESSSTARTP2;
extern u16 *g_txt_GEN_OVERWRITEWARNING;
extern u16 *g_txt_GEN_CONFIRMDISABLESAVE;
extern u16 *g_txt_PC_GAMESAVING;
extern u16 *g_txt_PC_GAMELOADING;
extern u16 *g_txt_PC_FAILEDTOLOAD;
extern u16 *g_txt_PC_FAILEDTOSAVE;
extern u16 *g_txt_PC_FAILEDTOOVERWRITE;
extern u16 *g_txt_PC_NODATAAVAILABLE;
extern u16 *g_txt_PC_AUTOSAVE_ENABLED;
extern u16 *g_txt_PC_FORMATTINGCOMPLETE;
extern u16 *g_txt_PC_DELETECOMPLETE;
extern u16 *apitxt_NOTENOUGHSPACE;
extern u16 *g_txt_PC_CONTROLLERREMOVED;

struct PrimMtl;
void FUN_006f5b20(u32 primitive_type, u32 vertex_format, PrimMtl *material);
void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);
void NuPrimFlushCount(void);

extern i32 MenuMemCardFade;

extern i32 MenuSFX;
extern i32 g_unk00ed45fc;
extern i32 MenuLanguages;
extern i32 MenusUsed;
extern i32 MENUSFX_MENUMOVE;
extern i32 g_unk00ed460c;
extern i32 MENUSFX_MENUBACK;
extern i32 MENUSFX_MENUNOENTRY;
extern i32 g_enableButtonPrompts;
extern f32 g_menuPromptAlphaMin;
extern f32 MenuTopY;
extern f32 MENUBOTY;
extern f32 MENUDY;
extern u8 MENUNORMALR;
extern u8 MENUNORMALG;
extern u8 MENUENTRYG;
extern u8 MENUENTRYB;
extern u8 MENUWARNR;
extern u8 MENUFLASH0G;
extern u8 MENUFLASH0B;
extern u8 MENUFLASH1R;
extern u8 MENUFLASH1B;
extern f32 dme_sx;
extern f32 dme_sy;
extern f32 g_unk0099e3e4;
extern char *g_unk00ed4660;
extern char *g_unk00ed4664;
extern char *g_unk00ed4668;
extern char *g_unk00ed466c;
extern char *g_unk00ed4670;
extern char *g_unk00ed4674;
extern u16 *apitxt_YES;
extern u16 *apitxt_NO;
extern u16 *g_txt_GEN_OK;
extern u16 *g_txt_GEN_CANCEL;
extern u16 *apitxt_RETRY;
extern u16 *g_txt_GEN_SLOT;
extern u16 *g_txt_GEN_PRESENT;
extern u16 *g_txt_GEN_EMPTY;
extern u16 *g_txt_GEN_NOSPACE;
extern u16 *g_txt_GEN_CONTINUE;
extern u16 *apitxt_LOADGAME;
extern u16 *apitxt_DELETEGAME;
extern u16 *g_txt_GEN_GAMESAVED;
extern u16 *g_txt_GEN_GAMEOVERWRITTEN;
extern u16 *g_txt_GEN_GAMELOADED;
extern u16 *g_txt_GEN_DELETING;
extern u16 *g_txt_GEN_FORMATTING;
extern u16 *g_txt_GEN_GAMEOVERWRITING;
extern u16 *g_txt_GEN_CORRUPTLOAD;
extern u16 *apitxt_CONFIRMLOAD;
extern u16 *g_txt_GEN_CONFIRMSAVE;
extern u16 *g_txt_GEN_CONFIRMOVERWRITE;
extern u16 *g_txt_GEN_DOYOUWANTTOSTART;
extern u16 *g_txt_GEN_DOYOUWANTTOABORT;
extern u16 *g_txt_GEN_DOYOUWANTTOABORTLOAD;
extern u16 *apitxt_DOYOUWANTTOABORTFORMAT;
extern u16 *g_txt_GEN_CONTINUEWITHOUTSAVING;
extern u16 *g_txt_GEN_CONTINUEWITHOUTLOADING;
extern u16 *g_txt_GEN_COMPLETED;
extern u16 *g_txt_GEN_SELECT;
extern u16 *g_txt_GEN_BACK;
extern u16 *g_txt_GEN_VIBRATION;
extern u16 *apitxt_CONFIRMDELETE;
extern u16 *g_txt_GEN_PROGRESS;
extern u16 *g_txt_GEN_TIMEPLAYED;
extern u16 *g_txt_PC_CONTROLLERREMOVED;
extern u16 *g_txt_GEN_PCPRESSSTART;
extern u16 *g_txt_GEN_OVERWRITEWARNING;
extern u16 *g_txt_GEN_CONFIRMDISABLESAVE;
extern u16 *g_txt_GEN_PCPRESSSTARTFE;
extern u16 *g_txt_GEN_PCPRESSSTARTP1;
extern u16 *g_txt_GEN_PCPRESSSTARTP2;
extern u16 *g_txt_PC_GAMESAVING;
extern u16 *g_txt_PC_GAMELOADING;
extern u16 *g_txt_PC_FAILEDTOLOAD;
extern u16 *g_txt_PC_FAILEDTOSAVE;
extern u16 *g_txt_PC_FAILEDTOOVERWRITE;
extern u16 *g_txt_PC_NODATAAVAILABLE;
extern u16 *g_txt_PC_AUTOSAVE_ENABLED;
extern u16 *g_txt_PC_FORMATTINGCOMPLETE;
extern u16 *g_txt_PC_DELETECOMPLETE;
extern u16 *apitxt_NOTENOUGHSPACE;
extern f32 SmartTextLongestWidth;
extern f32 text3d_height;
extern GAMEMENU_s GameMenu[10];
extern f32 text3d_width;
extern Unk6befa0 g_unk00ad7294;
extern f32 MenuVideoConfirmDuration;
extern i32 MenuVideoConfirmWait;
extern i32 MenuDisableHeaders;
extern i32 MenuStopDraw;
extern i32 MenuLoadOccurred;
extern i32 MenuLoadStarted;
extern i32 MenuResult;
extern i32 Menu_Overwriteflag;
extern i32 g_unk0109b210;
extern i32 MenuASCancelFinished;
extern i32 MenuValidated;
extern i32 g_unk0109b220;
extern i32 g_unk0109b224;
extern f32 MenuAlpha;
extern i32 MenuA;
extern i32 MenuFadeEnabled;
extern i32 menu_pulsate_angle;
extern f32 menu_pulsate_speed;
extern f32 menu_pulsate;
extern void (*predrawfn)(menu_s *menu);
extern i32 MenuDrawDropShadows;
extern NUMTL *MenuFadeMtl;
extern i32 g_unk0109b268;
extern i32 CurrentMenuId;
extern i32 MenuSuppressUpHeld;
extern i32 MenuSuppressDownHeld;
extern i32 MenuSuppressLeftHeld;
extern i32 MenuSuppressRightHeld;
extern f32 sfx_wait;
extern u8 MENUNORMALB;
extern u8 MENUENTRYR;
extern u8 MENUWARNG;
extern u8 MENUWARNB;
extern u8 MENUFLASH0R;
extern u8 MENUFLASH1G;

i32 MenuSFX = -1;
i32 g_unk00ed45fc = -1;
i32 MenuLanguages = 1;
i32 MenusUsed = 31;
i32 MENUSFX_MENUMOVE = -1;
i32 g_unk00ed460c = -1;
i32 MENUSFX_MENUBACK = -1;
i32 MENUSFX_MENUNOENTRY = -1;
i32 g_enableButtonPrompts = 1;
f32 g_menuPromptAlphaMin = 0.3f;
f32 MenuTopY = 0.8f;
f32 MENUBOTY = -0.75f;
f32 MENUDY = -0.10664f;
u8 MENUNORMALR = 255;
u8 MENUNORMALG = 127;
u8 MENUENTRYG = 127;
u8 MENUENTRYB = 255;
u8 MENUWARNR = 255;
u8 MENUFLASH0G = 255;
u8 MENUFLASH0B = 255;
u8 MENUFLASH1R = 127;
u8 MENUFLASH1B = 255;
f32 dme_sx = 1.0f;
f32 dme_sy = 1.0f;
f32 g_unk0099e3e4 = 1.25f;
char *g_unk00ed4660 = "English";
char *g_unk00ed4664 = "Fran\303\247ais";
char *g_unk00ed4668 = "Deutsch";
char *g_unk00ed466c = "Italiano";
char *g_unk00ed4670 = "Espa\303\261ol";
char *g_unk00ed4674 = "Dansk";
u16 *apitxt_YES = (u16 *)"Yes";
u16 *apitxt_NO = (u16 *)"No";
u16 *g_txt_GEN_OK = (u16 *)"OK";
u16 *g_txt_GEN_CANCEL = (u16 *)"Cancel";
u16 *apitxt_RETRY = (u16 *)"Retry";
u16 *g_txt_GEN_SLOT = (u16 *)"Profile";
u16 *g_txt_GEN_PRESENT = (u16 *)"Present";
u16 *g_txt_GEN_EMPTY = (u16 *)"Empty";
u16 *g_txt_GEN_NOSPACE = (u16 *)"No Space";
u16 *g_txt_GEN_CONTINUE = (u16 *)"Continue";
u16 *apitxt_LOADGAME = (u16 *)"Load Game";
u16 *apitxt_DELETEGAME = (u16 *)"Delete Game";
u16 *g_txt_GEN_GAMESAVED = (u16 *)"Save Successful";
u16 *g_txt_GEN_GAMEOVERWRITTEN = (u16 *)"Overwrite Successful";
u16 *g_txt_GEN_GAMELOADED = (u16 *)"Game Loaded";
u16 *g_txt_GEN_DELETING = (u16 *)"Deleting data.";
u16 *g_txt_GEN_FORMATTING = (u16 *)"Formatting.";
u16 *g_txt_GEN_GAMEOVERWRITING = (u16 *)"Overwriting data.";
u16 *g_txt_GEN_CORRUPTLOAD = (u16 *)"Load Corrupted";
u16 *apitxt_CONFIRMLOAD = (u16 *)"Confirm Load?";
u16 *g_txt_GEN_CONFIRMSAVE = (u16 *)"Confirm Save?";
u16 *g_txt_GEN_CONFIRMOVERWRITE = (u16 *)"Are you sure you wish to overwrite this save file?";
u16 *g_txt_GEN_DOYOUWANTTOSTART = (u16 *)"Do you want to start the game?";
u16 *g_txt_GEN_DOYOUWANTTOABORT = (u16 *)"Do you want to cancel the Save?";
u16 *g_txt_GEN_DOYOUWANTTOABORTLOAD = (u16 *)"Do you want to cancel the Load?";
u16 *apitxt_DOYOUWANTTOABORTFORMAT = (u16 *)"Do you want to cancel the Format?";
u16 *g_txt_GEN_CONTINUEWITHOUTSAVING = (u16 *)"Continue without Saving";
u16 *g_txt_GEN_CONTINUEWITHOUTLOADING = (u16 *)"Continue without loading";
u16 *g_txt_GEN_COMPLETED = (u16 *)"Completed";
u16 *g_txt_GEN_SELECT = (u16 *)"Select";
u16 *g_txt_GEN_BACK = (u16 *)"Back";
u16 *g_txt_GEN_VIBRATION = (u16 *)"Vibration";
u16 *apitxt_CONFIRMDELETE = (u16 *)"Are you sure you wish to delete this save file?";
u16 *g_txt_GEN_PROGRESS = (u16 *)"Progress: %.1f%%";
u16 *g_txt_GEN_TIMEPLAYED = (u16 *)"Time Played: %s";
u16 *g_txt_PC_CONTROLLERREMOVED = (u16 *)"The controller in controller port %i has been removed. "
                                         "Please insert a controller into controller port %i to "
                                         "continue with the game.";
u16 *g_txt_GEN_PCPRESSSTART = (u16 *)"Press START";
u16 *g_txt_GEN_OVERWRITEWARNING = (u16 *)"Overwriting this save file will delete all previous "
                                         "progress stored in that file.";
u16 *g_txt_GEN_CONFIRMDISABLESAVE = (u16 *)"Are you sure you want to continue without progress being saved?";
u16 *g_txt_GEN_PCPRESSSTARTFE = (u16 *)"FE Start?";
u16 *g_txt_GEN_PCPRESSSTARTP1 = (u16 *)"P1 ?";
u16 *g_txt_GEN_PCPRESSSTARTP2 = (u16 *)"P2 ?";
u16 *g_txt_PC_GAMESAVING = (u16 *)"Saving game...";
u16 *g_txt_PC_GAMELOADING = (u16 *)"Loading game...";
u16 *g_txt_PC_FAILEDTOLOAD = (u16 *)"Failed to Load";
u16 *g_txt_PC_FAILEDTOSAVE = (u16 *)"Failed to Save";
u16 *g_txt_PC_FAILEDTOOVERWRITE = (u16 *)"Failed to Overwrite";
u16 *g_txt_PC_NODATAAVAILABLE = (u16 *)"No %s data present";
u16 *g_txt_PC_AUTOSAVE_ENABLED = (u16 *)"Autosave will now use Game %i";
u16 *g_txt_PC_FORMATTINGCOMPLETE = (u16 *)"Formatting complete";
u16 *g_txt_PC_DELETECOMPLETE = (u16 *)"Delete complete";
u16 *apitxt_NOTENOUGHSPACE = (u16 *)"Insufficient drive space to save games.";
f32 SmartTextLongestWidth = 0.0f;
f32 text3d_height = 0.0f;
GAMEMENU_s GameMenu[10] = {0};
f32 text3d_width = 0.0f;
Unk6befa0 g_unk00ad7294 = {0};
f32 MenuVideoConfirmDuration = 0.0f;
i32 MenuVideoConfirmWait = 0;
i32 MenuDisableHeaders = 0;
i32 MenuStopDraw = 0;
i32 MenuLoadOccurred = 0;
i32 MenuLoadStarted = 0;
i32 MenuResult = 0;
i32 Menu_Overwriteflag = 0;
i32 g_unk0109b210 = 0;
i32 MenuASCancelFinished = 0;
i32 MenuValidated = 0;
i32 g_unk0109b220 = 0;
i32 g_unk0109b224 = 0;
f32 MenuAlpha = 0.0f;
i32 MenuA = 0;
i32 MenuFadeEnabled = 0;
i32 menu_pulsate_angle = 0;
f32 menu_pulsate_speed = 0.0f;
f32 menu_pulsate = 0.0f;
void (*predrawfn)(menu_s *menu) = 0;
i32 MenuDrawDropShadows = 0;
NUMTL *MenuFadeMtl = 0;
i32 g_unk0109b268 = 0;
i32 CurrentMenuId = 0;
i32 MenuSuppressUpHeld = 0;
i32 MenuSuppressDownHeld = 0;
i32 MenuSuppressLeftHeld = 0;
i32 MenuSuppressRightHeld = 0;
f32 sfx_wait = 0.0f;
u8 MENUNORMALB = 0;
u8 MENUENTRYR = 0;
u8 MENUWARNG = 0;
u8 MENUWARNB = 0;
u8 MENUFLASH0R = 0;
u8 MENUFLASH1G = 0;

void FUN_00a99330(MENU *menu);

void Unk_00a98cd0(void);

void MenuRememberCursor(MENU *menu);

MENU *NewMenuBatte(i32 menu_id, i32 menu_y, i32 unused) {
    MENU *menu = 0;
    i32 index;
    i32 selected = -1;
    i32 previous_index;
    Unk_00630ea0(1);
    CurrentMenuId = menu_id;
    for (index = 0; index < MenusUsed; index++) {
        if (MenuInfo[index].id == menu_id) {
            selected = index;
            break;
        }
    }
    ((MENU *)&GameMenu[g_unk00ed45fc])->state_bc = 0;
    previous_index = ((MENU *)&GameMenu[g_unk00ed45fc])->menu;
    MenuRememberCursor((MENU *)&GameMenu[g_unk00ed45fc]);
    if (selected != -1) {
        g_unk00ed45fc++;
        if (g_unk00ed45fc >= 10) {
            g_unk00ed45fc--;
        }
        menu = (MENU *)&GameMenu[g_unk00ed45fc];
        menu->menu_time = 0.0f;
        menu->time_04 = 0.0f;
        menu->first_column = 0;
        menu->first_row = 0;
        menu->last_column = 0;
        menu->last_row = 0;
        menu->state = 0;
        menu->draw_item = 0;
        menu->state_b8 = 1;
        menu->state_b4 = 1;
        menu->state_b0 = 0;
        menu->state_c0 = 0;
        menu->enter_state = 0;
        menu->previous_menu = (i8)previous_index;
        menu->menu = (i16)selected;
        MenuStopDraw = 1;
        if (MenuInfo[menu->menu].id != -1 && MenuInfo[menu->menu].draw_fn != 0) {
            MenuInfo[menu->menu].draw_fn(menu);
        }
        menu->last_row = (i16)((i16)menu->draw_item - 1);
        MenuStopDraw = 0;
        if (menu_y >= menu->first_row && menu_y <= menu->last_row) {
            menu->selected_row = (i16)menu_y;
        } else {
            menu->selected_row = 0;
        }
        menu->selected_column = 0;
        if (MenuInfo[menu->menu].enter_fn != 0) {
            MenuInfo[menu->menu].enter_fn(menu);
        }
        if (MenuInfo[menu->menu].memory_x != -1) {
            menu->selected_column = MenuInfo[menu->menu].memory_x;
        }
        if (menu->selected_column < menu->first_column) {
            menu->selected_column = menu->first_column;
        } else if (menu->selected_column > menu->last_column) {
            menu->selected_column = menu->last_column;
        }
        if (menu_y >= menu->first_row && menu_y <= menu->last_row) {
            menu->selected_row = (i16)menu_y;
        } else {
            if (MenuInfo[menu->menu].memory_y != -1) {
                menu->selected_row = MenuInfo[menu->menu].memory_y;
            }
            if (menu->selected_row < menu->first_row) {
                menu->selected_row = menu->first_row;
            } else if (menu->selected_row > menu->last_row) {
                menu->selected_row = menu->last_row;
            }
        }
        menu->menu_time = 0.0f;
        menu->time_04 = 0.0f;
        menu->flags_17 = -1;
        menu->transition_duration = 0.0f;
        menu->transition_time = 0.0f;
    } else {
        ((MENU *)&GameMenu[g_unk00ed45fc])->menu = -1;
    }
    MenuAlpha = 0.0f;
    MenuA = 0;
    MenuValidated = 0;
    return menu;
}

void BackupMenu(void) {
    i32 level = g_unk00ed45fc;
    if (level != 0) {
        MENU *menu = (MENU *)&GameMenu[level];
        MENU *view = menu;
        MENU *parent;
        if (MenuInfo[menu->menu].exit_fn != NULL) {
            MenuInfo[menu->menu].exit_fn(menu);
            level = g_unk00ed45fc;
        }
        MenuRememberCursor(menu);
        view->menu = -1;
        view->state_b4 = 0;
        view->state_b8 = 1;
        view->state_bc = 0;
        --level;
        parent = (MENU *)&GameMenu[level];
        parent->state_b8 = 1;
        parent->menu_time = 0.0f;
        parent->state_b4 = 1;
        g_unk00ed45fc = level;
        parent->state_b0 = 0;
        parent->state_c0 = 0;
        if (parent->menu != -1 && MenuInfo[parent->menu].enter_fn != NULL) {
            MenuInfo[parent->menu].enter_fn(parent);
            level = g_unk00ed45fc;
        }
        if (MenuSFX == -1) {
            MenuSFX = MENUSFX_MENUBACK;
        }
        MenuAlpha = 0.0f;
        MenuA = 0;
        MenuValidated = 0;
        if (level == 0) {
            Unk_00630ea0(-1);
        }
    }
}

void BackupMenuNoFn(void) {
    i32 level = g_unk00ed45fc;
    if (level != 0) {
        MENU *menu = (MENU *)&GameMenu[level];
        MENU *view = menu;
        MENU *parent;
        if (MenuInfo[menu->menu].exit_fn != NULL) {
            MenuInfo[menu->menu].exit_fn(menu);
            level = g_unk00ed45fc;
        }
        MenuRememberCursor(menu);
        view->state_b4 = 0;
        view->state_b8 = 1;
        view->state_bc = 0;
        --level;
        parent = (MENU *)&GameMenu[level];
        view->menu = -1;
        parent->menu_time = 0.0f;
        g_unk00ed45fc = level;
        parent->state_b8 = 1;
        parent->state_b4 = 1;
        parent->state_b0 = 0;
        parent->state_c0 = 0;
        if (MenuSFX == -1) {
            MenuSFX = MENUSFX_MENUBACK;
        }
        if (level == 0) {
            Unk_00630ea0(-1);
        }
        MenuA = 0;
        MenuAlpha = 0.0f;
        MenuValidated = 0;
    }
}

void Unk_00a98cd0(void) {
    Menu_InHeaderSave = 1;
    BackupMenuNoFn();
    NewMenuBatte(0x3e8, -1, -1);
}

// from saga-pc gameapi/gamemenuall.cpp
void FUN_00a98f50(MENU *menu) {
    if (menu->confirm_pressed != 0) {
        MenuSFX = g_unk00ed460c;
        i32 id = MenuInfo[GameMenu[g_unk00ed45fc - 1].menu].id;
        if (id == 0x3e8) {
            BackupMenuNoFn();
            NewMenuBatte(0x3f8, 1, -1);
        } else if (id == 0x3fc) {
            g_unk0109b210 = 3;
            memcard_cardchanged = 0;
            BackupMenuNoFn();
        } else {
            BackupMenuNoFn();
            NewMenuBatte(0x3f9, 1, -1);
        }
    }
}

// from saga-pc gameapi/gamemenuall.cpp
void FUN_00a99330(MENU *menu) {
    if (memcard_cardchanged != 0 || saveload_cardtype != 2) {
        FUN_00a98bf0(menu);
        return;
    }
    if (menu->confirm_pressed != 0) {
        MenuSFX = g_unk00ed460c;
        if (menu->selected_row == 0) {
            memcard_slot = menu->selected_column - menu->first_column;
            if (saveload_slotused[memcard_slot] != 0) {
                NewMenuBatte(0x3f5, 1, -1);
            } else {
                MenuSFX = MENUSFX_MENUNOENTRY;
            }
        } else if (menu->selected_row == menu->last_row) {
            NewMenuBatte(0x3f9, 1, -1);
        }
    }
}

// from saga-pc gameapi/gamemenuall.cpp
void FUN_00a99640(MENU *menu) {
    if (menu->confirm_pressed != 0) {
        if (menu->selected_row == 0) {
            MenuSFX = g_unk00ed460c;
            if (MenuInfo[((MENU *)&GameMenu[g_unk00ed45fc - 1])->menu].id == 0x3e8) {
                BackupMenuNoFn();
                NewMenuBatte(0x3f8, 1, -1);
            } else if (MenuInfo[((MENU *)&GameMenu[g_unk00ed45fc - 1])->menu].id == 0x3f4) {
                BackupMenuNoFn();
                NewMenuBatte(0x3f9, 1, -1);
            } else {
                BackupMenu();
            }
        } else {
            MenuSFX = g_unk00ed460c;
            BackupMenuNoFn();
            NewMenuBatte(0x3ee, 1, -1);
        }
    } else if (menu->cancel_pressed != 0) {
        MenuSFX = g_unk00ed460c;
        BackupMenuNoFn();
        NewMenuBatte(0x3ee, 1, -1);
    }
}
