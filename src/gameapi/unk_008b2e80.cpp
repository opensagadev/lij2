// from lij1 legogame/unk_004b6440.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
struct menu_s;
extern i32 g_unk00ed45fc;

struct TIMER_s {
    u8 pad00[0x10];
};

typedef struct TIMER_s TIMER;
extern u8 LevLock[];
extern f32 LevTime[];

struct GAMEMENU_e0 {
    char pad[0xe0];
};

extern struct GAMEMENU_s GameMenu[];
extern TIMER JoinInTimer;
struct menu_s;
extern "C" void MenuRememberCursor(menu_s *menu);
void MenuReset(void);
struct TIMER_s;
void ResetTimer(TIMER_s *timer, f32 reset_time);

__declspec(noinline) void EndMissionsMenu() {
    LevLock[3] = 1;
    LevTime[3] = 0.6f;
    MenuRememberCursor((menu_s *)&((GAMEMENU_e0 *)&GameMenu)[g_unk00ed45fc]);
    MenuReset();
    ResetTimer(&JoinInTimer, 0.0f);
}
