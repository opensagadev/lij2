// from saga-pc legogame/episodeI.cpp

#include "../nu2api/nucore/common.h"
#include <new>
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct racepod_resource_s {
    u8 pad00[0x94];
    void *next; // 0x94
    u8 pad98[0x8];
} RACEPOD_RESOURCE;

typedef struct podrace_resource_s {
    u8 pad00[0xa600];
    RACEPOD_RESOURCE lap_entries[16]; // 0xa600
    u8 padb000[0x30];
} PODRACE_RESOURCE;

extern PODRACE_RESOURCE *ActivePodRace;

RACEPOD_RESOURCE *RacePodAllocatePrivate(void) {
    PODRACE_RESOURCE *race = ActivePodRace;
    i32 slot;
    for (slot = 0; slot < 4; ++slot) {
        if (race->lap_entries[slot].next == NULL) {
            return &race->lap_entries[slot];
        }
    }
    return NULL;
}
