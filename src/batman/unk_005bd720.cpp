// from lb1 batman/unk_005bd720.cpp

#include "../gameapi/area_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamecamera_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/nucore/nuapi_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "batman_types.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <string.h>
i32 BonusWinner = -1;

i32 ChallengeMode = 0;

TIMER ChallengeTimer = {0};

STATUSCOLLECT_s *Game_CompletionSave = 0;

i32 COMPLETIONPOINTS = 0;

i32 GOLDBRICKPOINTS = 0;

void *Game_100PercentFn = 0;

void *Game_AllGoldBricksFn = 0;

char VersionName[64] = {0};

void Cheats_TurnOff(i32 cheat);

void ResetTimer(TIMER *timer, f32 reset_time);

void AddToCompletionPoints(u32 points) {
    if (Game_CompletionSave != NULL && Game_CompletionSave->completion_points < COMPLETIONPOINTS) {
        Game_CompletionSave->completion_points += points;
        if (Game_CompletionSave->completion_points >= COMPLETIONPOINTS) {
            Game_CompletionSave->completion_points = COMPLETIONPOINTS;
            if ((Game_CompletionSave->flags & 1) == 0) {
                if ((*(void (*(*))(void)) & Game_100PercentFn) != NULL) {
                    (*(void (*(*))(void)) & Game_100PercentFn)();
                }
                Game_CompletionSave->flags |= 1;
            }
        }
    }
}

i32 Game_100PercentComplete() {
    if (Game_CompletionSave != NULL && (Game_CompletionSave->flags & 1)) {
        return 1;
    }
    return 0;
}

void AddToGoldBricks() {
    if (GOLDBRICKPOINTS > 0 && Game_CompletionSave != NULL && Game_CompletionSave->gold_bricks < GOLDBRICKPOINTS) {
        Game_CompletionSave->gold_bricks++;
        if (Game_CompletionSave->gold_bricks == GOLDBRICKPOINTS && (Game_CompletionSave->flags & 2) == 0) {
            if ((*(void (*(*))(void)) & Game_AllGoldBricksFn) != NULL) {
                (*(void (*(*))(void)) & Game_AllGoldBricksFn)();
            }
            Game_CompletionSave->flags |= 2;
        }
    }
}

i32 Game_GotAllGoldBricks() {
    if (Game_CompletionSave != NULL && (Game_CompletionSave->flags & 2)) {
        return 1;
    }
    return 0;
}

extern i32 memcard_autosaveneeded;
extern i32 memcard_autosaveinprogress;

i32 Game_AutoSaving() {
    if (memcard_autosaveneeded != 0 || memcard_autosaveinprogress != 0) {
        return 1;
    }
    return 0;
}

struct GAMECAMERA_s;
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);

extern i32 LookAtBoth;

void SetBonusWinner(i32 player) {
    BonusWinner = player;
    GameCam_Blend(GameCam, 1.5f, 0.0f, 1);
    LookAtBoth = 1;
}

extern i32 g_unk0105d0a4;

void InitChallenge(i32 area) {
    ChallengeMode = 1;
    ResetTimer(&ChallengeTimer, 0.0f);
    Cheats_TurnOff(0);
    g_unk0105d0a4 = 0;
}

NUFPAR *NuFParCreate(char *filename);

i32 NuFParGetLine(NUFPAR *parser);

void NuFParDestroy(NUFPAR *parser);

// from lij1 legogame/menu.cpp
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
#include <d3d9types.h>
#include <stdio.h>
typedef struct nuvec_sLb1 NUVECLb1;
struct WORLDINFO_sLb1;
struct menu_s;
void CompleteLevel(struct WORLDINFO_s *);
typedef void (*CompleteLevel_fn)(struct WORLDINFO_sLb1 *world);
extern i32 BonusWinFlag;
void GameAudio_PlaySfx(int, struct nuvec_s *, int, int);
typedef void (*GameAudio_PlaySfx_fn)(char *, NUVECLb1 *);

typedef struct menu_s {
    // size 0xe0
    f32 menu_time;
    u8 pad04[0x10];
    i16 menu; // 0x14
    u8 pad16[0xca];
} MENU;

#pragma pack(push, 1)
#pragma pack(pop)
extern "C" void FUN_007eec20(MENU *);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct WORLDINFO_sLb1 {
    u8 pad00[0x5330];
} WORLDINFO;

extern struct WORLDINFO_s *WORLD;

extern "C" void FUN_007eec20(MENU *menu) {
    if (menu->menu_time >= 5.0f) {
        ((CompleteLevel_fn)CompleteLevel)((*(WORLDINFO **)&WORLD));
    } else if (menu->menu_time >= 1.5f && BonusWinFlag == 0) {
        ((GameAudio_PlaySfx_fn)GameAudio_PlaySfx)("Victory", NULL);
        BonusWinFlag = 1;
    }
}

void LoadVersionName(char *file) {
    NUFPAR *parser = NuFParCreate(file);
    if (parser != NULL) {
        if (NuFParGetLine(parser) != 0 && NuStrLen(parser->line_buf) < 64) {
            NuStrCpy(VersionName, parser->line_buf);
        }
        NuFParDestroy(parser);
    }
}

extern i32 BonusWinFlag;

struct menu_s;

extern menu_s *NewMenuBatte(i32 a, i32 b, i32 c);

struct nuvec_s;

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

extern GameObject_s *Player[8];

void ResetGameMessages(void);

extern i32 netclient;

extern i32 g_unk009630c0;

// from saga legoapi/world/missions.cpp
void EndChallenge(i32 mode, i32 b) {
    if (netclient == 0 || b == 0) {
        ChallengeMode = mode;
        SetBonusWinner(qrand() / 0x8000);
        if (Player[BonusWinner] == NULL || !(Player[BonusWinner]->b1fc & 0x80)) {
            BonusWinner = BonusWinner == 0;
        }
        BonusWinFlag = 0;
        NewMenuBatte(g_unk009630c0, -1, -1);
        ResetGameMessages();
        if (mode == 3) {
            GameAudio_PlaySfx(0x3b, NULL, 0, 0);
        }
    }
}

typedef struct MENU_s {
    f32 menu_time; // 0x00
} MENU_s;

void Text_MakeTime(float time, i32 show_hours, i32 show_minutes, i32 show_centiseconds, char *text);

extern "C" void Text3D(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green, u8 blue);

extern "C" void SmartText(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, i32 align, i32 red, i32 green, i32 blue, f32 max_width,
                          i32 center);

void DrawMiniKitCount(f32 time, f32 scale, i32 count, i32 max);

extern i32 MenuStopDraw;

extern AREADATA_s *ADataList;

extern f32 STATSPOSY;

extern i16 *g_unk00a95880;

extern char **TTab;

extern i32 menu_flash;

extern i32 g_unk00aca438;

extern f32 MiniKitScale;

extern f32 minikittime;

// from saga legoapi/menus/screens/gamemenuall.cpp
void MenuDrawEndChallenge(MENU_s *menu) {
    if (MenuStopDraw != 0) {
        return;
    }
    if (ChallengeMode == 2) {
        if (NuFmod(GameTimer.time_elapsed, 0.3f) < 0.2f) {
            char text[64];
            f32 remaining = (f32)(i32)ADataList[WORLD->i124].challenge_trial_time - ChallengeTimer.time_elapsed;
            if (remaining < 0.0f) {
                remaining = 0.0f;
            }
            Text_MakeTime(remaining, 0, 1, 1, text);
            Text3D(text, 0.0f, STATSPOSY, 1.0f, 0.6f, 0.6f, 0.6f, 0, 255, 191, 0);
        }
    } else if (g_unk00a95880 != NULL) {
        i32 red = 255;
        i32 green = 63;
        if (menu_flash != 0) {
            red = 191;
            green = 31;
        }
        SmartText(TTab[*g_unk00a95880], 0.0f, STATSPOSY, 1.0f, 1.0f, 1.0f, 1.0f, 0, red, green, 0, 1.7f, 1);
    }
    DrawMiniKitCount(minikittime, MiniKitScale, g_unk00aca438, 10);
}
