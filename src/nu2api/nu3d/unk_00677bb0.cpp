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

typedef struct nuvec4_s {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} NUVEC4;

void FUN_00661400(i32 id, void *data);

struct nuvec4_s;

extern NUVEC4 g_unk00f3cd08;

static void PcDisplaySetTint(const NUVEC4 *tint) {
    *(NUVEC4 *)((u8 *)&g_unk00f3cd08) = *tint;
    FUN_00661400(0x39, (NUVEC4 *)tint);
}

#pragma pack(push, 1)
#pragma pack(pop)
extern i32 g_unk00fd6e2c;

struct RndrVec5View {
    i32 w0;  // 0x0
    f32 w4;  // 0x4
    f32 w8;  // 0x8
    f32 wc;  // 0xc
    f32 w10; // 0x10
};

void NuRndrSetVec006ec7f0(RndrVec5View *p) {
    f32 v[4];
    v[0] = p->w8;
    v[1] = p->wc;
    g_unk00fd6e2c = p->w0;
    v[2] = p->w10;
    v[3] = p->w4;
    PcDisplaySetTint((NUVEC4 *)v);
}

void NuRndrSetVec006ec7f0(RndrVec5View *p);
extern __declspec(align(16)) nuvec4_s g_unk00f3cd08;
