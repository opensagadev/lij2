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
extern "C" i32 NextArea_FreePlay;

extern "C" void InitSuperStory(i32 episode);
struct mission_data_s;

typedef struct mission_sys_s {
    u8 pad00[0x30];
} MISSIONSYS;

extern "C" u32 SuperStoryScore;
extern "C" i32 g_unk01059b94;
extern i32 FreePlay;
extern i32 Arcade;
#define CHALLENGE_OFF 0
extern i32 ChallengeMode;
extern "C" i32 SuperStoryEpisode;
extern "C" TIMER SuperStoryTimer;
extern i32 SuperStory;
void Cheats_TurnOff(i32 only_powerups);
struct mission_sys_s;

struct mission_data_s {
    u8 pad00[0x18];
};

typedef struct mission_data_s MISSIONDATA;

struct MISSIONDATA_s *Mission_Active(struct MISSIONSYS_s *);
typedef MISSIONDATA *(*Mission_Active_fn)(struct mission_sys_s *);

extern char *g_unk00df9f48[5];
i32 NuStrICmp(const char *a, const char *b);

// The number of a set of animations. It tests the first name each time, so it would run
// past the end for a name that is not there.
i32 FUN_007ee730(char *name) {
    for (i32 i = 0; g_unk00df9f48[0] != NULL; i++) {
        if (NuStrICmp(g_unk00df9f48[i], name) == 0) {
            return i;
        }
    }
    return 0;
}

extern "C" void InitSuperStory(i32 episode) {
    SuperStory = 1;
    SuperStoryEpisode = episode;
    ResetTimer(&SuperStoryTimer, 0.0f);
    SuperStoryScore = 0;
    g_unk01059b94 = 0;
    NextArea_FreePlay = 0;
    FreePlay = 0;
    Cheats_TurnOff(0);
}

i32 FUN_007ee800(void) {
    if (FreePlay != 0 || ChallengeMode != CHALLENGE_OFF || ((Mission_Active_fn)Mission_Active)(NULL) != NULL || (u8)Arcade != 0) {
        return 0;
    }
    return 1;
}
