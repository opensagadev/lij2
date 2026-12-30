// from lb1 batman/unk_005a1040.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
struct Unk4b7890Obj;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct TIMER_s {
    // size 0x10
    union {
        struct {
            f32 time_elapsed;             // 0x00
            f32 last_time_elapsed;        // 0x04
            f32 time_elapsed_mod_seconds; // 0x08
        };

        nuvec_s elapsed_components; // 0x00
    };

    u8 pad0c[0x4];
};

typedef struct TIMER_s TIMER;
extern TIMER_s GameTimer;
float NuFmod(float a, float b);

static f32 FUN_00798900(i32 angle) {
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

typedef struct AREASAVE_s {
    u8 pad00[0xc];
} AREASAVE_s;

extern struct TIMER_s g_unk00a95ff0;
extern struct TIMER_s g_unk01058504;
extern i32 BonusWinner;
extern i32 CUTSTOPGAME;
extern i32 Paused;
extern i32 netclient;
extern f32 g_unk010585d0;
static f32 FUN_00798900(i32 angle);
void ResetTimer(TIMER *timer, f32 reset_time);
extern f32 FRAMETIME;
void UpdateTimer(TIMER *timer);

struct GameTimingLevel {
    u8 pad00[0x64];
    i32 flags; // 0x64
};

struct GameTimingArea {
    u8 pad00[0xc0];
    u8 flags; // 0xc0
    u8 padc1[0x3];
};

struct GameTimingWorld {
    u8 pad00[0x128];
    i32 area_index; // 0x128
    u8 pad12c[0x4];
    GameTimingLevel *current_level; // 0x130
    GameTimingArea *area;           // 0x134
};

struct GameTimingMission {
    u8 pad00[0x18];
    u16 time; // 0x18
};

struct GameTimingMissionSys {
    u8 pad00[0x4];
    GameTimingMission *active_mission; // 0x4
    TIMER timer;                       // 0x8
};

struct GameTimingAreaSave {
    u8 pad00[0x18];
    f32 challenge_time; // 0x18
};

struct GameObject_s;
typedef struct MISSIONSYS_s MISSIONSYS;
struct Unk4b7890Obj;
i32 GetMenuID();
i32 MenuAutosaveBusyCheck(void);
f32 SeekLinearF(f32 current, f32 target, f32 step);
void EndChallenge(i32 mode, i32 b);
i32 Mission_CurrentState(MISSIONSYS_s *ms);
void FUN_008b31d0(Unk4b7890Obj *obj, i32 mode, i32 b);
void UpdateGameMessages(void);
i32 qrand(void);
extern f32 g_unk0105b4d4;
extern i32 g_unk00ecbd78;
extern f32 g_unk0105b4d0;
extern i32 g_unk0105d0c8;
extern f32 lb1_var_00acb078;
extern f32 lb1_var_00acb07c;
extern TIMER g_unk010584c8;
extern TIMER g_unk01058518;
extern i32 g_unk00f1254c;
extern f32 g_unk010585d4;
extern i32 screendump;
extern TIMER PauseTimer;
struct TIMER_s;
extern TIMER_s JoinInTimer;
extern i32 lb1_var_00a97d34;
extern GameObject_s *Player[8];
extern TIMER g_unk0105857c;
extern TIMER g_unk010584dc;
extern "C" TIMER SuperStoryTimer;
extern i32 ChallengeMode;
extern TIMER ChallengeTimer;
struct AREASAVE_s;
extern AREASAVE_s *Game_AreaSave;
extern MISSIONSYS *MissionSys;
extern f32 DoubleScoreTime;
extern TIMER g_unk00a95ff0;
extern i32 menu_flash;
extern f32 MainRenderTargetTime;
extern "C" f32 MainRenderTime;

void FUN_00798990(GameTimingWorld *world, f32 *game_time) {
    i32 menu = GetMenuID();
    if (g_unk0105b4d4 > 0.0f) {
        g_unk0105b4d4 -= FRAMETIME;
    }
    g_unk0105b4d0 = SeekLinearF(g_unk0105b4d0,
                                ((g_unk00ecbd78 != -1 && menu == g_unk00ecbd78)
                                     ? 0.0f
                                     : ((MenuAutosaveBusyCheck() != 0) ? 0.0f : (g_unk0105b4d4 > 0.0f ? 1.0f : 0.0f))),
                                FRAMETIME + FRAMETIME);
    if (g_unk0105b4d0 == 1.0f) {
        g_unk0105d0c8 |= 1;
    }
    if (g_unk00ecbd78 != -1 && menu == g_unk00ecbd78 && g_unk0105b4d0 <= 0.0f) {
        g_unk0105b4d4 = 0.0f;
    }

    f32 target;
    if (lb1_var_00acb078 > 0.0f) {
        lb1_var_00acb078 -= FRAMETIME;
        target = 1.0f;
    } else {
        target = 0.0f;
    }
    lb1_var_00acb07c = SeekLinearF(lb1_var_00acb07c, target, FRAMETIME + FRAMETIME);

    if (Paused != 0) {
        if (screendump == 0) {
            UpdateTimer(&PauseTimer);
            if (g_unk0105b4d4 < 0.5f) {
                g_unk0105b4d4 = 0.5f;
            }
        }
        DoubleScoreTime = 0.0f;
    } else {
        if (game_time != 0) {
            *game_time += FRAMETIME;
        }
        UpdateTimer(&GameTimer);
        UpdateTimer(&g_unk01058504);
        UpdateTimer((TIMER *)&g_unk010584c8);
        UpdateTimer(&JoinInTimer);
        if (CUTSTOPGAME != 0) {
            DoubleScoreTime = 0.0f;
        } else {
            if (world->current_level != 0 && (world->current_level->flags & 2) != 0 && lb1_var_00a97d34 == 0 &&
                (Player[0] != 0 || Player[1] != 0)) {
                UpdateTimer(&g_unk0105857c);
                UpdateTimer(&g_unk010584dc);
                if (BonusWinner == -1) {
                    UpdateTimer((TIMER *)&g_unk01058518);
                }
                if ((world->current_level->flags & 0x2000) != 0) {
                    UpdateTimer(&SuperStoryTimer);
                    if (SuperStoryTimer.time_elapsed > 36000.0f) {
                        ResetTimer(&SuperStoryTimer, 36000.0f);
                    }
                }
                if (world->area != 0 && (world->area->flags & 0x10) != 0) {
                    if (ChallengeMode == 1) {
                        UpdateTimer(&ChallengeTimer);
                        if (((u8 *)Game_AreaSave) != 0 &&
                            ChallengeTimer.time_elapsed >=
                                ((GameTimingAreaSave *)((u8 *)Game_AreaSave))[world->area_index].challenge_time) {
                            EndChallenge(3, 1);
                        }
                    } else if (Mission_CurrentState(0) == 1) {
                        f32 time_limit = (f32)((GameTimingMissionSys *)MissionSys)->active_mission->time;
                        UpdateTimer(&((GameTimingMissionSys *)MissionSys)->timer);
                        if (((GameTimingMissionSys *)MissionSys)->timer.time_elapsed >= time_limit && netclient == 0) {
                            FUN_008b31d0((Unk4b7890Obj *)MissionSys, 3, 1);
                        }
                    }
                }
            }
            UpdateGameMessages();
            if (g_unk00f1254c != 0 && GetMenuID() == -1) {
                target = 1.0f;
            } else {
                target = 0.0f;
            }
            DoubleScoreTime = SeekLinearF(DoubleScoreTime, target, FRAMETIME);
        }
    }
    UpdateTimer(&g_unk00a95ff0);
    menu_flash = NuFmod(g_unk00a95ff0.time_elapsed_mod_seconds, 0.2f) < 0.1f;
    g_unk010585d0 = FUN_00798900((u16)(NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f) * 2.0f * 65536.0));
    g_unk010585d4 = FUN_00798900((u16)(NuFmod(g_unk00a95ff0.time_elapsed_mod_seconds, 0.5f) * 2.0f * 65536.0));
    MainRenderTime = SeekLinearF(MainRenderTime, MainRenderTargetTime, FRAMETIME);
    qrand();
}
