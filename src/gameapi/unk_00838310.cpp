// from lij1 gameapi/unk_0064d660.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
struct numtl_s;

struct FDMTL_s {
    u8 pad00[0x70];
    f32 alpha; // 0x70
};

numtl_s *GetPauseRndrMtl(void);
extern "C" i32 _ftol2_sse(i32 flags);
extern "C" void NuRndrClear(i32 clear_flags, i32 background_colour, f32 alpha);

void NuRndrGradRectUV2di(int, int, int, int, float, float, float, float, unsigned int *, struct numtl_s *);
typedef void (*NuRndrGradRectUV2di_fn)(i32 x, i32 y, i32 width, i32 height, f32 u0, f32 v0, f32 u1, f32 v1, i32 *colours,
                                       FDMTL_s *material);

extern "C" void NuRndrEndScene();
extern i32 g_unk00eca520[4];

void DrawStillScreenWithAlpha(i32 clear, f32 alpha) {
    FDMTL_s *mtl = (FDMTL_s *)GetPauseRndrMtl();
    mtl->alpha = alpha;
    _ftol2_sse(1);
    if (clear != 0) {
        NuRndrClear(0x500, 0, 1.0f);
    }
    i32 colour = ((i32)(alpha * 128.0f) << 24) | 0x808080;
    i32 colours[4] = {colour, colour, colour, colour};
    ((NuRndrGradRectUV2di_fn)NuRndrGradRectUV2di)(g_unk00eca520[0], g_unk00eca520[1], g_unk00eca520[2], g_unk00eca520[3], 0.0f, 0.0f, 1.0f,
                                                  1.0f, colours, mtl);
    NuRndrEndScene();
}
