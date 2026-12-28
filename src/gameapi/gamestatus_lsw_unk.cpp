
#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "emptystring_unk.h"
#include "fadesys_unk.h"
#include "gameapi_types.h"
#include "gamemsg_unk.h"
#include "gamepads_unk.h"
#include "sfx_unk.h"
#include "statuspacket_unk.h"
#include "timer_unk.h"
#include <stddef.h>
#include <stdio.h>

struct Unk0064cdd0Entry {
    char pad0[0xc];
    i32 id;
    char pad1[0x2c - 0x10];
};

struct StatusMtx64 {
    f32 m[4][4];
};

struct StatusPiece64 {
    char pad0[0xc];
    StatusMtx64 matrix; // 0x0c
    char pad4c[0x64 - 0x4c];
    i8 direction; // 0x64
    u8 pad65[2];
    u8 direction_index; // 0x67
};

struct StatusMiniKitCache64 {
    StatusMtx64 matrix;
    StatusPiece64 *piece;
    i32 active;
};

struct StatusLighting64 {
    char pad0[0xb0];
    NUVEC colour[3];
    NUVEC direction[3];
    NUVEC ambient;
};

f32 g_unk00966b44 = 6.0f;
f32 g_unk00ed1104 = 0.1f;
f32 g_unk00ed1108 = 0.25f;
f32 g_unk00966b50 = 0.5f;
i32 g_unk00966b58 = 255;
i32 g_unk00966b5c = 191;
f32 g_unk00966b60 = 0.715f;
f32 g_unk00966b64 = -0.666f;
f32 g_unk00966b68 = 0.6f;
f32 g_unk00966b6c = 350.0f;
f32 g_unk00966b70 = 300.0f;
f32 g_unk00966b74 = 0.035f;
f32 g_unk00966b78 = 0.125f;
f32 g_unk00966b7c = 0.39f;
f32 g_unk00966b80 = -0.2f;
f32 g_unk00966b84 = -0.5f;
f32 g_unk00966b88 = 0.5f;
f32 g_unk00966b8c = -0.425f;
f32 g_unk00ad1258 = 0.0f;
i32 g_unk00ad125c = 0;
i16 g_unk00ad1260[8] = {0};
i32 g_unk00ad1270 = 0;
int g_unk01060c30 = 0;
f32 g_unk01060c04 = 0.0f;
f32 g_unk00ad127c = 0.0f;
f32 g_unk01060c14 = 0.0f;
f32 g_unk00ad12a4 = 0.0f;
i32 g_unk00ad12a8 = 0;
u8 g_unk00ad12ac[8] = {0};
i32 g_unk00ad12b4 = 0;
i32 g_unk00ad12b8 = 0;
i32 g_unk00ad12bc = 0;
StatusLighting64 g_unk00ad12c0 = {0};
i32 g_unk00ad15ac = 0;
StatusMiniKitCache64 g_unk00ad15b0[10] = {0};
Unk0064cdd0Entry *g_unk01060bf8 = 0;
i32 g_unk00ad1884 = 0;
// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
StatusPacket64d2c0 g_unk01060d60 = {0};
i32 g_unk00ad1a08 = 0;
i16 *g_unk00ad1a0c = 0;
i32 g_unk00ad1a10 = 0;
u8 g_unk00ad1a18[64] = {0};

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuFdiv(f32 a, f32 b);
static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
static void NuMtxRotateXInline(f32 *m, i32 a);

static void NuMtxRotateYInline(f32 *m, i32 a);
static void NuMtxRotateZInline(f32 *m, i32 a);

extern const char *g_pcStringTable[40];
extern i32 g_pcStringsInit;
void PCInitStrings(void);

static __declspec(noinline) const char *Unk_0064c580(i32 id) {
    if (g_pcStringsInit == 0) {
        PCInitStrings();
    }
    return g_pcStringTable[id];
}

// Keeps Unk_0064c580 alive and static until its caller is in this file.
void Unk_InlineUser_0064c580(void) {
    for (i32 i = 0; i < 40; i++) {
        printf("%s\n", Unk_0064c580(i));
    }
}

struct numtx_s;
struct nuvec_s;
struct vufnt_s;
typedef struct vufnt_s VUFNT;
void NuQFntSetJustifiedTolerances(f32 squash, f32 stretch);
numtx_s *NuCameraGetMtx(void);
void NuQFntSet(VUFNT *font);
void NuQFntSetMtx(VUFNT *font, struct numtx_s *mtx);
void NuQFntPushPrintMode(u32 mode);
i32 NuQFntSetCoordinateSystem(i32 mode);
void NuQFntPopPrintMode(void);
void NuQFntSetColour(VUFNT *font, u32 colour);
void NuQFntSetScale(VUFNT *font, f32 x_scale, f32 y_scale);
f32 NuQFntHeight(VUFNT *font);
f32 NuQFntPrintLenW(VUFNT *font, u16 *text);
void NuQFntMove(VUFNT *font, f32 x, f32 y, f32 z);
void NuQFntPrintW(VUFNT *font, u16 *text);
void Text3DStringEncode(char *source, u16 *destination);
extern vufnt_s *QFont3DZ;
struct OPTIONSSAVE_s;
extern OPTIONSSAVE_s *Game_OptionsSave;

Unk0064cdd0Entry *Unk_008ef470(i32 id) {
    i32 i = 0;
    if (g_unk01060bf8->id != -1) {
        do {
            if (g_unk01060bf8[i].id == id) {
                return g_unk01060bf8 + i;
            }
            i++;
        } while (g_unk01060bf8[i].id != -1);
    }
    return 0;
}

struct Unk0064ce10Obj {
    u8 pad0[0x1c];
    u8 f1c;
    u8 pad1d[3];
    i32 f20;
    f32 f24;
    f32 f28;
};

struct RumbleSlot64cf80 {
    f32 f0; // amount
    f32 f1; // time left
    f32 f2; // duration
    f32 f3; // buzz time
    u8 b;   // buzz frames
    u8 pad[3];
};

// Status stage and packet, at the offsets this file's functions use.
struct StatusPacket64;

struct StatusStage64 {
    void (*draw_callback)(StatusStage64 *stage, StatusPacket64 *packet, i32 current);
    char pad4[0xc - 4];
    i32 type;
    char pad10[0x1c - 0x10];
    u8 shown;
    char pad1d[0x20 - 0x1d];
    i32 step;
    f32 step_time;
    f32 f28;
};
struct RUMBLE_PACKET_RESOURCE;

struct StatusPacket64 {
    char pad0[0x10];
    void (*draw_background_callback)(StatusPacket64 *packet);
    char pad14[0x20 - 0x14];
    void *area;
    char pad24[0x30 - 0x24];
    char rumble0[0x14];
    char rumble1[0x14];
    char pad58[0x68 - 0x58];
    f32 previous_best;
    f32 new_best;
    f32 elapsed;
    f32 stage_delay;
    char pad78[0xb2 - 0x78];
    u8 challenge;
    u8 mission;
    char padb4[0xbc - 0xb4];
    u32 flags;
    u8 status_flags; // 0xc0
    char padc1[0xc2 - 0xc1];
    u8 minikit_current; // 0xc2
    u8 minikit_max;
    u8 minikit_count; // 0xc4
    u8 stage_count;
    i8 current;
    char padc7[0xc9 - 0xc7];
    u8 newly_completed;
    char padca[0xd6 - 0xca];
    i8 stage_types[0x128 - 0xd6];
    i16 area_id;
    i16 next_area;
    char pad12c[0x130 - 0x12c];
    StatusStage64 *previous2;
    StatusStage64 *previous;
    StatusStage64 *stage;
    StatusStage64 *next;
};

void ResetRumble(RUMBLE_PACKET_RESOURCE *packet);
void ReCalculateCompletionPoints(void);

static inline void StatusStage_Reset64(StatusStage64 *stage) {
    if (stage != 0) {
        stage->step = -1;
        stage->step_time = 0.0f;
        stage->shown = 0;
        stage->f28 = 1.0f;
    }
}

void AddToGoldBricks();

extern double g_unk00850fd8;
void UpdateRumble(RUMBLE_PACKET_RESOURCE *packet);
i32 FUN_0073c990(f32 v);
void NuPadSetMotors(int *slot);

void Unk_UpdateAllRumble();

void NextStatusStage(StatusPacket64 *packet);

__declspec(noinline) void Unk_PushPair(char *obj, i32 a, i32 b) {
    *(u8 *)(obj + *(u8 *)(obj + 0xf1) + 0x102) = a;
    *(u8 *)(obj + *(u8 *)(obj + 0xf1) + 0x12a) = b;
    *(u8 *)(obj + 0xf1) += 1;
}

struct Unk0064d220Obj {
    int f0, f4, f8;
    void (*cb)(Unk0064d220Obj *);
    int f10, f14, f18, f1c;
    char pad20[0x74 - 0x20];
    f32 f74;
    char pad78[0x160 - 0x78];
};

// The status screen packet, as InitStatusScreen (saga name) fills it.
struct StatusAreaData64d2c0 {
    char pad0[0x7c];
    u32 flags;
    char pad80[0x86 - 0x80];
    i8 cheat;
    char pad87[0x8c - 0x87];
    u16 trial_time;
    i8 episode_index;
    i8 area_index;
    char pad90[0x98 - 0x90];
    u32 true_hero_targets[2];
    char pada0[0xbc - 0xa0];
};

struct StatusEpisode64d2c0 {
    char pad0[4];
    i16 area_ids[10];
    u8 area_count;
    u8 regular_areas;
    char pad1a[0x20 - 0x1a];
};

struct StatusEpisodeSave64d2c0 {
    f32 time;
    u32 score;
    u8 complete;
    u8 pad[3];
};

struct StatusAreaSave64d2c0 {
    u8 true_hero[2];  // 0x0
    u8 complete;      // 0x2
    u8 area_complete; // 0x3
    u8 minikits;      // 0x4
    u8 minikit_count; // 0x5
    u8 minikit_done;  // 0x6
    u8 flags;         // 0x7
    f32 best_time;    // 0x8
};

struct StatusWorld64d2c0 {
    char pad0[0x114];
    i32 loaded;
    char pad118[0x12c - 0x118];
    i32 current_level;
    StatusAreaData64d2c0 *area;
};

struct StatusInitObject64d2c0 {
    char pad0[0x1fc];
    u32 flags;
    char pad200[0xb88 - 0x200];
    u32 *coin_packet;
    char padb8c[0x15b0 - 0xb8c];
    i16 id;
};

struct StatusMissionSys64d2c0 {
    char pad0[4];

    struct {
        char pad0[0x12];
        i8 index;
    } *active;

    f32 time_elapsed;
};

struct StatusMissionSave64d2c0 {
    f32 best_times[20];
    u8 completed[20];
};

struct StatusMissionData64d2c0 {
    char pad0[0x10];
    u16 time;
};

struct StatusCollect64d2c0 {
    u8 completion_points;
    u8 pad1;
    u8 gold_bricks;
};
typedef struct MISSIONSYS_s MISSIONSYS;
typedef struct MISSIONDATA_s MISSIONDATA;
struct MISSIONSYS_s;
MISSIONDATA_s *Mission_Active(MISSIONSYS_s *ms);
struct MISSIONSYS_s;
i32 Mission_CurrentState(MISSIONSYS_s *ms);
struct AreaList00648de0;
struct Unk00648d80Obj;
int Episode_CountOpenAreas(AreaList00648de0 *list, int *num_done);
i32 FUN_00648d80(Unk00648d80Obj *o, u32 mask, u32 value);
int AllMiniKitsDone(char *p, u32 mask);
i32 AddToCollection(i32 id);
void FUN_00647f80(i32 idx);
void FUN_005fcbd0(i32 v);
void IncreaseScore(u32 *total, unsigned __int64 amount, i32 apply_multiplier);
void AddToCompletionPoints(u32 points);
void RememberPlayerIDs(i32 a, i32 b, i32 c);
struct StatusWorld64;
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
struct StatusArea64;
struct AREADATA_s;
extern AREADATA_s *ADataList;
struct EDATA_s;
extern EDATA_s *EDataList;
struct AREASAVE_s;
extern AREASAVE_s *Game_AreaSave;
extern f32 STATSPOSY;
extern f32 CoinTotalScale;
extern i32 SuperStory;
extern i32 FreePlay;
extern i32 g_unk009cae38;
extern i32 ChallengeMode;
extern u8 *g_unk00ab08b0;
struct STATUSCOLLECT_s;
extern STATUSCOLLECT_s *Game_CompletionSave;
struct LEVELDATA_s;
extern LEVELDATA_s *NewLData;
struct LEVELDATA_s;
extern LEVELDATA_s *STATUS_LDATA;
struct GameObject_s;
extern GameObject_s *Player[32];
extern struct EPISODESAVE_s *EpisodeSave;
extern TIMER SuperStoryTimer;
extern TIMER ChallengeTimer;
extern i32 SuperStoryScore;
extern TIMER g_unk00a96040;
extern TIMER g_unk00a95fd0;
extern i32 g_unk00ab0854;
extern MISSIONSYS *MissionSys;
extern u8 *g_unk00acd7fc;
extern i32 g_unk00ab08d4;
extern i32 g_unk00ab08d8;
extern i32 g_unk00ab08dc;
extern i32 g_unk00ab08e0;
extern i32 g_unk00ab08e4;
extern i32 g_unk00ab08e8;
extern i32 g_unk00ab08ec;
extern i32 g_unk00ab08f0;
extern i32 g_unk00ab08f4;
extern i32 EpisodeGoldBrickForSuperStory, EpisodeGoldBrickForSuperBonus;
extern i32 g_unk00ab090c, g_unk00ab0910, g_unk00ab0914, g_unk00ab0918;
extern i32 g_unk00ab0924, g_unk00ab0928, g_unk00ab092c;
extern i16 *g_unk00a95858;
extern i16 *g_unk00a95848;
extern i16 *g_unk00a95838;
extern i16 *g_unk00a95844;
extern i16 *g_unk00a95868;
extern i16 *g_unk00a95840;
extern i16 *g_unk00a95860;
extern i16 *g_unk00a9585c;
extern i32 g_unk00aca420;
extern i32 hub_from_superstory;
extern i32 hub_startoutsidebonusdoor_area;
extern u8 *g_unk00ad1164;
extern u8 *g_unk00ad1160;
extern u8 *g_unk00ad115c;

static __forceinline void StatusAddStage(StatusPacket64d2c0 *p, i32 type, i32 gold) {
    p->stage_types[p->stage_count] = (i8)type;
    p->stage_enabled[p->stage_count] = (u8)gold;
    ++p->stage_count;
}

static __forceinline void StatusFinishStages(StatusPacket64d2c0 *p) {
    p->stage_types[p->stage_count] = -1;
    p->current = -1;
    p->next_stage = Unk_008ef470(p->stage_types[0]);
    NextStatusStage((StatusPacket64 *)p);
}

struct HWND__;
extern HWND__ *g_hwnd;
extern "C" __declspec(dllimport) i32 __stdcall SendMessageA(void *hwnd, u32 msg, u32 wparam, i32 lparam);

// name is a pairing hint (saga-pc-guess): verify
void fun_00485010(void) {
    SendMessageA(g_hwnd, 0x10, 0, 0);
}

struct Obj64e720 {
    char pad0[0xac];
    i16 anim[2];
    u8 flags[2];
};

extern f32 MissionPlayerIconSize;
extern f32 ICONX;
extern i32 g_unk00967724;
extern i32 g_unk00967728;
void FUN_0061f8f0(i32 id, struct IconDrawName *name, f32 x, f32 y, f32 z, f32 scale, i32 special_index, f32 alpha_a, f32 alpha_b,
                  i32 draw_icon, NUHSPECIAL *special);

extern f32 g_unk0094380c;

int FUN_008ef790(int unused, f32 *p) {
    if (p[9] > p[10]) {
        p[9] = 0.0f;
        g_unk01060c30 += 1;
        g_unk01060c04 = 0.5f;
        g_unk01060c14 = 1.0f;
        return 1;
    }
    if (p[9] > p[10] - g_unk00ed1104 - g_unk00ed1108 && p[9] <= p[10] - g_unk00ed1104) {
        g_unk01060c14 = (p[10] - p[9] - g_unk00ed1104) / g_unk00ed1108;
    }
    return 0;
}

struct nuhspecial_s;

struct StatusObject64 {
    char pad0[0xe];
    u8 exists;
    u8 padf;
};

struct StatusWorldMiniKit64 {
    char pad0[0x297c];
    void *scene;
    StatusPiece64 *pieces;
    u8 piece_count;
    char pad2985[0x2b04 - 0x2985];
    StatusObject64 *objects;
};
struct StatusWorld64;
extern WORLDINFO_s *WORLD;
extern NUVEC v000;
extern f32 PANEL3DMULX;
extern f32 PANEL3DMULY;
extern i32 g_unk00967730;
i32 DrawPanel3DObjectMtxNoAlpha(nuhspecial_s *special, numtx_s *matrix);

struct Unk0064f380Entry {
    char pad0[8];
    u8 flags;
};

extern i16 Area_PlayerIDList[];
struct Collection00434630;
extern Collection00434630 g_unk00ad0bd8;
extern i32 g_unk00ab08d0;
i32 EpisodeObjMatchesFirst(struct EpisodeCheckObj *obj);
struct CollectEntry_s;
i32 InCollectList_Index(i32 id, CollectEntry_s *list, i32 count);
void AddToCompletionPoints(u32 points);

struct StatusPart64 {
    void *matrix;    // 0x00
    u32 pad4;        // 0x04
    NUVEC *velocity; // 0x08
    u32 padc[4];     // 0x0c
    f32 gravity;     // 0x1c
    u32 pad20;       // 0x20
    void *special;   // 0x24
    u32 pad28;       // 0x28
    u32 flags;       // 0x2c
    u32 pad30[(0x9c - 0x30) / 4];
    f32 time_step; // 0x9c
    u32 pada0;
    void *lighting; // 0xa4
    u32 pada8[(0xd8 - 0xa8) / 4];
};

struct StatusWorldObjects64 {
    char pad0[0x138];
    void *debris;
    char pad13c[0x2b04 - 0x13c];
    StatusObject64 *objects;
};

struct StatusMiniKitRow64 {
    i16 icon;
    u16 score;
    char pad4[0x3c - 4];
};

extern nuvec_s PanelLightingColours[3];
extern NUVEC g_unk00eca74c[3];
extern nuvec_s PanelLightingAmbient;
extern f32 STATSPOSY;
struct AddPartParams;
extern AddPartParams Default_ADDPART;
extern ADDGAMEMSG AddGameMsg_Default;
struct Unk0093e348;
extern Unk0093e348 g_unk0093e348[];
extern f32 g_unk00acd9c4[];
extern f32 g_unk0096530c;
extern f32 g_unk009652c8;
extern i32 g_unk00966618;
extern f32 FRAMETIME;
struct StatusWorld64;
extern WORLDINFO_s *WORLD;
i32 qrand(void);
struct PART_s;
struct AddPartParams;
PART_s *AddPart(AddPartParams *part);
struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG_s *message);
i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
void FUN_0083c740(f32 intensity);
void FUN_0064eea0(void *message);
void GameMsg_DrawAdjustNewPos_CoinToTotal(struct Unk00636060Msg *msg);
void EndScoreMessage(struct Unk48bf70Msg *message);

void FUN_0064eea0(void *message);

struct StatusArea64 {
    char pad0[0x60];
    i16 level;
    char pad62[0x7c - 0x62];
    u8 flags;
    char pad7d[0x84 - 0x7d];
    u8 index;
    char pad85[0x8e - 0x85];
    u8 episode;
    u8 area_index;
    char pad90[0xbc - 0x90];
};
struct TextFontView;
struct TextResetView;
extern i16 *g_unk00a95854;
extern i16 *g_unk00a95830;
extern i16 *g_unk00a95824;
extern i16 *g_unk00a9582c;
extern i16 *g_unk00a9584c;
extern i32 g_unk00960e58;
extern i32 EPISODECOUNT;

extern i32 menu_flash;
extern f32 menu_pulsate;
extern u8 MENUENTRYR;
extern u8 MENUFLASH0R;
extern u8 MENUFLASH1G;
extern u8 MENUENTRYG;
extern u8 MENUENTRYB;
extern u8 MENUFLASH0G;
extern u8 MENUFLASH0B;
extern u8 MENUFLASH1R;
extern u8 MENUFLASH1B;
extern char **TTab;
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha);
void FUN_00499f20(i32 unused, i32 *a, i32 *b);
void Hint_SetHintFromId(i32 hint_id, i32 force, i32 allow_completed);
void Hint_Draw(i32 viewport);
i32 Text_SelectFont(TextFontView *t);
void TextResetState_0059ef00(TextResetView *view);
struct StatusWorld64;
extern WORLDINFO_s *WORLD;

struct Unk0064f480Info {
    u8 pad0[0x7c];
    u32 flags; // 0x7c
};

struct WORLDINFO;
struct WORLDINFO_s;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
extern u32 g_itemMask;
extern u32 *g_unk00ad0c10;

struct Unk0064f480Obj {
    u8 pad0[0xa8];
    u32 fa8; // 0xa8
    u8 pada[0xc5 - 0xac];
    u8 count; // 0xc5
    u8 padc6[0xd6 - 0xc6];
    u8 state[0x28]; // 0xd6
    u8 timer[0x28]; // 0xfe
};

extern i16 *g_unk00a95848;
extern i16 *g_unk00a95850;
void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);
void Text_MakeTime(f32 time, i32 show_hours, i32 show_minutes, i32 show_seconds, char *out);
void NuStrCat(char *dst, const char *src);
int NuStrCpy(char *dst, const char *src);

extern i16 *g_unk00a95834;
extern f32 MENUDY;
extern f32 MenuTextScale;

extern u8 MENUFLASH0R;
extern u8 MENUFLASH0G;
extern u8 MENUFLASH0B;
extern u8 MENUFLASH1R;
extern u8 MENUFLASH1G;
extern u8 MENUFLASH1B;
extern u8 MENUENTRYR;
extern u8 MENUENTRYG;
extern u8 MENUENTRYB;
extern i32 g_unk0096772c;
extern TIMER g_unk00a95ff0;
extern const i32 g_unk0085ad44;
extern i32 GAMEDEMO;
extern i32 g_unk0096030c;
float NuFmod(float a, float b);
void NuRndrEndScene(void);
i32 NuRndrBeginScene(i32);
extern "C" void Text3D(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green, u8 blue);
i32 DrawPanel3DObjectNoAlpha(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y, f32 scale_z, u16 rotate_x, u16 rotate_y, u16 rotate_z,
                             nuhspecial_s *special, i32 rotate_order);

static inline char *PCString64(i32 id) {
    if (g_pcStringsInit == 0) {
        PCInitStrings();
    }
    return (char *)g_pcStringTable[id];
}

struct StatusLevel64 {
    char pad0[0x64];
    u32 flags;
    char pad68[0xab - 0x68];
    i8 area;
    char padac[0x150 - 0xac];
};

struct StatusWorld64 {
    char pad0[0x12c];
    i32 f12c;
};

struct StatusMission64 {
    char pad0[2];
    i16 level;
    char pad4[0x12 - 4];
    i8 index;
};
typedef struct MISSIONSYS_s MISSIONSYS;

struct MISSIONSYS_s {
    char pad0[4];
    StatusMission64 *active;
};

extern WORLDINFO_s *WORLD;
struct LEVELDATA_s;
extern LEVELDATA_s *LDataList;

extern i32 g_unk009638a0;
i32 GetUnk00aca8b4();
extern LEVELDATA_s *(*g_unk009638ac)(i32);
extern i32 (*g_unk009441a0)(void);
extern i32 g_unk009ca990;
extern i32 g_unk00a97d3c;
extern i32 g_unk00a97d5c;
extern i32 g_unk00ab0840;
extern i32 g_unk00ab0844;
extern i32 g_unk00ab0878[];
extern i32 g_unk00ab087c;
extern u32 ResetBits;
extern i32 g_unk00aca570;

extern LEVELDATA_s *CREDITS_LDATA;
extern LEVELDATA_s *g_unk00acb6e0;
void RememberPlayerIDs(i32 a, i32 b, i32 c);
LEVELDATA_s *Area_FindNextPlayLevel(i32 level);
void NeedScreenGrab(i32 needed);
void FUN_005a57d0(void);
void InitChallenge(i32 area);
void InitMission(MISSIONSYS *system, i32 index);
void NuSound3StopRumble(void);

void FUN_00650410(i32 choice);

void FUN_008f02d0(Unk0064cdd0Entry *entry, u32 *src) {
    g_unk01060bf8 = entry;
    g_unk01060d60.lsw_packet = (void *)src[0];
    g_unk01060d60.init_callback = (i32(*)(void *, StatusPacket64d2c0 *))src[1];
    g_unk01060d60.callback_08 = (void *)src[2];
    g_unk01060d60.callback_0c = (void *)src[3];
    g_unk01060d60.callback_10 = (void *)src[4];
    g_unk01060d60.area_callback = (void (*)(StatusAreaData64d2c0 *))src[5];
    g_unk01060d60.completed_callback = (void (*)(StatusPacket64d2c0 *))src[6];
    g_unk01060d60.final_callback = (void (*)(StatusPacket64d2c0 *))src[7];
    g_unk01060d60.f74 = ((f32 *)src)[8];
}

// One minikit model set of the world, 0x18 each from 0x2994.
struct StatusMiniKitSet64 {
    void *scene;
    StatusPiece64 *pieces;
    u8 piece_count;
    char pad9[0x18 - 9];
};

struct StatusWorldMiniKitSets64 {
    char pad0[0x2994];
    StatusMiniKitSet64 minikit[1];
};

float NuFmod(float a, float b);
struct Unk47e300Player;

struct Unk00650720Obj {
    u8 pad0[0x84];
    u8 type; // 0x84
};

struct Unk00650720Episode {
    u8 pad0[4];
    i16 type; // 0x4
    u8 pad6[0x20 - 6];
};

extern f32 FRAMETIME;
extern const i32 g_unk0085ad44;

extern LEVELDATA_s *TITLES_LDATA;
extern i32 g_unk0096030c;
extern u32 g_unk0095f740;
extern u32 g_unk0095f744;
extern u32 g_unk00ec6410;
extern u32 g_unk00ec63c0;
struct Unk432ff0Stage;
extern f32 STATSPOSY;
extern f32 g_unk0094380c;
extern i32 Text_Language;
f32 SeekLinearF(f32 current, f32 target, f32 step);
void FUN_00650410(i32 a);
void Unk_UpdateAllRumble();

struct StatusArea650df0 {
    u8 pad0[4];
    u16 id;
};

struct StatusStage650df0 {
    u8 pad0[4];
    void (*update)(StatusStage650df0 *stage, void *packet, f32 elapsed);
    void (*skip)(StatusStage650df0 *stage, void *packet);
};

Unk0064cdd0Entry *Unk_0064cdd0(i32 id);

void NextStatusStage(StatusPacket64 *packet) {
    if (packet->stage != 0 && packet->stage->step == -1 && packet->stage->step_time < packet->stage_delay) {
        packet->flags |= 2;
        return;
    }
    if (packet->stage != 0) {
        packet->stage->shown = 1;
    }
    packet->previous2 = packet->previous;
    packet->current++;
    packet->previous = packet->stage;
    packet->stage = packet->next;
    packet->next = (StatusStage64 *)Unk_0064cdd0(packet->stage_types[packet->current + 1]);
    while (packet->stage == 0 || packet->next == 0) {
        if (packet->stage == 0 && packet->next != 0) {
            packet->stage = packet->next;
            packet->next = 0;
        }
        if (packet->current + 1 >= packet->stage_count) {
            packet->next = (StatusStage64 *)Unk_0064cdd0(10);
        } else {
            packet->current++;
            packet->next = (StatusStage64 *)Unk_0064cdd0(packet->stage_types[packet->current + 1]);
        }
    }
    StatusStage_Reset64(packet->stage);
    packet->flags &= ~2;
    g_unk00ad1884 = 0;
    if ((packet->stage != 0 && packet->stage->type == 11) || packet->stage->type == 10) {
        ResetRumble((RUMBLE_PACKET_RESOURCE *)packet->rumble0);
        ResetRumble((RUMBLE_PACKET_RESOURCE *)packet->rumble1);
    }
    if (packet->stage != 0 && packet->stage->type == 11) {
        ReCalculateCompletionPoints();
    }
}

i32 Unk_AddBrickEntry(char *obj, i16 val) {
    i32 n = g_unk00ad12a8;
    if (n < 16) {
        *(i16 *)(obj + n * 2 + 0x16c) = val;
        g_unk00ad12a8 = n + 1;
    }
    AddToGoldBricks();
    return 1;
}

void Unk_ResetObj(Unk0064d220Obj *o) {
    int f0 = o->f0;
    int f4 = o->f4;
    int f8 = o->f8;

    struct {
        int f10, f14, f18, f1c;
        f32 f74;
    } s;

    s.f74 = o->f74;
    s.f10 = o->f10;
    s.f14 = o->f14;
    s.f18 = o->f18;
    s.f1c = o->f1c;
    void (*cb)(Unk0064d220Obj *) = o->cb;
    if (cb != 0) {
        cb(o);
    }
    memset(o, 0, 0x190);
    o->f74 = s.f74;
    o->f8 = f8;
    o->f10 = s.f10;
    o->cb = cb;
    o->f0 = f0;
    o->f4 = f4;
    o->f14 = s.f14;
    o->f18 = s.f18;
    o->f1c = s.f1c;
}

int FUN_008ef820(u8 *p) {
    int n = 0;
    if (Area_PlayerIDList[0] != -1) {
        i16 *src = Area_PlayerIDList;
        for (; *src != -1; src++) {
            if (n >= 7) {
                break;
            }
            i32 id = *src;
            int k = 0;
            if (n > 0) {
                for (; k < n; k++) {
                    if (g_unk00ad1260[k] == id) {
                        break;
                    }
                }
            }
            if (k == n) {
                if (Game_CharacterSave == 0 || (Game_CharacterSave[id] & 1) == 0 ||
                    EpisodeObjMatchesFirst((struct EpisodeCheckObj *)p) != 0) {
                    i32 idx = InCollectList_Index(id, (CollectEntry_s *)(*(Unk0064f380Entry **)&g_unk00ad0bd8), ((u16 *)&g_unk00ad0bd8)[3]);
                    if (idx != -1) {
                        u8 *fl = (u8 *)(*(Unk0064f380Entry **)&g_unk00ad0bd8) + idx * 28 + 8;
                        if ((*fl & 4) == 0) {
                            g_unk00ad1260[n++] = (i16)id;
                            if (*fl & 8) {
                                AddToCompletionPoints(g_unk00ab08d0);
                            }
                        }
                    }
                }
            }
        }
    }
    g_unk00ad1260[n] = -1;
    if (n != 0) {
        p[p[0xf1] + 0x102] = 0x23;
        p[p[0xf1] + 0x12a] = 0;
        p[0xf1] += 1;
    }
    return n;
}

void FUN_008efe30(StatusPacket64 *packet, f32 position, i32 alpha) {
    f32 y = g_unk00966b84 * position;
    char time[256];
    char previous[256];
    char *title;
    i32 red;
    i32 green;
    if (packet->new_best != 0.0f) {
        title = g_unk00a95848 ? TTab[*g_unk00a95848] : TTab[-1];
        red = 0;
        green = 255;
    } else {
        title = g_unk00a95850 ? TTab[*g_unk00a95850] : TTab[-1];
        red = 255;
        green = 0;
    }
    {
        f32 title_y = (f64)y + (f64)0.15f;
        SmartTextEx(title, 0.0f, title_y, 1.0f, 0.7f, 0.7f, 0.7f, 0, red, green, 0, 1.7f, 1, 0, 0, (u8)alpha);
    }
    {
        f32 value = packet->new_best != 0.0f ? packet->new_best : packet->elapsed;
        Text_MakeTime(value, 1, 1, 1, time);
    }
    {
        f32 time_y = (f64)y + 0.0;
        Text3DEx(time, 0.0f, time_y, 1.0f, 0.7f, 0.7f, 0.7f, 0, 255, 255, 255, alpha);
    }
    Text_MakeTime(packet->previous_best, 1, 1, 1, time);
    NuStrCpy(previous, "(");
    NuStrCat(previous, time);
    NuStrCat(previous, ")");
    {
        f32 previous_y = (f64)y - (f64)0.15f;
        Text3DEx(previous, 0.0f, previous_y, 1.0f, 0.7f, 0.7f, 0.7f, 0, 255, 255, 255, (u8)alpha >> 1);
    }
}

void Unk_008ef4b0(Unk0064ce10Obj *obj) {
    if (obj) {
        obj->f20 = -1;
        obj->f24 = 0.0f;
        obj->f1c = 0;
        obj->f28 = 1.0f;
    }
}
