// from saga-pc gameapi/gameliball.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>

typedef struct TERRAIN_TRACK_SLOT {
    // size 0x18
    void *id;
    u8 pad04[0x14];
} TERRAIN_TRACK_SLOT;

extern "C" struct TERRAIN_SET *CurrentTerrain;
struct TERRAIN_SET;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct TERRAIN_SET {
    u8 pad00[0x198];
    TERRAIN_TRACK_SLOT track_slots[64]; // 0x198
    u8 pad798[0x9cf8];
} TERRAIN_SET;

typedef TERRAIN_SET TERRSET;
extern "C" TERRAIN_TRACK_SLOT *AllocTerrId(void);
#pragma pack(push, 1)
#pragma pack(pop)
extern "C" TERRAIN_SET *CurrentTerrain;

extern "C" TERRAIN_TRACK_SLOT *AllocTerrId() {
    TERRSET *terrain = CurrentTerrain;
    if (terrain == NULL) {
        return NULL;
    }

    for (i32 slot_index = 0; slot_index < 24; ++slot_index) {
        if (terrain->track_slots[slot_index].id == NULL) {
            return &terrain->track_slots[slot_index];
        }
    }

    return NULL;
}
