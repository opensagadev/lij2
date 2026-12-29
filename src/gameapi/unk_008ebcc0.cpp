// from lij1 legoapi/charplatforms.cpp

#include "../nu2api/nucore/common.h"
#include <new>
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
struct gameobject_s;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct gameobject_s {
    u8 pad00[0x150c];
    i16 id; // 0x150c
    u8 pad150e[0xa2];
} GAMEOBJECT;

typedef struct CHARPLATFORMSYS_s CHARPLATFORMSYS_s;
typedef struct CHARPLATFORM_s CHARPLATFORM_s;

struct CHARPLATFORM_s {
    u8 pad00[0xe];
    i16 platform_id;             // 0xe
    struct gameobject_s *object; // 0x10
    u8 pad14[0x4];
};

struct CHARPLATFORMSYS_s {
    u8 pad00[0x4];
    i32 platform_count;                 // 0x4
    struct CHARPLATFORM_s platforms[1]; // 0x8
};

#pragma pack(push, 1)
#pragma pack(pop)

GAMEOBJECT *CharPlatform_FindObjFromPlatID(CHARPLATFORMSYS_s *platforms, i32 id) {
    i32 i;
    if (platforms == NULL) {
        return NULL;
    }
    for (i = 0; i < platforms->platform_count; ++i) {
        if (platforms->platforms[i].object != NULL && platforms->platforms[i].platform_id == id) {
            return platforms->platforms[i].object;
        }
    }
    return NULL;
}
