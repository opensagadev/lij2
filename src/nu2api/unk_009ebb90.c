// from lij1 nu2api/nuobject.c

#include "../nu2api/nucore/common.h"
#include <string.h>
#include <stddef.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
#include <d3d9types.h>

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
void NuFadeObjUpdateArray(NUVEC **positions);

void NuFadeObjUpdate(NUVEC *position) {
    i32 i;
    NUVEC *positions[8];
    for (i = 1; i < 8; ++i) {
        positions[i] = NULL;
    }
    positions[0] = position;
    NuFadeObjUpdateArray(positions);
}
