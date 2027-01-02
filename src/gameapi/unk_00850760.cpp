// from saga-pc legoapi/areas.cpp

#include "../nu2api/nucore/common.h"
#include <new>
typedef struct AREASAVE_s AREASAVE_s;

struct AREASAVE_s {
    u8 pad00[0x4];
    u8 true_hero_complete[2]; // 0x4
    u8 pad06[0x16];
};

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
extern i32 AREACOUNT;

extern "C" void Areas_CompleteAllBuildUps(AREASAVE_s *save) {
    if (save == NULL) {
        return;
    }
    for (i32 i = 0; i < AREACOUNT; ++i) {
        save[i].true_hero_complete[0] = 1;
        save[i].true_hero_complete[1] = 1;
    }
}
