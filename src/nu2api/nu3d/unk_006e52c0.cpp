// from lb1 nu2api/nu3d/nurndrstat_android_unk.cpp

#include "../../batman/pcsettings_unk.h"
void FUN_0071b710(i32 x, i32 y, i32 w, i32 h, f32 u0, f32 v0, f32 u1, f32 v1, u32 colour, void *material, i32 z);

extern void *g_unk00fd6ed4;

void NuRndrRectHook(i32, i32 x, i32 y, i32 width, i32 height, f32 u0, f32 v0, f32 u1, f32 v1, i32 colour, i32 z) {
    FUN_0071b710(x, y, width, height, u0, v0, u1, v1, colour, g_unk00fd6ed4, z);
}

extern void *g_unk00fd6ed4;
extern void *g_unk00fd6ed4;
