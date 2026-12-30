// from lb1 batman/hub_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct AREASAVE_s {
    u8 pad00[0xc];
} AREASAVE_s;

struct HUBAREAINFO_s;
struct GAMESAVE_s;
extern GAMESAVE_s *Game_;
typedef struct HUBAREAINFO_s HUBAREAINFO;
HUBAREAINFO *HubAreaInfo_FindFromAreaIndex(i32 index);
struct AREASAVE_s;
extern AREASAVE_s *Game_AreaSave;

struct HubAreaSaveView {
    u8 pad00[0x5];
    u8 b5; // 0x5
    u8 pad06;
    u8 flags7; // 0x7
    u8 pad08[0x4];
};

i32 Hub_GetAreaValue(i32 area) {
    HUBAREAINFO *info;
    i32 flags;
    i32 bit;
    if (((HubAreaSaveView *)Game_AreaSave)[area].flags7 & 4) {
        return 10;
    }
    info = HubAreaInfo_FindFromAreaIndex(area);
    if (info != NULL) {
        flags = *(i32 *)(*(char **)((char *)info + 0x20) + 0xc0);
        bit = flags & 4;
        if (bit != 0 && (flags & 0x4000) != 0) {
            return *(u8 *)((char *)Game_ + 0x20fd8);
        }
        if ((flags & 4) != 0 && (flags & 0x8000) != 0) {
            return *(u8 *)((char *)Game_ + 0x20fd9);
        }
    }
    return *(u8 *)((char *)Game_ + area * 12 + 0x206e3);
}
