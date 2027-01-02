// from lb1 batman/unk_00431950.cpp

#include "../gameapi/cheats_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/fadesys_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamecamera_unk.h"
#include "../gameapi/gamemsg_unk.h"
#include "../gameapi/statuspacket_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
#include "adaptivedifficulty_unk.h"
#include "batman_types.h"
#include "tempoptions_unk.h"
i32 g_unk009c5a00 = 0;

struct EpisodeCheckGame {
    char pad0[0x7bd4];
    u16 v;
    u8 gold_bricks; // 0x7bd6
    char pad1[0x19406];
    u8 flag;
};

struct GAMESAVE_s;
extern GAMESAVE_s *Game_;
struct CHEAT_s;
i32 Cheat_IsOn(CHEAT_s *cheat);

void *FUN_0047a6b0(char **p) {
    char *a = (char *)(((u32)*p + 0x1f) & ~0x1f);
    *p = a + 0x813d0;
    return a;
}

struct Unk432380Obj {
    u8 pad00[0x6c - 0x0];
    u8 b24c;
    u8 pad6d[0x24d - 0x6d];
};

extern CHEAT_s g_unk00dfb180[74];
extern i16 g_unk00941770[4][8];
i32 Cheat_IsOn(CHEAT_s *cheat);

i32 FUN_00465310(struct Unk426f80Obj *obj);

struct WORLDINFO_s {
    u8 pad0[0x53c8];
};

void UnlockCheat(i32 cheat);

struct Unk432200Data {
    u8 pad00[0x18 - 0x0];
    u32 flags14;
};

struct Unk432200Obj {
    u8 pad00[0x174c - 0x0];
    Unk432200Data *data1144;
};

i32 Unk_0047a780(Unk432200Obj *obj) {
    if (obj->data1144 != 0 && (obj->data1144->flags14 & 0x40) != 0) {
        return 1;
    }
    return 0;
}

struct Unk4322d0Data {
    u8 pad00[0x210 - 0x0];
    u32 flags144;
};

struct Unk4322d0Char {
    u8 pad00[0x2c - 0x0];
    Unk4322d0Data *data;
};

struct Unk4322d0Ride {
    u8 pad00[0x18 - 0x0];
    u8 flags14;
};

struct Unk4322d0Obj {
    u8 pad00[0x174c - 0x0];
    Unk4322d0Ride *p1144;
    u8 pad1750[0x1fd0 - 0x1750];
    Unk4322d0Char *chr;
};

i32 Unk_0047a7d0(Unk4322d0Obj *obj) {
    if (obj->p1144 != 0 && (obj->p1144->flags14 & 2)) {
        return 1;
    }
    return (obj->chr->data->flags144 >> 18) & 1;
}

i32 Unk_GetDefaultSfx(Unk432380Obj *obj, i32 sfx) {
    if (obj->b24c != 0xff) {
        if (Cheat_IsOn(&g_unk00dfb180[CHEAT_DARKSIDE])) {
            return g_unk00941770[0][2];
        }
        if (obj->b24c != 0xff && FUN_00465310((struct Unk426f80Obj *)obj)) {
            return g_unk00941770[3][2];
        }
    }
    if (sfx == -1) {
        return g_unk00941770[1][2];
    }
    return sfx;
}

i32 Unk_0047a8a0(Unk432200Obj *obj) {
    if (obj->data1144 != 0 && (obj->data1144->flags14 & 0x100) != 0) {
        return 1;
    }
    return 0;
}

struct GameObject_s;
void ReleaseTakeOver(GameObject_s *obj, i32 a, i32 b);

void ReleaseEat(GameObject_s *o);

void TightRope_Release(GameObject_s *obj);

void Obj00490af0ClearFlag(GameObject_s *obj);

void Unk_ResetGlowState(GameObject_s *obj);

void ReleaseTakeOverIfFlagged(GameObject_s *obj);

void FUN_004c6fa0(GameObject_s *obj, i32 arg);

void GameObject_Release_0047a8d0(GameObject_s *obj, i32 flag) {
    FUN_004c6fa0(obj, 0);
    ReleaseEat((GameObject_s *)obj);
    if (flag != 0) {
        ReleaseTakeOverIfFlagged(obj);
        ReleaseTakeOver(obj, 1, 0);
    }
}

struct AISYS_s;

struct Unk432480Char {
    u8 pad00[0x10];
    u32 flags4;
    u8 pad08[0x4];
    char *scriptName;
};

struct Unk432480Obj {
    u8 pad00[0x4c - 0x0];
    u32 f1fc;
    u8 pad50[0x6c - 0x50];
    u8 b24c;
    u8 pad6d[0xb0 - 0x6d];
    u32 f290;
    u8 padb4[0x114 - 0xb4];
    u32 f2f4;
    u8 pad118[0x1d00 - 0x118];
    u32 f1418;
    u8 pad1d04[0x1fd0 - 0x1d04];
    Unk432480Char *chr;
};

struct Unk432480World {
    u8 pad00[0x12c - 0x0];
    char *level;
    void *area;
    u8 pad134[0x440 - 0x134];
    AISYS_s *aiSys;
    u8 pad444[0x2bfc - 0x444];
};

extern "C" int sprintf(char *buf, const char *fmt, ...);
struct AISCRIPT_s;
AISCRIPT_s *AIScriptFind(AISYS_s *sys, char *name, i32 can_use_default, i32 a, i32 b);

struct MISSIONDATA_s;
struct MISSIONSYS_s;
MISSIONDATA_s *Mission_Active(MISSIONSYS_s *ms);

void AIScriptProcessorInit(AISYS_s *, struct AIPACKET_s *, struct AISCRIPTPROCESS_s *, struct AICREATURE_s *, char *, char *, i32,
                           AISCRIPT_s *, struct AISTATE_s *);

extern WORLDINFO_s *WORLD;
extern i32 FreePlay;

void InitPartyCharacterScript(Unk432480Obj *obj, i32 flag) {
    char buf[32];
    u32 f;
    obj->f1418 &= 0xffff7fff;
    if (obj->b24c == 0xff) {
        return;
    }
    if (flag != 0 && (obj->f1fc & 0x80) != 0 && AIScriptFind(((Unk432480World *)WORLD)->aiSys, "PlayerControl", 0, 1, 0) != 0) {
        sprintf(buf, "PlayerControl");
        obj->f1418 |= 0x8000;
        goto init;
    }
    if (FreePlay != 0) {
        if (AIScriptFind(((Unk432480World *)WORLD)->aiSys, "Freeplay", 0, 1, 0) != 0) {
            sprintf(buf, "Freeplay");
        } else {
            if (AIScriptFind(((Unk432480World *)WORLD)->aiSys, "party", 0, 1, 0) != 0) {
                sprintf(buf, "party");
            } else {
                sprintf(buf, "GeneralParty");
            }
        }
    } else if (Mission_Active(0) != 0) {
        if (AIScriptFind(((Unk432480World *)WORLD)->aiSys, "Mission", 0, 1, 0) != 0) {
            sprintf(buf, "Mission");
        } else {
            if (AIScriptFind(((Unk432480World *)WORLD)->aiSys, "party", 0, 1, 0) != 0) {
                sprintf(buf, "party");
            } else {
                sprintf(buf, "GeneralParty");
            }
        }
    } else {
        if (AIScriptFind(((Unk432480World *)WORLD)->aiSys, obj->chr->scriptName, 0, 1, 0) != 0) {
            sprintf(buf, obj->chr->scriptName);
        } else {
            f = obj->chr->flags4;
            if ((f & 8) != 0) {
                sprintf(buf, "Jedi");
            } else if ((f & 0x80) != 0) {
                sprintf(buf, "Blaster");
            } else {
                sprintf(buf, "NoWeapon");
            }
            if (AIScriptFind(((Unk432480World *)WORLD)->aiSys, buf, 0, 1, 0) == 0) {
                if (AIScriptFind(((Unk432480World *)WORLD)->aiSys, "party", 0, 1, 0) != 0) {
                    sprintf(buf, "party");
                } else {
                    sprintf(buf, "GeneralParty");
                }
            }
        }
    }
init:
    obj->f290 = 0;
    obj->f2f4 = 0;
    if (obj->f1fc & 0x2000) {
        ((void (*)(AISYS_s *, void *, void *, void *, char *, void *, i32, void *, void *))AIScriptProcessorInit)(
            ((Unk432480World *)WORLD)->aiSys, &obj->f290, &obj->f290, 0, buf, 0, 1, 0, 0);
    } else {
        ((void (*)(AISYS_s *, void *, void *, void *, char *, void *, i32, void *, void *))AIScriptProcessorInit)(
            ((Unk432480World *)WORLD)->aiSys, &obj->f290, &obj->f290, 0, buf, (void *)"InActive", 1, 0, 0);
    }
}

extern i32 VehicleArea;
extern WORLDINFO_s *WORLD;
struct GameObject_s;
struct LEVELDATA_s;
struct LEVELDATA_s;
struct LevelData004afd60;
extern LEVELDATA_s *TITLES_LDATA;
extern GameObject_s *Player[8];

struct EpisodeCheckEntry {
    char pad0[0xc];
    u16 id;
};

struct EpisodeCheckObj {
    u8 pad00[0xf5 - 0x0];
    u8 active;
    u8 padf6[0x154 - 0xf6];
    u16 id;
};

struct EDATA_s;
extern EDATA_s *EDataList;

struct CharDataView {
    char pad0[0x10];
    u32 flags;
};

struct CharDataBlock {
    char pad0[0x13c];
    u32 f13c;
    u32 out;
    u32 f144;
    u32 f148;
    char pad1[0x150 - 0x14c];
    u8 f150;
    char pad2[0x235 - 0x151];
    i8 f235;
    char pad3;
    i8 f237;
    char pad4[0x240 - 0x238];
    u8 pad_240[0x158];
};

extern i32 SecurityDoor_FindTypeIX(char *name);
char *Unk_FindItemByIdsMask(i32 id, u32 mask);

struct CHARACTERDATA;
extern CHARACTERDATA *CDataList;
struct GAMECHARACTERDATA_s;
extern GAMECHARACTERDATA_s *GCDataList;
extern u32 g_unk00acb834;
extern i8 g_unk009ce749;
extern i8 g_unk009ce74a;
extern i16 id_PENGUIN;
extern f32 minikittime;
extern i32 ChallengeMode;
extern f32 g_unk0105b4d0;

// from lij1 legogame/game.cpp
#include <stddef.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
#include <d3d9types.h>
#include <string.h>
#include <stdio.h>
void GameAudio_PlaySfx(i32, NUVEC *, i32, i32);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
struct nuvec_s;

struct AnimSfxObj {
    u8 pad00[0x8];
    void *model; // 0x8
    u8 pad0c[0x83c];
    i16 anim; // 0x848
    u8 pad84a[0x17a6];
    char position[0x9ba - 0x80]; // 0x1ff0
    u8 pad292a[0x2];
};

struct CHARACTERMODEL_s {
    u8 pad0[0x6c - 0x0];
};

u32 AnimFlags(CHARACTERMODEL_s *model, i32 animation);

// from saga-pc legogame/game.cpp
#include <new>
struct WORLDINFO_sTcs_47adc0;
struct level_data_sTcs_47adc0;
struct area_data_sTcs_47adc0;
extern f32 g_unk00f1053c;
extern "C" struct level_data_sTcs_47adc0 *CREDITS_LDATA;
struct APIDEBRISSYS;
typedef struct STATUSPACKET_s STATUSPACKET_s;
typedef struct STATUS_STAGE_s STATUS_STAGE_s;

struct STATUSPACKET_s {
    u8 pad00[0x14];
    struct area_data_sTcs_47adc0 *area; // 0x14
    u8 pad18[0x4];
    u32 *score; // 0x1c
    u8 pad20[0x90];

    union { // size 0x4
        u32 flags_word;

        struct { // size 0x4

            union { // size 0x1
                u8 result_flags;

                struct {                         // size 0x1
                    u8 : 2;                      // 0x0b0:0
                    u8 true_hero_complete : 1;   // 0x0b0:2
                    u8 next_area_unlocked : 1;   // 0x0b0:3
                    u8 new_minikit_complete : 1; // 0x0b0:4
                    u8 bonus_winner : 1;         // 0x0b0:5
                    u8 free_play : 1;            // 0x0b0:6
                    u8 vehicle_area : 1;         // 0x0b0:7
                };
            }; // 0x0b0

            union { // size 0x1
                u8 mode_flags;

                struct {                     // size 0x1
                    u8 bonus_mode : 1;       // 0x0b1:0
                    u8 super_bonus_mode : 1; // 0x0b1:1
                    u8 super_story_mode : 1; // 0x0b1:2
                    u8 saved_and_exited : 1; // 0x0b1:3
                    u8 continue_story : 1;   // 0x0b1:4
                    u8 : 3;                  // 0x0b1:5
                };
            }; // 0x0b1

            u8 reserved_flags_b2[2]; // 0x0b2
        };
    }; // 0x0b0

    u8 status_flags; // 0xb4
    u8 padb5[0x6f];
    struct STATUS_STAGE_s *stage; // 0x124
    u8 pad128[0x24];
};

#define STATUSPACKET_CONTINUE_STORY 0x1000
#define STATUS_STAGE_FADE 12

struct STATUS_STAGE_s {
    u8 pad00[0x18];
    i32 type; // 0x18
    u8 pad1c[0x8];
    f32 step_time; // 0x24
};

extern "C" STATUSPACKET_s StatusPacket;
#define MENU_SELECT_MODE 15
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)

typedef struct APIDEBRISSYS {
    u8 pad00[0xc];
} APIDEBRISSYS;

#pragma pack(push, 1)
#pragma pack(pop)

typedef struct WORLDINFO_sTcs_47adc0 {
    u8 pad00[0x130];
    struct level_data_sTcs_47adc0 *current_level; // 0x130
    struct area_data_sTcs_47adc0 *area;           // 0x134
    u8 pad138[0x44];
    struct APIDEBRISSYS *game_debris_sys; // 0x17c
    u8 pad180[0x502c];
} WORLDINFOTcs_47adc0;

extern struct WORLDINFO_s *WORLD;
extern i32 VehicleArea;
#pragma pack(push, 1)
#pragma pack(pop)

enum AREA_FLAGSTcs_47adc0 {
    AREAFLAG_VEHICLE_AREATcs_47adc0 = 0x1,            /* vehicle_area */
    AREAFLAG_ENDING_AREATcs_47adc0 = 0x2,             /* ending_area */
    AREAFLAG_BONUS_AREATcs_47adc0 = 0x4,              /* bonus_area */
    AREAFLAG_SINGLE_BUFFERTcs_47adc0 = 0x8,           /* single_buffer */
    AREAFLAG_MINIKITTcs_47adc0 = 0x10,                /* minikit */
    AREAFLAG_TEST_AREATcs_47adc0 = 0x20,              /* test_area */
    AREAFLAG_HUB_AREATcs_47adc0 = 0x40,               /* hub_area */
    AREAFLAG_NO_CHARACTER_COLLISIONTcs_47adc0 = 0x80, /* nocharactercollision(s), no_character_collision(s) */
    AREAFLAG_SUPER_BONUSTcs_47adc0 = 0x100,           /* the bit super_bonus_area adds to AREAFLAG_BONUS_AREATcs_47adc0 */
    AREAFLAG_SUPER_BONUS_AREATcs_47adc0 = AREAFLAG_SUPER_BONUSTcs_47adc0 | AREAFLAG_BONUS_AREATcs_47adc0, /* super_bonus_area */
    AREAFLAG_NOPICKUPGRAVITYTcs_47adc0 = 0x200,                                                           /* nopickupgravity */
    AREAFLAG_OVERRIDE_THINGS_SCENETcs_47adc0 = 0x400,                                                     /* override_things_scene */
    AREAFLAG_NO_GOLD_BRICKTcs_47adc0 = 0x800,                                                             /* no_gold_brick */
    AREAFLAG_NO_FREEPLAYTcs_47adc0 = 0x1000,                                                              /* no_freeplay */
    AREAFLAG_NO_COMPLETION_POINTSTcs_47adc0 = 0x2000                                                      /* no_completion_points */
};

typedef struct area_data_sTcs_47adc0 {
    u8 pad00[0x7a];
    u16 flags; // 0x7a
    u8 pad7c[0x20];
} AREA_DATATcs_47adc0;

struct STATUSPACKET_s;
struct STATUS_STAGE_s;

enum LEVEL_FLAGS {
    LEVEL_CONFIG_LOADED = 0x1,                   /* set once the level's config file has been read */
    LEVEL_GAMEPLAY = 0x2,                        /* a playable level: AI and gizmos load (status_level clears it) */
    LEVEL_TERRAIN = 0x8,                         /* the level has terrain (status_level clears it) */
    LEVEL_FLAT_TERRAIN = 0x10,                   /* flat_terrain */
    LEVEL_INTRO = 0x20,                          /* intro_level */
    LEVEL_MIDTRO = 0x40,                         /* midtro_level, cutscene_level */
    LEVEL_OUTRO = 0x80,                          /* outro_level */
    LEVEL_FIX_STROBING_ANIMS = 0x100,            /* fix_strobing_anims */
    LEVEL_TEST = 0x200,                          /* test_level */
    LEVEL_STATUS = 0x400,                        /* status_level */
    LEVEL_DOUBLE_SCORE = 0x800,                  /* double_score */
    LEVEL_METAL = 0x1000,                        /* metal */
    LEVEL_SHOW_COIN_TOTAL = 0x2000,              /* story levels of an episode: Super Story draws the coin total */
    LEVEL_CAMERA_RAIN = 0x4000,                  /* camera_rain */
    LEVEL_TERRAIN_RAIN = 0x8000,                 /* terrain_rain */
    LEVEL_NEWGAME = 0x10000,                     /* newgame_level */
    LEVEL_LOADGAME = 0x20000,                    /* loadgame_level */
    LEVEL_IN_SPACE = 0x40000,                    /* in_space */
    LEVEL_PICKUPS_TO_PANEL = 0x80000,            /* pickups_to_panel */
    LEVEL_FORGET_TAKEOVERS = 0x100000,           /* forget_takeovers */
    LEVEL_NARROW_SOCKS = 0x200000,               /* narrow_socks */
    LEVEL_OVERRIDE_NO_PICKUP_GRAVITY = 0x400000, /* override_nopickupgravity */
    LEVEL_HIDE_ICONS = 0x800000                  /* hidden_icons off */
};

typedef struct level_data_sTcs_47adc0 {
    u8 pad00[0x64];
    u32 flags; // 0x64
    u8 pad68[0xc8];
} LEVELDATATcs_47adc0;

extern struct LEVELDATA_s *TITLES_LDATA;
typedef i32 (*qrand_fn_47adc0)(void);
typedef struct game_message_s GAME_MESSAGE;
extern f32 g_unk00ecda9c;

struct game_message_s {
    u8 pad00[0x7c];
    NUVEC position_a; // 0x7c
    u8 pad88[0xc];
    NUVEC position; // 0x94
    u8 pada0[0x38];
    u32 flags; // 0xd8
    u32 score; // 0xdc
    u8 pade0[0x17];
    u8 alpha; // 0xf7
    u8 padf8;
    u8 has_start_position; // 0xf9
    u8 padfa[0x4];
    u8 target_is_coin_total; // 0xfe
    u8 padff[0x15];
};

i32 GetMenuID(void);
struct game_message_s;
void FUN_008eb690(int, struct nuvec_s *, int);
typedef i32 (*FUN_008eb690_fn)(APIDEBRISSYS *, i32, NUVEC *);
struct nuvec_s;
extern "C" i32 selectmodemode;
extern "C" f32 selectmodetime;
extern "C" f32 DrawBuildUpTime;
extern i32 CreditsFlag;
extern f32 CreditsAlpha;

void GameMsg_EndDelay_Game(GAME_MESSAGE *message) {
    i32 random;
    if (message->score <= 0) {
        return;
    }
    if (VehicleArea != 0) {
        DrawBuildUpTime = (f32)((f64)g_unk00ecda9c + 1.0);
        return;
    }
    if (message->target_is_coin_total != 1) {
        return;
    }
    ((FUN_008eb690_fn)FUN_008eb690)((*(WORLDINFOTcs_47adc0 **)&WORLD)->game_debris_sys, 0x38, &message->position_a);
    if ((*(WORLDINFOTcs_47adc0 **)&WORLD)->area != NULL &&
        ((*(WORLDINFOTcs_47adc0 **)&WORLD)->area->flags & AREAFLAG_SUPER_BONUSTcs_47adc0) != 0) {
        random = ((qrand_fn_47adc0)qrand)();
        message->position.x = (f32)((f64)random * (f64)(1.0f / 65535.0f) * (f64)0.2f - (f64)0.1f + (f64)message->position.x);
        random = ((qrand_fn_47adc0)qrand)();
        message->position.y = (f32)((f64)random * (f64)(1.0f / 65535.0f) * (f64)0.2f - (f64)0.1f + (f64)message->position.y);
        random = ((qrand_fn_47adc0)qrand)();
        message->has_start_position = 0;
        message->position.z = (f32)((f64)random * (f64)(1.0f / 65535.0f) * (f64)0.2f - (f64)0.1f + (f64)message->position.z);
    }
}

void BackDrop_Alpha(f32 *alpha) {
    if ((*(WORLDINFOTcs_47adc0 **)&WORLD) != NULL) {
        if ((*(WORLDINFOTcs_47adc0 **)&WORLD)->current_level == (*(LEVELDATATcs_47adc0 **)&TITLES_LDATA)) {
            *alpha *= g_unk00f1053c;
            return;
        }
        if ((*(WORLDINFOTcs_47adc0 **)&WORLD)->current_level == CREDITS_LDATA && CreditsFlag == 3) {
            *alpha *= CreditsAlpha;
            return;
        }
        if (((*(WORLDINFOTcs_47adc0 **)&WORLD)->current_level->flags & LEVEL_STATUS) != 0 && StatusPacket.status_flags != 0 &&
            StatusPacket.stage->type == STATUS_STAGE_FADE && (StatusPacket.flags_word & STATUSPACKET_CONTINUE_STORY) == 0) {
            if (StatusPacket.stage->step_time < 0.5f) {
                *alpha = 1.0f - StatusPacket.stage->step_time * 2.0f;
            } else {
                *alpha = 0.0f;
            }
            return;
        }
    }
    if (GetMenuID() == MENU_SELECT_MODE && selectmodemode == 4) {
        if (selectmodetime < 0.5f) {
            *alpha = 1.0f - selectmodetime * 2.0f;
        } else {
            *alpha = 0.0f;
        }
    }
}

void FUN_0047b2d0(AnimSfxObj *obj, void *position) {
    if (AnimFlags((CHARACTERMODEL_s *)obj->model, obj->anim) & 0x1000000) {
        if (position != 0) {
            GameAudio_PlaySfx(0x5e, (nuvec_s *)position, 0, 0);
        } else {
            GameAudio_PlaySfx(0x5f, (nuvec_s *)obj->position, 0, 0);
        }
    }
}

// from saga-pc legogame/game.cpp
#include <new>
struct APIDEBRISSYS;
struct WORLDINFO_sTcs;
struct gameobject_s;
struct level_data_s;
typedef struct STATUSCOLLECT_sTcs STATUSCOLLECT_sTcs;

struct STATUSCOLLECT_sTcs {
    u8 pad00[0x2];
    u8 gold_bricks; // 0x2
    u8 flags;       // 0x3
};

struct area_data_s;

typedef struct gamesave_s {
    u8 pad00[0x7c18];

    union {                            // size 0x4
        STATUSCOLLECT_sTcs completion; /* CustomiserCompletionSave points here */

        struct {                        // size 0x4
            u16 completion_points;      // 0x7c18
            u8 gold_bricks;             // 0x7c1a
            u8 customizer_weirdo_flags; // 0x7c1b
        };
    }; // 0x7c18

    u8 pad7c1c[0x230];
} GAMESAVE;

extern "C" GAMESAVE Game;
struct STATUSCOLLECT_sTcs;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct gameobject_s {
    u8 pad00[0x5c];
    NUVEC position; // 0x5c
    u8 pad68[0x1070];
} GAMEOBJECT;

typedef struct WORLDINFO_sTcs {
    u8 pad00[0x130];
    struct level_data_s *current_level; // 0x130
    struct area_data_s *area;           // 0x134
    u8 pad138[0x44];
    struct APIDEBRISSYS *game_debris_sys; // 0x17c
    u8 pad180[0x502c];
} WORLDINFO;

extern struct WORLDINFO_s *WORLD;
#pragma pack(push, 1)
#pragma pack(pop)
struct GIZBUILDIT;
extern "C" void *HubBuildIt;

enum AREA_FLAGS {
    AREAFLAG_VEHICLE_AREA = 0x1,                                            /* vehicle_area */
    AREAFLAG_ENDING_AREA = 0x2,                                             /* ending_area */
    AREAFLAG_BONUS_AREA = 0x4,                                              /* bonus_area */
    AREAFLAG_SINGLE_BUFFER = 0x8,                                           /* single_buffer */
    AREAFLAG_MINIKIT = 0x10,                                                /* minikit */
    AREAFLAG_TEST_AREA = 0x20,                                              /* test_area */
    AREAFLAG_HUB_AREA = 0x40,                                               /* hub_area */
    AREAFLAG_NO_CHARACTER_COLLISION = 0x80,                                 /* nocharactercollision(s), no_character_collision(s) */
    AREAFLAG_SUPER_BONUS = 0x100,                                           /* the bit super_bonus_area adds to AREAFLAG_BONUS_AREA */
    AREAFLAG_SUPER_BONUS_AREA = AREAFLAG_SUPER_BONUS | AREAFLAG_BONUS_AREA, /* super_bonus_area */
    AREAFLAG_NOPICKUPGRAVITY = 0x200,                                       /* nopickupgravity */
    AREAFLAG_OVERRIDE_THINGS_SCENE = 0x400,                                 /* override_things_scene */
    AREAFLAG_NO_GOLD_BRICK = 0x800,                                         /* no_gold_brick */
    AREAFLAG_NO_FREEPLAY = 0x1000,                                          /* no_freeplay */
    AREAFLAG_NO_COMPLETION_POINTS = 0x2000                                  /* no_completion_points */
};

typedef struct area_data_s {
    u8 pad00[0x7a];
    u16 flags; // 0x7a
    u8 pad7c[0x20];
} AREA_DATA;

int Hub_HasAreaKey(int);
typedef i32 (*Hub_HasAreaKey_fn)(struct GIZBUILDIT *);

typedef struct level_data_s {
    u8 pad00[0x64];
    u32 flags; // 0x64
    u8 pad68[0xc8];
} LEVELDATA;

typedef struct GIZBUILDIT {
    u8 pad00[0x34];
    NUVEC position; // 0x34
    u8 pad40[0x2c];
    u8 anim_object_count; // 0x6c
    u8 pad6d[0xf];
} GIZBUILDIT;

struct nuvec_s;

i32 GizBuildIt_CanStartBuildingFn_Game(GIZBUILDIT *input, GAMEOBJECT *object) {
    if ((*(WORLDINFO **)&WORLD)->area != NULL && ((*(WORLDINFO **)&WORLD)->area->flags & AREAFLAG_HUB_AREA) != 0) {
        if (input == HubBuildIt) {
            if (Game.gold_bricks < 2 * input->anim_object_count) {
                return 0;
            }
        } else if (Game.gold_bricks < input->anim_object_count && ((Hub_HasAreaKey_fn)Hub_HasAreaKey)(input) != 0) {
            return 0;
        }
    }
    return 1;
}

f32 Unk_0047bb90(void) {
    if ((minikittime > 0.0f && ChallengeMode == 0) || g_unk0105b4d0 > 0.0f) {
        return 0.0f;
    }
    return 1.0f;
}

void CharFlagsUpdate_0047bc60() {
    CharDataBlock *g = (CharDataBlock *)GCDataList;
    CharDataView *c = (CharDataView *)CDataList;
    i32 noDoor = SecurityDoor_FindTypeIX("NoDoor");
    i32 loveHearts = SecurityDoor_FindTypeIX("LoveHearts");
    i32 i;

    g_unk00acb834 |= 0x3ffff;
    for (i = 0; i < CHARCOUNT; i++, c = (CharDataView *)((char *)c + 0x48), g++) {
        u32 f;
        u32 h;
        if (c->flags & 0x2000) {
            continue;
        }
        if (Unk_FindItemByIdsMask(i, 2)) {
            g->out |= 1;
        }
        if (Unk_FindItemByIdsMask(i, 4)) {
            g->out |= 2;
        }
        if (Unk_FindItemByIdsMask(i, 8)) {
            g->out |= 4;
        }
        if (Unk_FindItemByIdsMask(i, 1)) {
            g->out |= 8;
        }
        if (Unk_FindItemByIdsMask(i, 0x80)) {
            g->out |= 0x10;
        }
        if (Unk_FindItemByIdsMask(i, 0x40)) {
            g->out |= 0x20;
        }
        if (Unk_FindItemByIdsMask(i, 0x20)) {
            g->out |= 0x40;
        }
        if (Unk_FindItemByIdsMask(i, 0x10)) {
            g->out |= 0x80;
        }
        f = g->f13c;
        if (f & 0x400000) {
            g->out |= 0x100;
        }
        if (f & 0x4000000) {
            g->out |= 0x200;
        }
        if (f & 0x800000) {
            g->out |= 0x400;
        }
        h = g->f148;
        if (h & 0x4000000) {
            g->out |= 0x800;
        }
        if (f & 0x1000000) {
            u8 v = g->f237;
            if (v == g_unk009ce749) {
                g->out |= 0x1000;
            }
            if (v == g_unk009ce74a) {
                g->out |= 0x800;
            }
        }
        if (g->f150 & 1) {
            g->out |= 0x4000;
        }
        if (h & 0x40000000) {
            g->out |= 0x80;
        }
        if (g->f144 & 0x40000) {
            g->out |= 1;
        }
        if (g->f235 == noDoor) {
            g->out |= 0x20000;
        }
        if (g->f235 == loveHearts) {
            g->out |= 0x10000;
        }
        if (i == id_PENGUIN) {
            g->out |= 0x10000;
        }
    }
}

i32 EpisodeObjMatchesFirst(EpisodeCheckObj *obj) {
    if ((*(EpisodeCheckGame **)&Game_)->flag == 0 && obj->active != 0 && EPISODECOUNT > 0 &&
        obj->id == ((EpisodeCheckEntry *)EDataList)->id) {
        return 1;
    }
    return 0;
}

extern f32 g_unk00a96078;
extern i32 g_unk00ab0938;
extern i32 (*g_unk00ace078)(void *obj);
void FUN_00638900(char *obj, i32 alpha);

void FUN_0047c390(char *obj) {
    if (VehicleArea != 0 && g_unk00ab0938 != 0) {
        return;
    }
    if (FadeSys.fade == 0.0f && (*(u8 *)(obj + 0x1fc) & 0x80)) {
        if (*(f32 *)(obj + 0x1848) > 0.0f) {
            if (*(f32 *)(obj + 0x1848) >= 2.0f || NuFmod(*(f32 *)(obj + 0x1848), 0.4f) >= (f64)0.2f) {
                FUN_00638900(obj, 0x80);
                return;
            }
        }
        if (*(f32 *)(obj + 0x1ce8) > 0.0f && !(*(u32 *)(((Unk432480World *)WORLD)->level + 0x64) & 0x800000) &&
            (g_unk00ace078 == 0 || !g_unk00ace078(obj))) {
            FUN_00638900(obj, (i32)((g_unk00a96078 * (f64)0.2f + (f64)0.8f) * 128.0 * *(f32 *)(obj + 0x1ce8)));
        }
    }
}

extern i32 g_unk009cae58;
struct LevelData004afd60;

struct Unk434000Obj {
    u8 pad00[0x130 - 0x0];
    LevelData004afd60 *level;
};

i32 FUN_0047c520(Unk434000Obj *obj) {
    if (obj != 0) {
        if (obj->level == ((LevelData004afd60 *)TITLES_LDATA) && g_unk009cae58 != 0) {
            return 1;
        }
    }
    return 0;
}

extern i32 EPISODECOUNT;
void UnlockCheat(i32 cheat);

i32 Cheat_SetOn(CHEAT_s *cheat, i32 on, i32 unused);

struct CheatSysView434e90 {
    char **entries;
    i32 count;
};

struct CHEATSYSTEM_s;
extern CHEATSYSTEM_s *CheatSystem;
typedef struct MISSIONSYS_s MISSIONSYS;

void Unk004eced0(i32 n);

void Cheats_UnlockFlagged_0047d490() {
    i32 n = 0;
    for (i32 i = 0; i < ((CheatSysView434e90 *)CheatSystem)->count; i++) {
        char *c = *(char **)((char *)((CheatSysView434e90 *)CheatSystem)->entries + i * 0x1c);
        if (c && ((*(u64 *)(c + 8)) & 0x4000000)) {
            UnlockCheat(i);
            Unk004eced0(n);
            c = *(char **)((char *)((CheatSysView434e90 *)CheatSystem)->entries + i * 0x1c);
            if ((*(u64 *)(c + 8)) & 0x4000000) {
                Cheat_SetOn((CHEAT_s *)c, 1, 1);
            }
            n++;
        }
    }
    *(i32 *)((char *)(*(EpisodeCheckGame **)&Game_) + 0x20f9c) = -1;
    *(i32 *)((char *)(*(EpisodeCheckGame **)&Game_) + 0x20fa0) = -1;
    *(i32 *)((char *)(*(EpisodeCheckGame **)&Game_) + 0x20fa4) = -1;
}

struct LEVELDATA_s;
struct WORLDINFO_s;
extern f32 g_unk0105b4d0;
struct AISCRIPTPROCESS_s;
void NewRumble(struct nupad_s *pad, float strength, i32);

struct nupad_s;
void NewBuzz(nupad_s *pad, f32 duration, i32 a);

void Game_KillPart(char *obj, i32 mode) {
    if (mode == 1) {
        u8 flags = obj[0x22a];
        if (flags != 0xff) {
            if (flags & 1) {
                if ((char *)Player[0] != 0) {
                    NewBuzz((nupad_s *)(**(void ***)((char *)Player[0] + 0x1730)), 0.2f, 0);
                    NewRumble((nupad_s *)(**(void ***)((char *)Player[0] + 0x1730)), 0.8f, 0);
                }
            }
            if (obj[0x22a] & 2) {
                if ((char *)Player[1] != 0) {
                    NewBuzz((nupad_s *)(**(void ***)((char *)Player[1] + 0x1730)), 0.2f, 0);
                    NewRumble((nupad_s *)(**(void ***)((char *)Player[1] + 0x1730)), 0.8f, 0);
                }
            }
        }
    }
}
