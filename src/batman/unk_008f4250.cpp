// from lb1 batman/levels_unk.cpp

struct AIPATH_s;
#include "../gameapi/anim_unk.h"
#include "../gameapi/area_unk.h"
#include "../gameapi/cheats_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamecamera_unk.h"
#include "../gameapi/gizmoblowup_unk.h"
#include "../gameapi/gizobstacle_unk.h"
#include "../gameapi/menuinfo_unk.h"
#include "../gameapi/splinepos_unk.h"
#include "../gameapi/streamstate_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nu3d/nudynamiclight_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "leveldata_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <string.h>
extern numtx_s g_unk009ce9a0;
extern numtx_s g_unk009ce920;
struct nuvec_s;
void FUN_006238f0(numtx_s *m, i32 *a);

// Stand-in for 0x00502690 (lives in unk_005026c0.cpp): gives
// FortBloxHero_C_Update its register convention.
static __declspec(noinline) void FUN_00502690(numtx_s *m, i32 x, i32 y) {
    i32 a[3];
    a[0] = x;
    a[1] = y;
    FUN_006238f0(m, a);
}

// The original pushes a sixth argument (0xff) that the definition never reads.
typedef void (*Unk00449a10Fn)(AISYS_s *, nuvec_s *, void *, nuvec_s *, AIPATH_s *, i32);

// Slot order from the PC vtable at 0x0085d75c (src/batman/unk_004f6ca0.cpp).
struct __declspec(align(16)) VuVec {
    f32 x, y, z, w;

    VuVec() {
    }

    VuVec(f32 a, f32 b, f32 c, f32 d) {
        x = a;
        y = b;
        z = c;
        w = d;
    }
};

struct numtl_s;
struct IDVEC2_s;

class InteractiveDisplay {
  public:
    virtual void InitializePerm(char *name, variptr_u *buf, variptr_u *end); // 0
    virtual void InitializeLevel(WORLDINFO_s *world);                        // 1
    virtual void ActivateLevel(WORLDINFO_s *world);                          // 2
    virtual void DumpLevel(WORLDINFO_s *world);                              // 3
    virtual i32 GetDoesLevelLoadRender() const;                              // 4
    virtual const char *GetClassNameA() const;                               // 5
    virtual i32 GetUsesStrobePattern() const;                                // 6
    virtual i32 GetUsesWhiteNoise() const;                                   // 7
    virtual i32 GetUsesInterlacePattern() const;                             // 8
    virtual i32 GetUsesOverlayTexture() const;                               // 9
    virtual void Update(f32 dt);                                             // 10
    virtual void Render();                                                   // 11
    virtual i32 ShouldUpdate() const;                                        // 12
    virtual i32 IsVisible() const;                                           // 13
    virtual i32 RenderWhenPaused() const;                                    // 14
    virtual i32 IsCameraTarget() const;                                      // 15
    virtual i32 IsInteractiveMode() const;                                   // 16
    virtual f32 GetDisplayAspectRatio() const;                               // 17
    virtual void LoadSettings(char *name);                                   // 18

    static void *GetFirstSpecialMaterial(nugscn_s *scene, char *name);
    void RenderWhiteNoise(f32 alpha) const;
    void RenderBackground(u8 r, u8 g, u8 b, numtl_s *mtl);
    void FUN_008f4250(f32 level, numtl_s *mtl);
    void RenderInterlacePattern();
    void RenderStrobePattern();
    void RenderOverlay();
    void RenderSquare(const VuVec &pos, f32 size, const u32 &colour, numtl_s *mtl, f32 depth) const;
    i32 RenderText(char *str, f32 *pos, f32 lh, i32 p5, u8 p6, u8 p7, u8 p8, u8 p9, u8 wrap, i32 nodraw);
    void RenderRectangle(IDVEC2_s *pos, f32 w, f32 h, u32 *color, numtl_s *mtl, f32 depth) const;
    void Unk005c47e0(IDVEC2_s *pos, IDVEC2_s *size, u32 colour, numtl_s *mtl, f32 depth, i32 z) const;
    void RenderSolidCircle(IDVEC2_s *c, f32 r, i32 segs, void *mtl, u32 colour);
    void *GetCharacterIconMaterial(WORLDINFO_s *world, i32 character, i32 alt) const;
    void *GetFrameMaterial(WORLDINFO_s *world, i32 index) const;
};

struct numtl_s;

static __declspec(noinline) void FUN_00512980(f32 *dst, const f32 *src) {
    dst[0] = src[0];
    dst[5] = src[1];
    dst[10] = src[2];
    dst[15] = src[3];
}

struct numtl_s;

void InteractiveDisplay::FUN_008f4250(f32 level, numtl_s *mtl) {
    u8 c = (u8)(level * 128.0);
    RenderBackground(c, c, c, mtl);
}

class InteractiveDisplay;

// Stand-in for 0x00514520 (lives in unk_00514340.cpp): that TU's copy of the
// header static.
static __declspec(noinline) void Unk_00514520(f32 *dst, f32 *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    dst[8] = src[8];
    dst[9] = src[9];
    dst[10] = src[10];
    dst[11] = src[11];
    dst[12] = src[12];
    dst[13] = src[13];
    dst[14] = src[14];
    dst[15] = src[15];
}

__declspec(noinline) void GameDrawMenuEntry(struct menu_s *menu_, char *text);

typedef void (*LEVELFIXUPFN)(void);

typedef void (*LoadLevelFn0080e870)(LEVELDATA *, i32, i32, i32);

struct WORLDINFO_s;
extern numtx_s g_unk009ce920;
extern numtx_s g_unk009ce9a0;
