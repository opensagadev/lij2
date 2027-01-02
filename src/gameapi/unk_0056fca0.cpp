// from lij1 legogame/menu.cpp

#include "../nu2api/nucore/common.h"
#include <stddef.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
#include <string.h>
#include <stdio.h>
struct eduiitem_s;
struct eduimenu_s;
struct gameobject_s;
extern "C" void ResumeGame(i32 play_sound);
struct menu_s;
extern "C" char **TTab;
extern "C" f32 PauseMenus_X;
struct FRAME_PAD;

typedef struct menu_s {
    u8 pad00[0x14];
    i16 menu; // 0x14
    u8 pad16[0x82];
    f32 draw_y; // 0x98
    u8 pad9c[0x44];
} MENU;

extern f32 MenuTextScale;
extern f32 MENUDY;
extern i32 MenuA;
void BackupMenu(void);
extern "C" void GameDrawMenuEntry(MENU *menu, char *text);
extern "C" void SmartTextEx(char *, f32, f32, f32, f32, f32, f32, u32, u8, u8, u8, f32, i32, void *, i32, i32);
extern "C" i32 MenuStopDraw;
extern "C" i8 DropInConfigurationPlayer;
extern "C" i8 DropInPendingPlayer;
extern "C" void MenuUpdateControlSetup(MENU *);
extern "C" void MenuDrawPauseRestart(MENU *);
i32 PcControlUpdate(struct FRAME_PAD *, struct FRAME_PAD *, f32);

typedef struct gameobject_s {
    u8 pad00[0x15b0];
} GAMEOBJECT;

extern "C" GAMEOBJECT *player;

typedef struct FRAME_PAD {
    u8 pad00[0xa4];
} FRAME_PAD;

typedef void (*EdUiMenuCallback)(struct eduimenu_s *menu, struct eduimenu_s *parent);
typedef void (*EdUiItemCallback)(struct eduimenu_s *menu, struct eduiitem_s *item, u32 value);
typedef i32 (*NURDPGETVARFN)(char *name, f32 *value, i32 *found);
extern "C" void NuPadMapPlayerToPort(i32 player, i32 port);
extern f32 FRAMETIME;
extern "C" struct FRAME_PAD **Game_NuPad;

void MenuUpdateControlSetup(MENU *) {
    i32 result = PcControlUpdate(Game_NuPad[0], Game_NuPad[1], FRAMETIME);
    if (DropInConfigurationPlayer >= 0) {
        if (result == 3) {
            DropInPendingPlayer = DropInConfigurationPlayer;
            DropInConfigurationPlayer = -1;
            ResumeGame(0);
        } else if (result == 2) {
            NuPadMapPlayerToPort(DropInConfigurationPlayer, -1);
            DropInConfigurationPlayer = -1;
            ResumeGame(0);
        }
    } else if (!result) {
        BackupMenu();
    }
}

extern i16 lij1_var_009c5258;
extern i16 lij1_var_009c5248;
extern i32 MenuA;
extern u8 g_unk00f106bc;
extern u8 g_unk00e0882d;
extern u8 g_unk00e0882c;
extern u32 g_unk0105d46c;
extern f32 MenuTextScale;
extern f32 MENUDY;
extern f32 PauseMenus_X;
extern i16 lij1_var_009c5224;
extern "C" i32 MenuStopDraw;

extern "C" struct FRAME_PAD **Game_NuPad;
struct menu_sLb1;

typedef struct menu_sLb1 {
    u8 pad00[0x14];
    i16 menu; // 0x14
    u8 pad16[0x1e];
    i32 selected_item; // 0x34
    u8 pad38[0x2c];
    i32 confirm_pressed; // 0x64
    u8 pad68[0x78];
} MENULb1;

extern u8 g_unk00f106bf;
void BackupMenu(void);
extern f32 FRAMETIME;
extern i32 UsePlayerList;
void FUN_0047f270(i32);
void FUN_0080ec50();
i32 PcControlUpdate(struct FRAME_PAD *, struct FRAME_PAD *, f32);

// from saga-pc legogame/menu.cpp
#include <new>
struct eduiitem_s;
struct eduimenu_s;
typedef struct nuvec_sTcs NUVECTcs;
void GameAudio_PlaySfx(int, struct nuvec_s *, int, int);
typedef void (*GameAudio_PlaySfx_fn)(i32, NUVECTcs *, i32, i32);
struct menu_sTcs;

typedef struct menu_sTcs {
    u8 pad00[0x14];
    i16 menu; // 0x14
    u8 pad16[0x1e];
    i32 selected_item; // 0x34
    u8 pad38[0x2c];
    i32 confirm_pressed; // 0x64
    i32 cancel_pressed;  // 0x68
    u8 pad6c[0x74];
} MENUTcs;

void PcControlInit(i32, i32, i32, u8);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
extern "C" void MenuEnterSelectControls(MENUTcs *);

extern "C" void MenuEnterSelectControls(MENUTcs *) {
    ((GameAudio_PlaySfx_fn)GameAudio_PlaySfx)(0x45, NULL, 0, 0);
    PcControlInit(1, -1, -1, 0);
}

void FUN_0056fd70(MENULb1 *) {
    if (!PcControlUpdate(Game_NuPad[0], Game_NuPad[1], FRAMETIME)) {
        BackupMenu();
        if (g_unk00f106bf) {
            g_unk00f106bf = 0;
        } else {
            FUN_0047f270(0);
            FUN_0080ec50();
            UsePlayerList = 2;
        }
    }
}

i32 PcControlUpdate(struct FRAME_PAD *first, struct FRAME_PAD *second, f32 elapsed);

extern "C" FRAME_PAD **Game_NuPad;

// from lij1 legogame/menu.cpp
#include <d3d9types.h>
typedef struct nuvec_s NUVEC;
struct eduiitem_s;
struct eduimenu_s;
struct WORLDINFO_s;
struct level_data_s;
int GameAudio_GetSfxId(int);
typedef void (*GameAudio_GetSfxId_fn)(i32, NUVEC *, i32, i32);
extern "C" i32 lij1_fn_GameAudio_GetSfxId(i32);
extern "C" struct level_data_s *CanSaveAndExit(struct WORLDINFO_s *world);
struct menu_sLb1_56fe10;
struct mission_data_s;

typedef struct mission_sys_s {
    u8 pad00[0x30];
} MISSIONSYS;

extern i32 ChallengeMode;
extern i32 pause_i_pad;

typedef struct menu_sLb1_56fe10 {
    u8 pad00[0x14];
    i16 menu; // 0x14
    u8 pad16[0x1e];
    i32 selected_item; // 0x34
    u8 pad38[0x2c];
    i32 confirm_pressed; // 0x64
    u8 pad68[0x78];
} MENULb1_56fe10;

struct menu_s *NewMenuBatte(int, int, int);
typedef MENULb1_56fe10 *(*NewMenuBatte_fn)(i32 menu_id, i32 remember, i32 argument);
extern i32 MenuSFX;
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct GAMEPAD {
    u8 pad00[0x60];
} GAMEPAD;

extern "C" GAMEPAD GamePadStorage[64];

typedef struct level_data_s {
    u8 pad00[0x148];
} LEVELDATA;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct GAMEPAD;
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct WORLDINFO_s {
    u8 pad00[0x5330];
} WORLDINFO;

extern struct CCBuilderAbilities *g_unk0105b664;
struct mission_sys_s;

struct mission_data_s {
    u8 pad00[0x18];
};

typedef struct mission_data_s MISSIONDATA;
struct MISSIONDATA_s *Mission_Active(struct MISSIONSYS_s *);
typedef MISSIONDATA *(*Mission_Active_fn)(struct mission_sys_s *);
extern "C" i32 GAMEDEMO;

struct Unk_GameObject112c {
    u8 pad0[0x5c - 0x0];
};

struct GameObject_s {
    u8 pad00[0x1730];
    Unk_GameObject112c *p112c; // 0x1730
    u8 pad1734[0x25c];

    union {
        u32 flags1410;

        struct {
            u32 : 6;
            u32 dont_move : 1;
            u32 dont_set_stopped : 1;
            u32 : 5;
            u32 doomed_take_damage : 1;
            u32 still_do_take_hit_anim : 1;
            u32 : 8;
            u32 b1410_25 : 1;
            u32 invulnerable : 1;
            u32 : 1;
            u32 not_with_party : 1;
        };
    }; // 0x1374

    u8 pad1994[0x238];
};

extern GameObject_s *Player[8];
i32 Players_BothActive(void);
extern "C" i32 g_unk00f106a8;
extern i32 SuperStory;
extern "C" void FUN_008c8740(i32 player, i32 resume, i32 quiet, i32 unused);

extern "C" void FUN_0056fe10(MENULb1_56fe10 *menu) {
    if (!menu->confirm_pressed) {
        return;
    }
    i32 both = Players_BothActive();
    if (g_unk00f106a8) {
        both = 0;
    }
    MenuSFX = lij1_fn_GameAudio_GetSfxId(0x45);
    i32 item = menu->selected_item;
    if (item == 0) {
        ResumeGame(1);
        return;
    }
    i32 next = 2;
    if (item == 1) {
        ((NewMenuBatte_fn)NewMenuBatte)(4, -1, -1);
        return;
    }
    if (!GAMEDEMO) {
        next = 3;
        if (item == 2) {
            if (SuperStory || ChallengeMode || ((Mission_Active_fn)Mission_Active)(0)) {
                ((GameAudio_GetSfxId_fn)GameAudio_GetSfxId)(0x47, 0, 0, 0);
            } else {
                ((NewMenuBatte_fn)NewMenuBatte)(5, -1, -1);
            }
            return;
        }
    }
    if (both) {
        i32 drop_item = next++;
        if (item == drop_item) {
            i32 player = -1;
            for (i32 i = 0; i < 8; ++i) {
                if (((GameObject_s *)Player[i]) &&
                    ((GameObject_s *)Player[i])->p112c == (Unk_GameObject112c *)&GamePadStorage[pause_i_pad]) {
                    player = i;
                }
                if ((GameObject_s *)Player[i]) {
                    ((GameObject_s *)Player[i])->flags1410 &= ~0x800000u;
                }
            }
            if (player != -1) {
                FUN_008c8740(player, 1, 0, 0);
            }
            return;
        }
    }
    if (item == next) {
        ((NewMenuBatte_fn)NewMenuBatte)(6, CanSaveAndExit((WORLDINFO_s *)(*(WORLDINFO **)&g_unk0105b664)) != 0 ? 2 : 1, -1);
    }
}

// from saga-pc legogame/menu.cpp
struct eduiitem_s;
struct eduimenu_s;
struct WORLDINFO_sTcs_570530;
typedef i32 (*GameAudio_GetSfxId_fn_570530)(i32);
extern "C" void NewGameMode(void);
struct menu_sTcs_570530;
extern "C" i32 reset_restart;
extern "C" u32 ResetBits;

typedef struct menu_sTcs_570530 {
    u8 pad00[0x14];
    i16 menu; // 0x14
    u8 pad16[0x1e];
    i32 selected_item; // 0x34
    u8 pad38[0x2c];
    i32 confirm_pressed; // 0x64
    i32 cancel_pressed;  // 0x68
    u8 pad6c[0x74];
} MENUTcs_570530;

void BackupMenu(void);
extern i32 MenuSFX;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
extern "C" void Players_InitPositions(struct WORLDINFO_sTcs_570530 *);
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct WORLDINFO_sTcs_570530 {
    u8 pad00[0x51ac];
} WORLDINFOTcs_570530;

extern struct WORLDINFO_s *WORLD;
extern "C" void MenuUpdatePauseRestart(MENUTcs_570530 *menu);
extern "C" void Door_Reset(void);

extern "C" void MenuUpdatePauseRestart(MENUTcs_570530 *menu) {
    if (menu->confirm_pressed != 0) {
        if (menu->selected_item == 0) {
            Door_Reset();
            Players_InitPositions((*(WORLDINFOTcs_570530 **)&WORLD));
            NewGameMode();
            ResetBits |= 0x21;
            reset_restart = 1;
            MenuSFX = ((GameAudio_GetSfxId_fn_570530)GameAudio_GetSfxId)(0x45);
            return;
        }
    } else if (menu->cancel_pressed == 0) {
        return;
    }
    BackupMenu();
    MenuSFX = ((GameAudio_GetSfxId_fn_570530)GameAudio_GetSfxId)(0x46);
}

void MenuDrawPauseRestart(MENU *menu) {
    if (MenuStopDraw == 0) {
        SmartTextEx(TTab[lij1_var_009c5224], PauseMenus_X, (f32)(menu->draw_y - MENUDY * 1.5), 1.0f, MenuTextScale, MenuTextScale,
                    MenuTextScale, g_unk0105d46c, g_unk00e0882c, g_unk00e0882d, g_unk00f106bc, 1.7f, 1, 0, 0, MenuA);
    }
    GameDrawMenuEntry(menu, TTab[lij1_var_009c5248]);
    GameDrawMenuEntry(menu, TTab[lij1_var_009c5258]);
}
