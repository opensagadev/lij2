// from saga-pc legogame/episodeI.cpp

#include "../nu2api/nucore/common.h"
#include <new>
struct WORLDINFO_s;
struct area_data_s;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

#pragma pack(push, 1)
#pragma pack(pop)

typedef struct area_data_s {
    u8 pad00[0x9c];
} AREA_DATA;

typedef struct WORLDINFO_s {
    u8 pad00[0x12c];
    struct area_data_s *area; // 0x12c
    u8 pad130[0x507c];
} WORLDINFO;

extern "C" i32 PodRace_InStartCountdown(WORLDINFO *);
extern "C" AREA_DATA *PODRACE_ADATA;

typedef struct podrace_resource_s {
    u8 pad00[0xb000];
    f32 lap_countdown; // 0xb000
    u8 padb004[0x2c];
} PODRACE_RESOURCE;

extern PODRACE_RESOURCE *ActivePodRace;

i32 PodRace_InStartCountdown(WORLDINFO *world) {
    PODRACE_RESOURCE *race = ActivePodRace;
    return world->area != NULL && world->area == PODRACE_ADATA && race != NULL && race->lap_countdown > 0.0f;
}
