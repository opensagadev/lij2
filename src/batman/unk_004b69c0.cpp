// from lb1 batman/unk_004b69c0.cpp

#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamepads_unk.h"
#include "../gameapi/menu_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
f32 MissionIconGap = 0.035f; // 0x0094162c

f32 MissionIconStep = 0.12f; // 0x00941630

static f32 MissionIconScale[20] = {0}; // 0x009caf30

static f32 MissionIconX[20] = {0}; // 0x009caf80

static f32 MissionIconTargetX[20] = {0}; // 0x009cafd0

static f32 MissionsAlpha = 0.0f; // 0x009cb020

static i32 MissionMenuSelection = 0; // 0x009cb024

typedef struct MISSIONSYS_s MISSIONSYS;

struct MISSIONSYS_s {
    u8 pad00[0x20 - 0x0];
    u8 count; // 0x1c
};

f32 SeekValF(f32 current, f32 target, f32 rate);

// from saga-pc legogame/missions.cpp
static void UpdateMissionIconX(MISSIONSYS *system, i32 initialize) {
    i32 index;
    f32 x;
    for (index = 0; index < system->count; ++index) {
        if (index < MissionMenuSelection) {
            x = 0.0f - MissionIconGap - (MissionMenuSelection - index) * MissionIconStep;
        } else if (index == MissionMenuSelection) {
            x = 0.0f;
        } else {
            x = 0.0f + MissionIconGap + (index - MissionMenuSelection) * MissionIconStep;
        }
        MissionIconTargetX[index] = x;
        if (initialize != 0) {
            MissionIconX[index] = x;
        } else {
            MissionIconX[index] = SeekValF(MissionIconX[index], x, 5.0f);
        }
    }
}

struct MS_MISSION {
    i16 find_character; // 0x00
    u8 pad02[2];
    i16 name_id; // 0x04
    u8 pad06[0xa];
    u16 time;
    u8 pad12[6];
};

struct MS_ACTIVE {
    u8 pad00[2];
    i16 level; // 0x02
    u8 pad04[0xe];
    i8 index; // 0x12
};

struct MS_SYS {
    MS_MISSION *missions;
    MS_ACTIVE *active_mission;
    u8 pad08[0x14];
    u8 count; // 0x1c
    u8 state;
};

extern MISSIONSYS *MissionSys;

// from saga-pc legogame/missions.cpp
void MenuInitMissions(MENU *menu) {
    MISSIONSYS *system = (MISSIONSYS *)(MS_SYS *)MissionSys;
    i32 index;
    MissionsAlpha = 0.0f;
    if (system == 0) {
        return;
    }
    for (index = 0; index < system->count; ++index) {
        MissionIconScale[index] = index == MissionMenuSelection ? 1.0f : 0.0f;
    }
    UpdateMissionIconX(system, 1);
}

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

struct IconDrawName;

struct Unk4b7890Player {
    char pad0[0x1e8];
    u64 collision_identity_mask; // 0x1e8
    u64 collision_contact_mask;  // 0x1f0
    char pad1f8[4];
    u32 b1fc; // 0x1fc
    char pad200[0x24c - 0x200];
    i8 player_index; // 0x24c
    char pad24d[0x257 - 0x24d];
    u8 dead; // 0x257
    char pad258[0x1144 - 0x258];
    IconDrawName *icon_name; // 0x1144
    char pad1148[0x1648 - 0x1148];
};

struct GameObject_s;
extern GameObject_s *Player[8];
struct WORLDINFO_s;
void CompleteLevel(WORLDINFO_s *world);

void PlaySfx(char *name, nuvec_s *position);

extern WORLDINFO_s *WORLD;
extern i32 BonusWinFlag;

void MenuUpdateEndMission(MENU *menu) {
    if (menu->menu_time >= 5.0f) {
        CompleteLevel(WORLD);
    } else if (menu->menu_time >= 1.5f && BonusWinFlag == 0) {
        PlaySfx("Victory", 0);
        BonusWinFlag = 1;
    }
}

struct Unk4b7890Obj {
    u8 pad00[0x21 - 0x0];
    u8 mode;
};

void SetBonusWinner(i32 player);

extern menu_s *NewMenuBatte(i32 a, i32 b, i32 c);
void ResetGameMessages(void);

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

extern i32 g_unk00ecbd9c;

void FUN_008b31d0(Unk4b7890Obj *obj, i32 mode, i32 b) {
    if (b == 0) {
        obj->mode = mode;
        SetBonusWinner(qrand() / 0x8000);
        if (((Unk4b7890Player *)Player[BonusWinner]) == 0 || !(*(u32 *)((u8 *)Player[BonusWinner] + 0x4c) & 0x100)) {
            BonusWinner = BonusWinner == 0;
        }
        BonusWinFlag = 0;
        NewMenuBatte(g_unk00ecbd9c, -1, -1);
        ResetGameMessages();
        if (mode == 3) {
            GameAudio_PlaySfx(0x3b, 0, 0, 0);
        }
    }
}

struct GameObject_s;
