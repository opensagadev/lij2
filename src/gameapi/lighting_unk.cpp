// from lb1 gameapi/lighting_unk.cpp

#include "../batman/pcsettings_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nu3d/nucamera.h"
#include "../nu2api/nu3d/nudynamiclight_unk.h"
#include "../nu2api/nu3d/nulightstate_unk.h"
#include "../nu2api/nu3d/nurndrlibscene.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec4.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gamecamera_unk.h"
#include "gamepads_unk.h"
#include "timer_unk.h"
#include <stdio.h>
#include <string.h>
static nulight_s *PCShadowCurrentLight = 0;
extern WORLDINFO_s *WORLD;

i32 Players_AveragePos(struct nuvec_s *position, struct SOCKPOSITION_s *socket_position);

struct CutStopInfo_unk;
extern CutStopInfo_unk *g_unk0105c230;
extern i32 editor_active;

struct ShadowEditor_s {
    nuvec_s direction;      // 0x00
    f32 secondary_strength; // 0x0c
    f32 spread;             // 0x10
    f32 falloff;            // 0x14
    f32 bias;               // 0x18
    f32 softness;           // 0x1c
    f32 distance20;         // 0x20
    f32 distance24;         // 0x24
    char pad28[0x34 - 0x28];
    f32 height_offset; // 0x34
};

struct ShadowLevel_s {
    char pad0[0x64];
    u32 flags; // 0x64
    char pad68[0xd4 - 0x68];
    i32 mode; // 0xd4
};

struct ShadowArea_s {
    char pad0[0x7c];
    u32 flags; // 0x7c
};

struct ShadowWorld_s {
    char pad0[0x12c];
    ShadowLevel_s *current_level; // 0x12c
    ShadowArea_s *area;           // 0x130
    char pad134[0x5284 - 0x134];
    ShadowEditor_s *shadow_editor; // 0x5284
};

extern f32 FRAMETIME;

struct BURN_SET;
struct BURN_PARAMETERS;
extern i32 netclient;

struct BurnParams00439fd0 {
    i32 enabled;
    i32 w1, w2, w3, w4;
    f32 intensity;
    i32 w6, w7, w8, w9, w10, w11, w12, w13, w14, w15, w16, w17, w18, w19, w20;
};

struct CutStop00439fd0 {
    char pad0[0x50];
    u32 flags;
};

struct Light00439fd0 {
    char pad0[4];
    u8 enabled;
};

struct ShadowEd00439fd0 {
    char pad0[0x28];
    f32 c0, c1, c2;
};

struct BurnWorld00439fd0 {
    char pad0[0x2aec];
    void *burnset;
};
struct CutStopInfo_unk;
extern CutStopInfo_unk *g_unk0105c230;
extern f32 FRAMETIME;
void edrtlCalculateBurnoutEx(struct BURN_SET *set, BURN_PARAMETERS *parameters, NUVEC *camera_position, f32 frame_time);
void Unk_SetPostBlock(void *unused, BURN_PARAMETERS *src);
extern "C" void NuRndrSetShadowCoefficient(i32 index, f32 value);
void UpdateShadowFlag(void);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);

// The shared empty string, for the two arrays that copy its byte at run time.
extern const char g_str00851479[1] = "";

// TCS layout, from saga-pc legoapi/render/fx/game_deb.h
typedef struct PC_GLOBAL_LIGHTING_STATE { // size 0x78
    NUVEC ambient;                        // 0x00
    NUVEC direction[3];                   // 0x0c
    NUVEC intensity[3];                   // 0x30
    NUVEC specular_direction;             // 0x54
    i32 specular_direction_missing;       // 0x60
    NUVEC4 specular_intensity;            // 0x64
    i32 specular_intensity_present;       // 0x74
} PC_GLOBAL_LIGHTING_STATE;

struct Unk63e9b0GameChar {
    char pad0[0x13c];
    u32 f13c;
    char pad140[4];
    u32 f144;
};

struct Unk63e9b0CharData {
    char pad0[0x24];
    Unk63e9b0GameChar *game_character;
};

struct Unk63e9b0Obj {
    char pad0[0x54];
    Unk63e9b0CharData *character_data;
    char pad58[0x1fc - 0x58];
    u8 f1fc;
    char pad1fd[0x24c - 0x1fd];
    signed char f24c;
    char pad24d[0x257 - 0x24d];
    u8 dead;
    char pad258[0x5e0 - 0x258];
    nuvec_s pk_intensity[3];
    nuvec_s pk_direction[3];
    nuvec_s pk_ambient;
    char pad634[0x81c - 0x634];
    nuvec_s st_ambient;
    nuvec_s st_intensity[3];
    nuvec_s st_direction[3];
    char pad870[0x120c - 0x870];
    f32 f120c;
    char pad1210[0x1260 - 0x1210];
    f32 f1260;
    char pad1264[0x1534 - 0x1264];
    f32 f1534;
    char pad1538[0x154c - 0x1538];
    f32 f154c;
    char pad1550[0x15c6 - 0x1550];
    u8 f15c6;
    signed char f15c7;
};

f32 g_unk008515b0 = 20.0f;
f32 g_unk009657e0 = 1.0f;
f32 g_unk009657e4 = 1.0f;
nuvec_s PanelLightingColours[3] = {{1.0f, 0.5f, 0.5f}, {0.5f, 1.0f, 0.5f}, {0.5f, 0.5f, 1.0f}};
extern NUVEC g_unk00eca74c[3];
nuvec_s PanelLightingAmbient = {1.0f, 1.0f, 1.0f};
i32 g_unk0096583c = 1;
i32 g_unk00965840 = 1;
f32 g_unk00965844 = 2.0f;
f32 g_unk00965848 = 2.0f;
f32 g_unk0096584c = 2.0f;
i32 g_unk00965850 = 1;
NUVEC g_unk00eca794 = {0.5f, 1.0f, -1.0f};
f32 g_unk00965868 = 1.0f;
f32 g_unk0096586c = 1.0f;
f32 g_unk00965870 = 1.0f;
f32 g_unk00965920 = 4.0f;
f32 g_unk00965924 = 0.004f;
u32 g_unk00965928 = 1;
nuvec_s g_unk0096592c = {0.0f, 1.0f};
static f32 g_unk00965938 = 5.0f;
f32 g_unk0096593c = 1.0f;
f32 g_unk00965940 = 3.0f;
f32 g_unk00965944 = 5.0f;
f32 g_unk00965948 = 20.0f;
f32 g_unk0096594c = -2.0f;
i32 g_unk00966470 = -1;
f32 g_unk00966524 = 0.15f;
f32 g_unk00966528 = 0.15f;
f32 g_unk0096652c = 5.0f;
f32 g_unk00966530 = 0.02f;
f32 g_unk00966534 = 1.0f;
static f32 SnakeBodyDefaultScale = 1.0f;
i32 g_unk009665e4 = -1;
i32 g_unk009665e8 = -1;
i32 DEBPAGE_AREA = -1;
i32 g_unk009665f0 = -1;
i32 g_unk009665f4 = -1;
i32 g_unk009665f8 = -1;
i32 g_unk009665fc = -1;
i32 g_unk00966600 = -1;
i32 g_unk00966604 = -1;
i32 g_unk00966608 = -1;
i32 g_unk0096660c = -1;
i32 g_unk00966610 = -1;
i32 g_unk00966614 = -1;
i32 g_unk00966618 = -1;
i32 g_unk0096661c = -1;
i32 g_unk00966620 = -1;
i32 g_unk00966624 = -1;
i32 g_unk00966628 = -1;
i32 g_unk0096662c = -1;
i32 g_unk00966630 = -1;
i32 g_unk00966634 = -1;
i32 g_unk00966638 = -1;
i32 g_unk0096663c = -1;
i32 g_unk00966640 = -1;
i32 g_unk00966644 = -1;
i32 g_unk00966648 = -1;
i32 g_unk0096664c = -1;
i32 g_unk00966650 = -1;
i32 g_unk00966654[1] = {-1};
i32 g_unk00966658 = -1;
i32 g_unk0096665c = -1;
u8 LevelLightingData[0x2ec] = {0};
f32 g_unk00ad0bb4 = 0.0f;
f32 g_unk00ad0bb8 = 0.0f;
f32 g_unk00ad0bbc = 0.0f;
i32 (*g_unk00ad0bc0)(Unk63e9b0Obj *) = 0;
i32 g_unk00ad0bc8 = 0;
i32 g_unk00ad0bd0 = 0;
f32 g_unk00ad0bd4 = 0.0f;

void NuRndrSetDirectionalLightsPS(nuvec_s *a0, nuvec_s *a1, nuvec_s *a2, nuvec_s *a3, nuvec_s *a4, nuvec_s *a5);

void NuRndrSetAmbientLightPS(NUVEC *colour);

extern PcGlobalLightingState PCGlobalLightingState;

static i32 LightingSetAmbientLight(NUVEC *ambient) {
    PCGlobalLightingState.ambient = *ambient;
    return ((i32(*)(const NUVEC *))NuRndrSetAmbientLightPS)(ambient);
}

// Out-of-line copy of LightingSetAmbientLight above (its callers inline it).
static i32 LightingSetAmbientLight(NUVEC *ambient);
static __forceinline i32 LightingSetSpecularLight(NUVEC *direction, NUVEC4 *intensity);

static void FUN_0063dad0(NUVEC *direction, NUVEC4 *intensity) {
    LightingSetSpecularLight(direction, intensity);
}

static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
static void NuVec4NormInline(f32 *out, f32 *v);

// Keeps that copy alive until a real caller keeps the call.

extern NuShadowLightManagerUnk nuspecial_shadow_manager;

struct Unk_0063dda0Obj {
    char pad0[6];
    char on;
    char pad1[0x12e8 - 7];
    i32 v;
    void Activate(i32 value);
};

struct LightVec4 {
    f32 x, y, z, w;

    void SetXYZW(f32 new_x, f32 new_y, f32 new_z, f32 new_w) {
        x = new_x;
        y = new_y;
        z = new_z;
        w = new_w;
    }
};

struct Light63dba0 {
    char pad0[0x10];
    LightVec4 light_position;   // 0x10
    LightVec4 light_direction4; // 0x20
    char pad30[0xe0 - 0x30];
    NUMTX view; // 0xe0
    void SetLookAt(NUVEC *eye, NUVEC *target, NUVEC *up);
};

static void LightingLookAtD3D(NUMTX *view, NUVEC *eye, NUVEC *target, NUVEC *up) {
    NuMtxLookAtD3D(view, eye, target, up);
}

static void NormaliseLightVec4(LightVec4 &destination, LightVec4 &source) {
    NuVecNorm((nuvec_s *)&destination, (nuvec_s *)&source);
    destination.w = 1.0f;
}

void Light63dba0::SetLookAt(NUVEC *eye, NUVEC *target, NUVEC *up) {
    light_direction4.SetXYZW(target->x - eye->x, target->y - eye->y, target->z - eye->z, 0.0f);
    NormaliseLightVec4(light_direction4, light_direction4);
    light_position.SetXYZW(eye->x, eye->y, eye->z, 1.0f);
    light_position.w = 1.0f;
    LightingLookAtD3D(&view, eye, target, up);
}

struct Unk0063dc40Light {
    i32 parameter_4; // 0x00
    u8 pad4[0x120 - 4];
    f32 projection[16]; // 0x120
    void SetOrthoProjection(f32 left, f32 right, f32 bottom, f32 top, f32 near_plane, f32 far_plane);
};

void Unk0063dc40Light::SetOrthoProjection(f32 left, f32 right, f32 bottom, f32 top, f32 near_plane, f32 far_plane) {
    parameter_4 = 0;
    NuMtxSetOrthoBlend((numtx_s *)projection, left, right, bottom, top, near_plane, far_plane);
}

struct Unk63dc90Obj {
    void SetParam(i32 id, f32 v);
};

void Unk63dc90Obj::SetParam(i32 id, f32 v) {
    char *p = (char *)this;
    switch (id) {
        case 0:
            *(f32 *)(p + 0x160) = v;
            break;
        case 1:
            *(f32 *)(p + 0x164) = v;
            break;
        case 2:
            *(f32 *)(p + 0x168) = v;
            break;
        case 3:
            *(f32 *)(p + 0x16c) = v;
            break;
        case 6:
        case 7:
            *(f32 *)(p + 0x250) = v;
            break;
        case 8:
            *(f32 *)(p + 0x520) = v;
            break;
        case 9:
        case 10:
        case 11:
            *(f32 *)(p + 0x244) = v;
            break;
        case 15:
        case 16:
            *(f32 *)(p + 0x514) = v;
            break;
        case 12:
        case 13:
        case 14:
            *(f32 *)(p + 0x240) = v;
            break;
        case 17:
        case 18:
            *(f32 *)(p + 0x510) = v;
            break;
        case 19:
            *(f32 *)(p + 0x170) = v;
            break;
        case 20:
            *(f32 *)(p + 0x174) = v;
            break;
    }
}

void Unk_0063dda0Obj::Activate(i32 value) {
    if (on) {
        ((InstSurfSlots *)&nuspecial_shadow_manager)->Add((InstSurfSlot *)this);
        v = value;
        currentScene.dyn_light_count = 1;
    }
}

extern nuvec_s APIObjectZeroMomentumPC;

extern NUVEC LightingUnitDirection;

void rtlResetEx(char *o, i32 flag);
void rtlApplySetScale(void *a, struct RtlSrchView *p, void *c, i32 d, void *e, f32 f, i32 g);
f32 rtlSpecularValue(char *p);
void Unk_009b4ab0(char *p, f32 v);
void FUN_009b4400(char *obj);
void FUN_0083bb30(void *a, f32 b);
void SetLights_Specular_RTLDATA(void *a, f32 b);

struct LvlAmbient4 {
    f32 x, y, z, w;
};

i32 NuRndrSetAmbientLightSpecular(const nuvec4_s *colour);

struct Unk63de30Buf {
    int d[0xbb];
};

void FUN_009b4380(char *obj);

void FUN_0083bb30(void *a, f32 b) {
    Unk63de30Buf local = *(Unk63de30Buf *)a;
    f32 *p = (f32 *)&local;
    p[0x2c] *= b;
    p[0x2d] *= b;
    p[0x2e] *= b;
    p[0x2f] *= b;
    p[0x30] *= b;
    p[0x31] *= b;
    p[0x32] *= b;
    p[0x33] *= b;
    p[0x34] *= b;
    p[0x3e] *= b;
    p[0x3f] *= b;
    p[0x40] *= b;
    FUN_009b4380((char *)&local);
}

void FUN_0058c4b0(char *obj);

void SetLights_Specular_RTLDATA(void *a, f32 b) {
    Unk63de30Buf local = *(Unk63de30Buf *)a;
    f32 *p = (f32 *)&local;
    p[0x2c] *= b;
    p[0x2d] *= b;
    p[0x2e] *= b;
    p[0x2f] *= b;
    p[0x30] *= b;
    p[0x31] *= b;
    p[0x32] *= b;
    p[0x33] *= b;
    p[0x34] *= b;
    p[0x3e] *= b;
    p[0x3f] *= b;
    p[0x40] *= b;
    FUN_0058c4b0((char *)&local);
}

extern NUVEC g_unk00fb4b9c;
extern i32 g_unk00fb4ba8;
extern NUVEC4 g_unk029f1bec;
extern i32 g_unk00fb4bbc;
i32 NuRndrSetSpecularLightPS(const NUVEC *direction, const NUVEC4 *intensity);

static __forceinline i32 LightingSetSpecularLight(NUVEC *direction, NUVEC4 *intensity) {
    if (direction != NULL) {
        g_unk00fb4b9c = *direction;
        g_unk00fb4ba8 = 0;
    } else {
        g_unk00fb4ba8 = 1;
    }
    if (intensity != NULL) {
        g_unk029f1bec = *intensity;
        g_unk00fb4bbc = 1;
    } else {
        g_unk00fb4bbc = 0;
    }
    return NuRndrSetSpecularLightPS(direction, intensity);
}

static void FUN_0063dad0(NUVEC *direction, NUVEC4 *intensity);

// Keeps FUN_0063dad0 alive and static until its caller is in this file.
void Unk_InlineUser_0063dad0(NUVEC *a, NUVEC4 *b, NUVEC *c, NUVEC4 *d) {
    FUN_0063dad0(a, b);
    FUN_0063dad0(c, d);
}

static __forceinline void PanelLightScale(NUVEC *out, const NUVEC *in, f32 s) {
    out->x = in->x * s;
    out->y = in->y * s;
    out->z = in->z * s;
}

void FUN_0083bd40(void *c, void *b, void *a) {
    rtlResetEx((char *)b, 1);
    if (c != NULL) {
        ((void (*)(void *, void *, void *, i32, i32, f32, i32))rtlApplySetScale)(a, b, c, 0, -1, 1.0f, 0);
    }
}

const char *FUN_0083bd80(void) {
    return "";
}

char *rtlGetEnvSceneName(void) {
    return WORLD->config_file;
}

void NuLightSpotFadeSet(u32 fade);

struct nulight_s;

void NuSpecialAddShadowLight(nulight_s *light);

struct ShadowLightView {
    char pad0[4];
    char flag;
};

struct ShadowModeView {
    char pad0[0xd4];
    int mode;
};

struct ShadowObjView {
    char pad0[0x12c];
    ShadowModeView *info;
};

struct GameObject_s;
extern GameObject_s *Player[32];

struct Unk63f480Player {
    char pad0[0x1fc];
    u32 flags;
    char pad200[0x7fc - 0x200];
    nuvec_s pos;
    f32 f808;
};

extern i32 SetUnk00ed5d24(i32 value);

struct Unk2ec {
    int d[0xbb];
};

i32 NuFileExists(char *name);
void *rtlLoadSet(const char *path, variptr_u *buffer_, void *buffer_end);
struct BURN_SET *edrtlBurnoutLoad(char *filename, VARIPTR *buffer, i32 unused_end);

i32 rtlDynamicAlloc(void);
i32 rtlDynamicSetType(i32 id, i32 type);
i32 rtlDynamicEnable(i32 id, i32 enabled);

extern "C" void rtlDynamicFree(i32 id);

struct PcShadowLightView {
    i32 f0;
    u8 pad4;
    u8 b5;
    u8 b6;
    char pad7[0x119];
    f32 mtx[16];
};

extern "C" PcShadowLightView *FUN_00735140(void);
extern "C" void NuDynamicLightSetParameterf(void *light, i32 idx, f32 v);

struct LgoWorld140 {
    char pad0[0x20c];
    void *f20c;
};

struct WorldView140 {
    char pad0[0x140];
    LgoWorld140 *p140;
    char pad144[0x5380 - 0x144];
    f32 amb[3];
    f32 scale;
};

struct LgoObj {
    char pad0[0x80];
    nuvec_s pos;
    char pad8c[0x530 - 0x8c];
    char packet[0xb0];
    nuvec_s pk_intensity[3];
    nuvec_s pk_direction[3];
    nuvec_s pk_ambient;
    char pad634[0x81c - 0x634];
    nuvec_s st_ambient;
    nuvec_s st_intensity[3];
    nuvec_s st_direction[3];
    char pad870[0x1410 - 0x870];
    u32 flags;
};
struct WORLDINFO_s;
extern i32 FUN_00703d20(void *a, nuvec_s *b, nuvec_s *c, nuvec_s *d);
f32 SeekValF(f32 current, f32 target, f32 rate);

struct Unk63e9b0Owner {
    Unk63e9b0Obj *owner;
};

i32 qrand(void);
unsigned __int64 Cheats_CheckFlags(unsigned __int64 flags);

struct Unk63f0f0Block {
    i32 active;
    f32 f1;
    f32 f2;
    f32 f3;
    u32 f4;
    u32 f5;
};

f32 NuCameraFOVToFocalLen(f32 fov);
extern "C" f32 NuCameraCalcAperture(f32 focal, f32 root);
struct nucamera_s;
nucamera_s *NuCameraGetAxes(void);
numtx_s *NuCameraGetMtx(void);
void NuVecInvMtxRotateTranslate_00623ad0(nuvec_s *out, nuvec_s *v, numtx_s *m);
void Unk_007149e0(NU_POST_DOF_PARAMETERS *src);
extern u8 CutSceneCameraCTRL;
extern u8 cutscenecam_usefocusloc;
extern i32 cutscenecamchange;
extern f32 dof_fstop;
extern i32 MiniCutCam;
extern f32 cutscenecam_fstop;
extern f32 cutscenecam_focalLength;
extern f32 cutscenecam_focusDistance;
extern nuvec_s cutscenecam_focusloc;

static const f32 g_unk0086e14c = 22.0f;

#undef SHADOW_WORLD
#undef SHADOW_LIGHT

#define SHADOW_WORLD ((ShadowWorld_s *)WORLD)
#define SHADOW_LIGHT ((Unk63dc90Obj *)PCShadowCurrentLight)

struct Unk736ba0 {
    void FUN_00736ba0(void *camera, f32 *splits, i32 count);
};

f32 NuPowCached(f32 value, f32 power);
extern nucamera_s *pNuCam;

struct Unk73b470Scene;

struct Unk73b470Shadows {
    void FUN_0073b470(Unk73b470Scene *scene);
};

int NuSpecialSetClipping(int enabled, int state);
void NuSpecialClearShadowLights(void);
void NuSpecialClearShadowClipTestResults(void);
i32 NuRndrBeginScene(i32 flags);
void NuRndrEndScene(void);

// from saga-pc legoapi/lighting.cpp
extern "C" void SetSpotLightMode(void) {
    NuLightSpotFadeSet(0x80808080);
}

// TCS layout, from saga-pc legoapi/menus/screens/store.h

struct LightView_0083bfd0 {
    char pad0[0x59];
    u8 flags;
};

struct RtlWorldView {
    char pad0[0x2af4];
    char *entries;
};

extern "C" i32 rtlFindByUserId(char *entries, u32 user_id);

void Light_SetBit0(LightView_0083bfd0 *l, i32 on) {
    if (on) {
        l->flags |= 1;
    } else {
        l->flags &= ~1;
    }
}

struct Unk_0063fc20Vec {
    i32 x, y, z;
};

struct Unk_0063fc20Obj {
    char pad0[0x18];
    Unk_0063fc20Vec a;
    Unk_0063fc20Vec b;
};

void Unk_0083bff0(Unk_0063fc20Obj *o, Unk_0063fc20Vec *v) {
    o->a = *v;
    o->b = *v;
}

struct Unk_0063fc80Set {
    Unk_0063fc20Vec v[8];
    char flags[4];
    char ids[4];
    i32 count;
};

struct Unk_0063fc80Owner {
    u8 pad00[0x348 - 0x0];
    Unk_0063fc80Set *set; // 0x348
};

struct Unk_0063fc80Src {
    char pad0[0x18];
    Unk_0063fc20Vec a;
    Unk_0063fc20Vec b;
    char pad1[0x59 - 0x30];
    u8 f59;
};

void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

struct Unk_0063fc50Obj {
    u8 pad00[0x104 - 0x0];
    variptr_u buf;     // 0x104
    variptr_u buf_end; // 0x108
    u8 pad10c[0x348 - 0x10c];
    void *set; // 0x348
};

void Unk_0083c020(Unk_0063fc50Obj *o) {
    o->set = GameBufferAlloc(&o->buf, &o->buf_end, 0x6c);
}

void FUN_0083c050(Unk_0063fc80Owner *o, Unk_0063fc80Src *s, i32 id) {
    if (o->set) {
        for (i32 i = 0; i < o->set->count; i++) {
            if (o->set->ids[i] == id) {
                return;
            }
        }
        o->set->ids[o->set->count] = (char)id;
        o->set->v[o->set->count] = s->a;
        o->set->v[o->set->count + 4] = s->b;
        o->set->flags[o->set->count] = s->f59 & 1;
        o->set->count++;
    }
}

struct Unk63fd30Data {
    char pad0[0x68];
    i32 count;
};

struct Unk63fd30Owner {
    char pad0[0x2b00];
    char *data;
};

void FUN_0058e6f0(struct RtlUpdView *view, f32 v);

static f32 NuFabs(f32 f);
static f32 NuFsign(f32 f);
static i16 NuASin(f32 sin);

nuhspecial_s snake_hspecials[3];

struct SnakeSegment_s {
    NUVEC position;
    f32 ground_height; // 0x0c
    i32 yaw;           // 0x10
    i32 pitch;         // 0x14
};

struct SnakeBody_s {
    SnakeSegment_s segments[11];
    f32 scale;         // 0x108
    u16 segment_count; // 0x10c
    u16 flags;         // 0x10e
};

struct SnakeObject_s {
    u8 pad0[0x19c];
    NUVEC lower_position; // 0x19c
    u8 pad1a8[0x246 - 0x1a8];
    u16 movement_angle; // 0x246
    u8 pad248[0x530 - 0x248];
    u8 lighting_packet[0x152c - 0x530]; // 0x530
    f32 collision_scale;                // 0x152c
    u8 pad1530[0x15f0 - 0x1530];
    SnakeBody_s *snake_body; // 0x15f0
};

SnakeBody_s snakebodies[4];

void FUN_006238f0(NUMTX *m, i32 *a);

static void Unk_00641990(NUMTX *m, i32 x, i32 y) {
    i32 angles[3];
    angles[0] = x;
    angles[1] = y;
    FUN_006238f0(m, angles);
}

// Keeps Unk_00641990 alive and static until its caller is in this file.
void Unk_InlineUser_00641990(NUMTX *m, i32 *a) {
    Unk_00641990(m, a[0], a[1]);
}

struct NUGSCN_s;
i32 edppLoadPage(char *path, i8 a, NUGSCN_s *scene);
APIDEBRISSYS_s *InitGameDebris(variptr_u *cursor, variptr_u end, i32 count, i32 flags, char **names, i32 page);

struct LightingWorld_s {
    char pad0[0x152c];
    f32 f152c;
    char pad1[0x15f0 - 0x1530];
    void *p15f0;
};

i32 NuAngAdd(i32 a, i32 b);
void FUN_006238f0(NUMTX *m, i32 *a);
i32 NuSpecialExistsFn(nuhspecial_s *sp);
i32 NuSpecialDrawAt(nuhspecial_s *sp, NUMTX *mtx);

struct GameObject_s;
u16 SeekRot(u16 current, u16 target, f32 rate);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 terrain_mask);
extern f32 g_unk009ca98c;

static __forceinline void SnakeMtxSetRotationXY(NUMTX *m, i32 pitch, i32 yaw) {
    i32 ang[3];
    ang[0] = pitch;
    ang[1] = yaw;
    FUN_006238f0(m, ang);
}

struct PART_s;

struct SnakeAddPart_s {
    NUMTX *matrix; // 0x00
    i32 pad04;
    NUVEC *velocity; // 0x08
    i32 pad0c[2];
    f32 start_radius; // 0x14
    f32 end_radius;   // 0x18
    f32 gravity;      // 0x1c
    i32 pad20;
    nuhspecial_s *special; // 0x24
    i32 pad28;
    u32 flags; // 0x2c
    i32 pad30[3];
    void (*impact_fn)(PART_s *); // 0x3c
    i32 pad40[4];
    void (*stop_fn)(PART_s *); // 0x50
    i32 pad54;
    void (*draw_fn)(PART_s *); // 0x58
    i32 pad5c[16];
    f32 time_step; // 0x9c
    i32 padA0;
    void *lighting_data; // 0xa4
    i32 padA8[12];
};

void PartStop_Flickerer(PART_s *part);
i32 PartDraw_Flickerer(PART_s *part);
void PartImpact_Brick(PART_s *part);
void SetKillPartMom(NUVEC *momentum);
struct AddPartParams;
PART_s *AddPart(AddPartParams *params);
extern AddPartParams Default_ADDPART;

extern "C" void PlatOnOff(i32 index, i32 enabled);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 flags);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void PlayGruntSfx(GameObject_s *object);

// The carried object's view of the +0x9bc pointer.
struct SUPERCARRYOBJ_s {
    u32 pad0[0x58 / 4];
    nuvec_s pos; // 0x58
    u32 pad64[(0xa0 - 0x64) / 4];
    u32 flags; // 0xa0
    u32 pada4[(0x10c - 0xa4) / 4];
    u16 pad10c;
    i16 platform; // 0x10e
    u32 pad110[(0x120 - 0x110) / 4];
    u16 pad120;
    u16 flags122; // 0x122
};

void edppClearPage(i8);

void edppStopPage(i8);

extern "C" i32 LookupDebrisEffectPageOnly(char *name, char page);
extern void DebrisStatusAlwaysOn(i32 *handle);
extern void DebrisStatusAlwaysOff(i32 *handle);
struct WORLDINFO_s *WorldInfo_CurrentlyActive(void);

struct UnkWorldPage {
    char pad0[0x2adc];
    u8 page; // 0x2adc
};

struct UnkWorldPage2 {
    char pad0[0x2adc];
    u8 page;
    char pad1[7];
    i32 startPage;
};

void FUN_005818d0(i32 v);
void SetUnk00a28cd0(i32 v);
extern "C" void edanimStartPage(i32 page);

extern "C" void edanimStopPage(i32 page);
void edppStopPage(i8 page);
void DebFreeAllCreatedEffects(void);

struct Unk6425e0Fx {
    char pad0[8];
    i32 (*effects)[5];
};

struct Unk6425e0P138 {
    char pad0[8];
    i32 *effects;
};

struct Unk6425e0Obj {
    char pad0[0x12c];

    struct {
        char pad0[0x64];
        u32 flags;
    } *p12c;

    char pad1[8];
    Unk6425e0P138 *p138;
};

void AddVariableShotDebrisEffectTimed1(i32 effect, NUVEC *position, i32 count, f32 time, i16 z_rotation, i16 y_rotation,
                                       NUMTX *particle_orientation);

// Keeps the vector wrapper copies above alive.
void Unk_InlineUser_VecWrap_0063db80(f32 *v) {
    NuVec4NormInline(v, v + 4);
}

struct Unk644650Gizmo {
    char pad0[0xa0];
    u32 f_a0;
};

struct Unk644650Player {
    char pad0[0x1fc];
    u32 flags;
    char pad200[0x9bc - 0x200];
    Unk644650Gizmo *gizmo;
    char pad9c0[0x9db - 0x9c0];
    i8 b9db;
};

extern i32 LEGOCONTEXT_SUPERCARRY;
extern void GizmoBlowup_SetVisibility(GIZMOBLOWUP_s *blowup, i32 visible);

struct SCSlot {
    u8 used;
    u8 b1;
    u8 pad2[2];
    f32 f4;
    void *p[2];
    void *blowup;
    char pad14[0xc];
};

SCSlot g_unk00ad1080[1];
extern i16 g_unk0096197c;
extern i16 LEGOACT_SUPERCARRY_IDLE;
extern f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 subtract_blend_out);
i32 FUN_005f5350(GameObject_s *obj, struct Unk5f5350TgtA *a, struct Unk5f5350TgtB *b);
struct Slot00ad1080;
Slot00ad1080 *Unk_00642ac0(void *p);
extern GameObject_s *player;
extern GameObject_s *player2;

static __inline SCSlot *SCSlot_Alloc() {
    for (i32 i = 0; i < 1; i++) {
        if (!g_unk00ad1080[i].used) {
            return &g_unk00ad1080[i];
        }
    }
    return 0;
}

u32 FUN_00642c00(char *obj, void *special, u16 target, f32 *out, f32 *out2, i16 *rot, f32 *size);

#define OF(o, T, off) (*(T *)((char *)(o) + (off)))

extern nuvec_s v001;
PLAYERITEMTYPE_s *PlayerItemType_FindFromIx(i32 ix);
i32 PlayerItems_DontPickUpItemType(GameObject_s *obj, PLAYERITEMTYPE_s *type);

static char *FUN_00644ab0(GameObject_s *obj, char *w, char *p2) {
    struct {
        f32 best;
        char *found;
    } res;

    nuvec_s dv;
    nuvec_s rot;
    char *e;
    i32 i;
    res.best = 100000.0f;
    NuVecRotateY(&rot, (nuvec_s *)((f32 *)&v001), OF(obj, u16, 0x5a));
    e = OF(w, char *, 0x5230);
    i = 0;
    res.found = 0;
    if (e == 0) {
        goto done;
    }
    i32 n = OF(w, i32, 0x5228);
    if (i < n) {
        do {
            if (p2 != 0) {
                e = p2;
                i = n;
            }
            u32 fl = OF(e, u32, 0xa0);
            if ((fl & 1) == 0 && (fl & 0x800000) != 0 && (fl & 0x4000) != 0 && (fl & 0x8000) != 0 && (OF(e, u16, 0xa8) & 5) != 0 &&
                (OF(e, i16, 0x10e) == -1 || OF(obj, i16, 0x15b8) != OF(e, i16, 0x10e))) {
                u32 pf = OF(OF(OF(obj, void *, 0x54), void *, 0x24), u32, 0x148);
                void *it;
                if (((pf & 0x80000000) == 0 || (OF(e, u16, 0xa8) & 4) == 0) &&
                    ((pf & 0x200) == 0 || (OF(obj, u32, 0x1418) & 0x400000) != 0 ||
                     (it = PlayerItemType_FindFromIx(OF(OF(e, char *, 0xb0), i8, 0x106))) == 0 || (OF(it, u64, 0x30) & 0x200000) == 0) &&
                    ((OF(e, u8, 0xa8) & 4) == 0 || (it = PlayerItemType_FindFromIx(OF(OF(e, char *, 0xb0), i8, 0x106))) == 0 ||
                     PlayerItems_DontPickUpItemType(obj, (PLAYERITEMTYPE_s *)it) == 0) &&
                    !(OF(e, f32, 0x68) > OF(obj, f32, 0x194))) {
                    f32 d = NuVecDistSqr((nuvec_s *)(e + 0x58), (nuvec_s *)((char *)obj + 0x80), &dv);
                    if (d < res.best) {
                        f32 r = OF(obj, f32, 0x1dc) + OF(e, f32, 0xb4) + 0.25;
                        if (d < r * r) {
                            if (dv.x * rot.x + dv.z * rot.z > 0.0) {
                                res.best = d;
                                res.found = e;
                            } else if ((OF(e, u8, 0xa8) & 4) != 0) {
                                f32 t = d * 2.0f;
                                if (t < res.best) {
                                    res.best = t;
                                    res.found = e;
                                }
                            }
                        }
                    }
                }
            }
            n = OF(w, i32, 0x5228);
            i++;
            e += 0x12c;
        } while (i < n);
    }
    if (Player[0] != 0 && Player[1] != 0 && ((void *)obj == Player[0] || (void *)obj == (void *)Player[1])) {
        void *o = (void *)Player[OF(obj, i8, 0x24c) == 0];
        if (OF(o, i8, 0x9db) == LEGOCONTEXT_SUPERCARRY) {
            e = OF(o, char *, 0x9bc);
            if ((OF(e, u8, 0xa8) & 2) != 0) {
                f32 d = NuVecDistSqr((nuvec_s *)(e + 0x58), (nuvec_s *)((char *)obj + 0x80), &dv);
                if (d < res.best) {
                    f32 r = OF(obj, f32, 0x1dc) + OF(e, f32, 0xb4) + 0.25;
                    if (d < r * r && rot.z * dv.z + rot.x * dv.x > 0.0) {
                        res.found = e;
                    }
                }
            }
        }
    }
done:
    return res.found;
}

u16 SeekRot(u16 current, u16 target, f32 rate);
u16 TurnRot(u16 current, u16 target, i32 rate, i32 *difference);
struct Unk00ad1080 *SuperCarry_FindCoopCarryByObj(struct GameObject_s *obj);

extern i16 LEGOACT_SUPERCARRY_WALK;
struct CHARACTERMODEL_s;
f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);

static __forceinline i32 SuperCarry_Walk(GameObject_s *obj, u16 angle, f32 speed) {
    OF(obj, nuvec_s, 0x1440).x = NuSinApprox(angle) * speed;
    OF(obj, nuvec_s, 0x1440).z = NuCosApprox(angle) * speed;
    return 0;
}

static char *FUN_00644ab0(GameObject_s *obj, char *w, char *p2);

// Keeps FUN_00644ab0 alive and static until its callers (0x00645f20 ..
// 0x00646d80) are in this file.
char *Unk_InlineUser_00644ab0(GameObject_s *obj, char *w, char *p) {
    char *a = FUN_00644ab0(obj, w, 0);
    char *b = FUN_00644ab0(obj, w, p);
    return a ? a : b;
}

void InitGameObjectLights(void) {
    for (i32 i = 0; i < 64; ++i) {
        Obj[i].dynamic_light_id = -1;
        for (i32 j = 0; j < 5; j++) {
            if (Obj[i].lights[j].light != 0) {
                NuDynamicLight::destroy(Obj[i].lights[j].light);
                Obj[i].lights[j].light = 0;
            }
        }
    }
    GameObject_s *object = Obj;
    for (i32 i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
        if ((object->flags1fc & 1) && (object->flags1fc & 0x2000)) {
            object->dynamic_light_id = rtlDynamicAlloc();
            if (object->dynamic_light_id != -1) {
                rtlDynamicSetType(object->dynamic_light_id, 2);
                rtlDynamicEnable(object->dynamic_light_id, 0);
            }
        }
    }
}
