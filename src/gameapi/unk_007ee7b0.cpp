// from lij1 legoapi/gamestructure.cpp

#include "../nu2api/nucore/common.h"
#include <new>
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

typedef struct TIMER_s {
    u8 pad00[0x10];
} TIMER;

void ResetTimer(TIMER *timer, f32 reset_time);
i32 FUN_007ee800(void);
extern "C" void InitSuperStory(i32 episode);
struct mission_data_s;

typedef struct mission_sys_s {
    u8 pad00[0x30];
} MISSIONSYS;

extern "C" u32 SuperStoryScore;
extern "C" i32 g_unk01059b94;
extern "C" i32 FreePlay;
extern "C" i32 Arcade;
#define CHALLENGE_OFF 0
extern i32 ChallengeMode;
extern "C" i32 SuperStoryEpisode;
extern "C" TIMER SuperStoryTimer;
extern i32 SuperStory;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
void Cheats_TurnOff(i32 only_powerups);
struct mission_sys_s;

struct mission_data_s {
    u8 pad00[0x18];
};

typedef struct mission_data_s MISSIONDATA;

struct MISSIONDATA_s *Mission_Active(struct MISSIONSYS_s *);
typedef MISSIONDATA *(*Mission_Active_fn)(struct mission_sys_s *);

#pragma pack(push, 1)
#pragma pack(pop)

extern "C" void InitSuperStory(i32 episode) {
    SuperStory = 1;
    SuperStoryEpisode = episode;
    ResetTimer(&SuperStoryTimer, 0.0f);
    SuperStoryScore = 0;
    g_unk01059b94 = 0;
    FreePlay = 0;
    Cheats_TurnOff(0);
}

i32 FUN_007ee800(void) {
    if (FreePlay != 0 || ChallengeMode != CHALLENGE_OFF || ((Mission_Active_fn)Mission_Active)(NULL) != NULL || Arcade != 0) {
        return 0;
    }
    return 1;
}
