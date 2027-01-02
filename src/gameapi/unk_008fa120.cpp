// from saga-pc legoapi/parts.cpp

#include "../nu2api/nucore/common.h"
#include <new>
#include <stdio.h>

struct WORLDINFO_s;
struct level_data_s;

struct NUGSCN_s;
i32 NuFileExists(char *filepath);
extern "C" void edpartSetParticlePage(i32);

typedef struct NUGSCN_s {
    u8 pad00[0x20c];
} NUGSCN;

typedef struct partdebrissys_s {
    u8 pad00[0xc];
} PARTDEBRISSYS;

extern "C" i32 edpartLoadPage(char *, i8, struct NUGSCN_s *);
#pragma pack(push, 1)
#pragma pack(pop)

extern i32 part_debris_count;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

struct partdebrissys_s;

typedef struct WORLDINFO_s {
    u8 pad00[0x80];
    char config_file[0x80]; // 0x80
    u8 pad100[0x4];
    VARIPTR giz_buffer; // 0x104
    VARIPTR buffer_end; // 0x108
    u8 pad10c[0x1c];
    struct level_data_s *current_level; // 0x128
    u8 pad12c[0x10];
    struct NUGSCN_s *current_gscn; // 0x13c
    u8 pad140[0x40];
    struct partdebrissys_s *part_debris_sys; // 0x180
    u8 pad184[0x1a0];
    i32 page_pp;   // 0x324
    i32 page_part; // 0x328
    u8 pad32c[0x270c];
} WORLDINFO;

extern "C" char **saga_var_PDebNameList;
extern "C" void LoadPartFile(WORLDINFO *);

enum LEVEL_FLAGS {
    LEVEL_CONFIG_LOADED = 0x1,                   /* set once the level's config file has been read */
    LEVEL_GAMEPLAY = 0x2,                        /* a playable level: AI and gizmos load (status_level clears it) */
    LEVEL_TERRAIN = 0x8,                         /* the level has terrain (status_level clears it) */
    LEVEL_FLAT_TERRAIN = 0x10,                   /* flat_terrain */
    LEVEL_INTRO = 0x20,                          /* intro_level */
    LEVEL_MIDTRO = 0x40,                         /* midtro_level, cutscene_level */
    LEVEL_OUTRO = 0x80,                          /* outro_level */
    LEVEL_FIX_STROBING_ANIMS = 0x100,            /* fix_strobing_anims */
    LEVEL_TEST = 0x200,                          /* test_level */
    LEVEL_STATUS = 0x400,                        /* status_level */
    LEVEL_DOUBLE_SCORE = 0x800,                  /* double_score */
    LEVEL_METAL = 0x1000,                        /* metal */
    LEVEL_SHOW_COIN_TOTAL = 0x2000,              /* story levels of an episode: Super Story draws the coin total */
    LEVEL_CAMERA_RAIN = 0x4000,                  /* camera_rain */
    LEVEL_TERRAIN_RAIN = 0x8000,                 /* terrain_rain */
    LEVEL_NEWGAME = 0x10000,                     /* newgame_level */
    LEVEL_LOADGAME = 0x20000,                    /* loadgame_level */
    LEVEL_IN_SPACE = 0x40000,                    /* in_space */
    LEVEL_PICKUPS_TO_PANEL = 0x80000,            /* pickups_to_panel */
    LEVEL_FORGET_TAKEOVERS = 0x100000,           /* forget_takeovers */
    LEVEL_NARROW_SOCKS = 0x200000,               /* narrow_socks */
    LEVEL_OVERRIDE_NO_PICKUP_GRAVITY = 0x400000, /* override_nopickupgravity */
    LEVEL_HIDE_ICONS = 0x800000                  /* hidden_icons off */
};

typedef struct level_data_s {
    u8 pad00[0x64];
    u32 flags; // 0x64
    u8 pad68[0xc8];
} LEVELDATA;

PARTDEBRISSYS *InitPartDebris(VARIPTR *, VARIPTR *, i32, i32, char **, i32);

extern i32 part_debris_count;
PARTDEBRISSYS *InitPartDebris(VARIPTR *buffer, VARIPTR *end, i32 capacity, i32 named_count, char **names, i32 page);

void LoadPartFile(WORLDINFO *world) {
    char path[256];
    world->page_part = -1;
    edpartSetParticlePage(world->page_pp);
    if ((world->current_level->flags & (LEVEL_INTRO | LEVEL_MIDTRO | LEVEL_OUTRO)) == 0) {
        sprintf(path, "%s.par", world->config_file);
        if (NuFileExists(path) > 0) {
            world->page_part = edpartLoadPage(path, 1, world->current_gscn);
        }
        world->part_debris_sys =
            InitPartDebris(&world->giz_buffer, &world->buffer_end, 64, part_debris_count, saga_var_PDebNameList, world->page_part);
    }
}
