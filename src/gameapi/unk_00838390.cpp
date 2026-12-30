// from lb1 gameapi/unk_006710d0.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
struct numtl_s;
struct numtl_s;

extern "C" void NuRndrRect(f32 x, f32 y, f32 z, f32 w, f32 h, f32 u0, f32 v0, f32 u1, f32 v1, u32 colour, numtl_s *mtl);

i32 NuRndrBeginScene(i32 flags);
extern "C" void NuRndrClear(i32 clear_flags, i32 background_colour, f32 alpha);
void NuRndrEndScene();
extern numtl_s *g_unk00a97cf0;

void DrawCurrentScreenWithAlpha(i32 clear, f32 alpha) {
    NuRndrBeginScene(1);
    if (clear != 0) {
        NuRndrClear(0x500, 0, 1.0f);
    }
    NuRndrRect(-48.0f, -28.0f, 1.0f, 10260.0f, 3592.0f, 0.0f, 0.0f, 1.0f, 1.0f, (u32)((1.0f - alpha) * 128.0f) << 24, g_unk00a97cf0);
    NuRndrEndScene();
}
