// from lb1 batman/hub_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct CustomiserOwnerView;
struct FRAME_PAD;
struct GAMECAMERA_s;
struct GIZAIMESSAGESYS_s;
struct GIZAIMESSAGE_s;
struct GIZMOSYS_s;
struct GIZMO_s;
struct GameObject_s;
class InteractiveDisplay;
struct Unk_GameObject1144;
struct CustomiserOwnerView;
struct GAMECAMERA_s;
struct GIZAIMESSAGESYS_s;
struct GIZAIMESSAGE_s;
struct GIZMOSYS_s;
struct GIZMO_s;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

typedef struct numtx_s {
    f32 m00;
    f32 m01;
    f32 m02;
    f32 m03;
    f32 m10;
    f32 m11;
    f32 m12;
    f32 m13;
    f32 m20;
    f32 m21;
    f32 m22;
    f32 m23;
    f32 m30;
    f32 m31;
    f32 m32;
    f32 m33;
} NUMTX;

typedef struct nugscn_s {
    u8 pad00[0x1d4];

    struct {            // size 0xc
        u8 *data;       // 0x1d4
        u32 size;       // 0x1d8
        u32 unknown_08; // 0x1dc
    } ingest;           // 0x1d4

    u8 pad1e0[0x2c];
} NUGSCN;

struct nugscn_s;
struct nuspecial_s;

struct nuhspecial_s {
    u8 pad00[0x4];
    struct nuspecial_s *special; // 0x4
    u8 pad08[0x4];
};

struct nuspecial_s {
    u8 pad00[0x30];
    struct nuvec_s pos; // 0x30
    u8 pad3c[0xc];
    unsigned int flags; // 0x48
    u8 pad4c[0x4];
};

struct nugspline_s {
    u8 pad00[0xc];
};

struct numtx_s;
struct nuvec_s;
struct vufnt_s;
typedef struct numtx_s NUMTX;
typedef struct nuvec_s NUVEC;

typedef struct AREADATA_s {
    u8 pad00[0xc0];
    u32 flags; // 0xc0
    u8 padc4[0x4];
    u8 index; // 0xc8
    u8 padc9[0x7];
    u16 challenge_trial_time; // 0xd0
    u8 padd2[0x2];
    i16 minikit_id;   // 0xd4
    u8 episode_index; // 0xd6
    u8 area_index;    // 0xd7
} AREADATA;

typedef struct numtx_s NUMTX;

typedef struct AREASAVE_s {
    u8 pad00[0x3];
    u8 area_complete; // 0x3
    u8 pad04[0x8];
} AREASAVE_s;

struct TERRSURFACE_s {
    u8 pad00[0xc];
    f32 f0;    // 0xc
    u32 flags; // 0x10
    u8 pad14[0x4];
};

extern struct TIMER_s g_unk00a95ff0;
extern i32 lb1_var_009c5a00;
extern struct vufnt_s *QFont3DZ;
struct GAMEPAD_s;
struct nupad_s;

struct GAMEPAD_s {
    // size 0x60
    union {
        struct FRAME_PAD *bound_pad; // 0x00
        struct nupad_s *pad;         // 0x00, the same pad: what NewRumble takes
    };

    u32 buttons_held;    // 0x4
    u32 buttons_pressed; // 0x8
    u8 pad0c[0x4e];

    union { // size 0x2
        u16 runtime_flags;
        u8 b5a; // 0x5a low byte

        struct {                       // size 0x2
            u16 allocated : 1;         // 0x5a:0 (GamePad_Allocate)
            u16 : 2;                   // 0x5a:1
            u16 waggle : 1;            // 0x5a:3 (GAMEPAD_WAGGLE)
            u16 : 2;                   // 0x5a:4
            u16 magnitude_changed : 1; // 0x5a:6
            u16 : 9;                   // 0x5a:7
        };
    }; // 0x5a

    u8 pad5c[0x4];
};

extern GAMEPAD_s GamePad[64];
struct menu_s;

typedef struct menu_s {
    u8 pad00[0x40];
    u32 buttons_held;    // 0x40
    u32 buttons_pressed; // 0x44
    u8 pad48[0x98];
} MENU;

struct TIMER_s {
    // size 0x10
    union {
        struct {
            f32 time_elapsed;             // 0x00
            f32 last_time_elapsed;        // 0x04
            f32 time_elapsed_mod_seconds; // 0x08
        };

        nuvec_s elapsed_components; // 0x00
    };

    u8 pad0c[0x4];
};

typedef struct TIMER_s TIMER;
extern TIMER_s GameTimer;

typedef struct nupad_s {
    u8 pad00[0xa4];
} NUPAD;

i32 NuStrCpy(char *dst, const char *src);
extern "C" i32 NuSPrintf(char *dest, const char *format, ...);
extern "C" f32 FUN_00523240(f32 f);
float NuFmod(float a, float b);

static f32 FUN_00523400(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

static f32 NuCosApprox(i32 angle) {
    return FUN_00523400(angle + 0x4000);
}

extern "C" struct numtx_s vumtx_identity;

static void NuMtxSetRotationXInline(f32 *m, i32 a) {
    f32 *id = (f32 *)&vumtx_identity;
    f32 c = NuCosApprox(a);
    f32 s = FUN_00523400(a);
    m[0] = id[0];
    m[1] = id[1];
    m[2] = id[2];
    m[3] = id[3];
    m[4] = 0.0f;
    m[5] = c;
    m[6] = s;
    m[7] = 0.0f;
    m[8] = 0.0f;
    m[9] = -s;
    m[10] = c;
    m[11] = 0.0f;
    m[12] = id[12];
    m[13] = id[13];
    m[14] = id[14];
    m[15] = id[15];
}

static void NuMtxSetRotationYInline(f32 *m, i32 a) {
    f32 *id = (f32 *)&vumtx_identity;
    f32 c = NuCosApprox(a);
    f32 s = FUN_00523400(a);
    m[0] = c;
    m[1] = 0.0f;
    m[2] = -s;
    m[3] = 0.0f;
    m[4] = id[4];
    m[5] = id[5];
    m[6] = id[6];
    m[7] = id[7];
    m[8] = s;
    m[9] = 0.0f;
    m[11] = 0.0f;
    m[10] = c;
    m[12] = id[12];
    m[13] = id[13];
    m[14] = id[14];
    m[15] = id[15];
}

static void FUN_005239f0(f32 *m, i32 a) {
    f32 cosx = NuCosApprox(a);
    f32 sinx = FUN_00523400(a);
    f32 m01 = m[1];
    f32 m11 = m[5];
    f32 m21 = m[9];
    f32 m31 = m[13];

    m[1] = -(m[2] * sinx) + m01 * cosx;
    m[2] = m01 * sinx + m[2] * cosx;
    m[5] = m11 * cosx - m[6] * sinx;
    m[6] = m11 * sinx + m[6] * cosx;
    m[9] = m21 * cosx - m[10] * sinx;
    m[10] = m21 * sinx + m[10] * cosx;
    m[13] = m31 * cosx - m[14] * sinx;
    m[14] = m31 * sinx + m[14] * cosx;
}

static void FUN_00523af0(f32 *m, i32 a) {
    f32 cosx = NuCosApprox(a);
    f32 sinx = FUN_00523400(a);
    f32 m00 = m[0];
    f32 m10 = m[4];
    f32 m20 = m[8];
    f32 m30 = m[12];

    m[0] = m00 * cosx + m[2] * sinx;
    m[2] = m[2] * cosx - m00 * sinx;
    m[4] = m10 * cosx + m[6] * sinx;
    m[6] = m[6] * cosx - m10 * sinx;
    m[8] = m20 * cosx + m[10] * sinx;
    m[10] = m[10] * cosx - m20 * sinx;
    m[12] = m30 * cosx + m[14] * sinx;
    m[14] = m[14] * cosx - m30 * sinx;
}

static void FUN_00523bf0(f32 *m, i32 a) {
    f32 cosx = NuCosApprox(a);
    f32 sinx = FUN_00523400(a);
    f32 m00 = m[0];
    f32 m10 = m[4];
    f32 m20 = m[8];
    f32 m30 = m[12];

    m[0] = -(m[1] * sinx) + m00 * cosx;
    m[1] = m00 * sinx + m[1] * cosx;
    m[4] = m10 * cosx - m[5] * sinx;
    m[5] = m10 * sinx + m[5] * cosx;
    m[8] = m20 * cosx - m[9] * sinx;
    m[9] = m20 * sinx + m[9] * cosx;
    m[12] = m30 * cosx - m[13] * sinx;
    m[13] = m30 * sinx + m[13] * cosx;
}

void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);
void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right);
void NuMtxSetRotationX(NUMTX *m, i32 a);
void NuMtxSetRotationY(NUMTX *m, i32 a);
void NuMtxTranslate(NUMTX *m, NUVEC *v);
void NuMtxRotateY(NUMTX *m, i32 a);
void NuMtxPreRotateZ(NUMTX *m, i32 a);
int qrand(void);

typedef struct LEVELDATA_s {
    u8 pad00[0x60];
    i16 name_id; // 0x60
    i16 index;   // 0x62
    u32 flags;   // 0x64
    u8 pad68[0x43];
    i8 area_index; // 0xab
    u8 padac[0xa4];
} LEVELDATA;

struct LEVEL_OBJECT_RUNTIME_s {
    nuhspecial_s special; // 0x0
    u8 pad0c[0x4];
};

struct WORLDINFO_s {
    u8 pad00[0x128];
    i32 area_index; // 0x128
    u8 pad12c[0x4];
    struct LEVELDATA_s *current_level; // 0x130
    struct AREADATA_s *area;           // 0x134
    u8 pad138[0x21c];
    nugscn_s *current_gscn; // 0x184
    u8 pad188[0x1b4];
    void *rtl_set; // 0x33c
    u8 pad340[0xc];
    LEVEL_OBJECT_RUNTIME_s *lev_objs; // 0x34c
    u8 pad350[0x4];
    GIZMOSYS_s *gizmo_sys; // 0x354
    u8 pad358[0x5070];
};

extern WORLDINFO_s *WORLD;
extern GAMECAMERA_s *GameCam;
GIZMO_s *GizmoFindByName(GIZMOSYS_s *sys, i32 type_id, char *name);

extern "C" GIZAIMESSAGE_s *CheckGizAIMessage(GIZAIMESSAGESYS_s *sys, char const *name, GIZAIMESSAGE_s *out);

struct HubCursorIcon {
    u8 pad00[0x14];
    f32 grid_x; // 0x14
    f32 grid_y; // 0x18
};

struct HubCursorCollection {
    HubCursorIcon *list; // 0x0
    u8 pad04[0x2];
    u16 count; // 0x6
    u8 pad08[0x8];
    f32 scale; // 0x10
};

struct HubMkLevel {
    u8 pad00[0x62];
    i16 id; // 0x62
};

struct APICHARACTERMODELLIST {
    // size 0x4
    i16 model_id;
    u8 pad02[0x2];
};

struct Unk009c96b4 {
    u8 pad00[0x30];
    f32 f28; // 0x28
};

struct HubUpdateView9114 {
    u8 pad00[0x28];
    f32 f28; // 0x28
};

extern const f64 g_unk00851338 = 2000000.0;
extern const f32 g_unk008513fc = 4.0f;
extern f32 HubEpisodeTitleY;
extern f32 HubEpisodeTitleSize;
extern f32 HubEpisodeSubtitleY;
extern f32 HubEpisodeSubtitleSize;
extern u8 HubEpisodeRed;
extern u8 HubEpisodeGreen;
extern nuvec_s g_unk00e05b84;
extern f32 g_unk00ecbfa4;
extern f32 g_unk00e05b90;
extern f32 HubTrueJediLabelOffset;
extern f32 HubTrueJediLabelScale;
extern f32 HubTrueJediLabelWidth;
extern u8 HubTrueJediLabelRed;
extern u8 HubTrueJediLabelGreen;
extern u8 HubTrueJediLabelBlue;
extern i32 HubTrueJediTypeAlpha;
extern nuvec_s g_unk00e05bb8;
extern f32 HubMiniKitViewerBaseY;
extern f32 HubMiniKitViewerStep;
extern f32 HubMiniKitViewerReflectY;
extern f32 g_unk00e05be8;
extern f32 g_unk00e05bf0;
extern nuvec_s g_unk00e05bf4;
extern f32 g_unk00e066a8;
extern f32 g_unk00e066c4[6];
extern f32 *HubAreaPanelX;
extern i32 g_unk00e066ec;
extern f32 g_unk00e066f0;
extern u32 g_unk00e066f4;
extern u32 g_unk00e066f8;
extern f32 g_unk00f0cb0c;
extern f32 HubMiniKitPanelTime;
extern f32 g_unk00f0cb48;
extern f32 g_unk00f0cb10;
extern i32 HubMiniKitArea;
extern HubUpdateView9114 *g_unk00f0cb84;
extern i32 HubEpisode;
extern i32 g_unk00f0c324[2];
extern i32 lb1_var_009c9124;
extern f32 g_unk00f0cb50;
extern i32 g_unk009c9130;
extern f32 HubStatsTime;
extern i32 fpcount;
extern APICHARACTERMODELLIST fplist[329];
extern i32 lb1_var_009c96b0;
extern Unk009c96b4 *g_unk00f0cb88;
extern f32 lb1_var_009c96b8[2];
extern u8 HubEpisodeBlue;
extern f32 g_unk00f0cb98;
extern f32 g_unk00f0cb9c;
extern i32 g_unk00f0cba8;
extern f32 g_unk00f0cbac;
extern i32 g_unk009c96f4;
extern f32 g_unk00f0cbb4;
extern f32 g_unk00f0cbb8;
extern i32 g_unk00f0cbbc;
extern i32 g_unk00f0cbc0;
extern i32 g_unk00f0cbc4;
extern void (*lb1_var_009c970c)(WORLDINFO_s *world);
extern f32 *g_unk00f0cbd4;
extern u16 HubIconWibbleAngle[4];
extern f32 HubIconWibbleTime[4];
extern i32 g_unk00f0cc08;
extern u8 g_unk00f0cc14;
static f32 FUN_00523400(i32 angle);
static f32 NuCosApprox(i32 angle);
static void NuMtxSetRotationXInline(f32 *m, i32 a);
static void NuMtxSetRotationYInline(f32 *m, i32 a);
static void FUN_005239f0(f32 *m, i32 a);
static void FUN_00523af0(f32 *m, i32 a);
static void FUN_00523bf0(f32 *m, i32 a);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
struct LEVELDATA_s;
extern LEVELDATA_s *LDataList;
extern AREADATA_s *ADataList;
struct EDATA_s;
extern EDATA_s *EDataList;
typedef struct LEVELDATA_s LEVELDATA;
extern char *PrevLevelData;
extern i32 Arcade;
i32 GetMenuID();
struct HUBAREAINFO_s;
struct CHARACTERDATA;
extern CHARACTERDATA *CDataList;

int Collection_Got(int, int);
typedef i32 (*Collection_Got_fn)(i32 id);

void MenuReset(void);

struct HubSpecialView {
    u8 pad00[0x70];
    u8 count; // 0x70
    u8 pad71[0x3];
};

extern "C" void NuSpecialSetVisibility(void *special, i32 visible);
struct GAMESAVE_s;
extern GAMESAVE_s *Game_;
extern GIZMO_s *g_unk00f0eea0[12];
struct AREADATA_s;
struct COLLECTION_s;
COLLECTION_s *VehicleArea_GetCollection(AREADATA_s *area);

struct Unk49b2e0Inner {
    i16 f0; // 0x0
    u8 pad02[0x1a];
    i16 f1c; // 0x1c
};

struct Unk49b2e0Area {
    Unk49b2e0Inner *f0; // 0x0
    u8 pad04[0x12];
    u8 f16; // 0x16
    u8 pad17;
};

extern COLLECTION_s g_unk00f07fb0;
extern i32 hub_new_level;

extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha);

extern char **TTab;
extern i16 lb1_var_009cd8d8;
extern i16 lb1_var_009cd8dc;
extern i32 g_unk01059cb0;
extern u8 MissionPacket[];
extern u8 *const pMissionPacket1;
extern u8 MissionPacket[4];
void PlaySfx(char *name, struct nuvec_s *position);

struct HubCollectionView {
    // size 0x18, a COLLECTION_s
    void *list;
    u8 pad04[0x2];
    u16 count; // 0x6
    u8 pad08[0x10];
};

extern HubCollectionView MiniKitCollection;
extern APICHARACTERMODELLIST FreePlayModelList[50];
extern i32 FreePlayModelCount;
extern i32 FreePlayResidentCount;
extern i32 FreePlayBonusCount;
extern i16 PlayerList[8];
i32 InCollectList_Index(i32 id, struct CollectEntry_s *list, i32 count);
void MakeFreePlayModelList(i32 first, i32 second, i32 area, i32 a, i32 b);

struct HubFreeLevel {
    u8 pad00[0xab];
    i8 area_index; // 0xab
    u8 padac[0xa4];
};

struct HubFreeArea {
    u8 pad00[0x7c];
    u32 flags; // 0x7c
    u8 pad80[0x3c];
    u8 pad_bc[0x76c];
};

struct HubFreeChar {
    u8 pad00[0x4];
    u32 model_flags; // 0x4
    u8 pad08[0x40];
};

static void Hub_MakeFreePlayList(i32 first_model, i32 second_model) {
    fpcount = 0;
    const i32 area = ((HubFreeLevel *)LDataList)[hub_new_level].area_index;
    MakeFreePlayModelList(first_model, second_model, area, -1, 1);
    if ((((HubFreeArea *)(char *)ADataList)[area].flags & 5) == 5) {
        for (i32 index = 0; index < FreePlayModelCount; ++index) {
            const i32 model = FreePlayModelList[index].model_id;
            if ((((HubFreeChar *)CDataList)[model].model_flags & 0x4000000) == 0 ||
                InCollectList_Index(model, (struct CollectEntry_s *)MiniKitCollection.list, MiniKitCollection.count) == -1 ||
                model == PlayerList[0] || model == PlayerList[1] || ((Collection_Got_fn)Collection_Got)(model) == 0) {
                continue;
            }
            fplist[fpcount++] = FreePlayModelList[index];
        }
    } else {
        const i32 count = FreePlayResidentCount + FreePlayBonusCount;
        for (i32 offset = 0; offset < count; ++offset) {
            const i32 index = offset + 2;
            const i32 model = FreePlayModelList[index].model_id;
            if (model == -1) {
                break;
            }
            if (area != -1) {
                if ((((HubFreeArea *)(char *)ADataList)[area].flags & 1) != 0) {
                    if ((((HubFreeChar *)CDataList)[model].model_flags & 0x2000) == 0) {
                        continue;
                    }
                } else if ((((HubFreeChar *)CDataList)[model].model_flags & 0x2000) != 0) {
                    continue;
                }
            }
            if (((Collection_Got_fn)Collection_Got)(model) != 0) {
                fplist[fpcount++] = FreePlayModelList[index];
            }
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
}

typedef struct HUBAREAINFO_s HUBAREAINFO;
HUBAREAINFO *HubAreaInfo_FindFromAreaIndex(i32 index);

struct Customiser {
    static void LoadAll(WORLDINFO_s *);
    static void Draw3D();
};

extern f32 FRAMETIME;
typedef struct LEVELDATA_s LEVELDATA;
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
float SeekLinearF(float current, float target, float step);
extern i16 HubFreePlayModel[2];
extern u32 lb1_var_0095f778;
extern u32 g_unk00ec6414;
extern f32 g_unk0105d464[2];
extern f32 g_unk0105d45c[2];
extern f32 g_unk0105d454[2];
extern f32 g_unk0105d44c[2];
struct nuhspecial_s;

void FUN_00810df0(int, struct IconDrawName *, float, float, float, float, int, float, float, int, struct nuhspecial_s *, int);
typedef void (*FUN_00810df0_fn)(i32 id, Unk_GameObject1144 *name, f32 x, f32 y, f32 z, f32 scale, i32 special_index, f32 alpha_a,
                                f32 alpha_b, i32 draw_icon, nuhspecial_s *special);

struct OPTIONSSAVE_s;
extern "C" OPTIONSSAVE_s *Game_OptionsSave;
extern f32 MissionPlayerIconSize;

void HubDrawIconCursors(HubCursorCollection *collection, i32 active_cursors, f32 alpha, f32 scale) {
    if (alpha <= 0.0f || scale < -0.0f) {
        return;
    }
    f32 z = 0.0f;
    for (i32 player = 1; player >= 0; --player) {
        const i32 wibble = player << 1;
        i32 model = HubFreePlayModel[player];
        i32 index = InCollectList_Index(model, (CollectEntry_s *)collection->list, collection->count);
        if (index == -1) {
            continue;
        }
        if (!((Collection_Got_fn)Collection_Got)(model)) {
            model = -1;
        }
        const i32 frame = player != 0 ? 0x84 : 0x85;
        if (active_cursors != 0 && ((u8 *)MissionPacket)[player] != 0) {
            z = (f32)(z - 0.0024999999441206455);
            f32 size = g_unk00e05be8;
            f32 amount;
            if ((u8 *)Game_OptionsSave != NULL && ((u8 *)Game_OptionsSave)[0xc] != 0) {
                size = (f32)(size * 0.875);
            }
            size = (f32)(size * (collection->scale / 0.675000011920929));
            if (lb1_var_009c96b8[player] > 0.0f) {
                amount = lb1_var_009c96b8[player] / g_unk00e066a8;
                if (g_unk00f0c324[player] == 0) {
                    amount = 1.0f - amount;
                }
                size = (f32)(size * (1.0 - (FUN_00523400(0x4000 - (i32)(amount * -32768.0)) + 1.0) * 0.5));
            } else if (g_unk00f0c324[player] != 0) {
                size = 0.0f;
            }
            size *= scale;
            if (size > 0.0f) {
                amount = (f32)((collection->scale / 0.675000011920929) * (f64)0.01f);
                ((FUN_00810df0_fn)FUN_00810df0)(model, NULL,
                                                collection->list[index].grid_x + amount * FUN_00523400(HubIconWibbleAngle[wibble]),
                                                collection->list[index].grid_y + amount * FUN_00523400(HubIconWibbleAngle[wibble + 1]), z,
                                                size, frame, alpha, alpha, 1, NULL);
            }
        } else {
            ((FUN_00810df0_fn)FUN_00810df0)(model, NULL, collection->list[index].grid_x, collection->list[index].grid_y, 0.0f,
                                            collection->scale * MissionPlayerIconSize * scale, frame, alpha, alpha, 1, NULL);
        }
    }
}

struct MINIKIT;

struct HubMkWorld {
    u8 pad00[0x130];
    HubMkLevel *current_level; // 0x130
    u8 pad134[0xdc];
    MINIKIT **minikits; // 0x210
    u8 pad214[0x140];
    void *gizmo_sys; // 0x354
    u8 pad358[0xe0];
    f32 *area_entries; // 0x438
    u8 pad43c[0x27b8];
};

extern i32 AREACOUNT;
extern u8 LevLock[16];
extern f32 g_unk00ecfb28;
i32 NuAtan2D(f32 dx, f32 dy);

f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 flags);

extern "C" i32 ShadowInfo(void);
extern "C" void *GizmoGetPos(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo);

struct HubAreaBox {
    u8 pad00[0x10];
    f32 a10; // 0x10
    u8 pad14[0x4];
    f32 a18; // 0x18
    f32 a1c; // 0x1c
    u8 pad20[0x4];
    f32 a24; // 0x24
};

struct HubAreaBoxRef {
    HubAreaBox *box;
};

struct HubPosHolder {
    u8 pad00[0x8];
    f32 *pos; // 0x8
};

struct HubAreaEnt {
    f32 x, y, z;                                // 0x0
    f32 f0c, f10;                               // 0xc
    i32 r14, r18, r1c, r20, r24, r28, r2c, r30; // 0x14
    i16 ang;                                    // 0x34
    i16 s36, s38, s3a;                          // 0x36
    u8 b3c, b3d;                                // 0x3c
    i8 shadow;                                  // 0x3e
    u8 pad3f[0x2d];
    f32 f6c, f70, f74, f78; // 0x6c
    u8 pad7c[0x4];
};

struct HubAreaInfo95f40 {
    u8 pad00[0x38];
    HubAreaBoxRef *gizmo; // 0x38
    HubPosHolder *holder; // 0x3c
};

void FUN_005266c0(HubMkWorld *w) {
    HubAreaEnt *e = (HubAreaEnt *)w->area_entries;
    i32 i;
    if (e != 0 && (i = 0, 0 < AREACOUNT)) {
        do {
            HubAreaInfo95f40 *info = (HubAreaInfo95f40 *)HubAreaInfo_FindFromAreaIndex(i);
            u32 *p;
            i32 ang;
            f32 h;
            e->y = 2000000.0f;
            e->f0c = 0.0f;
            e->f10 = 0.0f;
            e->shadow = -1;
            if (info != 0 && info->gizmo != 0) {
                HubAreaBox *b = info->gizmo->box;
                ang = NuAtan2D(b->a1c - b->a10, b->a24 - b->a18) + 0x8000;
            } else {
                ang = qrand();
            }
            e->ang = (i16)ang;
            if (g_unk009c9130 == 0 && info != 0) {
                if (info->gizmo != 0) {
                    p = (u32 *)GizmoGetPos((GIZMOSYS_s *)w->gizmo_sys, (GIZMO_s *)info->gizmo);
                    if (p != 0) {
                        ((u32 *)e)[0] = p[0];
                        ((u32 *)e)[1] = p[1];
                        ((u32 *)e)[2] = p[2];
                    }
                } else if (info->holder != 0) {
                    p = (u32 *)(info->holder->pos + 3);
                    ((u32 *)e)[0] = p[0];
                    ((u32 *)e)[1] = p[1];
                    ((u32 *)e)[2] = p[2];
                }
            }
            h = GameShadow(0, (nuvec_s *)e, 5.0f, -1);
            if (h != g_unk00851338) {
                e->y = h;
                e->shadow = (i8)ShadowInfo();
                if (e->shadow < 0 || e->shadow >= 0x1c) {
                    e->shadow = -1;
                }
            }
            e->r14 = qrand();
            e->r1c = qrand();
            e->r24 = qrand();
            e->r2c = qrand();
            e->r18 = (i32)((f32)qrand() * (1.0f / 65535.0f) * 5461.0 + 5461.0);
            e->r20 = (i32)((f32)qrand() * (1.0f / 65535.0f) * 5461.0 + 5461.0);
            e->r28 = (i32)((f32)qrand() * (1.0f / 65535.0f) * 5461.0 + 5461.0);
            e->r30 = (i32)((f32)qrand() * (1.0f / 65535.0f) * 10922.0 + 10922.0);
            e->f74 = 0.0f;
            e->f6c = 0.0f;
            e->f78 = 0.0f;
            e->s3a = e->ang;
            e->f70 = 0.0f;
            e->s36 = 0;
            e->s38 = 0;
            e->b3d = 0;
            e->b3c = 0;
            i++;
            e++;
        } while (i < AREACOUNT);
    }
}

struct HubMiniKit {
    nuvec_s position;      // 0x0
    f32 scale;             // 0xc
    f32 scale_target;      // 0x10
    i32 phase_x;           // 0x14
    i32 rate_x;            // 0x18
    i32 phase_y;           // 0x1c
    i32 rate_y;            // 0x20
    i32 phase_z;           // 0x24
    i32 rate_z;            // 0x28
    i32 phase_rotation;    // 0x2c
    i32 rate_rotation;     // 0x30
    u16 rotation;          // 0x34
    u16 rotation_velocity; // 0x36
    u16 tilt;              // 0x38
    u16 target_rotation;   // 0x3a
    u8 displayed_count;    // 0x3c
    u8 target_count;       // 0x3d
    i8 shadow_surface;     // 0x3e
    u8 pad3f;
    nuvec_s center; // 0x40
    nuvec_s min;    // 0x4c
    nuvec_s max;    // 0x58
    f32 radius;     // 0x64
    f32 height;     // 0x68
    f32 offset_x;   // 0x6c
    f32 offset_z;   // 0x70
    f32 velocity_x; // 0x74
    f32 velocity_z; // 0x78
    f32 glow;       // 0x7c
};

static i32 FUN_00526990(i32 idx, HubMkWorld *w) {
    const i32 id = *(i16 *)((char *)ADataList + idx * 0x828 + 0xd4);
    if (id == -1 || w->area_entries == 0) {
        return 0;
    }
    HubMiniKit *kit = &((HubMiniKit *)w->area_entries)[idx];
    HUBAREAINFO *info = HubAreaInfo_FindFromAreaIndex(idx);
    const f32 bottom = *(f32 *)((char *)CDataList + id * 0x48 + 0x38);
    const f32 top = *(f32 *)((char *)CDataList + id * 0x48 + 0x3c);
    const f32 radius = *(f32 *)((char *)CDataList + id * 0x48 + 0x34);
    kit->radius = radius;
    const f32 height = (top - bottom) / (radius * 2.0);
    kit->height = height;
    kit->center.x = kit->offset_x + kit->position.x;
    kit->center.z = kit->offset_z + kit->position.z;
    kit->center.y = (top + bottom) * 0.5 + kit->position.y;
    const f32 scale = kit->scale;
    kit->center.y += (1.0 - (FUN_00523400(0x4000 - (i32)(scale * -32768.0)) + 1.0) * 0.5) * g_unk00ecfb28;
    kit->center.y += FUN_00523400(kit->phase_rotation) * 0.025f * scale;
    kit->center.y += info ? *(f32 *)((char *)info + 0x14) : 0.0f;
    kit->min.x = kit->center.x - radius;
    kit->max.x = kit->center.x + radius;
    kit->min.y = kit->center.y - height * radius;
    kit->max.y = kit->center.y + height * radius;
    kit->min.z = kit->center.z - radius;
    kit->max.z = kit->center.z + radius;
    return 1;
}

void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);

void FUN_004e5f60(f32 x, f32 y, i32 w, i32 h, f32 a, f32 b, f32 c, u16 d);
extern f32 g_unk00ecfafc;
extern f32 g_unk00ecfb00;
extern f32 g_unk00ecfb04;
extern f32 g_unk00ecfaf8;
extern TIMER g_unk00a95ff0;

i32 DrawPanel3DObjectNoAlpha(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y, f32 scale_z, u16 rotate_x, u16 rotate_y, u16 rotate_z,
                             nuhspecial_s *special, i32 rotate_order);

static void Hub_DrawMiniKitCount(i32 count, f32 x, f32 y, i32 total, f32 alpha) {
    char buf[128];
    u16 ang;
    f32 v;
    const i32 idx = g_unk00f0cc08 != 0 ? 0xb1 : 0xad;
    g_unk00f0cc08 = 0;
    if (total == 1) {
        NuStrCpy(buf, count == total ? "$" : "X");
    } else {
        sprintf(buf, "%i/%i", count, total);
    }
    Text3DEx(buf, x, y, 1.0f, g_unk00ecfb00 * g_unk00ecbfa4, g_unk00ecfb00, g_unk00ecfb00, 0, 0xff, 0, 0x7f, (u8)(i32)(alpha * 128.0));
    ang = (u16)(i32)((f64)NuFmod(g_unk00a95ff0.time_elapsed, g_unk008513fc) * 0.25 * 65536.0);
    v = FUN_00523400((i32)(alpha * 16384.0)) * g_unk00ecfaf8;
    DrawPanel3DObjectNoAlpha(x, g_unk00ecfafc + y - g_unk00ecfb04, 1.0f, v, v, v, (u16)(i32)(FUN_00523400(ang * 2) * 1820.0), ang, 0,
                             (nuhspecial_s *)((char *)WORLD->lev_objs + idx * 16), 2);
    if (idx == 0xad) {
        char *p = (char *)WORLD->lev_objs;
        if (*(u8 *)(p + 0xaee) != 0) {
            DrawPanel3DObjectNoAlpha(x, g_unk00ecfafc + y - g_unk00ecfb04, 1.0f, v, v, v, 0, 0,
                                     (u16)(i32)((f64)(NuFmod(*(f32 *)&GameTimer, 15.0f)) / 15.0 * -65536.0), (nuhspecial_s *)(p + 0xae0),
                                     2);
        }
        p = (char *)WORLD->lev_objs;
        if (*(u8 *)(p + 0xafe) != 0) {
            DrawPanel3DObjectNoAlpha(x, g_unk00ecfafc + y - g_unk00ecfb04, 1.0f, v, v, v, 0, 0,
                                     (u16)(i32)((f64)(NuFmod(*(f32 *)&GameTimer, 15.0f)) / 15.0 * 65536.0), (nuhspecial_s *)(p + 0xaf0), 2);
        }
    }
}

void Hub_DrawImportantBrick(i32 object, f32 x, f32 y, f32 alpha, i32 count, i32 total);

struct WORLDINFO_s;

class InteractiveDisplayManager {
  public:
    InteractiveDisplayManager();
    static void AddDisplay(InteractiveDisplay *display);
    static void InitializeLevel(WORLDINFO_s *world);
    static void ActivateLevel(WORLDINFO_s *world);
    static void DumpLevel(WORLDINFO_s *world);
    void UpdateInputs();
    void UpdateInternal(f32 dt);
    static InteractiveDisplay *GetTransitioningDisplay();
    static InteractiveDisplay *GetCameraTarget();
    void UpdateCamera_Internal(nuvec_s &pos, nuvec_s &target);
    static InteractiveDisplay *IsDisplayOfClassInteractiveMode(char const *name);
    static i32 NumDisplaysOfClassRegistered(char const *name);
    static InteractiveDisplay *GetDisplayOfClass(char const *name, i32 index);
    static InteractiveDisplay *IsDisplayOfClassPresent(char const *name);
    static void Render(i32 scene);
    static void InitializePerm(variptr_u *buf, variptr_u *end);
    static InteractiveDisplay *IsDisplayOfClassRegistered(char const *name);

    // Defined in credits_unk.cpp.
    static InteractiveDisplayManager m_oSingleton;

    InteractiveDisplay *displays[16]; // 0x00
    i32 count;                        // 0x40
    f32 time;                         // 0x44
    f32 f48;                          // 0x48
    f32 f4c;                          // 0x4c
    f32 f50;                          // 0x50
    i32 i54;                          // 0x54, confirm pressed
    i32 i58;                          // 0x58, cancel pressed
    i32 level_load_render;            // 0x5c
    i32 i60;                          // 0x60
};

extern i16 lb1_var_009cd728;
extern i32 g_unk01059c58;
extern i32 GOLDBRICKPOINTS;
extern i32 EpGoldBrickCount;
extern i32 EpGoldBrickTotal;
extern i32 EpCharKitCount;
extern i32 EpCharKitTotal;
i32 Episode_CountOpenAreas(i32 episode, i32 area);

void FUN_00528c50(f32 phase, i32 area_index, i32 flag) {
    if (InteractiveDisplayManager::IsDisplayOfClassPresent("WorldMap")) {
        return;
    }
    char *area = (char *)ADataList + area_index * 0x828;
    const i32 alpha = (i32)(phase * 128.0);
    SmartTextEx(TTab[*(i16 *)(area + 0x78)], 0.0f, HubEpisodeSubtitleY, 1.0f, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize,
                HubEpisodeSubtitleSize, 0, HubEpisodeRed, HubEpisodeGreen, HubEpisodeBlue, 1.7f, 1, NULL, 0, alpha);
    if (*(u8 *)((char *)Game_ + area_index * 12 + 0x77db) != 0 && (*(u8 *)(area + 0xc0) & 4) == 0) {
        char text[128];
        f32 x;
        Episode_CountOpenAreas(*(i8 *)(area + 0x8e), area_index);
        if ((*(u8 *)(area + 0xc0) & 0x10) != 0) {
            if (g_unk01059c58 != 0) {
                x = HubAreaPanelX[1];
                if (x > -99.0f) {
                    FUN_004e5f60(x, HubEpisodeTitleY + g_unk00ecfafc - g_unk00ecfb04, 100, 100, FUN_00523400((i32)(16384.0 * phase)), 1.0f,
                                 1.0f, 0);
                    NuStrCpy(text, *(u8 *)((char *)Game_ + area_index * 12 + 0x77d8) != 0 ? "$" : "X");
                    Text3DEx(text, x, HubEpisodeTitleY, 1.0f, g_unk00ecfb00, g_unk00ecfb00, g_unk00ecfb00, 0, 0xff, 0, 0x7f, alpha);
                    SmartTextEx(TTab[lb1_var_009cd8d8], x, HubTrueJediLabelOffset + HubEpisodeTitleY, 1.0f, HubTrueJediLabelScale,
                                HubTrueJediLabelScale, HubTrueJediLabelScale, 0, HubTrueJediLabelRed, HubTrueJediLabelGreen,
                                HubTrueJediLabelBlue, HubTrueJediLabelWidth, 1, NULL, 0, (i32)((f32)HubTrueJediTypeAlpha * phase));
                }
                x = HubAreaPanelX[4];
                if (x > -99.0f) {
                    FUN_004e5f60(x, HubEpisodeTitleY + g_unk00ecfafc - g_unk00ecfb04, 100, 100, FUN_00523400((i32)(16384.0 * phase)), 1.0f,
                                 1.0f, 0);
                    NuStrCpy(text, *(u8 *)((char *)Game_ + area_index * 12 + 0x77d9) != 0 ? "$" : "X");
                    Text3DEx(text, x, HubEpisodeTitleY, 1.0f, g_unk00ecfb00, g_unk00ecfb00, g_unk00ecfb00, 0, 0xff, 0, 0x7f, alpha);
                    SmartTextEx(TTab[lb1_var_009cd8dc], x, HubTrueJediLabelOffset + HubEpisodeTitleY, 1.0f, HubTrueJediLabelScale,
                                HubTrueJediLabelScale, HubTrueJediLabelScale, 0, HubTrueJediLabelRed, HubTrueJediLabelGreen,
                                HubTrueJediLabelBlue, HubTrueJediLabelWidth, 1, NULL, 0, (i32)((f32)HubTrueJediTypeAlpha * phase));
                }
            } else {
                x = HubAreaPanelX[1];
                if (x > -99.0f) {
                    FUN_004e5f60(x, HubEpisodeTitleY + g_unk00ecfafc - g_unk00ecfb04, 100, 100, FUN_00523400((i32)(16384.0 * phase)), 1.0f,
                                 1.0f, 0);
                    NuStrCpy(text, *(u8 *)((char *)Game_ + area_index * 12 + 0x77d8) != 0 ||
                                           *(u8 *)((char *)Game_ + area_index * 12 + 0x77d9) != 0
                                       ? "$"
                                       : "X");
                    Text3DEx(text, x, HubEpisodeTitleY, 1.0f, g_unk00ecfb00, g_unk00ecfb00, g_unk00ecfb00, 0, 0xff, 0, 0x7f,
                             (u8)(phase * 128.0));
                }
            }
            x = HubAreaPanelX[0];
            if (x > -99.0f) {
                Hub_DrawMiniKitCount(*(u8 *)((char *)Game_ + area_index * 12 + 0x77dd), x, HubEpisodeTitleY, 10, phase);
            }
            x = HubAreaPanelX[2];
            if (x > -99.0f) {
                Hub_DrawImportantBrick(0xb4, x, HubEpisodeTitleY, phase, *(u8 *)((char *)Game_ + area_index * 12 + 0x77df) & 1, 1);
            }
        }
        if (GOLDBRICKPOINTS > 0) {
            x = HubAreaPanelX[3];
            if (x > -99.0f) {
                Hub_DrawImportantBrick(0xb5, x, HubEpisodeTitleY, phase, EpGoldBrickCount, EpGoldBrickTotal);
            }
        }
        if (g_unk01059cb0 != 0) {
            x = HubAreaPanelX[5];
            if (x > -99.0f) {
                g_unk00f0cc08 = 1;
                Hub_DrawMiniKitCount(EpCharKitCount, x, HubEpisodeTitleY, EpCharKitTotal, phase);
            }
        }
    } else if (*(i8 *)(area + 0x8f) != -1 && (*(i32 *)(area + 0xc0) & 0x14) == 0x10) {
        char text[128];
        sprintf(text, "%s %i", TTab[lb1_var_009cd728], *(i8 *)(area + 0x8f) + 1);
        SmartTextEx(text, 0.0f, HubEpisodeTitleY, 1.0f, HubEpisodeTitleSize, HubEpisodeTitleSize, HubEpisodeTitleSize, 0, HubEpisodeRed,
                    HubEpisodeGreen, HubEpisodeBlue, 1.7f, 1, NULL, 0, alpha);
    }
}

extern i16 tUNKNOWN;

static void Hub_DrawCounter(i32 cur, f32 x, f32 y, i32 max, f32 a) {
    char buf[28];
    NuSPrintf(buf, "%i/%i", cur, max);
    Text3DEx(buf, x, y, 1.0f, g_unk00ecfb00 * g_unk00ecbfa4, g_unk00ecfb00, g_unk00ecfb00, 0, 0xff, 0, 0x7f, (u8)(i32)(a * 128.0));
    FUN_004e5f60(x, g_unk00ecfafc + y - g_unk00ecfb04, 100, 0, FUN_00523400((i32)(a * 16384.0)), 1.0f, a, 0);
}

void Hub_DrawSuperBonusStats(i32 index, f32 phase) {
    char title[128];
    HubAreaInfo_FindFromAreaIndex(index);
    char *area = (char *)ADataList + index * 0x828;
    const i32 alpha = (i32)(phase * 128.0);
    f32 scale;
    char *text;
    i32 count;
    const u32 flags = *(u32 *)(area + 0xc0);
    if (flags & 0x4000) {
        count = *(u8 *)((char *)Game_ + 0x7bdc);
    } else if (flags & 0x8000) {
        count = *(u8 *)((char *)Game_ + 0x7bdd);
    } else {
        return;
    }
    if (count >= 15) {
        scale = HubEpisodeTitleSize;
        const i32 kit = *(i16 *)(area + 0x92);
        if (kit != -1 && *(i32 *)((char *)CDataList + kit * 0x48) != -1 && *(i32 *)((char *)CDataList + kit * 0x48) != tUNKNOWN) {
            SmartTextEx(TTab[*(i32 *)((char *)CDataList + kit * 0x48)], 0.0f, HubEpisodeTitleY, 1.0f, HubEpisodeSubtitleSize,
                        HubEpisodeSubtitleSize, HubEpisodeSubtitleSize, 0, HubEpisodeRed, HubEpisodeGreen, HubEpisodeBlue, 1.7f, 1, NULL, 0,
                        alpha);
        }
        sprintf(title, "(%s)", TTab[*(i16 *)(area + 0x78)]);
        text = title;
    } else if (count > 0) {
        scale = HubEpisodeSubtitleSize;
        Hub_DrawCounter(count, 0.0f, HubEpisodeTitleY, 15, phase);
        text = TTab[*(i16 *)(area + 0x78)];
    } else {
        return;
    }
    if (scale > 0.0f && text != NULL) {
        SmartTextEx(text, 0.0f, HubEpisodeSubtitleY, 1.0f, scale, scale, scale, 0, HubEpisodeRed, HubEpisodeGreen, HubEpisodeBlue, 1.7f, 1,
                    NULL, 0, alpha);
    }
}

extern f32 CoinTotalScale;
struct AREASAVE_s;
extern AREASAVE_s *Game_AreaSave;
void Hint_CancelCurrent(void);
void MakeMenuPacket();
int NuSpecialExistsFn(nuhspecial_s *sp);
extern nuhspecial_s LevHSpecial[88];
extern i32 HubLastArea;
extern f32 HubEpisodeTime;
extern i32 HubArea;
extern f32 HubAreaTime;
MENU *NewMenuBatte(i32 menu_id, i32 menu_y, i32 unused);
extern i32 COMPLETIONPOINTS;

struct EDATA_s {
    u8 pad00[0x1f84];
    i16 name_id; // 0x1f84
    i16 text_id; // 0x1f86
};

extern i32 EpCompleteCount;
extern i32 EpStoryBuildUpCount;
extern i32 EpStoryBuildUpTotal;
extern i32 EpFreePlayBuildUpCount;
extern i32 EpFreePlayBuildUpTotal;
extern i32 EpBuildUpCount;
extern i32 EpBuildUpTotal;
extern i32 EpMiniKitCount;
extern i32 EpMiniKitTotal;
extern i32 EpRedBrickCount;
extern i32 EpRedBrickTotal;

void Hub_DrawEpisodeStats(i32 index, f32 phase) {
    char text[256];
    EDATA_s *episode = &((EDATA_s *)EDataList)[index];
    const i32 alpha = (i32)(128.0 * phase);
    Episode_CountOpenAreas(index, -1);
    if (EpCompleteCount == 0) {
        if (episode->name_id != -1) {
            SmartTextEx(TTab[episode->name_id], 0.0f, HubEpisodeTitleY, 1.0f, HubEpisodeTitleSize, HubEpisodeTitleSize, HubEpisodeTitleSize,
                        0, HubEpisodeRed, HubEpisodeGreen, HubEpisodeBlue, 1.7f, 1, NULL, 0, alpha);
        }
    } else {
        if (g_unk01059c58) {
            f32 x = HubAreaPanelX[1];
            if (x > -99.0f) {
                FUN_004e5f60(x, HubEpisodeTitleY + g_unk00ecfafc - g_unk00ecfb04, 100, 100, FUN_00523400((i32)(16384.0 * phase)), 1.0f,
                             1.0f, 0);
                sprintf(text, "%i/%i", EpStoryBuildUpCount, EpStoryBuildUpTotal);
                Text3DEx(text, x, HubEpisodeTitleY, 1.0f, g_unk00ecfb00, g_unk00ecfb00, g_unk00ecfb00, 0, 0xff, 0, 0x7f, alpha);
                SmartTextEx(TTab[lb1_var_009cd8d8], x, HubTrueJediLabelOffset + HubEpisodeTitleY, 1.0f, HubTrueJediLabelScale,
                            HubTrueJediLabelScale, HubTrueJediLabelScale, 0, HubTrueJediLabelRed, HubTrueJediLabelGreen,
                            HubTrueJediLabelBlue, HubTrueJediLabelWidth, 1, NULL, 0, (i32)((f32)HubTrueJediTypeAlpha * phase));
            }
            f32 x2 = HubAreaPanelX[4];
            if (x2 > -99.0f) {
                FUN_004e5f60(x2, HubEpisodeTitleY + g_unk00ecfafc - g_unk00ecfb04, 100, 100, FUN_00523400((i32)(16384.0 * phase)), 1.0f,
                             1.0f, 0);
                sprintf(text, "%i/%i", EpFreePlayBuildUpCount, EpFreePlayBuildUpTotal);
                Text3DEx(text, x2, HubEpisodeTitleY, 1.0f, g_unk00ecfb00, g_unk00ecfb00, g_unk00ecfb00, 0, 0xff, 0, 0x7f, alpha);
                SmartTextEx(TTab[lb1_var_009cd8dc], x2, HubTrueJediLabelOffset + HubEpisodeTitleY, 1.0f, HubTrueJediLabelScale,
                            HubTrueJediLabelScale, HubTrueJediLabelScale, 0, HubTrueJediLabelRed, HubTrueJediLabelGreen,
                            HubTrueJediLabelBlue, HubTrueJediLabelWidth, 1, NULL, 0, (i32)((f32)HubTrueJediTypeAlpha * phase));
            }
        } else {
            f32 x = HubAreaPanelX[1];
            if (x > -99.0f) {
                FUN_004e5f60(x, HubEpisodeTitleY + g_unk00ecfafc - g_unk00ecfb04, 100, 100, FUN_00523400((i32)(16384.0 * phase)), 1.0f,
                             1.0f, 0);
                sprintf(text, "%i/%i", EpBuildUpCount, EpBuildUpTotal);
                Text3DEx(text, x, HubEpisodeTitleY, 1.0f, g_unk00ecfb00, g_unk00ecfb00, g_unk00ecfb00, 0, 0xff, 0, 0x7f, alpha);
            }
        }
        f32 px = HubAreaPanelX[0];
        if (px > -99.0f) {
            Hub_DrawMiniKitCount(EpMiniKitCount, px, HubEpisodeTitleY, EpMiniKitTotal, phase);
        }
        px = HubAreaPanelX[2];
        if (px > -99.0f) {
            Hub_DrawImportantBrick(0xb4, px, HubEpisodeTitleY, phase, EpRedBrickCount, EpRedBrickTotal);
        }
        px = HubAreaPanelX[3];
        if (px > -99.0f) {
            Hub_DrawImportantBrick(0xb5, px, HubEpisodeTitleY, phase, EpGoldBrickCount, EpGoldBrickTotal);
        }
        px = HubAreaPanelX[5];
        if (px > -99.0f) {
            g_unk00f0cc08 = 1;
            Hub_DrawMiniKitCount(EpCharKitCount, px, HubEpisodeTitleY, EpCharKitTotal, phase);
        }
    }
    if (episode->text_id != -1) {
        SmartTextEx(TTab[episode->text_id], 0.0f, HubEpisodeSubtitleY, 1.0f, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize,
                    HubEpisodeSubtitleSize, 0, HubEpisodeRed, HubEpisodeGreen, HubEpisodeBlue, 1.7f, 1, NULL, 0, alpha);
    }
}

extern i32 PlayerID[2];
void FUN_00528c50(f32 alpha, i32 area, i32 flag);

struct HubAreaSaveView {
    u8 pad00[0xc];
};

i32 FUN_00522b60();
i32 Hub_GetAreaValue(i32 area);

extern "C" void Text_MakeTime(float time, i32 show_hours, i32 show_minutes, i32 show_seconds, char *out);

void Hub_DrawImportantBrick(i32 id, f32 x, f32 y, f32 alpha, i32 count, i32 total);

extern "C" struct numtx_s vumtx_identity;
extern i32 last_hub_area;
extern u32 GAMEPAD_TOGGLELEFT;
extern u32 g_unk00ec63d4;
extern f32 LevTime[16];
extern i32 g_unk0105d5bc;
i32 TriggerAutoSave(void);

void FUN_005247b0(i32 area, i32 a, i32 b) {
    Unk49b2e0Area *p;
    if (((HubFreeArea *)(char *)ADataList)[area].flags & 1) {
        p = (Unk49b2e0Area *)VehicleArea_GetCollection((AREADATA_s *)&((HubFreeArea *)(char *)ADataList)[area]);
    } else {
        p = (Unk49b2e0Area *)&g_unk00f07fb0;
    }
    i32 first;
    i32 second;
    if (p->f16 & 1) {
        first = a;
        if (first == -1) {
            first = p->f0->f0;
        }
        second = b;
        if (second == -1) {
            second = p->f0->f1c;
        }
    } else {
        first = second = -1;
    }
    Hub_MakeFreePlayList(first, second);
    if (first != -1 && second != -1) {
        HubFreePlayModel[0] = (u16)first;
        HubFreePlayModel[1] = (u16)second;
    } else {
        HubFreePlayModel[0] = (u16)PlayerID[0];
        HubFreePlayModel[1] = (u16)PlayerID[1];
    }
    g_unk00f0cb10 = 0.0f;
    lb1_var_009c9124 = 0;
    g_unk00f0c324[0] = 0;
    g_unk00f0cb0c = 1.0f;
    g_unk00f0c324[1] = 0;
    g_unk0105d464[0] = 0.0f;
    g_unk0105d45c[0] = 0.0f;
    g_unk0105d454[0] = 0.0f;
    g_unk0105d44c[0] = 0.0f;
    g_unk0105d464[1] = 0.0f;
    g_unk0105d45c[1] = 0.0f;
    g_unk0105d454[1] = 0.0f;
    g_unk0105d44c[1] = 0.0f;
    for (i32 i = 0; i < 4; i++) {
        HubIconWibbleAngle[i] = qrand();
        HubIconWibbleTime[i] = 0.0f;
    }
    lb1_var_009c96b0 = area;
}

struct HubMkPiece {
    u8 pad00[0x1f84];
    nuhspecial_s special; // 0x1f84
    numtx_s matrix;       // 0x1f90
    u8 pad1fd0[0x6];
    u8 enabled; // 0x1fd6
    u8 pad1fd7;
};

struct MINIKIT {
    u8 pad00[0x4];
    HubMkPiece *pieces; // 0x4
    u8 piece_count;     // 0x8
    u8 pad09[0x3];
    nuhspecial_s shadow; // 0xc
};

extern f32 g_unk0105d584[2];
extern u16 g_unk0105d580[2];
extern unsigned int *g_unk01056bb0;
extern u32 g_unk00ec63c4;
extern "C" int abs(int);
i32 RotDiff(u16 current, u16 target);
u16 SeekRot(u16 current, u16 target, f32 rate);
u16 TurnRot(u16 current, u16 target, i32 rate, i32 *difference);
f32 SeekValF(f32 current, f32 target, f32 rate);
void FUN_0078ed80(float strength, float duration, i32 frames, i32);

extern "C" void PushAway(nuvec_s *position, f32 radius, i32 minimum, i32 maximum, i32 object_, i32 excluded, i32 excluded_count,
                         f32 speed_multiplier, i32 flags);

struct AIANTINODE;
AIANTINODE *AIAntinodeCreateSingleFrame(nuvec_s *position, f32 radius);

void Hub_UpdateMiniKits(WORLDINFO_s *wi) {
    f32 target;
    i32 count[72];
    if (g_unk00f0cb88 != 0) {
        g_unk00f0cb88->f28 = 0.0f;
    }
    f32 speed = 0.0f;
    u16 angle = 0;
    const i32 viewer = GetMenuID() == 0xe;
    if (viewer && g_unk00f0cbb8 <= 0.0f) {
        if (g_unk0105d584[0] > 0.0f) {
            if (g_unk0105d584[1] > 0.0f) {
                speed = (g_unk0105d584[0] + g_unk0105d584[1]) * 0.5;
                angle = (i32)((f64)RotDiff(g_unk0105d580[0], g_unk0105d580[1]) * 0.5 + g_unk0105d580[0] + *(i32 *)((u8 *)GameCam + 0x1fc));
            } else {
                speed = g_unk0105d584[0];
                angle = g_unk0105d580[0] + *(i32 *)((u8 *)GameCam + 0x1fc);
            }
        } else if (g_unk0105d584[1] > 0.0f) {
            speed = g_unk0105d584[1];
            angle = g_unk0105d580[1] + *(i32 *)((u8 *)GameCam + 0x1fc);
        }
    }
    HubMkWorld *world = (HubMkWorld *)wi;
    if (world->minikits == 0 || world->area_entries == 0) {
        return;
    }
    if (viewer) {
        if (g_unk00f0cbac < 1.0f) {
            g_unk00f0cbac += FRAMETIME * 2.0f;
            if (g_unk00f0cbac > 1.0f) {
                g_unk00f0cbac = 1.0f;
            }
        }
    } else {
        g_unk00f0cbac = 0.0f;
    }
    if (g_unk00f0cbb8 > 0.0f) {
        g_unk00f0cbb8 -= FRAMETIME;
        if (g_unk00f0cbb8 <= 0.0f) {
            g_unk00f0cbb4 = 0.0f;
        }
    }
    PlaySfx("ui_hover_lp", &g_unk00e05bb8);
    HubMiniKit *kit = (HubMiniKit *)world->area_entries;
    for (i32 i = 0; i < AREACOUNT; i++, kit++) {
        MINIKIT *pieces = world->minikits[i];
        if (pieces == 0) {
            continue;
        }
        count[i] = Hub_GetAreaValue(i);
        if (count[i] > pieces->piece_count) {
            count[i] = pieces->piece_count;
        }
        HUBAREAINFO *info = HubAreaInfo_FindFromAreaIndex(i);
        const i32 visible = count[i];
        if (visible == 0xf && info != 0 && *(i32 *)((char *)info + 0x38) != 0) {
            ((u8 *)Game_AreaSave)[i * 12 + 2] = 1;
            if (g_unk00f0cb88 != 0) {
                g_unk00f0cb88->f28 = 1.0f;
            }
        }
        i32 selected;
        if (g_unk009c9130 != 0) {
            selected = g_unk00f0cba8;
            kit->scale = 1.0f;
        } else {
            double temp61;
            selected = HubMiniKitArea;
            target = kit->scale_target;
            if (kit->scale == target) {
                if (i == selected && visible == pieces->piece_count && viewer && g_unk00f0cbb8 <= 0.0f) {
                    kit->scale_target = 1.0f;
                } else {
                    kit->scale_target = 0.0f;
                }
                target = kit->scale_target;
            }
            temp61 = FRAMETIME / 1.5;
            kit->scale = SeekLinearF(kit->scale, target, (f32)(temp61));
        }
        NUVEC target_velocity;
        target_velocity.x = (0.0f - kit->offset_x) * 5.0;
        target_velocity.z = (0.0f - kit->offset_z) * 5.0;
        kit->velocity_x = SeekValF(kit->velocity_x, target_velocity.x, 10.0f);
        kit->velocity_z = SeekValF(kit->velocity_z, target_velocity.z, 10.0f);
        const u16 old_rotation = kit->rotation;
        kit->offset_x += kit->velocity_x * FRAMETIME;
        kit->offset_z += kit->velocity_z * FRAMETIME;
        if (i == selected) {
            if (speed > 0.0f) {
                kit->target_rotation = TurnRot(kit->target_rotation, angle + 0x8000, (u16)(i32)(kit->scale * 32768.0), 0);
            }
            kit->target_count = count[i];
            if (viewer && visible >= pieces->piece_count) {
                if (((*(u8 *)MissionPacket) != 0 && (GamePad[0].buttons_held & ((*(u32 *)&g_unk01056bb0) | g_unk00ec63c4)) != 0) ||
                    (*pMissionPacket1 != 0 && (GamePad[1].buttons_held & ((*(u32 *)&g_unk01056bb0) | g_unk00ec63c4)) != 0)) {
                    kit->target_count = 1;
                }
            }
        } else if (visible == 0) {
            kit->target_count = 0;
            kit->displayed_count = 0;
        } else {
            kit->target_count = count[i];
        }
        kit->rotation = SeekRot(kit->rotation, kit->target_rotation, 3.0f);
        i32 rate = (i32)(RotDiff(old_rotation, kit->rotation) / FRAMETIME);
        if (rate < -0x10000) {
            rate = -0x10000;
        } else if (rate > 0x10000) {
            rate = 0x10000;
        }
        rate /= 8;
        if (rate < -4551) {
            rate = -4551;
        } else if (rate > 4551) {
            rate = 4551;
        }
        kit->rotation_velocity = SeekRot(kit->rotation_velocity, rate, 8.0f);
        i32 tilt = 0;
        if (i == selected && speed > 0.0f) {
            f32 angular_speed = abs(RotDiff(old_rotation, kit->rotation)) / FRAMETIME;
            if (angular_speed < 32768.0f) {
                tilt = (i32)((1.0 - angular_speed * (1.0 / 32768.0)) * 4551.0);
            }
        }
        kit->tilt = SeekRot(kit->tilt, -tilt, 3.0f);
        for (i32 j = 0; j < pieces->piece_count; j++) {
            pieces->pieces[j].enabled = 0;
            if (NuSpecialExistsFn(&pieces->pieces[j].special)) {
                NuSpecialSetVisibility(&pieces->pieces[j].special, 0);
                if (j < visible) {
                    pieces->pieces[j].enabled = 1;
                }
            }
        }
        kit->phase_x = (i32)(kit->rate_x * FRAMETIME + kit->phase_x);
        if (kit->phase_x > 0x10000) {
            kit->phase_x -= 0x10000;
        }
        kit->phase_y = (i32)(kit->rate_y * FRAMETIME + kit->phase_y);
        if (kit->phase_y > 0x10000) {
            kit->phase_y -= 0x10000;
        }
        kit->phase_z = (i32)(kit->rate_z * FRAMETIME + kit->phase_z);
        if (kit->phase_z > 0x10000) {
            kit->phase_z -= 0x10000;
        }
        kit->phase_rotation = (i32)(kit->rate_rotation * FRAMETIME + kit->phase_rotation);
        if (kit->phase_rotation > 0x10000) {
            kit->phase_rotation -= 0x10000;
        }
        FUN_00526990(i, world);
        target = ((*(u8 *)((char *)Game_ + i * 12 + 0x77de) != 0 && !viewer && kit->displayed_count == kit->target_count) ||
                  ((((u8 *)Game_AreaSave)[i * 12 + 7] & 4) != 0 && !viewer))
                     ? 1.0f
                     : 0.0f;
        kit->glow = SeekLinearF(kit->glow, target, FRAMETIME);
    }
    kit = (HubMiniKit *)world->area_entries;
    for (i32 i = 0; i < AREACOUNT; i++, kit++) {
        if (((HubMkWorld *)wi)->minikits[i] == 0) {
            continue;
        }
        if (kit->displayed_count != kit->target_count &&
            (i32)(*(f32 *)&GameTimer / (f64)0.15f) != (i32)(GameTimer.last_time_elapsed / (f64)0.15f)) {
            if (kit->displayed_count < kit->target_count) {
                kit->displayed_count++;
            } else if (kit->displayed_count > kit->target_count) {
                kit->displayed_count--;
            }
            if (i == HubMiniKitArea) {
                PlaySfx("LegoForm", (nuvec_s *)kit);
            }
            FUN_0078ed80(0.0f, 0.0f, 1, 0);
            if (i == HubMiniKitArea) {
                GameCam_Blend(0, 1.0f, 0.0f, 1);
            }
        }
        if (count[i] > 0 && kit->displayed_count > 0) {
            PushAway(&kit->center, kit->radius, (i32)&kit->min, (i32)&kit->max, 0, 0, 0, 2.5f, 5);
            AIAntinodeCreateSingleFrame(&kit->center, kit->radius);
        }
    }
}

static char *FUN_00527600(i32 area, i32 mode) {
    char *list[72];
    i32 count;
    i32 i;
    i32 j;
    if (*(u8 *)((char *)Game_ + area * 12 + 0x77de) == 0 &&
        (*(u8 *)((char *)((HubAreaSaveView *)Game_AreaSave) + area * 12 + 7) & 4) == 0) {
        return 0;
    }
    count = 0;
    for (i = 0; i < AREACOUNT; i++) {
        char *a = (char *)ADataList + i * 0x828;
        if (*(u8 *)(a + 0xec) > 0) {
            list[count++] = a;
        }
    }
    if (count > 1) {
        for (i = 0; i < count - 1; i++) {
            for (j = 0; j < count - 1; j++) {
                if (*(u8 *)(list[j] + 0xec) > *(u8 *)(list[j + 1] + 0xec)) {
                    i32 t = *(u8 *)(list[j] + 0xec);
                    *(u8 *)(list[j] + 0xec) = *(u8 *)(list[j + 1] + 0xec);
                    *(u8 *)(list[j + 1] + 0xec) = t;
                }
            }
        }
    }
    for (i = 0; i < count; i++) {
        if (*(u8 *)((char *)Game_ + area * 12 + 0x77dc) < *(u8 *)(list[i] + 0xec) &&
            (i == 0 || *(u8 *)((char *)Game_ + area * 12 + 0x77dc) >= *(u8 *)(list[i - 1] + 0xec))) {
            if (mode == 0) {
                if (i == 0) {
                    return (char *)&LevHSpecial[16];
                }
                if (i == 1) {
                    return (char *)&LevHSpecial[17];
                }
                return i == 2 ? (char *)&LevHSpecial[18] : 0;
            } else if (mode == 1) {
                if (i == 0) {
                    return (char *)&LevHSpecial[23];
                }
                if (i == 1) {
                    return (char *)&LevHSpecial[19];
                }
                return i == 2 ? (char *)&LevHSpecial[21] : 0;
            } else if (mode == 2) {
                if (i == 0) {
                    return (char *)&LevHSpecial[24];
                }
                if (i == 1) {
                    return (char *)&LevHSpecial[20];
                }
                return i == 2 ? (char *)&LevHSpecial[22] : 0;
            }
        }
    }
    return 0;
}

struct HubLightState {
    i32 d[0xbb];
};

struct TERRSURFACE_s;
extern TERRSURFACE_s SurfaceTypes[32];
extern i32 g_unk00ecd77c;
extern f32 g_unk00ecfb2c;
void FUN_0083bf80(i32 enable);
void FUN_0083bf90(void);
void SetLevelLights(void *set, f32 scale);
void FUN_0083d6b0(void *position, f32 scale, void *set, void *buf);

i32 MatrixReflection(numtx_s *matrix, i32 axis, f32 plane, f32 override_plane, numtx_s *out);

int NuSpecialDrawAtAlpha(struct nuhspecial_s *, struct numtx_s *, float, int);
typedef i32 (*NuSpecialDrawAtAlpha_fn)(nuhspecial_s *handle, numtx_s *matrix, f32 alpha);

int NuSpecialDrawAt(struct nuhspecial_s *, struct numtx_s *, int);
typedef i32 (*NuSpecialDrawAt_fn)(nuhspecial_s *special, numtx_s *matrix);

extern "C" void NuSpecialGetBounds(nuhspecial_s *special, nuvec_s *min, nuvec_s *max);

extern "C" void NuRndrStartReflectionRender(i32 value);
void FUN_006449c0(void);

void Hub_DrawMiniKits(WORLDINFO_s *wi) {
    HubMkWorld *world = (HubMkWorld *)wi;
    i32 areas[72];
    HubLightState lights;
    i32 drawn;
    HubMiniKit *kit;
    f32 bottom = 1000000000.0f;
    f32 top = -1000000000.0f;
    i32 total = 0;
    g_unk00f0cbd4 = 0;
    if (world->minikits == 0 || world->area_entries == 0) {
        return;
    }
    i32 count = 0;
    i32 selected = -1;
    i32 area;
    for (area = 0; area < AREACOUNT; area++) {
        if (((AREADATA *)(char *)ADataList)[area].flags & 0x10) {
            if (area == g_unk00f0cba8) {
                selected = count;
            }
            areas[count++] = area;
        } else if (((AREADATA *)(char *)ADataList)[area].minikit_id != -1) {
            areas[count++] = area;
        }
    }
    FUN_0083bf80(0);
    for (i32 index = 0; index < count; index++, kit++) {
        area = areas[index];
        if (world->minikits[area] == 0 || ((AREADATA *)(char *)ADataList)[area].minikit_id == -1) {
            continue;
        }
        HUBAREAINFO *info = HubAreaInfo_FindFromAreaIndex(area);
        kit = &((HubMiniKit *)world->area_entries)[area];
        NUVEC position;
        if (g_unk009c9130 != 0) {
            f32 offset;
            if (area == areas[(selected + count - 2) % count]) {
                offset = -HubMiniKitViewerStep * 2.0f;
            } else if (area == areas[(selected + count - 1) % count]) {
                offset = -HubMiniKitViewerStep;
            } else if (area == areas[selected]) {
                offset = 0.0f;
            } else if (area == areas[(selected + 1) % count]) {
                offset = HubMiniKitViewerStep;
            } else if (area == areas[(selected + 2) % count]) {
                offset = HubMiniKitViewerStep * 2.0f;
            } else {
                continue;
            }
            position.x = g_unk00e05bb8.x + offset;
            if (g_unk00f0cbb8 > 0.0f) {
                const f32 ease = 1.0 - (FUN_00523400(0x4000 - (i32)(g_unk00f0cbb8 * -32768.0)) + 1.0) * 0.5;
                position.x += ease * HubMiniKitViewerStep * g_unk00f0cbb4;
                position.y = g_unk00e05bb8.y;
            } else {
                position.y = g_unk00e05bb8.y;
            }
            position.z = g_unk00e05bb8.z;
        } else {
            position = kit->position;
        }
        MINIKIT *pieces = world->minikits[area];
        const f32 scale = kit->scale;
        const f32 lift = (1.0 - (FUN_00523400(0x4000 - (i32)(scale * -32768.0)) + 1.0) * 0.5) * g_unk00ecfb28;
        const u16 phase_x = (i32)(FUN_00523400(kit->phase_x) * 910.0);
        const u16 phase_y = (i32)(FUN_00523400(kit->phase_y) * 910.0);
        const u16 phase_z = (i32)(FUN_00523400(kit->phase_z) * 910.0);
        const u16 rotation = (i32)(RotDiff(0, phase_y) * scale) + kit->rotation;
        const f32 bob = FUN_00523400(kit->phase_rotation) * g_unk00ecfb2c * scale;
        const f32 tilt_scale = (info ? *(f32 *)((char *)info + 0x18) : 1.0f) * scale;
        numtx_s matrix;
        numtx_s matrix_b;
        numtx_s matrix_c;
        NuMtxSetRotationXInline((f32 *)&matrix, (i32)(RotDiff(0, kit->tilt) * tilt_scale));
        FUN_005239f0((f32 *)&matrix, (i32)(RotDiff(0, phase_x) * scale));
        FUN_00523bf0((f32 *)&matrix, (i32)(RotDiff(0, phase_z) * scale));
        matrix_b = matrix;
        matrix_c = matrix;
        FUN_00523bf0((f32 *)&matrix_c,
                     ((index * 20) << 16) / 360 - (u16)(i32)((f64)NuFmod(GameTimer.time_elapsed, 15.0f) / 15.0 * 65536.0));
        FUN_00523bf0((f32 *)&matrix_b,
                     (u16)(i32)((f64)NuFmod(GameTimer.time_elapsed, 15.0f) / 15.0 * 65536.0) - ((index * 20) << 16) / 360);
        FUN_00523af0((f32 *)&matrix_c, RotDiff(0, *(i32 *)((u8 *)GameCam + 0x1fc)));
        FUN_00523af0((f32 *)&matrix_b, RotDiff(0, *(i32 *)((u8 *)GameCam + 0x1fc)));
        FUN_00523af0((f32 *)&matrix, rotation);
        *(NUVEC *)&matrix.m30 = position;
        matrix.m30 += kit->offset_x;
        matrix_c.m30 = matrix_b.m30 = matrix.m30;
        matrix.m31 += lift + bob + (info ? *(f32 *)((char *)info + 0x14) : 0.0f);
        matrix_c.m31 = matrix_b.m31 = matrix.m31;
        matrix.m32 += kit->offset_z;
        matrix_c.m32 = matrix_b.m32 = matrix.m32;
        NuMtxPreRotateZ(&matrix, (i32)(RotDiff(0, kit->rotation_velocity) * scale));
        NuMtxPreRotateZ(&matrix_c, (i32)(RotDiff(0, kit->rotation_velocity) * scale));
        NuMtxPreRotateZ(&matrix_b, (i32)(RotDiff(0, kit->rotation_velocity) * scale));
        FUN_0083d6b0(&matrix.m30, 1.0f, wi->rtl_set, &lights);
        f32 kit_bottom = 1000000000.0f;
        f32 kit_top = -1000000000.0f;
        i32 pieces_drawn = 0;
        NUVEC min;
        NUVEC max;
        for (i32 piece = 0; piece < pieces->piece_count; piece++) {
            if ((pieces->pieces[piece].enabled || (((u8 *)Game_AreaSave)[area * 12 + 7] & 4)) &&
                NuSpecialExistsFn(&pieces->pieces[piece].special) && piece < kit->displayed_count) {
                numtx_s piece_matrix = pieces->pieces[piece].matrix;
                NuMtxMulVU0(&piece_matrix, &piece_matrix, &matrix);
                if (pieces->pieces[piece].enabled) {
                    drawn = ((NuSpecialDrawAt_fn)NuSpecialDrawAt)(&pieces->pieces[piece].special, &piece_matrix);
                    // time_elapsed_mod_seconds; naming the member swaps operands here.
                } else if (NuFmod((&GameTimer.time_elapsed)[2], 0.5f) < 0.25f) {
                    ((NuSpecialDrawAt_fn)NuSpecialDrawAt)(&pieces->pieces[piece].special, &piece_matrix);
                }
                NuSpecialGetBounds(&pieces->pieces[piece].special, &min, &max);
                min.y += pieces->pieces[piece].matrix.m31 + (lift + position.y);
                max.y += pieces->pieces[piece].matrix.m31 + (lift + position.y);
                if (HubMiniKitArea == area) {
                    if (bottom > min.y) {
                        bottom = min.y;
                    }
                    if (top < max.y) {
                        top = max.y;
                    }
                    total++;
                }
                if (kit_bottom > min.y) {
                    kit_bottom = min.y;
                }
                if (kit_top < max.y) {
                    kit_top = max.y;
                }
                pieces_drawn++;
                const f32 plane = g_unk009c9130 != 0                                                           ? HubMiniKitViewerReflectY
                                  : kit->shadow_surface != -1 && (SurfaceTypes[kit->shadow_surface].flags & 2) ? kit->position.y
                                                                                                               : 2000000.0f;
                numtx_s reflected;
                if (plane != 2000000.0 && MatrixReflection(&piece_matrix, 2, plane, 2000000.0f, &reflected)) {
                    NuRndrStartReflectionRender(drawn);
                    ((NuSpecialDrawAt_fn)NuSpecialDrawAt)(&pieces->pieces[piece].special, &reflected);
                    FUN_006449c0();
                }
            }
        }
        matrix_c.m31 = matrix_b.m31 = (kit_top + kit_bottom) * 0.5;
        if (g_unk00ecd77c != 0 && NuSpecialExistsFn(&pieces->shadow)) {
            numtx_s base_matrix;
            NuMtxSetRotationY(&base_matrix, rotation);
            base_matrix.m30 = position.x;
            if (g_unk009c9130 != 0) {
                base_matrix.m31 = HubMiniKitViewerBaseY;
                base_matrix.m32 = g_unk00e05bb8.z;
            } else {
                base_matrix.m31 = kit->position.y + 0.004999999888241291;
                base_matrix.m32 = position.z;
            }
            ((NuSpecialDrawAtAlpha_fn)NuSpecialDrawAtAlpha)(&pieces->shadow, &base_matrix, 1.0 - kit->scale * 0.5);
        }
        if (kit->glow > 0.0f && pieces_drawn > 0) {
            nuhspecial_s *glow = (nuhspecial_s *)FUN_00527600(area, 0);
            nuhspecial_s *glow_c = (nuhspecial_s *)FUN_00527600(area, 1);
            nuhspecial_s *glow_b = (nuhspecial_s *)FUN_00527600(area, 2);
            if (NuSpecialExistsFn(glow) && NuSpecialExistsFn(glow_c) && NuSpecialExistsFn(glow_b)) {
                NUVEC centre;
                NUVEC delta;
                numtx_s glow_matrix;
                centre.x = position.x;
                centre.y = (kit_top + kit_bottom) * 0.5;
                centre.z = position.z;
                NuVecSub(&delta, &g_unk00e05bf4, &centre);
                NuMtxSetRotationX(&glow_matrix, -NuAtan2D(delta.y, FUN_00523240(delta.x * delta.x + delta.z * delta.z)));
                NuMtxRotateY(&glow_matrix, NuAtan2D(delta.x, delta.z));
                NuMtxTranslate(&glow_matrix, &centre);
                ((NuSpecialDrawAtAlpha_fn)NuSpecialDrawAtAlpha)(glow, &glow_matrix, kit->glow);
                ((NuSpecialDrawAtAlpha_fn)NuSpecialDrawAtAlpha)(glow_c, &matrix_c, kit->glow);
                ((NuSpecialDrawAtAlpha_fn)NuSpecialDrawAtAlpha)(glow_b, &matrix_b, kit->glow);
            }
        }
    }
    FUN_0083bf90();
    SetLevelLights(wi->rtl_set, 1.0f);
    if (total > 0) {
        const f32 middle = (top + bottom) * 0.5;
        g_unk00f0cbd4 = &g_unk00f0cb48;
        g_unk00f0cb48 = middle + g_unk00e05bf0;
    }
}

void Hub_UpdateKit(void) {
    i32 left = 0;
    i32 right = 0;
    i32 cancel = 0;
    if (g_unk00f0cbc0 != 0) {
        g_unk00f0cbbc = 0;
        g_unk00f0cbc0 = 0;
        g_unk00f0cbc4 = 0;
        cancel = 1;
    }
    if (g_unk00f0cbb8 <= 0.0f) {
        for (i32 i = 0; i < 2; i++) {
            if (((u8 *)MissionPacket)[i] == 0) {
                continue;
            }
            if ((GamePad[i].buttons_held & GAMEPAD_TOGGLELEFT) != 0 && (GamePad[i].buttons_held & g_unk00ec63d4) == 0) {
                left++;
            } else if ((GamePad[i].buttons_held & g_unk00ec63d4) != 0 && (GamePad[i].buttons_held & GAMEPAD_TOGGLELEFT) == 0) {
                right++;
            }
            GAMEPAD_s *pad = &GamePad[i];
            if ((pad->buttons_pressed & g_unk00ec6414) != 0) {
                if ((((u8 *)Game_AreaSave)[HubMiniKitArea * 12 + 7] & 4) != 0 && g_unk00f0cbc4 != 0) {
                    if (TriggerAutoSave() != 0) {
                        g_unk00f0cbc4 = 0;
                        cancel = 1;
                    } else if (g_unk00f0cbc0 == 0) {
                        NewMenuBatte(0x3e8, -1, -1);
                        g_unk00f0cbc0 = 1;
                    }
                } else {
                    cancel = 1;
                }
            }
            if (g_unk0105d5bc != 0 && (pad->buttons_pressed & lb1_var_0095f778) != 0) {
                if (FUN_00522b60() != 0) {
                    MakeMenuPacket();
                    Hint_CancelCurrent();
                    NewMenuBatte(0xf, 1, -1);
                    g_unk00f0cbbc = 1;
                } else if ((((u8 *)Game_AreaSave)[HubMiniKitArea * 12 + 7] & 4) == 0) {
                    CoinTotalScale = 1.5f;
                    PlaySfx("Shop_NotEnufMuny", 0);
                }
            }
        }
    }
    i32 idx = g_unk00f0cba8;
    i32 prev = idx;
    if (left != 0 && right == 0) {
        g_unk00f0cbb4 = -1.0f;
        i32 n = 0;
        do {
            idx--;
            if (idx < 0) {
                idx = AREACOUNT;
            }
            if (++n >= AREACOUNT) {
                break;
            }
        } while ((*(u8 *)((char *)ADataList + idx * 0x828 + 0xc0) & 0x10) == 0);
    } else if (right != 0 && left == 0) {
        g_unk00f0cbb4 = 1.0f;
        i32 n = 0;
        do {
            idx++;
            if (idx >= AREACOUNT) {
                idx = 0;
            }
            if (++n >= AREACOUNT) {
                break;
            }
        } while ((*(u8 *)((char *)ADataList + idx * 0x828 + 0xc0) & 0x10) == 0);
    } else {
        goto after;
    }
    g_unk00f0cba8 = idx;
    if (idx != prev) {
        g_unk00f0cbac = 0.0f;
        g_unk00f0cbb8 = 1.0f;
        PlaySfx("JForcePush", &g_unk00e05bb8);
    }
after:
    if (cancel != 0) {
        GameAudio_PlaySfx(0x44, NULL, 0, 0);
        MenuReset();
        HubMiniKitPanelTime = 0.0f;
        HubMiniKitArea = -1;
        g_unk00f0cb50 = 0.0f;
        LevLock[2] = 1;
        LevTime[2] = 0.6f;
    }
}

void MakeFreePlayModelList(i32 a, i32 b, i32 area, i32 c, i32 d);
struct HubUpdateView9114;
struct nugspline_s;
extern HubSpecialView *g_unk00f0eed0[12];
extern GIZAIMESSAGESYS_s *gizaimessagesys;
extern i32 obstacle_gizmotype_id;
extern i32 hub_startoutsidebonusdoor_area;
void HubAreaInfo_Init(WORLDINFO_s *world);
void HubEpisodeInfo_Init(WORLDINFO_s *world);
void CutScenePlayer_Reset(void);
nugspline_s *NuSplineFind(nugscn_s *scene, char *name);
char *FUN_008d03e0(struct Unk005cab70Obj *obj, const char *name);
void FUN_0059dee0(char *world);
void lb1_fn_006118e0(struct World006118e0 *world);

void Hub_Init(WORLDINFO_s *wi) {
    *(u8 *)((char *)Game_ + 0x7be1) = 1;
    g_unk00f0cb88 = (Unk009c96b4 *)CheckGizAIMessage(gizaimessagesys, "msgIsHubSuperkitComplete", 0);
    if (g_unk00f0cb88 != 0) {
        g_unk00f0cb88->f28 = 0.0f;
    }
    g_unk00f0cb84 = (HubUpdateView9114 *)CheckGizAIMessage(gizaimessagesys, "msgActiveSelectAreaEpisode", 0);
    if (g_unk00f0cb84 != 0) {
        ((Unk009c96b4 *)g_unk00f0cb84)->f28 = -1.0f;
    }
    g_unk00e05b90 = 1.0f;
    HubAreaPanelX = g_unk00e066c4;
    HubAreaInfo_Init(wi);
    HubEpisodeInfo_Init(wi);
    g_unk009c9130 = (i32)GizmoFindByName(wi->gizmo_sys, obstacle_gizmotype_id, "conveyor_test");
    g_unk009c96f4 = (i32)NuSplineFind(wi->current_gscn, "mini_cam_e1_1");
    if (g_unk009c9130 == 0) {
        g_unk009c96f4 = 0;
    }
    HubAreaTime = 0.0f;
    HubArea = -1;
    HubEpisodeTime = 0.0f;
    HubLastArea = -1;
    HubStatsTime = 0.0f;
    HubEpisode = -1;
    HubMiniKitPanelTime = 0.0f;
    HubMiniKitArea = -1;
    if (wi->current_level != 0 && (*(u32 *)((u8 *)wi->current_level + 0x64) & 0x8000000) != 0) {
        FUN_0059dee0((char *)wi);
    }
    FUN_005266c0((HubMkWorld *)wi);
    LevTime[0] = LevTime[1] = 3.0f;
    g_unk00f0cb9c = g_unk00f0cb98 = 0.0f;
    lb1_fn_006118e0((struct World006118e0 *)wi);
    if (lb1_var_009c5a00 != 0 && lb1_var_009c970c != 0) {
        lb1_var_009c970c(wi);
    }
    hub_startoutsidebonusdoor_area = -1;
    CutScenePlayer_Reset();
    g_unk00f0eed0[0] = (HubSpecialView *)FUN_008d03e0((struct Unk005cab70Obj *)wi, "fountain");
    g_unk00f0eea0[0] = (GIZMO_s *)GizmoFindByName(wi->gizmo_sys, -1, "fountain");
    if (g_unk00f0eed0[0] == 0 || g_unk00f0eea0[0] == 0) {
        g_unk00f0eed0[0] = 0;
        g_unk00f0eea0[0] = 0;
    }
    last_hub_area = -1;
    Arcade = 0;
    (*(i32 *)&(*(LEVELDATA_s **)&PrevLevelData)) = 0;
}

i32 CustomiserEntryLoaded(CustomiserOwnerView *o);
void FUN_0059e2a0(char *w);
void NuQFntPushPrintMode(u32 mode);
void NuQFntPopPrintMode(void);
i32 NuQFntSetCoordinateSystem(i32 mode);
f32 NuQFntStringWidthUTF8Unk(vufnt_s *font_, char *str);
void NuQFntSet(struct vufnt_s *font);
void NuQFntSetScale(struct vufnt_s *font, f32 x_scale, f32 y_scale);
void NuQFntSetMtx(struct vufnt_s *font, numtx_s *mtx);
void NuQFntSetColour(struct vufnt_s *font, u32 colour);
extern "C" void NuQFntMove(struct vufnt_s *font, f32 x, f32 y, f32 z);
void NuQFntPrintU(struct vufnt_s *font, char *text);
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
int Episode_CountOpenAreas(struct AreaList00648de0 *list, int *num_done);

void Hub_Draw3D(WORLDINFO_s *world) {
    if (CustomiserEntryLoaded((CustomiserOwnerView *)world)) {
        Customiser::Draw3D();
    }
    FUN_0059e2a0((char *)world);
    Hub_DrawMiniKits(world);
    if (QFont3DZ != NULL) {
        const i32 spin = (i32)((f64)NuFmod(*(f32 *)&GameTimer, 5.0f) / 5.0 * 65536.0);
        const u16 angle = (u16)(i32)((f64)FUN_00523400(spin) * 2730.0 + (f32)((g_unk00e066ec << 16) / 360));
        const i32 pulse = (i32)((f64)NuFmod(*(f32 *)&GameTimer, 3.21f) / (f64)3.21f * 65536.0);
        const f32 bob = FUN_00523400(pulse) * g_unk00e066f0;
        const i32 alpha = (i32)((f64)g_unk00f0cb98 * 15.0 + 56.0);
        char text[128];
        f32 matrix[16];
        u32 colour;
        sprintf(text, "%.1f%%", (f64)(*(u16 *)((char *)Game_ + 0x7bd4) * 100) / (f64)COMPLETIONPOINTS);
        NuMtxSetRotationYInline(matrix, angle);
        NuMtxTranslate((numtx_s *)matrix, &g_unk00e05b84);
        matrix[13] += bob;
        NuQFntPushPrintMode(4);
        NuQFntSet(QFont3DZ);
        NuQFntSetMtx(QFont3DZ, (numtx_s *)matrix);
        NuQFntSetCoordinateSystem(4);
        colour = ((((u32)alpha << 8) | (u8)g_unk00e066f8) << 8 | (u8)g_unk00e066f4) << 8 | g_unk00f0cc14;
        NuQFntSetColour(QFont3DZ, colour);
        NuQFntSetScale(QFont3DZ, 0.00375f, 0.005f);
        NuQFntMove(QFont3DZ, (f32)(-NuQFntStringWidthUTF8Unk((vufnt_s *)QFont3DZ, text) * 0.5), 0.0f, 0.0f);
        NuQFntPrintU(QFont3DZ, text);
        NuQFntPopPrintMode();
        Text_MakeTime(*(f32 *)((char *)Game_ + 0x7be4), 1, 1, 1, text);
        NuMtxSetRotationYInline(matrix, angle);
        NuMtxTranslate((numtx_s *)matrix, &g_unk00e05b84);
        matrix[13] += bob;
        matrix[13] = (f32)(matrix[13] + (f64)0.16f);
        NuQFntPushPrintMode(4);
        NuQFntSet(QFont3DZ);
        NuQFntSetMtx(QFont3DZ, (numtx_s *)matrix);
        NuQFntSetCoordinateSystem(4);
        colour = ((((u32)alpha << 8) | (u8)g_unk00e066f8) << 8 | (u8)g_unk00e066f4) << 8 | g_unk00f0cc14;
        NuQFntSetColour(QFont3DZ, colour);
        NuQFntSetScale(QFont3DZ, 0.0028124998f, 0.00375f);
        NuQFntMove(QFont3DZ, (f32)(-NuQFntStringWidthUTF8Unk((vufnt_s *)QFont3DZ, text) * 0.5), 0.0f, 0.0f);
        NuQFntPrintU(QFont3DZ, text);
        NuQFntPopPrintMode();
        if (NuSpecialExistsFn(&LevHSpecial[15])) {
            const nuvec_s position = *NuSpecialGetDrawPos(&LevHSpecial[15]);
            NuMtxSetRotationYInline(matrix, angle);
            NuMtxTranslate((numtx_s *)matrix, (nuvec_s *)&position);
            ((NuSpecialDrawAtAlpha_fn)NuSpecialDrawAtAlpha)(&LevHSpecial[15], (numtx_s *)matrix,
                                                            (f32)(g_unk00f0cb98 * (f64)0.2f + (f64)0.8f));
        }
    }
}

typedef struct LEVELDATA_s LEVELDATA;
