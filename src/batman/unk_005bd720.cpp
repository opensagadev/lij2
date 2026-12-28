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

void LoadVersionName(char *file) {
    NUFPAR *parser = NuFParCreate(file);
    if (parser != NULL) {
        if (NuFParGetLine(parser) != 0 && NuStrLen(parser->line_buf) < 64) {
            NuStrCpy(VersionName, parser->line_buf);
        }
        NuFParDestroy(parser);
    }
}
