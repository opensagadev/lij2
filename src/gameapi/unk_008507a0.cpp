// from lb1 gameapi/unk_005fa140.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct apicharactermodellist_s {
    // size 0x4
    i16 model_id;
    u8 pad02[0x2];
} APICHARACTERMODELLIST;

typedef struct AREADATA_s {
    u8 pad00[0x84];
    u8 index; // 0x84
    u8 pad85[0x37];
} AREADATA;

extern AREADATA_s *ADataList;
extern i32 AREACOUNT;
extern struct apicharactermodellist_s *CurrentCList;
extern struct apicharactermodellist_s *CurrentStoryCList;
extern i16 *g_AreaIdList_aca5a8;
extern i32 g_AreaIdCount_aca5ac;
struct AREADATA_s;

extern "C" i8 Area_CharIDInCurrentList(i32 character_id) {
    i32 index;
    if (CurrentCList != NULL) {
        for (index = 0; CurrentStoryCList[index].model_id != -1; ++index) {
            if (index >= 64) {
                break;
            }
            if (CurrentStoryCList[index].model_id == character_id) {
                return (i8)index;
            }
        }
    }
    return -1;
}

void FUN_008507e0(variptr_u *cursor_, variptr_u end) {
    u32 *cursor = (u32 *)cursor_;
    i32 i;
    *cursor = (*cursor + 3) & ~3;
    g_AreaIdList_aca5a8 = (i16 *)*cursor;
    g_AreaIdCount_aca5ac = 0;
    for (i = 0; i < AREACOUNT; i++) {
        if (*((char *)ADataList + i * 0x828 + 0xd6) == -1) {
            g_AreaIdList_aca5a8[g_AreaIdCount_aca5ac] = (i16)i;
            g_AreaIdCount_aca5ac++;
        }
    }
    if (g_AreaIdCount_aca5ac > 0) {
        *cursor = ((u32)(g_AreaIdList_aca5a8 + g_AreaIdCount_aca5ac) + 3) & ~3;
    } else {
        g_AreaIdList_aca5a8 = 0;
    }
}
