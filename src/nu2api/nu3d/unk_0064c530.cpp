// from lij1 nu2api/nu3d/unk_006ca660.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <math.h>
#include <stdio.h>
#include <xmemory>
#include <stddef.h>
#include <string.h>
struct PC_EFFECT_SURFACE;
extern PC_EFFECT_SURFACE *PcSurfaceRegistry[256];

struct PC_EFFECT_SURFACE {
    i32 f0;
    u8 f4;
    char pad5[3];
    i32 f8;
    i16 fc;
    char pad0e[2];
    i32 f10;
    i16 f14;
    i16 f16;
    i16 registry_index;
    char pad1a[6];
    PC_EFFECT_SURFACE();
    ~PC_EFFECT_SURFACE();
    void Reset();
};

extern u8 g_pc_surface_registry_init;

PC_EFFECT_SURFACE::PC_EFFECT_SURFACE() {
    f0 = 0;
    f4 = 0;
    f8 = 0;
    fc = 0;
    f10 = 0;
    f14 = 0;
    f16 = 0;
    registry_index = -1;
    Reset();
    if (g_pc_surface_registry_init == 0) {
        memset(PcSurfaceRegistry, 0, sizeof(PcSurfaceRegistry));
        g_pc_surface_registry_init = 1;
    }
    for (i32 i = 0; i != 256; i++) {
        if (PcSurfaceRegistry[i] == NULL) {
            PcSurfaceRegistry[i] = this;
            registry_index = (i16)i;
            return;
        }
    }
}
