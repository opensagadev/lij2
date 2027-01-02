// from saga-pc gameapi/gameliball.cpp

#include "../nu2api/nucore/common.h"
extern "C" struct TERRAIN_SET *CurrentTerrain;
struct TERRAIN_SKIN_INFO;
extern "C" void TerrainSkinInitArena(struct TERRAIN_SKIN_INFO *base, u8 *end, i32 capacity);
struct TERRAIN_SET;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct TERRAIN_SET {
    u8 pad00[0x14c];
    i16 group_count; // 0x14c
    u8 pad14e[0xa342];
} TERRAIN_SET;

#pragma pack(push, 1)
#pragma pack(pop)

typedef struct TERRAIN_SKIN_INFO {
    u8 pad00[0x1c];
} TERRAIN_SKIN_INFO;

extern "C" TERRAIN_SKIN_INFO *PlatSkinInfo;
extern void *g_unk00fd5b10;
extern int g_unk00fd6ec8;
extern i32 g_unk00f19288;
extern "C" TERRAIN_SET *CurrentTerrain;
extern "C" u8 *TerrainSkinArenaEnd;
extern void *g_unk00f192f4;
extern "C" struct TERRAIN_SKIN_INFO *PlatSkinInfo;
extern void *g_unk00f194ac;

extern "C" void TerrainSkinInitArena(TERRAIN_SKIN_INFO *base, u8 *end, i32 capacity) {
    PlatSkinInfo = base;
    (*(u8 **)&g_unk00fd6ec8) = (u8 *)(base + capacity);
    g_unk00f19288 = 0;
    (*(i32 *)&g_unk00fd5b10) = capacity;
    (*(i32 *)&g_unk00f192f4) = 0;
    TerrainSkinArenaEnd = end;
    (*(i32 *)&g_unk00f194ac) = CurrentTerrain->group_count;
}
