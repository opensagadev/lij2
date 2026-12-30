// from lb1 nu2api/nu3d/nu3d_pc_includes.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <d3d9.h>
#include <stdio.h>
#include <string.h>
#include <vector>
#include <math.h>
#include <stdlib.h>
#include <windows.h>
#include <stddef.h>
#include <xmemory>
#include <float.h>
#include <stdarg.h>
#pragma pack(push, 1)
#pragma pack(pop)
extern i32 g_dwa_limit;
extern i32 g_dwa_count;
extern i32 DwaBlockCount;
extern i32 DwaWeightCapacity;
extern i32 DwaPointerCapacity;
extern i32 DwaBlockCapacity;
extern void *(__cdecl *g_unk00ad1d58)(void *, void *);
extern i32 DwaStreamCapacity;
extern char DwaBlockTable[0x400];

void NuRndrDwaInit(void) {
    DwaWeightCapacity = 0x4000;
    DwaPointerCapacity = 0x4000;
    DwaBlockCapacity = 0x2000;
    (*(i32 *)&g_unk00ad1d58) = 1;
    DwaBlockCount = 0;
    g_dwa_limit = 0xef00;
    g_dwa_count = 0x800;
    memset(DwaBlockTable, 0, sizeof(DwaBlockTable));
    DwaStreamCapacity = 0x2000;
}
