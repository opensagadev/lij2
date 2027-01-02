// from saga-pc legoapi/areas.cpp

#include "../nu2api/nucore/common.h"
#include <new>
struct level_data_s;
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
    u8 pad00[0x60];
    i16 levels[12]; // 0x60
    u8 pad78[0x2];
    u16 flags;      // 0x7a
    u8 index;       // 0x7c
    u8 level_count; // 0x7d
    u8 pad7e[0x9];
    i8 area_index; // 0x87
    u8 pad88[0x7a0];
} AREA_DATA;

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
    u8 pad00[0x62];
    i16 index; // 0x62
    u32 flags; // 0x64
    u8 pad68[0x3b];
    i8 area_index; // 0xa3
    u8 pada4[0x24];
    i8 area_level_index; // 0xc8
    u8 padc9[0x447];
} LEVELDATA;

extern struct LEVELDATA_s LDataList[];
extern "C" struct level_data_s *Area_FindStatusLevel(struct area_data_s *area, i32 *index_out);

LEVELDATA *Area_FindStatusLevel(AREA_DATA *area, i32 *index_out) {
    i32 index;

    if (index_out != NULL) {
        *index_out = -1;
    }
    if (area != NULL) {
        for (index = 0; index < area->level_count; ++index) {
            if (((*(LEVELDATA **)&LDataList)[area->levels[index]].flags & LEVEL_STATUS) != 0) {
                if (index_out != NULL) {
                    *index_out = area->levels[index];
                }
                return &(*(LEVELDATA **)&LDataList)[area->levels[index]];
            }
        }
    }
    return NULL;
}
