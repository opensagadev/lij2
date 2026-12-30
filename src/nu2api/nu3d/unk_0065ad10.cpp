// from lb1 nu2api/nu3d/unk_00528e10.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdarg.h>
extern "C" void NuThreadCriticalSectionBegin(i32 cs);
extern "C" void NuThreadCriticalSectionEnd(i32 cs);

extern i32 lb1_var_009d58f4;
extern "C" void PCDeviceSetGammaRamp(const struct D3DGAMMARAMP *ramp);

struct GammaRampView {
    unsigned short red[256];   // 0x0
    unsigned short green[256]; // 0x200
    unsigned short blue[256];  // 0x400
};

void FUN_0065ad10(f32 gamma) {
    GammaRampView ramp;
    for (i32 i = 0; i != 256; i++) {
        f32 x = (f32)i / 255.0;
        f32 x2 = x * x;
        f32 y = x2 + (x - x2) * gamma;
        i32 v = (i32)(y * 65535.0);
        if (v >= 0xffff) {
            v = 0xffff;
        }
        v &= (v <= 0) - 1;
        ramp.blue[i] = ramp.green[i] = ramp.red[i] = (unsigned short)v;
    }
    NuThreadCriticalSectionBegin(lb1_var_009d58f4);
    PCDeviceSetGammaRamp((const D3DGAMMARAMP *)&ramp);
    NuThreadCriticalSectionEnd(lb1_var_009d58f4);
}
