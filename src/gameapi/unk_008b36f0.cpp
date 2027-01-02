// from saga-pc legogame/missions.cpp

#include "../nu2api/nucore/common.h"
#include <new>
struct nuhspecial_s;

static inline f32 NuFabs(f32 f) {
    f32 rv;

    *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
    return rv;
}

struct menu_s;
struct mission_data_s;

typedef struct MISSION_SAVE_READER {
    // size 0x64
    f32 best_times[20];
    u8 completed[20]; // 0x50
} MISSION_SAVE_READER;

typedef struct mission_sys_s {
    // size 0x30
    struct mission_data_s *missions;
    u8 pad04[0x1c];
    u8 count; // 0x20
    u8 pad21[0x13];
} MISSIONSYS;

struct MISSION_SAVE_READER;
extern "C" i16 MissionMenuInstructionText;
extern "C" f32 MissionIconBaseSize;
extern "C" f32 MissionIconSelectedSize;
extern "C" f32 MissionIconY;
extern "C" f32 MissionNameY;
extern "C" f32 MissionNameScale;
extern "C" f32 MissionBestTimeX;
extern "C" f32 MissionBestTimeY;
extern "C" f32 MissionBestTimeScale;

typedef struct gamesave_s {
    u8 pad00[0x7c94];
    MISSION_SAVE_READER mission_save; // 0x7c94
    u8 pad7cf8[0x154];
} GAMESAVE;

extern "C" GAMESAVE Game;
extern "C" f32 g_unk00d12554;
extern i32 menu_flash;
extern "C" char **TTab;

typedef struct menu_s {
    u8 pad00[0x14];
    i16 menu; // 0x14
    u8 pad16[0xca];
} MENU;

typedef struct MISSION_MENU_PACKET {
    // size 0xa
    i16 player_model[2];
    u8 active_player[2]; // 0x4
    u8 pad06[0x2];
    u8 selected[2]; // 0x8
} MISSION_MENU_PACKET;

extern "C" f32 ICONX;
extern f32 MenuAlpha;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
extern "C" void DrawPlayerIconPrompts(i32, i32, f32, i32, i32, i32, i32, i32, i32, f32, i32, i32, i32, i32);
#pragma pack(push, 1)
#pragma pack(pop)
extern i16 HubFreePlayModel[];
extern "C" f32 MissionDropInAlpha;
extern f32 HubEpisodeTitleY;
extern "C" i16 saga_var_00880888;
extern "C" i16 saga_var_00880eac;

void Text3DEx(char *, float, float, float, float, float, float, unsigned int, unsigned int, unsigned int, unsigned int, unsigned char);
typedef void (*Text3DEx_fn)(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, u8 alpha);

extern "C" void saga_fn_SmartTextEx(char *, f32, f32, f32, f32, f32, f32, u32, u8, u8, u8, f32, i32, void *, i32, i32);
extern "C" i32 MenuStopDraw;
extern "C" void Text_MakeTime(f32 time, i32 show_hours, i32 show_minutes, i32 show_centiseconds, char *text);
extern "C" f32 g_unk00d12558;
extern "C" i16 saga_var_00880890;
extern "C" void MenuDrawMissions(MENU *);

void FUN_00810df0(int, struct IconDrawName *, float, float, float, float, int, float, float, int, struct nuhspecial_s *, int);
typedef void (*FUN_00810df0_fn)(i32, f32, f32, f32, f32, i32, f32, f32, i32, nuhspecial_s *);

extern "C" i16 saga_var_00880844;
extern "C" i16 saga_var_00880eb0;
void Hub_DrawImportantBrick(i32, f32, f32, f32, i32, i32);
struct mission_sys_s;

struct mission_data_s {
    u8 pad00[0x1f7c];
    // size 0x18
    i16 find_character;
    u8 pad1f7e[0x2];
    i16 name_id; // 0x1f80
    u8 pad1f82[0xa];
    u16 time; // 0x1f8c
    u8 pad1f8e[0x2];
};

extern struct MISSIONSYS_s *MissionSys;
extern "C" i32 NuSPrintf(char *buffer, const char *format, ...);
extern "C" i32 MissionMenuSelection;
extern "C" f32 MissionIconX[20];
extern "C" f32 MissionsAlpha;
extern "C" f32 MissionIconScale[20];
extern f32 MissionIconBaseSize;
extern f32 MissionIconSelectedSize;
extern f32 MissionIconY;
extern f32 MissionNameY;
extern f32 MissionNameScale;
extern "C" f32 MissionBestBrickX = -0.15f;
extern f32 MissionBestTimeX;
extern f32 MissionBestTimeY;
extern f32 MissionBestTimeScale;

void MenuDrawMissions(MENU *menu) {
    f32 alpha;
    f32 opacity;
    f32 size;
    f32 absolute_x;
    i32 i;
    char time[68];
    char text[68];
    i32 select0;
    i32 back0;
    i32 status0;
    i32 select1;
    i32 back1;
    i32 status1;
    if (MenuStopDraw) {
        return;
    }
    alpha = MenuAlpha;
    saga_fn_SmartTextEx(TTab[(*(struct mission_sys_s **)&MissionSys)->missions[MissionMenuSelection].name_id], 0.0f, MissionNameY, 1.0f,
                        MissionNameScale, MissionNameScale, MissionNameScale, 0, 255, 191, 0, 1.7f, 1, NULL, 0,
                        (u32)(i32)(128.0f * MissionsAlpha * alpha));
    saga_fn_SmartTextEx(TTab[MissionMenuInstructionText], 0.0f, 0.525f, 1.0f, MissionNameScale, MissionNameScale, MissionNameScale, 0, 255,
                        255, 255, 1.25f, 1, NULL, 0, (u32)(i32)(96.0f * alpha));
    if (Game.mission_save.completed[MissionMenuSelection] != 0) {
        opacity = alpha * MissionsAlpha;
        if (opacity > 0.0f) {
            Hub_DrawImportantBrick(211, MissionBestBrickX, HubEpisodeTitleY + 0.1f, opacity, -1, -1);
            Text_MakeTime(Game.mission_save.best_times[MissionMenuSelection], 0, 1, 1, time);
            NuSPrintf(text, "~0(~2%s~0)", time);
            ((Text3DEx_fn)Text3DEx)(text, MissionBestTimeX, MissionBestTimeY, 1.0f, MissionBestTimeScale, MissionBestTimeScale,
                                    MissionBestTimeScale, 0, 0, 255, 0, (u8)(opacity * 128.0f));
        }
    }
    for (i = 0; i < (*(struct mission_sys_s **)&MissionSys)->count; ++i) {
        opacity = (MissionIconScale[i] * 0.3f + 0.7f) * alpha;
        absolute_x = NuFabs(MissionIconX[i] - 0.0f);
        if (!(absolute_x > 1.0f)) {
            if (absolute_x > 0.5f) {
                opacity *= 1.0f - (absolute_x - 0.5f) * 2.0f;
            }
            if (opacity > 0.0f) {
                ((FUN_00810df0_fn)FUN_00810df0)((*(struct mission_sys_s **)&MissionSys)->missions[i].find_character, MissionIconX[i],
                                                MissionIconY, 0.0f,
                                                MissionIconBaseSize + MissionIconScale[i] * (MissionIconSelectedSize - MissionIconBaseSize),
                                                Game.mission_save.completed[i] != 0 ? 168 : 167, opacity,
                                                (i == MissionMenuSelection && menu_flash ? 0.7f : 1.0f) * opacity, 1, NULL);
            }
        }
    }
    size = (*(MISSION_MENU_PACKET *)&HubFreePlayModel).active_player[0] ? 1.0f : MissionDropInAlpha;
    ((FUN_00810df0_fn)FUN_00810df0)((*(MISSION_MENU_PACKET *)&HubFreePlayModel).player_model[0], -ICONX, g_unk00d12554, 0.0f, g_unk00d12558,
                                    166, size, size, 1, NULL);
    size = (*(MISSION_MENU_PACKET *)&HubFreePlayModel).active_player[1] ? 1.0f : MissionDropInAlpha;
    ((FUN_00810df0_fn)FUN_00810df0)((*(MISSION_MENU_PACKET *)&HubFreePlayModel).player_model[1], ICONX, g_unk00d12554, 0.0f, g_unk00d12558,
                                    165, size, size, 1, NULL);
    if ((*(MISSION_MENU_PACKET *)&HubFreePlayModel).active_player[0] != 0 &&
        (*(MISSION_MENU_PACKET *)&HubFreePlayModel).active_player[1] != 0) {
        const i16 select = saga_var_00880888;
        const i16 back = saga_var_00880844;
        const i16 status = saga_var_00880eac;
        const i16 unselect = saga_var_00880890;
        if ((*(MISSION_MENU_PACKET *)&HubFreePlayModel).selected[0] != 0) {
            select0 = -1;
            back0 = unselect;
            status0 = saga_var_00880eb0;
        } else {
            select0 = select;
            back0 = back;
            status0 = status;
        }
        if ((*(MISSION_MENU_PACKET *)&HubFreePlayModel).selected[1] != 0) {
            select1 = -1;
            back1 = unselect;
            status1 = saga_var_00880eb0;
        } else {
            select1 = select;
            back1 = back;
            status1 = status;
        }
    } else {
        select0 = select1 = saga_var_00880888;
        back0 = back1 = saga_var_00880844;
        status0 = status1 = saga_var_00880eac;
    }
    DrawPlayerIconPrompts((*(MISSION_MENU_PACKET *)&HubFreePlayModel).active_player[0], select0, 1.0f, -1, back0, -1, status0,
                          (*(MISSION_MENU_PACKET *)&HubFreePlayModel).active_player[1], select1, 1.0f, -1, back1, -1, status1);
}
