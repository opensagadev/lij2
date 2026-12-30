// from lb1 batman/unk_004b69c0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
struct FRAME_PAD;
struct MS_MISSION;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct nuvec_s;
struct GAMEPAD_s;
struct nupad_s;

struct GAMEPAD_s {
    // size 0x60
    union {
        struct FRAME_PAD *bound_pad; // 0x00
        struct nupad_s *pad;         // 0x00, the same pad: what NewRumble takes
    };

    u8 pad04[0x4];
    u32 buttons_pressed; // 0x8
    u8 pad0c[0x4];
    u32 left_pressed; // 0x10
    u8 pad14[0x4c];
};

extern GAMEPAD_s GamePad[64];
struct menu_s;

typedef struct menu_s {
    u8 pad00[0x14];
    i16 menu; // 0x14
    u8 pad16[0x2e];
    u32 buttons_pressed; // 0x44
    u8 pad48[0x14];
    i32 left_pressed; // 0x5c
    u8 pad60[0x80];
} MENU;

typedef struct nuvec_s NUVEC;

struct MISSIONDATA_s {
    i16 find_character;
    i16 level;   // 0x2
    i16 name_id; // 0x4
    u8 pad06[0xa];
    u16 time; // 0x10
    i8 index; // 0x12
    u8 pad13[0x5];
};

typedef struct MISSIONDATA_s MISSIONDATA;

struct MISSIONSYS_s {
    MISSIONDATA *missions;       // 0x0
    MISSIONDATA *active_mission; // 0x4
    u8 pad08[0x18];
    u8 count; // 0x20
    u8 pad21[0x13];
};

extern f32 MissionIconGap;
extern f32 MissionIconStep;
extern "C" f32 MissionIconScale[20];
extern f32 MissionIconX[20];
extern f32 MissionIconTargetX[20];
extern "C" f32 MissionsAlpha;
extern "C" i32 MissionMenuSelection;
typedef struct MISSIONSYS_s MISSIONSYS;
f32 SeekValF(f32 current, f32 target, f32 rate);
__declspec(noinline) void EndMissionsMenu();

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

struct MS_ACTIVE {
    u8 pad00[0x2];
    i16 level; // 0x2
    u8 pad04[0xe];
    i8 index; // 0x12
    u8 pad13;
};

struct MS_SYS {
    MS_MISSION *missions;      // 0x0
    MS_ACTIVE *active_mission; // 0x4
    u8 pad08[0x18];
    u8 count; // 0x20
    u8 pad21[0x3];
};

extern MISSIONSYS *MissionSys;

struct MS_LDATA {
    u8 pad[0x150];
};

extern u8 MissionPacket[];
#define MissionActivePlayer MissionPacket
#define MissionSelected(i) MissionPacket[(i) + 2]
extern u32 lb1_var_0095f778;
extern u32 lb1_var_0095f77c;
extern "C" u32 GAMEPAD_DLEFT;
extern u32 lb1_var_0095f74c;
extern f32 FRAMETIME;
extern "C" i32 NextArea_FreePlay;
extern i32 FreePlay;
struct LEVELDATA_s;
extern LEVELDATA_s *LDataList;
extern LEVELDATA_s *NewLData;

void Cheats_TurnOff(int);
typedef void (*Cheats_TurnOff_fn)(MISSIONSYS *system, i32 index);

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

void MenuUpdateMissions(MENU *menu) {
    i32 previous = MissionMenuSelection;
    i32 right = 0;
    i32 left = 0;
    i32 start = 0;
    i32 cancel = 0;
    i32 player = 0;
    i32 index;
    if ((MS_SYS *)MissionSys == 0) {
        cancel = 1;
    }
    for (; player < 2; ++player) {
        GAMEPAD_s *pad;
        if (start != 0 || cancel != 0) {
            break;
        }
        if (MissionActivePlayer[player] == 0) {
            continue;
        }
        pad = &GamePad[player];
        if (pad->buttons_pressed & lb1_var_0095f778) {
            if (MissionActivePlayer[0] == 0 || MissionActivePlayer[1] == 0) {
                start = 1;
            } else if (MissionSelected(player) == 0) {
                MissionSelected(player) = 1;
                if (MissionSelected(0) != 0 && MissionSelected(1) != 0) {
                    start = 1;
                } else {
                    GameAudio_PlaySfx(0x45, 0, 0, 0);
                }
            }
        } else if (pad->buttons_pressed & lb1_var_0095f77c) {
            if (MissionActivePlayer[0] == 0 || MissionActivePlayer[1] == 0 || MissionSelected(player) == 0) {
                cancel = 1;
            } else {
                MissionSelected(player) = 0;
                GameAudio_PlaySfx(0x46, 0, 0, 0);
            }
        } else if (MissionSelected(0) == 0 && MissionSelected(1) == 0) {
            if ((pad->left_pressed & GAMEPAD_DLEFT) != 0 || (pad->buttons_pressed & GAMEPAD_DLEFT) != 0) {
                left = 1;
            } else if ((pad->left_pressed & lb1_var_0095f74c) != 0 || (pad->buttons_pressed & lb1_var_0095f74c) != 0) {
                right = 1;
            }
        }
    }
    if (start != 0) {
        ((Cheats_TurnOff_fn)Cheats_TurnOff)((MISSIONSYS *)(MS_SYS *)MissionSys, MissionMenuSelection);
        GameAudio_PlaySfx(0x45, 0, 0, 0);
        NextArea_FreePlay = 0;
        FreePlay = 0;
        (*(MS_LDATA **)&NewLData) = &((MS_LDATA *)LDataList)[((MS_SYS *)MissionSys)->active_mission->level];
    } else if (cancel != 0) {
        GameAudio_PlaySfx(0x46, 0, 0, 0);
        EndMissionsMenu();
    } else if (left != 0) {
        if (MissionMenuSelection > 0) {
            --MissionMenuSelection;
        }
    } else if (right != 0 && MissionMenuSelection < ((MISSIONSYS *)(MS_SYS *)MissionSys)->count - 1) {
        ++MissionMenuSelection;
    }
    if (MissionMenuSelection != previous) {
        GameAudio_PlaySfx(0x44, 0, 0, 0);
        MissionsAlpha = 0.0f;
    } else {
        MissionsAlpha += FRAMETIME * 2.0f;
        if (MissionsAlpha > 1.0f) {
            MissionsAlpha = 1.0f;
        }
    }
    if ((MS_SYS *)MissionSys != 0) {
        for (index = 0; index < ((MISSIONSYS *)(MS_SYS *)MissionSys)->count; ++index) {
            MissionIconScale[index] = SeekValF(MissionIconScale[index], index == MissionMenuSelection ? 1.0f : 0.0f, 5.0f);
        }
        UpdateMissionIconX((MISSIONSYS *)(MS_SYS *)MissionSys, 0);
    }
}
