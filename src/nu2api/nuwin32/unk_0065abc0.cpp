// from lij1 nu2api/nuwin32/d3dApiCalls.cpp

#include "../../nu2api/nucore/common.h"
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
typedef i32 (*NURDPGETVARFN)(char *name, f32 *value, i32 *found);
f32 NuPowCached(f32 base, f32 exponent);
extern "C" void PCDeviceSetGammaRamp(const void *ramp);

extern void *g_unk0103eb94;
// IDirect3DDevice9::SetGammaRamp, slot 21 of its table
typedef void(__stdcall *GammaRampFn)(void *device, u32 chain, u32 flags, const void *ramp);

extern "C" void PcSetGammaPower(f32 gamma) {
    u16 ramp[3][256];
    i32 i;
    for (i = 0; i != 256; ++i) {
        f32 level = i / 255.0;
        i32 value = NuPowCached(level, gamma) * 65535.0;
        if (value >= 0xffff) {
            value = 0xffff;
        }
        value = value <= 0 ? 0 : value;
        ramp[0][i] = value;
        ramp[1][i] = value;
        ramp[2][i] = value;
    }
    (*(GammaRampFn **)g_unk0103eb94)[0x54 / 4](g_unk0103eb94, 0, 1, ramp);
}

extern "C" void PcSetGammaContrast(f32 gamma) {
    u16 ramp[3][256];
    i32 i;
    for (i = 0; i != 256; ++i) {
        f32 level = i / 255.0;
        i32 value;
        level = (level - 0.5) * gamma + 0.5;
        value = level * 65535.0;
        if (value >= 0xffff) {
            value = 0xffff;
        }
        value = value <= 0 ? 0 : value;
        ramp[0][i] = value;
        ramp[1][i] = value;
        ramp[2][i] = value;
    }
    (*(GammaRampFn **)g_unk0103eb94)[0x54 / 4](g_unk0103eb94, 0, 1, ramp);
}
