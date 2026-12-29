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
