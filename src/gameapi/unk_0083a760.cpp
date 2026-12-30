// from lij1 legoapi/screen.cpp

#include "../nu2api/nucore/common.h"
#include <new>
#include <stddef.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
#include <string.h>
#include <stdio.h>
struct numtx_s;

typedef struct nuvec_s {
    // size 0xc
    f32 x;
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

typedef struct NUVEC4 {
    // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    u8 pad0c[0x4];
} NUVEC4;

typedef struct numtx_s {
    // size 0x40

    union { // size 0x40

        struct {     // size 0x40
            f32 m00; // 0x00
            f32 m01; // 0x04
            f32 m02; // 0x08
            f32 m03; // 0x0c
            f32 m10; // 0x10
            f32 m11; // 0x14
            f32 m12; // 0x18
            f32 m13; // 0x1c
            f32 m20; // 0x20
            f32 m21; // 0x24
            f32 m22; // 0x28
            f32 m23; // 0x2c

            union { // size 0xc

                struct {     // size 0xc
                    f32 m30; // 0x30
                    f32 m31; // 0x34
                    f32 m32; // 0x38
                };

                NUVEC translation;
            }; // 0x30

            f32 m33; // 0x3c
        };

        NUVEC4 rows[4];
    }; // 0x00
} NUMTX;

void NuMtxSetScale(NUMTX *matrix, NUVEC *scale);
struct nuhspecial_s;
typedef struct nuhspecial_s nuhspecial_s;

struct nuhspecial_s {
    u8 pad00[0xc];
};

struct numtl_s;
struct NUVEC4;
struct nucamera_s;
extern unsigned char *g_unk01059d1c;

enum FADETYPE_VALUE {
    FADE_TYPE_NONE = -1,
    FADE_TYPE_SCREEN = 0,
    FADE_TYPE_WIPE = 1,
    FADE_TYPE_STILL_WIPE = 2,
    FADE_TYPE_STILL = 3,
};

struct FADEINFO_s;

struct FADETYPE {        // size 0x4
    FADETYPE_VALUE type; // 0x0
};

class FadeBase {
  public:
    FADEINFO_s *info;

    FadeBase() : info(NULL) {
    }

    virtual ~FadeBase();
    virtual void Init(FADEINFO_s *info) = 0;
    virtual void InitFade() = 0;
    virtual void UpdateFade() = 0;
    virtual void DrawFade() = 0;
    virtual FADETYPE_VALUE GetFadeType() const = 0;
};

struct FADEINFO_s {
    // size 0x2c
    u32 direction;
    f32 fade; // 0x4
    u8 pad08[0x8];
    i32 stage; // 0x10
    u8 pad14[0x10];
    FADETYPE_VALUE pending_type; // 0x24
    i32 fade_started;            // 0x28
};

class FadeSystem : public FADEINFO_s { // size 0x2c
  public:
    FadeSystem() {
    }

    ~FadeSystem() {
    }

    void SetFadeStarted(i32 started) {
        fade_started = started;
    }

    i32 GetFadeStarted() {
        return fade_started;
    }

    void SetFade(f32 value) {
        fade = value;
    }

    FADETYPE_VALUE GetPendingType() {
        return pending_type;
    }

    void Init();
    void Update();
    void Draw();
    void SetStage(char stage);
    i32 SetFade(FADETYPE const &type, u32 frames);
    i32 AddFade(FadeBase *fade);
};

class Fade : public FadeBase {
  public:
    void Init(FADEINFO_s *state);
    void InitFade();
    void UpdateFade();
    void DrawFade();
    FADETYPE_VALUE GetFadeType() const;
};

extern "C" Fade fade;
extern "C" f32 MainRenderTime;
typedef struct FadeBase FadeBase;

typedef struct nucamera_s {
    // size 0x78
    NUMTX mtx;
    u8 pad40[0x8];
    f32 near_clip; // 0x48
    f32 far_clip;  // 0x4c
    u8 pad50[0x1c];
    NUVEC scale; // 0x6c
} NUCAMERA;

extern "C" void NuCameraSet(NUCAMERA *camera);

typedef struct numtl_s {
    // size 0x2c4

    union { // size 0x2
        u16 flags;

        struct {                // size 0x2
            i16 in_use : 1;     // 0x000:0 pool slot taken
            i16 flag_02 : 1;    // 0x000:1
            i16 flag_04 : 1;    // 0x000:2
            i16 flag_08 : 1;    // 0x000:3
            i16 sort_layer : 8; // 0x000:4 major display sort key
        };
    }; // 0x000

    u8 pad02[0x2c2];
} NUMTL;

int NuSpecialDrawAt(struct nuhspecial_s *, struct numtx_s *, int);
typedef i32 (*NuSpecialDrawAt_fn)(nuhspecial_s *, NUMTX *);

void BackDrop_Draw(f32, i32);
extern "C" void NoRender(void);
extern "C" i32 back_rgba[2];
extern "C" FadeSystem FadeSys;
void NuRndrEndScene(void);
extern "C" i32 NuRndrBeginScene(i32 begin_flags);
extern "C" void NuRndrClear(i32 clear_flags, i32 bg_colour, f32 alpha);
extern "C" void NuRndrGradClear(i32 clear_flags, i32 top_colour, i32 bottom_colour, f32 alpha);
extern "C" void NuRndrRectUV2di(i32 x, i32 y, i32 width, i32 height, f32 u0, f32 v0, f32 u1, f32 v1, i32 colour, struct numtl_s *material);

void NuRndrGradRectUV2di(int, int, int, int, float, float, float, float, unsigned int *, struct numtl_s *);
typedef void (*NuRndrGradRectUV2di_fn)(i32 x, i32 y, i32 width, i32 height, f32 u0, f32 v0, f32 u1, f32 v1, u32 *colours, void *material);

extern NUMTX numtx_identity;
extern NUMTL *pause_rndr_mtl;
void FUN_005e6400(void);
extern f32 lij1_var_00ac15e8;
extern f32 lij1_var_00ac15ec;
void BackDrop_Draw(f32 alpha, i32 flag);

void FUN_0083a760(nuhspecial_s *sp) {
    numtx_s mtx;
    nuvec_s scale;
    scale.x = scale.y = scale.z = (f32)(((f32 *)(*(struct nucamera_s **)&g_unk01059d1c))[0x50 / 4] * (f64)0.1f * 0.5);
    NuMtxSetScale(&mtx, &scale);
    f32 *c = (f32 *)(*(struct nucamera_s **)&g_unk01059d1c);
    mtx.m30 = c[0x30 / 4];
    mtx.m31 = c[0x34 / 4];
    mtx.m32 = c[0x38 / 4];
    f32 sv8 = lij1_var_00ac15ec;
    f32 svc = lij1_var_00ac15e8;
    lij1_var_00ac15ec = 0.0f;
    FUN_005e6400();
    ((NuSpecialDrawAt_fn)NuSpecialDrawAt)(sp, &mtx);
    lij1_var_00ac15ec = sv8;
    lij1_var_00ac15e8 = svc;
    FUN_005e6400();
}

// from lb1 gameapi/screen_unk.cpp
typedef struct LEVELDATA_s {
    u8 pad00[0x64];
    u32 flags; // 0x64
    u8 pad68[0x43];
    i8 area_index; // 0xab
    u8 padac[0xa4];
} LEVELDATA;

static f32 FUN_00839e90(i32 angle) {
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

extern f32 lb1_var_00a97d4c;
static f32 FUN_00839e90(i32 angle);

struct FADEMTL_s {
    u8 pad00[0x78];
};

extern FADEMTL_s *g_unk0105b7fc;
i32 NuRndrBeginScene(i32 flags);
void FUN_00846e20(void *);
typedef void (*FUN_00846e20_fn)();
struct Unk5a5330Flags;
struct CutStopInfo_unk;
extern CutStopInfo_unk *g_unk0105c230;

struct CutStopInfo_unk {
    u8 pad00[0x7c];
    f32 camera_near_clip; // 0x7c
    u8 pad80[0x78];
    u16 camera_far_clip; // 0xf8
    u8 padfa[0x2];
};

extern LEVELDATA_s *TITLES_LDATA;

struct Unk5a5330Flags {
    u8 pad00[0x50];
    int flags; // 0x50
};

struct Unk5a5330Ref {
    Unk5a5330Flags **inner; // 0x0
    int kind;               // 0x4
};

struct Unk5a5330World {
    u8 pad00[0x12c];
    int f12c; // 0x12c
    u8 pad130[0x29c0];
    Unk5a5330Ref *ref; // 0x2af0
};

void NuRndrRect2di(i32 x, i32 y, i32 w, i32 h, u32 colour, void *material);
void lb1_fn_0061ce10(void *p);

void FUN_0083aae0(i32 widescreen) {
    f32 border_scale;
    i32 height;
    if (((Unk5a5330World *)g_unk0105c230)->f12c == (int)TITLES_LDATA || !(lb1_var_00a97d4c > 0.0f)) {
        return;
    }
    NuRndrBeginScene(1);
    if (((Unk5a5330Flags *)g_unk0105c230 != NULL && (((Unk5a5330Flags *)g_unk0105c230)->flags & 0x4000) != 0) ||
        (((Unk5a5330World *)g_unk0105c230)->ref != NULL && ((Unk5a5330World *)g_unk0105c230)->ref->kind == 1 &&
         ((*((Unk5a5330World *)g_unk0105c230)->ref->inner)->flags & 0x4000) != 0)) {
        border_scale = 0.21631205f;
    } else {
        border_scale = 0.125f;
    }
    if (widescreen != 0) {
        border_scale = (f32)((border_scale * 4.0 - 0.5) / 3.0);
    }
    if (border_scale < 0.02f) {
        border_scale = 0.02f;
    }
    height = (i32)(FUN_00839e90((i32)(lb1_var_00a97d4c * 16384.0)) * (border_scale * 3616.0));
    NuRndrRect2di(-10, -10, 0x2814, height + 10, 0x80000000, g_unk0105b7fc);
    NuRndrRect2di(-10, 0xe20 - height, 0x2814, height + 10, 0x80000000, g_unk0105b7fc);
    if ((Unk5a5330Flags *)g_unk0105c230 != NULL) {
        lb1_fn_0061ce10((Unk5a5330Flags *)g_unk0105c230);
    }
    ((FUN_00846e20_fn)FUN_00846e20)();
}

extern "C" void DrawPauseScreenWipe(void) {
    i32 x;
    i32 y;
    i32 width;
    i32 height;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;

    NuRndrBeginScene(1);
    x = -0x20;
    u0 = 0.0f;
    v0 = 0.0f;
    u1 = 1.0f;
    v1 = 1.0f;
    y = -0xc;
    width = 0x2814;
    height = 0xe08;
    {
        u32 colours_left[4];
        u32 colours_right[4];
        u32 colours_top[4];
        u32 colours_bottom[4];
        if ((FadeSys.direction & 3) != 0) {
            if ((FadeSys.direction & 1) != 0) {
                colours_left[0] = 0x808080;
                colours_left[1] = 0x80808080;
                colours_left[2] = 0x808080;
                colours_left[3] = 0x80808080;
                x = (i32)((1.0f - FadeSys.fade) * 10260.0f);
                u0 = 1.0f - FadeSys.fade;
                width -= x;
                ((NuRndrGradRectUV2di_fn)NuRndrGradRectUV2di)(x - 0x402, y, 0x402, height, u0 - 0.1f, 0.0f, u0, 1.0f, colours_left,
                                                              pause_rndr_mtl);
            } else {
                colours_right[0] = 0x80808080;
                colours_right[1] = 0x808080;
                colours_right[2] = 0x80808080;
                colours_right[3] = 0x808080;
                width = (i32)(FadeSys.fade * 10260.0f);
                u1 = FadeSys.fade;
                ((NuRndrGradRectUV2di_fn)NuRndrGradRectUV2di)(width - 0x20, -0xc, 0x402, 0xe08, u1, 0.0f, u1 + 0.1f, 1.0f, colours_right,
                                                              pause_rndr_mtl);
            }
        } else if ((FadeSys.direction & 0xc) != 0) {
            if ((FadeSys.direction & 4) != 0) {
                colours_top[0] = 0x808080;
                colours_top[1] = 0x808080;
                colours_top[2] = 0x80808080;
                colours_top[3] = 0x80808080;
                y = (i32)((1.0f - FadeSys.fade) * 3592.0f);
                v0 = 1.0f - FadeSys.fade;
                height -= y;
                ((NuRndrGradRectUV2di_fn)NuRndrGradRectUV2di)(-0x20, y - 0x167, 0x2814, 0x167, 0.0f, v0 - 0.1f, 1.0f, v0, colours_top,
                                                              pause_rndr_mtl);
            } else {
                colours_bottom[0] = 0x80808080;
                colours_bottom[1] = 0x80808080;
                colours_bottom[2] = 0x808080;
                colours_bottom[3] = 0x808080;
                height = (i32)(FadeSys.fade * 3592.0f);
                v1 = FadeSys.fade;
                ((NuRndrGradRectUV2di_fn)NuRndrGradRectUV2di)(-0x20, height - 0xc, 0x2814, 0x167, 0.0f, v1, 1.0f, v1 + 0.1f, colours_bottom,
                                                              pause_rndr_mtl);
            }
        }
    }
    NuRndrRectUV2di(x, y, width, height, u0, v0, u1, v1, (i32)0x80808080, pause_rndr_mtl);
    NuRndrEndScene();
}

extern "C" void NoRender(void) {
    (*(struct nucamera_s **)&g_unk01059d1c)->mtx = numtx_identity;
    NuCameraSet((*(struct nucamera_s **)&g_unk01059d1c));
    NuRndrBeginScene(1);
    if (back_rgba[0] == back_rgba[1]) {
        NuRndrClear(0xf00, back_rgba[0], 1.0f);
    } else {
        NuRndrGradClear(0xf00, back_rgba[0], back_rgba[1], 1.0f);
    }
    if (MainRenderTime != 1.0f) {
        BackDrop_Draw(1.0f - MainRenderTime, 0);
    }
    NuRndrEndScene();
}
