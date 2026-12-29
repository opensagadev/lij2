// from lij1 legoapi/utilities.cpp

#include "../nu2api/nucore/common.h"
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
#include <stdlib.h>

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
extern "C" f32 FindReflectionNoPlatforms(NUVEC *position);

struct TERRSURFACE_s {
    u8 pad00[0x4];
    u32 flags; // 0x4
    u8 pad08[0x14];
};

extern TERRSURFACE_s TerSurface[32];
extern "C" i32 ShadowInfo(void);
extern "C" f32 NewShadowEx(nuvec_s *position, f32 unk, f32 height_above, f32 height_below, i32 terrain_mask);
extern f32 g_unk009ca98c;
extern "C" void NewTerrPlatformsOff(void);

f32 FindReflectionNoPlatforms(nuvec_s *position) {
    NewTerrPlatformsOff();
    f32 height = NewShadowEx(position, 0.0f, g_unk009ca98c, g_unk009ca98c, -1);
    if (height != 2000000.0f) {
        u32 surface = ShadowInfo();
        if (surface <= 31 && (TerSurface[surface].flags & 2) != 0) {
            return height;
        }
    }
    return 2000000.0f;
}
