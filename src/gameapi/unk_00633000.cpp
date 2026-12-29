// from lij1 legogame/nuwin32_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <windows.h>
#include <shellapi.h>
extern f32 g_pcMouseX;
extern f32 g_pcMouseY;
extern i32 g_pcClientX;
extern i32 g_pcClientY;
extern u32 g_unk00eb2bb8;
extern u32 g_unk00eb2bbc;
extern "C" i32 PCDeviceSetCursorPosition(i32 x, i32 y);

void FUN_00633000(f32 x, f32 y) {
    g_pcMouseX = x;
    g_pcMouseY = y;
    i32 px = (u32)(g_unk00eb2bb8 * x) + g_pcClientX;
    i32 py = (u32)(g_unk00eb2bbc * y) + g_pcClientY;
    SetCursorPos(px, py);
    PCDeviceSetCursorPosition(px, py);
}
