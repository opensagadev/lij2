// from lij1 nu2api/nu3d/unk_006ffd60.cpp

#include "../../nu2api/nucore/common.h"
#include <stdlib.h>
#include <string.h>
#include <xmmintrin.h>

struct Cam006dccd0_6ffd60 {
    void Init();
    u8 pad00[0x12e8];
};

struct DynLight : Cam006dccd0_6ffd60 {
    char padx[0x12f0 - sizeof(Cam006dccd0_6ffd60)];
};

extern unsigned char g_dynamicLightUsed[20];
extern DynLight g_dynamicLights[];
extern unsigned char g_dynamicLightsInit;
extern void lij1_fn_006d46c0(void);

Cam006dccd0_6ffd60 *NuDynamicLightAlloc(void) {
    if (!g_dynamicLightsInit) {
        // NOLINTNEXTLINE(clang-diagnostic-fortify-source)
        memset(g_dynamicLightUsed, 0, 32);
        g_dynamicLightsInit = 1;
    }
    int i = 0;
    do {
        if (!g_dynamicLightUsed[i]) {
            g_dynamicLightUsed[i] = 1;
            g_dynamicLights[i].Init();
            return &g_dynamicLights[i];
        }
        i++;
    } while (i != 32);
    lij1_fn_006d46c0();
    return 0;
}
