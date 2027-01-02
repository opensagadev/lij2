// from saga-pc legogame/levels.cpp

#include "../nu2api/nucore/common.h"
#include <new>
struct level_data_s;
struct nufpar_s;

typedef struct nufpar_s {
    u8 pad00[0x584];
} NUFPAR;

i32 NuFParGetInt(NUFPAR *parser);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct level_data_s {
    u8 pad00[0x174];
    u8 max_tightropes; // 0x174
    u8 max_zipups;     // 0x175
    u8 max_shards;     // 0x176
    u8 pad177;
    u8 max_climb_objects; // 0x178
    u8 pad179[0x3];
} LEVELDATA;

extern struct LEVELDATA_s *levelconfig_ldata;
extern "C" void LC_BL_max_tightropes(NUFPAR *parser);
extern "C" void LC_BL_max_zipups(NUFPAR *parser);
extern "C" void LC_BL_max_climb_objects(NUFPAR *parser);
extern "C" void LC_BL_max_shards(NUFPAR *parser);

extern "C" void LC_BL_max_tightropes(NUFPAR *parser) {
    (*(LEVELDATA **)&levelconfig_ldata)->max_tightropes = (u8)NuFParGetInt(parser);
}

extern "C" void LC_BL_max_zipups(NUFPAR *parser) {
    (*(LEVELDATA **)&levelconfig_ldata)->max_zipups = (u8)NuFParGetInt(parser);
}

extern "C" void LC_BL_max_climb_objects(NUFPAR *parser) {
    (*(LEVELDATA **)&levelconfig_ldata)->max_climb_objects = (u8)NuFParGetInt(parser);
}

extern "C" void LC_BL_max_shards(NUFPAR *parser) {
    (*(LEVELDATA **)&levelconfig_ldata)->max_shards = (u8)NuFParGetInt(parser);
}
