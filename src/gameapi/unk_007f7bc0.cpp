// from saga-pc legoapi/worldinfo.cpp

#include "../nu2api/nucore/common.h"
#include <new>
#include <string.h>

struct WORLDINFO_s;
struct level_data_s;
struct area_data_s;
struct level_progress_s;
extern "C" i32 new_level_from_menu;
extern struct AREADATA_s ADataList[];

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

extern "C" void SetLevelExBlowupFlags(u32);

typedef struct WORLDINFO_s {
    // size 0x51ac
    char name[0x80];
    char config_file[0x80]; // 0x80
    void *buffer_start;     // 0x100
    VARIPTR giz_buffer;     // 0x104
    VARIPTR buffer_end;     // 0x108
    u8 pad10c[0xc];
    i32 loaded; // 0x118
    u8 pad11c[0x8];
    i32 level_idx;                           // 0x124
    i32 area_index;                          // 0x128
    i32 episode_index;                       // 0x12c
    struct level_data_s *current_level;      // 0x130
    struct area_data_s *area;                // 0x134
    struct level_progress_s *level_progress; // 0x138
    u8 pad13c[0x2964];
    i32 page_pp;     // 0x2aa0
    i32 page_part;   // 0x2aa4
    i32 page_anim;   // 0x2aa8
    i32 page_grass;  // 0x2aac
    i32 page_bridge; // 0x2ab0
    u8 pad2ab4[0x167c];
} WORLDINFO;

extern "C" WORLDINFO WorldInfo[2];
extern "C" void WorldInfo_Dump(WORLDINFO *);
extern "C" i32 WorldInfo_Reset(WORLDINFO *, i32);
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct area_data_s {
    // size 0x9c
    char dir[0x40];
    u8 pad40[0x46];
    i8 episode_index; // 0x86
    i8 area_index;    // 0x87
    u8 pad88[0x14];
} AREA_DATA;

extern "C" struct area_data_s *saga_var_ADataList;

typedef struct level_progress_s {
    u8 pad00[0x828];
} LEVEL_PROGRESS;

typedef struct level_data_s {
    // size 0x130
    char dir[0x40];
    char name[0x20]; // 0x40
    u8 pad60[0x43];
    i8 area_index; // 0xa3
    u8 pada4[0x24];
    i8 area_level_index; // 0xc8
    u8 padc9[0x447];
} LEVELDATA;

extern struct LEVELDATA_s LDataList[];
extern "C" void ResetLevSfx(WORLDINFO *world);
void NuStrCat(char *str, const char *ext);
i32 NuStrCpy(char *dst, const char *src);
extern "C" void WorldInfo_Dump(WORLDINFO *world);

extern "C" i32 WorldInfo_Reset(WORLDINFO *world, i32 level_index) {
    void *start;
    VARIPTR end;
    i32 buffer_size;
    i32 progress_index;
    i32 was_loaded = world->loaded != 0;
    SetLevelExBlowupFlags(0);
    if (was_loaded != 0) {
        if (world->level_idx == level_index && (*(LEVELDATA **)&LDataList)[level_index].area_index != -1 && new_level_from_menu == 0) {
            return 0;
        }
        WorldInfo_Dump(world);
    }
    if (new_level_from_menu != 0) {
        WORLDINFO *other = world == &WorldInfo[0] ? &WorldInfo[1] : &WorldInfo[0];
        if (other->loaded != 0 && other->level_idx == level_index) {
            WorldInfo_Dump(other);
        }
    }
    start = world->buffer_start;
    end = world->buffer_end;
    memset(world, 0, sizeof(*world));
    world->buffer_start = start;
    world->buffer_end = end;
    world->giz_buffer.void_ptr = start;
    buffer_size = (i32)(end.addr - (u32)start);
    if (buffer_size > 0) {
        memset(start, 0, buffer_size);
    }
    world->level_idx = level_index;
    world->area_index = -1;
    world->episode_index = -1;
    if (level_index != -1) {
        world->current_level = &(*(LEVELDATA **)&LDataList)[level_index];
        world->area_index = world->current_level->area_index;
        if (world->area_index != -1) {
            world->area = &saga_var_ADataList[world->area_index];
            world->episode_index = saga_var_ADataList[world->area_index].episode_index;
        }
        world->page_pp = -1;
        world->page_anim = -1;
        world->page_grass = -1;
        world->page_bridge = -1;
        world->page_part = -1;
        progress_index = (*(LEVELDATA **)&LDataList)[level_index].area_level_index;
        if (progress_index != -1 && progress_index < 12) {
            world->level_progress = &(*(struct level_progress_s **)&ADataList)[progress_index];
        } else {
            world->level_progress = NULL;
        }
        NuStrCpy(world->name, "levels\\");
        NuStrCat(world->name, world->current_level->dir);
        NuStrCpy(world->config_file, world->name);
        NuStrCat(world->config_file, "\\");
        NuStrCat(world->config_file, world->current_level->name);
        ResetLevSfx(world);
    }
    return 1;
}
