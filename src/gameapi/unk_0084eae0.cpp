// from lb1 gameapi/unk_005fa140.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct LEVELDATA_s {
    u8 pad00[0x4];
    char dir[0x40];  // 0x4
    char name[0x20]; // 0x44
    i16 name_id;     // 0x64
    i16 index;       // 0x66
    u32 flags;       // 0x68
    u8 pad6c[0x9b];
    i8 area_index; // 0x107
    u8 pad108[0x2c];
    i8 area_level_index; // 0x134
    u8 pad135[0x3db];
} LEVELDATA;

i32 NuStrICmp(const char *a, const char *b);

typedef struct AREADATA_s {
    char dir[0x40];  // 0x0
    char file[0x20]; // 0x40
    i16 levels[0xe]; // 0x60
    u32 flags;       // 0x7c
    u8 pad80[0x4];
    u8 index;       // 0x84
    u8 level_count; // 0x85
    u8 pad86[0x9];
    u8 area_index;         // 0x8f
    u8 pad90[0x92 - 0x90]; // 0x90
    i16 minikit_id;        // 0x92
    u8 pad94[0x794];
} AREADATA;

extern AREADATA_s *ADataList;
extern i32 AREACOUNT;
extern i32 g_unk0105d110;
extern i32 g_unk0105d114;

typedef struct AREAX {
    u8 pad00[0x10];
    u32 padAC; // 0x10
    u8 pad14[0x2c];
    char file[0x20]; // 0x40
    i16 levels[12];  // 0x60
    u8 pad78[0x48];
    u32 flags; // 0xc0
    f32 mass;  // 0xc4
    u8 padc8;
    u8 level_count; // 0xc9
    i8 cheat;       // 0xca
    u8 padcb[0x5];
    u16 trial_time; // 0xd0
    u8 padd2[0x2];
    i16 boss_id; // 0xd4
    u8 padd6[0x2a];
    u32 coin_total; // 0x100
    u8 pad104[0x1e80];
    char dir[0x40]; // 0x1f84
    u8 pad1fc4[0x24];
    i16 name_id;          // 0x1fe8
    u8 minikits_required; // 0x1fea
    u8 pad1feb[0x9];
    u8 index; // 0x1ff4
    u8 pad1ff5[0x2];
    u8 pad87;  // 0x1ff7
    u32 pad88; // 0x1ff8
    u8 pad1ffc[0x2];
    u8 pad8e[2];    // 0x1ffe
    i16 pad90;      // 0x2000
    i16 minikit_id; // 0x2002
    u8 pad2004[0x4];
    u32 pad98;   // 0x2008
    u32 pad9c;   // 0x200c
    i16 text_id; // 0x2010
    u8 padA2;    // 0x2012
    u8 padA3;    // 0x2013
    u32 padA4;   // 0x2014
    u32 padA8;   // 0x2018
    u8 pad201c[0x8];
    f32 icon_scale; // 0x2024
} AREAX;

struct LEVELDATA_s;
struct AREADATA_s;
i32 FUN_007ee800(void);

i32 FUN_0084eae0(i32 area) {
    if (area > -1) {
        if (g_unk0105d110 != 0 && !FUN_007ee800()) {
            return 0;
        }
        if (g_unk0105d114 != 0 && (((AREAX *)ADataList)[area].flags & 0x40)) {
            return 0;
        }
        if (((AREAX *)ADataList)[area].flags & 0x400000) {
            return 0;
        }
    }
    return 1;
}

extern LEVELDATA *LDataList;

AREADATA *Area_FindByName(char *name, i32 *indexDest) {
    if (name != 0) {
        for (i32 i = 0; i < AREACOUNT; i++) {
            if (NuStrICmp(ADataList[i].file, name) == 0) {
                if (indexDest != 0) {
                    *indexDest = i;
                }
                return &ADataList[i];
            }
        }
    }

    if (indexDest != 0) {
        *indexDest = -1;
    }

    return 0;
}

typedef struct AREAFIXUP {
    char *name;      // 0x0
    AREADATA **area; // 0x4
} AREAFIXUP;

void Areas_FixUp(AREAFIXUP *fixup) {
    if (fixup != 0) {
        char *name = fixup->name;
        while (name != 0) {
            if (fixup->area != 0) {
                *fixup->area = Area_FindByName(name, 0);
            }
            fixup++;
            name = fixup->name;
        }
    }
    for (i32 i = 0; i < AREACOUNT; i++) {
        if (ADataList[i].flags & 0x40) {
            for (i32 j = 0; j < ADataList[i].level_count; j++) {
                LDataList[ADataList[i].levels[j]].flags |= 0x1000000;
            }
        }
    }
}
