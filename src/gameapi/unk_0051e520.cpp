// from lij1 legogame/hub_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
#include <stddef.h>
struct AREADATA_s;
struct GameObject_s;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct nuvec_s;
extern "C" f32 STATSPOSY;
extern i32 BonusWinFlag;
extern "C" i32 MenuStopDraw;
extern i32 g_unk00eca530;
extern i32 g_unk00ed45fc;
int qrand(void);

struct WORLDINFO_s {
    u8 pad00[0x130];
    struct LEVELDATA_s *current_level; // 0x130
    struct AREADATA_s *area;           // 0x134
    u8 pad138[0x5294];
};

extern WORLDINFO_s *WORLD;
extern void *g_unk00f0cbd8;
extern i32 FreePlay;
extern struct AREADATA_s ADataList[];
extern struct LEVELDATA_s *NewLData;
void HubSelectLevelFromEvent(void);
extern i32 g_unk01056e8c;
extern i32 g_unk00f0f5bc;
extern f32 lij1_var_00ac16a4;

void *NewCutScene(void *, struct cutsys_s *, char *);
typedef void *(*NewCutScene_fn)(void *info, void *system, char *name, i32 extra);

void BackupMenu(void);

enum HubFadeType { HUBFADE_3 = 3, HUBFADE_6 = 6 };

struct HubFadeSystem {
    i32 SetFade(HubFadeType const &type, u32 frames);
    void SetStage(char stage);
    void FUN_009baac0(f32 value);
};

extern struct FadeSystemIndy *g_unk0105b7ec;

void Hub_StartLevelEntry(char *level) {
    i32 flag = 0;
    if (level[0x107] >= 0) {
        flag = *(i32 *)((*(char **)&ADataList) + level[0x107] * 0x828 + 0xc0) & 0x800000;
    }
    (*(char **)&NewLData) = level;
    HubSelectLevelFromEvent();
    g_unk01056e8c = 0;
    if (flag == 0 && g_unk00f0cbd8 != 0) {
        *(i16 *)((char *)g_unk00f0cbd8 + 0x100) = *(i16 *)((*(char **)&NewLData) + 0xa8);
        (*(char **)&NewLData) = 0;
        ((NewCutScene_fn)NewCutScene)(g_unk00f0cbd8, *(void **)((char *)WORLD + 0x338), 0, 0);
        if (g_unk00ed45fc != 0) {
            do {
                BackupMenu();
            } while (g_unk00ed45fc != 0);
        }
    } else {
        g_unk00f0f5bc = 1;
        HubFadeType t = HUBFADE_6;
        ((HubFadeSystem *)g_unk0105b7ec)->SetFade(t, 0);
        ((HubFadeSystem *)g_unk0105b7ec)->SetStage(2);
        ((HubFadeSystem *)g_unk0105b7ec)->FUN_009baac0(1.0f);
        g_unk00eca530 = 1;
    }
}

void FUN_007c9db0(void);

void FUN_007c9e40(struct GameObject_s *, struct nuvec_s *, float, int, void *);
typedef void (*FUN_007c9e40_fn)(GameObject_s *object, NUVEC *position, f32 radius, i32 type);

extern f32 HubForceBackRadius;
extern NUVEC HubForceBackPosition;
i32 Arcade_BothPlayersActive(void);
i32 GetMenuID();

int Collection_Got(int, int);
typedef i32 (*Collection_Got_fn)(i32 id);

// from lb1 batman/hub_unk.cpp
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
struct GameObject_s;
extern i32 CHARCOUNT;

struct GameObject_s {
    u8 pad00[0x1f8];

    union {
        u32 flags1f8; // 0x1f8
        u8 b1f8;      // 0x1f8 low byte

        struct {
            u32 b1f8_0 : 1; // 0x1f8 bit 0
            u32 : 9;
            u32 creature : 1; // 0x1f8 bit 10
            u32 b1f8_11 : 1;  // 0x1f8 bit 11
            u32 : 6;
            u32 network_controlled : 1; // 0x1f8 bit 18
        };
    };

    union {
        u32 flags1fc; // 0x1fc

        struct {
            u8 : 7;
            u8 player_controlled : 1; // 0x1fc bit 7, tested as a byte
        };

        // low byte; bit 7 = active player (PlayerIdToGameObj)
        u8 b1fc;

        struct {
            u32 b1fc_0 : 1;    // 0x1fc bit 0
            u32 dont_push : 1; // 0x1fc bit 1
            u32 b1fc_2 : 1;    // 0x1fc bit 2
            u32 b1fc_3 : 1;    // 0x1fc bit 3
            u32 b1fc_4 : 1;    // 0x1fc bit 4
            u32 : 1;
            u32 b1fc_6 : 1;              // 0x1fc bit 6
            u32 player_active : 1;       // 0x1fc bit 7
            u32 ai_override_control : 1; // 0x1fc bit 8
            u32 b1fc_9 : 1;              // 0x1fc bit 9
            u32 : 2;
            u32 is_character : 1; // 0x1fc bit 12
            u32 b1fc_13 : 1;      // 0x1fc bit 13
            u32 jumping : 1;      // 0x1fc bit 14
            u32 : 1;
            u32 b1fc_16 : 1; // 0x1fc bit 16
            u32 b1fc_17 : 1; // 0x1fc bit 17
        };
    };

    u8 pad200[0x280];

    union {
        u32 flags480; // 0x480

        struct {
            u32 b480_0 : 1; // 0x480 bit 0
            u32 : 2;
            u32 ai_following_formation : 1; // 0x480 bit 3
            u32 b480_4 : 1;                 // 0x480 bit 4
            u32 b480_5 : 1;                 // 0x480 bit 5
            u32 b480_6 : 1;                 // 0x480 bit 6
            u32 : 2;
            u32 b480_9 : 1; // 0x480 bit 9
            u32 : 1;
            u32 b480_11 : 1; // 0x480 bit 11
            u32 : 6;
            u32 zero_acceleration : 1;      // 0x480 bit 18
            u32 ai_intermediate_target : 1; // 0x480 bit 19
            u32 b480_20 : 1;                // 0x480 bit 20
            u32 : 5;
            u32 move_range_type : 2; // 0x480 bit 26-27
        };
    };

    u8 pad484[0x560];

    union {
        u32 context_variant_flags; // 0x9e4
        u8 b9e4;                   // 0x9e4 low byte

        struct {
            u8 pad9e4[2];
            u8 b9e6; // 0x9e6
        };

        struct {
            u32 b9e4_0 : 1; // 0x9e4 bit 0
            u32 : 2;
            u32 smashed : 1;         // 0x9e4 bit 3
            u32 b9e4_4 : 1;          // 0x9e4 bit 4
            u32 on_zipup : 1;        // 0x9e4 bit 5
            u32 hit_done : 1;        // 0x9e4 bit 6
            u32 facing_reversed : 1; // 0x9e4 bit 7
            u32 b9e4_8 : 1;          // 0x9e4 bit 8
            u32 grabbing : 1;        // 0x9e4 bit 9
            u32 b9e4_10 : 1;         // 0x9e4 bit 10
            u32 : 9;
            u32 placed : 1;  // 0x9e4 bit 20
            u32 b9e4_21 : 1; // 0x9e4 bit 21
            u32 : 1;
            u32 end_right : 1; // 0x9e4 bit 23
            u32 end_left : 1;  // 0x9e4 bit 24
            u32 b9e4_25 : 1;   // 0x9e4 bit 25
        };

        struct {
            u32 : 23;
            u32 swing_forward : 1; // 0x9e4 bit 23, on a grapple
        };
    };

    u8 pad9e8[0x924];

    union {
        u32 flags130c; // 0x130c
        u8 b130c;      // 0x130c low byte

        struct {
            u32 : 5;
            u32 update_skipped : 1; // 0x130c bit 5
            u32 : 13;
            u32 weapon_animation : 1; // 0x130c bit 19
        };
    };

    union {
        u32 flags1310; // 0x1310
        u8 b1310;      // 0x1310 low byte

        struct {
            u32 b1310_0 : 1; // 0x1310 bit 0
            u32 b1310_1 : 1; // 0x1310 bit 1
            u32 : 17;
            u32 hit_side : 3; // 0x1310 bit 19-21
            u32 : 1;
            u32 b1310_23 : 1; // 0x1310 bit 23
        };
    };

    u8 pad1314[0xf8];

    union {
        u32 flags140c; // 0x140c

        struct {
            u32 b140c_0 : 1; // 0x140c bit 0
            u32 : 7;
            u32 keep_weapon_out : 1; // 0x140c bit 8
            u32 : 4;
            u32 can_attack : 1; // 0x140c bit 13
            u32 : 1;
            u32 made_noise : 1; // 0x140c bit 15
            u32 : 2;
            u32 b140c_18 : 1; // 0x140c bit 18
            u32 : 2;
            u32 predictive_aim : 1; // 0x140c bit 21
            u32 : 2;
            u32 respawnable : 1;        // 0x140c bit 24
            u32 respawn_at_origin : 1;  // 0x140c bit 25
            u32 portal_enabled : 1;     // 0x140c bit 26
            u32 portal_update_room : 1; // 0x140c bit 27
            u32 players_only : 1;       // 0x140c bit 28
            u32 catch_up_forbidden : 1; // 0x140c bit 29
            u32 cannot_drop_in : 1;     // 0x140c bit 30
            u32 sees_hidden : 1;        // 0x140c bit 31
        };
    };

    union {
        u32 flags1410; // 0x1410
        u8 b1410;      // 0x1410 low byte

        struct {
            u32 b1410_0 : 1; // 0x1410 bit 0
            u32 : 1;
            u32 prefers_players : 1; // 0x1410 bit 2
            u32 : 2;
            u32 cannot_be_seen : 1; // 0x1410 bit 5
            u32 : 2;
            u32 dont_move : 1;        // 0x1410 bit 8
            u32 dont_set_stopped : 1; // 0x1410 bit 9
            u32 : 4;
            u32 catch_up : 1;               // 0x1410 bit 14
            u32 doomed_take_damage : 1;     // 0x1410 bit 15
            u32 still_do_take_hit_anim : 1; // 0x1410 bit 16
            u32 : 8;
            u32 b1410_25 : 1;     // 0x1410 bit 25
            u32 invulnerable : 1; // 0x1410 bit 26
            u32 : 1;
            u32 not_with_party : 1; // 0x1410 bit 28
        };

        struct {
            u32 flags1410_lo : 15;
        };
    };

    union {
        u32 flags1414; // 0x1414
        u8 b1414;      // 0x1414 low byte

        struct {
            u8 pad1414[2];
            u8 b1416; // 0x1416
        };

        struct {
            u32 b1414_0 : 1; // 0x1414 bit 0
            u32 : 3;
            u32 can_be_carried : 1;       // 0x1414 bit 4
            u32 b1414_5 : 1;              // 0x1414 bit 5
            u32 b1414_6 : 1;              // 0x1414 bit 6
            u32 b1414_7 : 1;              // 0x1414 bit 7
            u32 no_time_based_update : 1; // 0x1414 bit 8
            u32 : 1;
            u32 awkward_shape_override : 1; // 0x1414 bit 10
            u32 b1414_11 : 1;               // 0x1414 bit 11
            u32 : 1;
            u32 ignore_slide_terrain : 1; // 0x1414 bit 13
            u32 : 1;
            u32 spline_follow_terrain : 1; // 0x1414 bit 15
            u32 use_one_at_once : 1;       // 0x1414 bit 16
            u32 : 7;
            u32 b1414_24 : 1;                  // 0x1414 bit 24
            u32 item_ignore_los : 1;           // 0x1414 bit 25
            u32 ignore_last_safe_path_pos : 1; // 0x1414 bit 26
            u32 no_idle_speed : 1;             // 0x1414 bit 27
            u32 b1414_28 : 1;                  // 0x1414 bit 28
            u32 b1414_29 : 1;                  // 0x1414 bit 29
            u32 b1414_30 : 1;                  // 0x1414 bit 30
        };
    };

    union {
        u32 flags1418; // 0x1418

        struct {
            u32 b1418_0 : 1; // 0x1418 bit 0
            u32 : 1;
            u32 can_move_when_deactivated : 1; // 0x1418 bit 2
            u32 process_when_deactivated : 1;  // 0x1418 bit 3
            u32 : 3;
            u32 dont_target_others_opponent : 1; // 0x1418 bit 7
            u32 ignore_phobia : 1;               // 0x1418 bit 8
            u32 can_be_targetted_by_cable : 1;   // 0x1418 bit 9
            u32 deflect_bolts : 1;               // 0x1418 bit 10
            u32 : 2;
            u32 can_be_mind_controlled : 1; // 0x1418 bit 13
            u32 b1418_14 : 1;               // 0x1418 bit 14
            u32 : 1;
            u32 b1418_16 : 1; // 0x1418 bit 16
            u32 woozy : 1;    // 0x1418 bit 17
            u32 : 3;
            u32 near_techno : 1;         // 0x1418 bit 21
            u32 whip_disabled : 1;       // 0x1418 bit 22
            u32 b1418_23 : 1;            // 0x1418 bit 23
            u32 no_object_collision : 1; // 0x1418 bit 24
            u32 : 3;
            u32 b1418_28 : 1; // 0x1418 bit 28
        };
    };

    u8 pad141c[0x22c];
};

extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;
struct CHARACTERDATA;
extern CHARACTERDATA *CDataList;
struct GAMECHARACTERDATA_s;
extern GAMECHARACTERDATA_s *GCDataList;
extern i16 id_WEIRDO1;
extern i16 id_WEIRDO2;
extern i32 lb1_var_0096068c[2];
int Collection_Got(int, int);
int FUN_007a9cf0(void *, int);
typedef struct APICHARACTERMODEL *(*FUN_007a9cf0_fn)(i32 character_id);

i32 Hub_GetRandomCharType() {
    for (i32 i = 0; i < CHARCOUNT; i++) {
        if ((*(u32 *)((char *)GCDataList + i * 0x398 + 0x214) & 0x200000) && !(*(u32 *)((char *)CDataList + i * 0x48 + 16) & 0x4002000) &&
            i != id_WEIRDO1 && i != id_WEIRDO2 && ((Collection_Got_fn)Collection_Got)(i) && ((FUN_007a9cf0_fn)FUN_007a9cf0)(i) &&
            i != lb1_var_0096068c[0] && i != lb1_var_0096068c[1]) {
            i32 n = HIGHGAMEOBJECT;
            i32 j = 0;
            if (n > 0) {
                char *o = (char *)Obj;
                do {
                    if (o && *(i16 *)(o + 0x1ec8) == i) {
                        goto next;
                    }
                    j++;
                    o += 0x22d0;
                } while (j < n);
            }
            return i;
        }
    next:;
    }
    return -1;
}

// from lb1 batman/hub_unk.cpp
struct HubAreaEntry {
    i32 active; // 0x0
    u8 pad04[0x30];
    i32 *key; // 0x34
    u8 pad38[0x8];
};

struct HUBAREAINFO_s;
HUBAREAINFO_s *HubAreaInfo_Get(void);

i32 Hub_HasAreaKey(i32 key) {
    HubAreaEntry *e = (HubAreaEntry *)HubAreaInfo_Get();
    if (e && e->active) {
        do {
            if (e->key && e->key[1] == key) {
                return 1;
            }
            e++;
        } while (e->active);
    }
    return 0;
}

// from lb1 batman/hub_unk.cpp
struct GIZBUILDIT_s;
struct GIZBUILDIT_s;
struct GIZMO_s;
struct HUBAREAINFO_s;
HUBAREAINFO_s *HubAreaInfo_Get(void);
struct GAMESAVE_s;
extern GAMESAVE_s *Game_;
extern GIZMO_s *g_unk00f0eea0[12];
void FUN_008d3290(GIZBUILDIT_s *buildit);

struct HubE64 {
    int a; // 0x0
    u8 pad_pad04[0x8];
    u8 pad04[0x28];
    void **p34; // 0x34
    u8 pad_pad38[0x8];
    u8 pad38[0x8];
};

void HubBuildits_Update() {
    int i = 0;
    int bit = 0;
    HubE64 *info = (HubE64 *)HubAreaInfo_Get();
    if (info != 0 && info[0].a != 0) {
        do {
            void **q = info[i].p34;
            if (q != 0) {
                if (*(u8 *)((char *)Game_ + 0x20fd4) & (1 << bit)) {
                    FUN_008d3290((GIZBUILDIT_s *)(*q));
                }
                bit++;
            }
            i++;
        } while (info[i].a != 0);
    }
    if (*(u8 *)((char *)Game_ + 0x20fd4) & 0x80) {
        if (g_unk00f0eea0[0] != 0) {
            FUN_008d3290(*(GIZBUILDIT_s **)g_unk00f0eea0[0]);
        }
    }
}

// from lij1 legogame/hub_unk.cpp
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <d3d9types.h>
struct GAMESAVE_s;
extern "C" GAMESAVE_s Game;
extern struct LEVELDATA_s LDataList[];
extern struct AREADATA_s ADataList[];
extern i32 hub_new_level;
extern i32 g_unk00f0cb80;

struct HubMenuLevel {
    u8 pad00[0xab];
    char area_index; // 0xab
    u8 padac[0x464];
};

struct HubMenuAreaSave {
    u8 pad00[0x2];
    u8 open;          // 0x2
    u8 area_complete; // 0x3
    u8 pad04[0xc];
};

struct HubMenuGame {
    u8 pad00[0x782c];
    HubMenuAreaSave area_save[1]; // 0x782c
};

extern i16 lij1_var_009c529c;
extern i16 lij1_var_009c5288;

struct HubMenuArea {
    u8 pad00[0x7c];
    u32 flags; // 0x7c
    u8 pad80[0x2c];
};

extern i16 lij1_var_009c528c;
extern i32 g_unk01059cb0;
extern i16 lij1_var_009c5150;
extern f32 HubSelectMenuY;
extern i32 menu_flash;
extern u8 MENUFLASH0R;
extern u8 MENUFLASH0G;
extern u8 MENUFLASH0B;
extern u8 MENUFLASH1R;
extern u8 MENUFLASH1G;
extern u8 MENUFLASH1B;
extern f32 menu_pulsate;
extern u8 MENUENTRYR;
extern u8 MENUENTRYG;
extern u8 MENUENTRYB;

extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha);

extern struct GAMESAVE_s *Game_;

void HubDrawSelectModeMenu(i32 selected, f32 alpha) {
    const i32 area = ((HubMenuLevel *)(*(char **)&LDataList))[hub_new_level].area_index;
    const i32 complete = ((HubMenuGame *)&Game)->area_save[area].area_complete;
    i32 ids[10];
    i32 opacity[10];
    i32 count;
    ids[0] = complete != 0 ? lij1_var_009c529c : lij1_var_009c5288;
    opacity[0] = 128;
    count = 1;
    if ((((HubMenuArea *)(char *)(*(char **)&ADataList))[area].flags & 0x1000) == 0) {
        ids[1] = lij1_var_009c528c;
        opacity[1] = complete != 0 ? 128 : 32;
        count = 2;
        if (g_unk01059cb0 != 0 && (((HubMenuArea *)(char *)(*(char **)&ADataList))[area].flags & 0x10) != 0) {
            ids[2] = lij1_var_009c5150;
            opacity[2] = opacity[1];
            count = 3;
        }
    }
    f32 y = (f32)(HubSelectMenuY - (count - 1) * -0.20000000298023224 * 0.5);
    for (i32 i = 0; i < count; ++i) {
        i32 red;
        i32 green;
        i32 blue;
        if (selected != 0 && g_unk00f0cb80 == i) {
            if (menu_flash != 0) {
                red = MENUFLASH0R;
                green = MENUFLASH0G;
                blue = MENUFLASH0B;
            } else {
                red = MENUFLASH1R;
                green = MENUFLASH1G;
                blue = MENUFLASH1B;
            }
            if (menu_pulsate > 0.0f) {
                red = (i32)(MENUFLASH0R * menu_pulsate + MENUFLASH1R * (1.0f - menu_pulsate));
                green = (i32)(MENUFLASH0G * menu_pulsate + MENUFLASH1G * (1.0f - menu_pulsate));
                blue = (i32)(MENUFLASH0B * menu_pulsate + MENUFLASH1B * (1.0f - menu_pulsate));
            }
        } else {
            red = MENUENTRYR;
            green = MENUENTRYG;
            blue = MENUENTRYB;
        }
        SmartTextEx((*(char ***)&Game_)[ids[i]], 0.0f, y, 1.0f, 0.7f, 0.7f, 0.7f, 0, red, green, blue, 1.7f, 1, NULL, 0,
                    (i32)(opacity[i] * alpha));
        y = (f32)(y - 0.20000000298023224);
    }
}

void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);
void Hub_DrawImportantBrick(i32 object, f32 x, f32 y, f32 alpha, i32 count, i32 total);
extern f32 HubEpisodeTitleSize;
extern f32 HubEpisodeTitleY;
extern f32 HubEpisodeSubtitleSize;
extern u8 HubEpisodeRed;
extern u8 HubEpisodeGreen;
extern u8 HubEpisodeBlue;
extern f32 HubEpisodeSubtitleY;

struct HubStatsArea {
    u8 pad00[0x78];
    i16 name_id; // 0x78
    u8 pad7a[0x4e];
    u8 index; // 0xc8
    u8 padc9[0x51];
};

struct HubGameAreaSave {
    u8 pad00[0x3];
    u8 area_complete; // 0x3
    u8 pad04[0x34];
    f32 challenge_trial_time; // 0x38
};

struct HubGameSave {
    u8 pad00[0x782c];
    HubGameAreaSave area_save[1]; // 0x782c
};

extern i16 lij1_var_009c50f0;
extern "C" void Text_MakeTime(float time, i32 show_hours, i32 show_minutes, i32 show_seconds, char *out);
extern i32 EpisodeGoldBrickForSuperBonus;

void HubDrawSuperBonusStats(HubStatsArea *area, f32 alpha) {
    const i32 opacity = (i32)(alpha * 128.0);
    if (area == NULL) {
        SmartTextEx((char *)"?", 0.0f, HubEpisodeSubtitleY, 1.0f, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize, 0,
                    HubEpisodeRed, HubEpisodeGreen, HubEpisodeBlue, 1.7f, 1, NULL, 0, opacity);
        return;
    }
    SmartTextEx((*(char ***)&Game_)[area->name_id], 0.0f, HubEpisodeSubtitleY, 1.0f, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize,
                HubEpisodeSubtitleSize, 0, HubEpisodeRed, HubEpisodeGreen, HubEpisodeBlue, 1.7f, 1, NULL, 0, opacity);
    if (((HubGameSave *)&Game)->area_save[area->index].area_complete != 0) {
        char text[68];
        SmartTextEx((*(char ***)&Game_)[lij1_var_009c50f0], 0.0f, (f32)(HubEpisodeTitleY + 0.125), 1.0f, HubEpisodeTitleSize,
                    HubEpisodeTitleSize, HubEpisodeTitleSize, 0, 191, 0, 127, 0.7f, 1, NULL, 0, opacity);
        Text_MakeTime(((HubGameSave *)&Game)->area_save[area->index].challenge_trial_time, 1, 1, 1, text);
        Text3DEx(text, 0.0f, HubEpisodeTitleY, 1.0f, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize, 0, 255, 255,
                 255, opacity);
        if (EpisodeGoldBrickForSuperBonus != 0) {
            Hub_DrawImportantBrick(256, 0.0f, (f32)(HubEpisodeTitleY + 0.125), alpha, -1, -1);
        }
    }
}

void FUN_0051fa60() {
    if (GetMenuID() == -1 && Arcade_BothPlayersActive() == 0) {
        ((FUN_007c9e40_fn)FUN_007c9e40)(NULL, &HubForceBackPosition, HubForceBackRadius, 4);
    } else {
        FUN_007c9db0();
    }
}

typedef struct menu_s {
    // size 0xe0
    f32 menu_time;
    u8 pad04[0x10];
    i16 menu; // 0x14
    u8 pad16[0xca];
} MENU;

extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha);

extern i32 menu_flash;
extern "C" i16 lij1_var_009c5140;
extern "C" char **TTab;
void PlaySfx(char *name, struct nuvec_s *position);

void FUN_0051fab0(MENU *menu) {
    if (menu->menu_time >= 5.0f) {
        (*(char **)&NewLData) = (char *)WORLD->current_level;
    } else if (menu->menu_time >= 1.5f && BonusWinFlag == 0) {
        PlaySfx("Victory", NULL);
        BonusWinFlag = 1;
    }
}

extern "C" void Arcade_DrawEndMenu(MENU *menu) {
    if (MenuStopDraw != 0) {
        return;
    }
    SmartTextEx(TTab[lij1_var_009c5140], 0.0f, STATSPOSY, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, menu_flash ? 191 : 255, 0, 1.7f, 1, NULL, 0, 0);
}

struct APICHARACTERMODELLIST {
    // size 0x4
    i16 model_id;
    u8 pad02[0x2];
};

extern u8 net_recievedFreePlayList;
extern i8 net_FreePlayModelCount;
extern APICHARACTERMODELLIST NetFreePlayModelList[];
extern APICHARACTERMODELLIST FreePlayModelList[];
extern APICHARACTERMODELLIST fplist[];
extern i32 fpcount;
extern "C" i32 NextArea_FreePlay;

i32 HubCopyNetworkFreePlayList(void) {
    if (net_recievedFreePlayList == 0) {
        return 0;
    }
    fpcount = 0;
    for (i32 i = 0; i < net_FreePlayModelCount; ++i) {
        FreePlayModelList[i] = NetFreePlayModelList[i];
        if (((Collection_Got_fn)Collection_Got)(NetFreePlayModelList[i].model_id) != 0) {
            fplist[fpcount++] = NetFreePlayModelList[i];
        }
    }
    fplist[fpcount].model_id = -1;
    if (fpcount > 3) {
        for (i32 shuffle = 0; shuffle < 64; ++shuffle) {
            i32 first = qrand() / (0xffff / (fpcount - 2) + 1);
            const i32 second = qrand() / (0xffff / (fpcount - 3) + 1);
            const i32 second_index = (second + first) % (fpcount - 2) + 2;
            first += 2;
            const APICHARACTERMODELLIST saved = fplist[first];
            fplist[first] = fplist[second_index];
            fplist[second_index] = saved;
        }
    }
    NextArea_FreePlay = 1;
    FreePlay = 1;
    return 1;
}

typedef struct AREADATA_s {
    u8 pad00[0x7c];
    u32 flags; // 0x7c
    u8 pad80[0x4];
    u8 index; // 0x84
    u8 pad85[0x7];
    u16 challenge_trial_time; // 0x8c
    u8 pad8e;
    u8 area_index; // 0x8f
    u8 pad90[0x2c];
} AREADATA;

extern f32 HubEpisodeTitleY;
extern f32 HubEpisodeTitleSize;
extern f32 HubEpisodeSubtitleY;
extern f32 HubEpisodeSubtitleSize;
extern u8 HubEpisodeRed;
extern u8 HubEpisodeGreen;
extern u8 HubEpisodeBlue;
struct EDATA_s;
extern EDATA_s *EDataList;
struct GAMESAVE_s;
struct AREADATA_s;
extern i16 lb1_var_009cd730;
extern i16 lb1_var_009cd734;
extern "C" void Text_MakeScore(u32 score, char *text);
i32 FUN_008f7860(struct Unk00648d80Obj *o, u32 mask, u32 value);

void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);

void Hub_DrawImportantBrick(i32 object, f32 x, f32 y, f32 alpha, i32 count, i32 total);

struct EDATA_s {
    i16 name_id; // 0x0
    u8 pad02[0x1e];
};

extern "C" void Text_MakeTime(float time, i32 show_hours, i32 show_minutes, i32 show_seconds, char *out);

void Hub_DrawImportantBrick(i32 id, f32 x, f32 y, f32 alpha, i32 count, i32 total);

extern i32 EpisodeGoldBrickForSuperStory;

void HubDrawBonusStats(f32 alpha, i32 area, i32 episode, i32 mode) {
    char text[64];
    char score[64];
    if (episode == -1) {
        if (area == -1) {
            return;
        }
        episode = *(i8 *)((char *)ADataList + area * 0x828 + 0x8e);
        if (episode == -1) {
            return;
        }
    }
    const i32 opacity = (i32)(alpha * 128.0);
    const i32 character_area = FUN_008f7860((struct Unk00648d80Obj *)(*(char **)&EDataList + episode * 0x20), 5, 4);
    const i32 vehicle_area = FUN_008f7860((struct Unk00648d80Obj *)(*(char **)&EDataList + episode * 0x20), 5, 5);
    SmartTextEx(TTab[-1], 0.0f, HubEpisodeSubtitleY, 1.0f, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize, 0,
                HubEpisodeRed, HubEpisodeGreen, HubEpisodeBlue, 1.7f, 1, NULL, 0, opacity);
    f32 x;
    f32 time;
    switch (mode) {
        case 0:
            x = -0.4f;
            time = *(f32 *)((char *)Game_ + episode * 12 + 0x7b38);
            SmartTextEx(TTab[lb1_var_009cd734], 0.4f, (f32)(HubEpisodeTitleY + 0.125), 1.0f, HubEpisodeTitleSize, HubEpisodeTitleSize,
                        HubEpisodeTitleSize, 0, 191, 0, 127, 0.7f, 1, NULL, 0, opacity);
            Text_MakeScore(*(u32 *)((char *)Game_ + episode * 12 + 0x7b3c), score);
            Text3DEx(score, 0.4f, HubEpisodeTitleY, 1.0f, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize, 0, 255,
                     255, 255, opacity);
            break;
        case 1:
            if (character_area == -1) {
                return;
            }
            time = *(f32 *)((char *)Game_ + character_area * 12 + 0x206f4);
            x = 0.0f;
            break;
        case 2:
            if (vehicle_area == -1) {
                return;
            }
            time = *(f32 *)((char *)Game_ + vehicle_area * 12 + 0x206f4);
            x = 0.0f;
            break;
        default:
            time = 0.0f;
            x = 0.0f;
            break;
    }
    if (mode != -1) {
        SmartTextEx(TTab[lb1_var_009cd730], x, (f32)(HubEpisodeTitleY + 0.125), 1.0f, HubEpisodeTitleSize, HubEpisodeTitleSize,
                    HubEpisodeTitleSize, 0, 191, 0, 127, 0.7f, 1, NULL, 0, opacity);
        Text_MakeTime(time, 1, 1, 1, text);
        Text3DEx(text, x, HubEpisodeTitleY, 1.0f, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize, 0, 255, 255, 255,
                 opacity);
    } else {
        i32 total = 0;
        i32 count = 0;
        if (character_area != -1) {
            total++;
            if (*(f32 *)((char *)Game_ + character_area * 12 + 0x206f4) < *(u16 *)((char *)ADataList + character_area * 0x828 + 0x8c)) {
                count++;
            }
        }
        if (vehicle_area != -1) {
            total++;
            if (*(f32 *)((char *)Game_ + vehicle_area * 12 + 0x206f4) < *(u16 *)((char *)ADataList + vehicle_area * 0x828 + 0x8c)) {
                count++;
            }
        }
        if (EpisodeGoldBrickForSuperStory != 0) {
            total++;
            if (*(u8 *)((char *)Game_ + episode * 12 + 0x7b40) != 0) {
                count++;
            }
        }
        Hub_DrawImportantBrick(215, 0.0f, HubEpisodeTitleY, alpha, count, total);
    }
}
