// from lb1 gameapi/screen_unk.cpp

#include "../batman/leveldata_unk.h"
#include "../batman/pcsettings_unk.h"
#include "../nu2api/nu2api_types.h"
#include "../nu2api/nu3d/pc/pc_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gamefog_unk.h"
#include "streamstate_unk.h"

struct nuhspecial_s;

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
static void NuPrim2DAddCLR(u32 c);
static void NuPrimPushCoordSystemInline(i32 cs);
static void NuPrimPopCoordSystemInline(void);

#include "../nu2api/nu3d/nucamera.h"
#include "../nu2api/nu3d/nugscn_unk.h"
#include "../nu2api/nu3d/numtl.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec4.h"
#include "fade_unk.h"
#include "gamecamera_unk.h"

struct FADEMTL_s {
    u8 pad0[0x40];
    u32 b0 : 4;
    u32 b4 : 2;
    u32 b6 : 2;
    u32 b8 : 2;
    u32 b10 : 2;
    u32 b12 : 2;
    u32 b14 : 2;
    u32 b16 : 2;
    u32 b18 : 1;
    u8 pad1[0x70 - 0x44];
    f32 opacity;
    u16 texture_id;
    u16 sort_priority;
};

i32 g_unk0095f834 = 1;
f32 g_backdropColourBlend = 24.0f;
f32 g_unk00eca538 = 24.0f;
static f32 GameFogDefaultFStop = 22.0f;
extern "C" f32 ScreenPauseFadeSpeed = 2.0f;
i32 g_unk0095f84c = 1; // clear_screen_onstill
Fade g_unk0095f8f0;
BlackWipe g_unk0095f8f8;
StillScreenWipe g_unk0095f900;
StillScreen g_unk0095f908;
SpinWipe g_unk0095f910;
CrossFade g_unk0095f918;
BlackCrossFade g_unk0095f920;
i32 g_unk0095f9f8 = 10240; // screen rect width
i32 g_unk0095f9fc = 3584;  // screen rect height
nuhspecial_s RenderBackdropSpecials[4] = {0};
f32 GameFogTime = 0.0f;
void *GameFogSet = 0;
f32 GameFogDuration = 0.0f;
static numtl_s *pause_rndr_mtl = 0;
GameFog_unk GameFogOld = {0};
f32 dof_fstop = 0.0f;
i32 GameFogSnap = 0;
nuhspecial_s FadeLoop_ObjHSpecial = {0};
f32 MainRenderTime = 0.0f;
f32 MainRenderTargetTime = 0.0f;
static GameFog_unk GameFogNew = {0};
GameFog_unk GameFog = {0};
i32 back_rgba[2] = {0};
FADEMTL_s *g_unk0105b7f0 = 0;
FADEMTL_s *g_unk00a97cec = 0;
numtl_s *g_unk00a97cf0 = 0;
struct NUGSCN_s *FadeLoop_ObjScene = 0;
NUGSCN_s *backdrop_scene = 0;
f32 g_backdropColourTarget0 = 0.0f;
f32 g_backdropColourTarget1 = 0.0f;
f32 g_backdropColourTarget2 = 0.0f;
f32 g_backdropColourTarget3 = 0.0f;
f32 g_backdropColourTarget4 = 0.0f;
f32 g_unk0105b81c = 0.0f;
f32 g_unk0105b820 = 0.0f;
f32 g_unk0105b824 = 0.0f;
f32 g_unk0105b828 = 0.0f;
f32 g_unk0105b82c = 0.0f;
f32 g_unk0105b830 = 0.0f;
i32 g_unk0105b834 = 0;
u8 ScreenGrabNeeded = 0;
i32 screendump = 0;
i32 g_unk00a97d34 = 0;
i32 g_unk00a97d3c = 0;
void *g_unk00a97d48 = 0;
f32 g_unk00a97d4c = 0.0f;
i32 g_unk00a97d54 = 0; // old_pause_state
i32 g_unk00a97d58 = 0;
i32 g_unk00a97d5c = 0; // LevelCompletionFallbackFlagPC
f32 pause_fade = 0.0f;
i32 g_unk00a97d64 = 0;
// screendump
i32 (*g_unk00a97d68)(void) = 0; // PauseRenderOffFn
FadeSystem FadeSys;
static i32 g_unk00a97da4 = 0;
static i32 g_unk00a97da8 = 0;
i32 g_unk00a97dac = 0;
i32 g_unk00a97db0 = 0; // screen rect x
i32 g_unk00a97db4 = 0; // screen rect y

extern i32 g_unk0095f628;
extern i32 g_unk0095f62c;

struct numtl_s;

// Fade class inline members (fade_unk.h), emitted here in class order: ctor,
// dtor, GetFadeType, scalar deleting dtor.

FadeBase::FadeBase() : info(NULL) {
}

FadeBase::~FadeBase() {
}

Fade::Fade() {
}

Fade::~Fade() {
}

BlackWipe::BlackWipe() {
}

BlackWipe::~BlackWipe() {
}

StillScreenWipe::StillScreenWipe() {
}

StillScreenWipe::~StillScreenWipe() {
}

CrossFade::CrossFade() {
}

CrossFade::~CrossFade() {
}

BlackCrossFade::BlackCrossFade() {
}

BlackCrossFade::~BlackCrossFade() {
}

SpinWipe::SpinWipe() {
}

SpinWipe::~SpinWipe() {
}

StillScreen::StillScreen() {
}

StillScreen::~StillScreen() {
}

NuMusic music_man;

i32 NuRndrBeginScene(i32 flags);
char *NuVpGetCurrentViewport(void);
void NuRndrClear(i32 clear_flags, i32 background_colour, f32 alpha);
void NuRndrRectUV2di(i32 x, i32 y, i32 width, i32 height, f32 u0, f32 v0, f32 u1, f32 v1, u32 colour, void *material);
void NuRndrGradRectUV2di(i32 x, i32 y, i32 w, i32 h, f32 u0, f32 v0, f32 u1, f32 v1, u32 *colours, numtl_s *material);
void NuRndrEndScene();

i32 NuSpecialDrawAtAlpha(nuhspecial_s *, NUMTX *, f32, i32);

int NuSpecialExistsFn(nuhspecial_s *sp);

struct Unk_005a3e80_s {
    Unk_005a3e80_s *Get();
};

Unk_005a3e80_s *Unk_005a3e80_s::Get() {
    return this;
}

int NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 unused);

void NuGScnUpdate(void *scene, f32 delta);
numtl_s *NuMtlCreate(i32 count);
void NuMtlUpdate(numtl_s *);

void BackDrop_ClearColourTargets(void) {
    g_backdropColourTarget0 = 0.0f;
    g_backdropColourTarget1 = 0.0f;
    g_backdropColourTarget2 = 0.0f;
    g_backdropColourTarget3 = 0.0f;
    g_backdropColourTarget4 = 0.0f;
    g_backdropColourBlend = 0.0f;
}

void BackDrop_ResetColours(void) {
    g_unk0105b81c = 0.0f;
    g_unk0105b820 = 0.0f;
    g_unk0105b824 = 0.0f;
    g_unk0105b828 = 0.0f;
    g_unk0105b82c = 0.0f;
    g_unk00eca538 = 0.0f;
    g_unk0105b830 = 0.0001f;
    g_backdropColourTarget0 = 0.0f;
    g_backdropColourTarget1 = 0.0f;
    g_backdropColourTarget2 = 0.0f;
    g_backdropColourTarget3 = 0.0f;
    g_backdropColourTarget4 = 0.0f;
    g_backdropColourBlend = 0.0f;
}

extern f32 FRAMETIME;
f32 SeekLinearF(f32 current, f32 target, f32 step);
#define RenderBackdropBlack g_unk0105b834
#define RenderBackdropTopR g_unk0105b81c
#define RenderBackdropTopG g_unk0105b820
#define RenderBackdropTopB g_unk0105b824
#define RenderBackdropBottomR g_unk0105b828
#define RenderBackdropBottomG g_unk0105b82c
#define RenderBackdropBottomB g_unk00eca538
#define RenderBackdropWait g_unk0105b830
#define RenderBackdropTargetTopR g_backdropColourTarget0
#define RenderBackdropTargetTopG g_backdropColourTarget1
#define RenderBackdropTargetTopB g_backdropColourTarget2
#define RenderBackdropTargetBottomR g_backdropColourTarget3
#define RenderBackdropTargetBottomG g_backdropColourTarget4
#define RenderBackdropTargetBottomB g_backdropColourBlend

// from saga-pc legoapi/screen.cpp
void BackDrop_UpdateColours(i32 instant) {
    if (RenderBackdropBlack) {
        RenderBackdropTopR = 0.0f;
        RenderBackdropTopG = 0.0f;
        RenderBackdropTopB = 0.0f;
        RenderBackdropBottomR = 0.0f;
        RenderBackdropBottomG = 0.0f;
        RenderBackdropBottomB = 0.0f;
        return;
    }
    if (RenderBackdropWait > 0.0f) {
        RenderBackdropWait -= FRAMETIME;
        if (!(RenderBackdropWait <= 0.0f)) {
            return;
        }
        if (instant) {
            RenderBackdropTargetTopB = 0.0f;
            RenderBackdropTargetTopG = 0.0f;
            RenderBackdropTargetTopR = 0.0f;
            RenderBackdropTargetBottomB = 0.0f;
            RenderBackdropTargetBottomG = 0.0f;
            RenderBackdropTargetBottomR = 0.0f;
        } else {
            BackDrop_ClearColourTargets();
        }
        return;
    }
    if (RenderBackdropTopR == RenderBackdropTargetTopR && RenderBackdropTopG == RenderBackdropTargetTopG &&
        RenderBackdropTopB == RenderBackdropTargetTopB && RenderBackdropBottomR == RenderBackdropTargetBottomR &&
        RenderBackdropBottomG == RenderBackdropTargetBottomG && RenderBackdropBottomB == RenderBackdropTargetBottomB) {
        RenderBackdropWait = (f32)((f64)qrand() * (f64)(1.0f / 65535.0f) * 2.5 + 2.5);
        return;
    }
    {
        f32 step = (f32)(FRAMETIME * 10.0);
        RenderBackdropTopR = SeekLinearF(RenderBackdropTopR, RenderBackdropTargetTopR, step);
        RenderBackdropTopG = SeekLinearF(RenderBackdropTopG, RenderBackdropTargetTopG, step);
        RenderBackdropTopB = SeekLinearF(RenderBackdropTopB, RenderBackdropTargetTopB, step);
        RenderBackdropBottomR = SeekLinearF(RenderBackdropBottomR, RenderBackdropTargetBottomR, step);
        RenderBackdropBottomG = SeekLinearF(RenderBackdropBottomG, RenderBackdropTargetBottomG, step);
        RenderBackdropBottomB = SeekLinearF(RenderBackdropBottomB, RenderBackdropTargetBottomB, step);
    }
}

extern "C" NUGSCN *NuGScnRead(VARIPTR *buf, VARIPTR buf_end, char *path);

void BackDrop_Init(char *path, VARIPTR *buffer, VARIPTR *end) {
    NUGSCN *scene = (NUGSCN *)backdrop_scene;
    if (scene == NULL) {
        scene = NuGScnRead(buffer, *end, path);
        backdrop_scene = scene;
    }
    memset(RenderBackdropSpecials, 0, sizeof(RenderBackdropSpecials));
    if (scene == NULL) {
        return;
    }
    NuSpecialFind((nugscn_s *)backdrop_scene, &RenderBackdropSpecials[0], "ball1", 1);
    NuSpecialFind((nugscn_s *)backdrop_scene, &RenderBackdropSpecials[1], "ball2", 1);
    NuSpecialFind((nugscn_s *)backdrop_scene, &RenderBackdropSpecials[2], "ball3", 1);
    NuSpecialFind((nugscn_s *)backdrop_scene, &RenderBackdropSpecials[3], "ball4", 1);
}

// from saga-pc legoapi/screen.cpp
void BackDrop_Update(f32 dt) {
    if (backdrop_scene != NULL) {
        NuGScnUpdate(backdrop_scene, (f32)(dt * 60.0));
    }
}

void NuGScnRemove(nugscn_s *);
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);

void BackDrop_Draw(f32 alpha, i32 flag);

struct Unk005a46b0Obj {
    u8 pad00[0x3eb8 - 0x0];
    i32 count;      // 0x3eb8
    char *specials; // 0x3ebc
};

extern "C" void NuSpecialSetVisibility(void *special_ptr, int visible, int unk);

struct Unk005a4620Obj {
    char pad0[0x104];
    char *pos;
    char *end;
    char pad10c[0x140 - 0x10c];
    void *f140;
    char pad144[0x53b8 - 0x144];
    i32 count;
    char *specials;
};

int NuSpecialFindSubstr(nugscn_s *scene, nuhspecial_s *dest, char *pattern, int capacity, int flags);

void HideAllSpecials(Unk005a46b0Obj *obj) {
    if (obj->specials != 0) {
        for (i32 i = 0; i < obj->count; i++) {
            NuSpecialSetVisibility(obj->specials + i * 12, 0, 0);
        }
    }
}

void FUN_00409140(void);
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

extern struct nucamera_s *pNuCam;

struct FogSet_unk {
    f32 start;               // 0x00
    f32 end;                 // 0x04
    u32 colour;              // 0x08
    i32 low_quality_density; // 0x0c
    u32 low_quality_colour;  // 0x10
    u8 pad14[0x18 - 0x14];
    u8 depth_of_field_fstop; // 0x18
    u8 b19;                  // 0x19
    u8 pad1a[0x2c - 0x1a];
    f32 density; // 0x2c
    u8 pad30[0x40 - 0x30];
    f32 f40;
    f32 f44;
};

struct FogWorld_unk {
    u8 pad0[0x2af4];
    char *rtl_set; // 0x2af4
};

struct FogCutStop_unk {
    u8 pad0[0x50];
    u8 flags; // 0x50
};
struct RtlLightView;
RtlLightView *rtlFindNearestLight(char *base, NUVEC *pos);
struct Unk5a5330Flags;
struct CutStopInfo_unk;
extern CutStopInfo_unk *g_unk0105c230; // CutStopInfo
extern i32 CUTSTOPGAME;
extern struct nucamera_s *pNuCam;

struct CutStopInfo_unk {
    u8 pad0[0x70];
    f32 camera_near_clip; // 0x70
    u8 pad74[0xec - 0x74];
    u16 camera_far_clip; // 0xec
};

struct LEVEL_DISPLAY_unk {
    u8 pad0[4];
    f32 near_clip; // 0x04
    u16 far_clip;  // 0x08
    u8 bg_red_top;
    u8 bg_red_bottom;
    u8 bg_green_top;
    u8 bg_green_bottom;
    u8 bg_blue_top;
    u8 bg_blue_bottom;
};

struct WorldArea_unk {
    u8 pad0[0x7c];
    u8 flags; // 0x7c
    u8 pad7d[0xbc - 0x7d];
};

struct WorldLevel_unk {
    u8 pad0[0x124];
    i32 area_index; // 0x124
    u8 pad128[4];
    LEVELDATA_s *current_level; // 0x12c
    WorldArea_unk *area;        // 0x130
};
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
extern LEVELDATA_s *TITLES_LDATA; // TITLES_LDATA
extern LEVELDATA_s *STATUS_LDATA;
extern LEVELDATA_s *CREDITS_LDATA;

extern u8 CutSceneCameraCTRL;
extern f32 cutscenecam_focalLength;
f32 NuCameraFocalLenToFOV(f32 focal_length);
void SetUnk0099efec(f32 a, f32 b);

#define CAMF(o) (((f32 *)pNuCam)[(o) / 4])
#undef CAMF

// from saga-pc legoapi/screen.cpp
void KeepPointOnScreen(NUVEC *position, NUVEC *velocity) {
    if ((f64)position->x < (f64)-0.85f) {
        position->x = -0.85f;
        if (velocity != NULL) {
            velocity->x = 0.0f;
        }
    } else if ((f64)position->x > (f64)0.85f) {
        position->x = 0.85f;
        if (velocity != NULL) {
            velocity->x = 0.0f;
        }
    }
    if ((f64)position->y < (f64)-0.85f) {
        position->y = -0.85f;
        if (velocity != NULL) {
            velocity->y = 0.0f;
        }
    } else if ((f64)position->y > (f64)0.85f) {
        position->y = 0.85f;
        if (velocity != NULL) {
            velocity->y = 0.0f;
        }
    }
}

extern i32 g_unk00acb7e8;

void FUN_007284b0(i32 a, i32 b);
extern "C" i32 NuMtlSetCurrentRenderPlane(i32 render_plane);
extern numtl_s *NuMtlCreate3D(i32 count);

extern "C" i32 FUN_0073c990(f32 v);

struct Unk5a5330Flags {
    char pad0[0x50];
    int flags;
};

struct Unk5a5330Inner {
    Unk5a5330Flags **ppp;
};

struct Unk5a5330Ref {
    Unk5a5330Flags **inner;
    int kind;
};

struct Unk5a5330World {
    char pad0[0x12c];
    int f12c;
    char pad130[0x2af0 - 0x130];
    Unk5a5330Ref *ref;
};
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;

void NuRndrRect2di(i32 x, i32 y, i32 w, i32 h, u32 colour, void *material);
void FUN_0061ce10(void *p);

struct PauseFadeView {
    u8 direction;
    char pad[3];
    f32 fade;
};

extern "C" i32 FUN_0073c990(f32 v);
extern i32 PS2_VREZ_W;
extern i32 PS2_VREZ_H;
extern i32 PS2_REZ_W;
extern i32 PS2_REZ_H;
struct PrimMtl;
void FUN_006f5b20(u32 a, u32 b, PrimMtl *c);
void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);
void NuPrimFlushCount(void);
void SetUnk029f2d88(i32 v);

void Unk_00839a50(void) {
}

void NeedScreenGrab(i32 needed) {
    ScreenGrabNeeded = needed != 0;
}

u8 IsScreenGrabNeeded(void) {
    return ScreenGrabNeeded;
}

#define MIN(a, b) ((a) < (b) ? (a) : (b))

#define MAX(a, b) ((a) > (b) ? (a) : (b))

extern "C" {}

extern f32 FRAMETIME;

extern i32 NetPaused;

extern i32 editor_active;

// from saga-pc legoapi/screen.cpp
extern "C" void DrawPauseFade(void) {
    if (editor_active != 0 || screendump != 0) {
        return;
    }
    if (Paused == 0 && NetPaused == 0) {
        pause_fade = MAX(pause_fade - FRAMETIME * ScreenPauseFadeSpeed, 0.0f);
    } else {
        pause_fade = MIN(FRAMETIME * ScreenPauseFadeSpeed + pause_fade, 1.0f);
    }
}

void BackDrop_Draw(f32, i32);

void NuRndrGradClear(i32 clear_flags, i32 top_colour, i32 bottom_colour, f32 alpha);

void NuCameraSet(i32 a);

extern struct nucamera_s *pNuCam;

struct FadeMtlOpaque;
void NuRndrGradRect2di(i32 x, i32 y, i32 w, i32 h, u32 *colours, void *mtl);

struct USEFULMTL_s;
extern USEFULMTL_s *SolidMtl;
extern i32 Paused;   // Paused
extern i32 GAMEDEMO; // GAMEDEMO
extern i32 g_unk00ab39e0;
extern i32 g_unk00acafd0;
extern i32 g_unk00acb7a4;
extern LEVELDATA *NewLData;    // NewLData
extern LEVELDATA_s *LastLData; // LastLData

extern NUMTX numtx_identity;
void NuFrameBegin(void);
f32 NuFrameEnd(void);

extern f32 g_unk00a95fe4; // DEFAULTFRAMETIME
void SetQFont2D();
extern "C" void Text3D(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green, u8 blue);
float SeekLinearF(float current, float target, float step);

// from saga-pc legoapi/screen.cpp
void FadeLoop_SetObj(struct NUGSCN_s *scene, char *name) {
    FadeLoop_ObjScene = scene;
    if (scene != NULL && NuSpecialFind((nugscn_s *)scene, &FadeLoop_ObjHSpecial, name, 1) == 0) {
        FadeLoop_ObjScene = NULL;
    }
}

// from saga-pc legoapi/screen.cpp
void FadeLoop_DrawObj(float alpha) {
    if (FadeLoop_ObjScene != NULL && NuSpecialExistsFn(&FadeLoop_ObjHSpecial)) {
        NUVEC scale = {0.125f, 0.125f, 0.125f};
        NUMTX matrix;
        NuMtxSetScale(&matrix, &scale);
        matrix.m32 = 1.0f;
        NuSpecialDrawAtAlpha(&FadeLoop_ObjHSpecial, &matrix, alpha, 0);
    }
}

void FUN_008399a0(void) {
    f32 target;
    if (g_unk00acb7e8 != 0) {
        g_unk00acb7e8 = 0;
        g_unk00a97d4c = 0.0f;
        return;
    }
    if (CUTSTOPGAME != 0 || (g_unk0095f628 != -1 && GameCam->mode == g_unk0095f628) ||
        (g_unk0095f62c != -1 && GameCam->mode == g_unk0095f62c && g_unk00acb110 != 0)) {
        target = 1.0f;
    } else {
        target = 0.0f;
    }
    g_unk00a97d4c = SeekLinearF(g_unk00a97d4c, target, FRAMETIME * 2.0f);
}
