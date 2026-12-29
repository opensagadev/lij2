// from lij1 legoapi/characters.cpp

#include "../nu2api/nucore/common.h"
#include <stdio.h>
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
struct NUGSCN_s;

typedef struct KILLPARTS_CHARSCENE {
    // size 0x10
    struct NUGSCN_s *scene;
    u8 pad04[0x27c];
} KILLPARTS_CHARSCENE;

typedef struct NUGSCN_s {
    u8 pad00[0x20c];
} NUGSCN;

extern "C" void FUN_00a4ef00(NUGSCN *);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
extern i32 MAXPARTS;
extern "C" void FUN_00a4ef70(void);
extern KILLPARTS_CHARSCENE *KillPartsCharSceneArea;

extern "C" void FUN_00a4ef70() {
    if (KillPartsCharSceneArea == NULL) {
        return;
    }
    for (i32 i = 0; i < MAXPARTS; ++i) {
        if (KillPartsCharSceneArea[i].scene != NULL) {
            FUN_00a4ef00(KillPartsCharSceneArea[i].scene);
        }
        KillPartsCharSceneArea[i].scene = NULL;
    }
}
