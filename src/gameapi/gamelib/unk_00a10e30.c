// from lij1 gameapi/gamelib/terrain.c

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
#include <d3d9types.h>
#include <stdlib.h>
#include <string.h>

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

f32 NewShadowEx(NUVEC *position, f32 a, f32 height_above, f32 height_below, i32 terrain_mask);

f32 NewShadow(NUVEC *position, f32 a, f32 height, i32 terrain_mask) {
    return NewShadowEx(position, a, height, height, terrain_mask);
}
