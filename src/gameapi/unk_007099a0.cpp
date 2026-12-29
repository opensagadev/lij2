// from lij1 legogame/pc/d3dCore.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <math.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <d3d9.h>

static void NuVec4Copy(f32 *dst, f32 *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

static void NuVecScaleInline(f32 *dst, f32 *src, f32 s) {
    dst[0] = src[0] * s;
    dst[1] = src[1] * s;
    dst[2] = src[2] * s;
}

extern i32 g_unk00eb5230;

struct NUVEC4 {
    f32 x, y, z, w;
    void SetXYZW(f32 nx, f32 ny, f32 nz, f32 nw);

    void Set(const NUVEC4 &v) {
        NuVec4Copy(&x, (f32 *)&v.x);
    }
};

static inline NUVEC4 operator*(f32 scale, const NUVEC4 &v) {
    NUVEC4 result;
    NuVecScaleInline(&result.x, (f32 *)&v.x, scale);
    return result;
}

struct PCSettingsView3 {
    void SetV(i32 v);
    void FUN_00631330();
};

extern "C" PCSettingsView3 PcWindowOptions;
extern i32 g_unk010497f4;

struct CD3DCoreRes {
    u8 pad00[0x618];
    i32 f618; // 0x618
    u8 pad61c[0xc];
    i32 f620; // 0x628
    u8 pad62c[0x8];
    i32 f62c; // 0x634
    u8 pad638[0x30];
    u8 f664; // 0x668
    u8 pad669[0x3];
    i32 f668; // 0x66c
    u8 f66c;  // 0x670
    u8 pad671[0x3];
    i32 f670; // 0x674
    u16 f674; // 0x678
    u8 f676;  // 0x67a
    u8 pad67b;
    i32 f678; // 0x67c
    u8 f67c;  // 0x680
    u8 pad681[0x3];
    i32 f680; // 0x684
    u16 f684; // 0x688
    u8 pad68a[0x2];
    i32 f688; // 0x68c
    void BuildDeviceFromResolution(int);
    void FUN_007099a0();
    u8 pad690[0x94];
};

void CD3DCoreRes::FUN_007099a0() {
    f664 = f676;
    if (f678 < f618) {
        f668 = f678;
    } else {
        f668 = f620;
    }
    f66c = f67c;
    f670 = f680;
    f674 = f684;
    PcWindowOptions.SetV(f688);
    PcWindowOptions.FUN_00631330();
    i32 v = g_unk00eb5230;
    if (v == 3) {
        v = f62c;
    }
    g_unk010497f4 = v;
    BuildDeviceFromResolution(1);
}
