// from lb1 gameapi/terrain_unk.cpp

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gamelib/terrain_init.h"
#include "streamstate_unk.h"
#include "timer_unk.h"
#include <stdio.h>
#include <string.h>
struct WORLDINFO_s;
#include "../batman/leveldata_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"

typedef struct AREADATA_s {
    unsigned char pad0[0x7c];
    u32 flags; // 0x7c
    unsigned char pad80[0x8e - 0x80];
    i8 episode_index; // 0x8e
    unsigned char pad8f[0xbc - 0x8f];
} AREADATA;

typedef struct LEVELPROGRESS_s {
    unsigned char scene_progress[0x2800];
    u32 flags; // 0x2800
    unsigned char pad2804[0x2e90 - 0x2804];
} LEVELPROGRESS;

struct CutSceneRecord_unk {
    u32 pad0;
    void *instance;
};

struct cutsys_s {
    CutSceneRecord_unk **records;
    i32 count;
};

struct APIOBJECTSYS_s {
    u32 pad0;
    void *objects; // 0x4
};

struct LightningMtlView {
    void DestroyMtls();
};

typedef struct PORTALDOOR_s {
    u32 pad0[3];
    u16 flags; // 0xc
    u16 pade;
} PORTALDOOR;

typedef struct WORLDINFO_s {
    char name[0x80];
    char config_file[0x80];
    // 0x80
    u32 buffer_start;
    // 0x100
    u32 giz_buffer;
    // 0x104
    void *giz_buffer_end;
    u8 pad10c[0x110 - 0x10c];
    i32 unk110;
    i32 loaded;
    // 0x114
    i32 initialized;
    // 0x118
    i32 reset_flags;
    u8 pad120[0x124 - 0x120];
    // 0x11c
    i32 level_idx;
    // 0x124
    i32 episode_index;
    // 0x120
    i32 area_index;
    LEVELDATA *current_level;
    // 0x130
    LEVELPROGRESS *level_progress;
    // 0x12c
    AREADATA *area;
    u8 pad13c[0x144 - 0x13c];
    // 0x140
    void *unk144;
    void *unk148;
    u8 pad14c[0x184 - 0x14c];
    struct WorldScene_s *current_gscn;
    u8 pad188[0x1a8 - 0x188];
    // 0x164
    void *terrain;
    u8 pad1ac[0x330 - 0x1ac];
    // 0x2ae4
    i32 page_grass;
    u8 pad334[0x2978 - 0x334];
    void *icons_scene;
    u8 pad297c[0x29d0 - 0x297c];
    APIOBJECTSYS_s *object_sys;
    // 0x29d0
    u8 room_visibility_flag;
    // 0x29d4
    u8 rooms_visible[0x100];
    u8 pad2ad5[0x2ad8 - 0x2ad5];
    u8 *rooms_visible_ptr;
    // 0x2ad8
    i32 page_pp;
    // 0x2adc
    i32 page_part;
    // 0x2ae0
    i32 page_anim;
    u8 pad2ae8[0x2af0 - 0x2ae8];
    struct cutsys_s *cutscene_sys;
    // 0x2af0
    u32 rtl_set;
    u8 pad2af8[0x47a8 - 0x2af8];
    struct DOOR_s *doors;
    // 0x47a8
    i32 door_count;
    u8 pad47b0[0x51bc - 0x47b0];
    PORTALDOOR *portal_doors;
    // 0x51bc
    i32 portal_door_count;
    u8 pad51c4[0x5304 - 0x51c4];
    i32 belt_active;
    // 0x5304
    u32 ripple_mtls;
    u8 pad530c[0x5380 - 0x530c];
    f32 unk5380;
    f32 unk5384;
    f32 unk5388;
    f32 unk538c;
    u8 pad5390[0x53ac - 0x5390];
    struct vufnt_s *font;
    u8 pad53b0[0x53b4 - 0x53b0];
    LightningMtlView *lightning;
    unsigned char scene_progress[0x2800];
} WORLDINFO;

// Only the room table is evidenced (WorldInfo_UpdateRoomVisibility).
struct WorldScene_s {
    unsigned char pad0[0x74];
    i32 num_rooms; // 0x74
    u8 *rooms;     // 0x78, 0x18 bytes per room, byte 0x10 bit 2 = visible
};

struct DOOR_s {
    unsigned char pad0[0xd4];
    nuvec_s pos; // 0xd4
    unsigned char pade0[0x128 - 0xe0];
};

i32 Grass_Available = 0;

i32 NuFileExists(char *name);

struct nugscn_s;

void LoadTerrainFile(WORLDINFO *world) {
    world->terrain = 0;
    if ((*(u64 *)&world->current_level->flags & 8) != 0) {
        LEVELDATA *level = world->current_level;
        world->giz_buffer = (world->giz_buffer + 3) & ~3;
        world->terrain = TerrainInitEx(world->level_idx, &world->giz_buffer, world->giz_buffer_end, 0, world->config_file,
                                       world->current_gscn, 0, level->max_ter_groups, level->max_ter_groups, level->max_ter_platforms);
    }
}

i32 edgraLoadPage(char *path, nugscn_s *scene, void *terrain, variptr_u *buffer, void **buffer_end);

void LoadGrassFile(WORLDINFO *world) {
    char path[256];

    world->page_grass = -1;
    if (Grass_Available) {
        sprintf(path, "%s.gra", world->config_file);
        if (NuFileExists(path)) {
            world->page_grass = edgraLoadPage(path, (nugscn_s *)world->current_gscn, world->terrain, (variptr_u *)&world->giz_buffer,
                                              &world->giz_buffer_end);
        }
    }
}
