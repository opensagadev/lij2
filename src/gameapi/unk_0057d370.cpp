// from lij1 legogame/move.cpp

#include "../nu2api/nucore/common.h"
#include <new>
#include <stddef.h>
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
#include <string.h>
#include <stdio.h>
#include <float.h>
#include <stdlib.h>
struct WORLDINFO_s;
struct gameobject_s;
struct level_data_s;
extern "C" const f32 LevelConfigFarDistance;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
struct PLAYERCHARACTERCONFIG;
struct characterdata_s;
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct gameobject_s {
    u8 pad00[0x54];
    struct characterdata_s *character_data; // 0x54
    u8 pad58[0x2104];
    f32 floor_height; // 0x215c
    f32 water_height; // 0x2160
    u8 pad2164[0x21];
    i8 ground_layer; // 0x2185
    u8 pad2186[0x1362];
} GAMEOBJECT;

extern "C" f32 GetHoverPosY(GAMEOBJECT *object);
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct PLAYERCHARACTERCONFIG {
    u8 pad00[0x64];
    f32 hover_height; // 0x64
    u8 pad68[0x164];
} PLAYERCHARACTERCONFIG;

extern "C" f32 VehicleTurnOrLoopOffset(struct gameobject_s *);
#define CHARACTER_MODEL_VEHICLE 0x2000 /* vehicle */

typedef struct characterdata_s {
    u8 pad00[0x4];
    u32 model_flags; // 0x4
    u8 pad08[0x1c];
    PLAYERCHARACTERCONFIG *game_character; // 0x24
    u8 pad28[0xd0];
    u8 flags; // 0xf8
    u8 padf9[0xb];
} CHARACTERDATA;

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
    u8 pad68[0xa4];
    f32 hover_height; // 0x10c
    u8 pad110[0x94];
} LEVELDATA;

typedef struct WORLDINFO_s {
    u8 pad00[0x12c];
    struct level_data_s *current_level; // 0x12c
    u8 pad130[0x5200];
} WORLDINFO;

extern "C" WORLDINFO *WORLD;
extern "C" WORLDINFO *WorldInfo_CurrentlyActive(void);
extern "C" const f64 GameObjectNearFloorNoFloorHeight;

f32 GetHoverPosY(GAMEOBJECT *object) {
    f32 offset;
    f32 height;
    if ((object->character_data->model_flags & CHARACTER_MODEL_VEHICLE) != 0 &&
        (WorldInfo_CurrentlyActive()->current_level->flags & LEVEL_IN_SPACE) == 0) {
        offset = VehicleTurnOrLoopOffset(object);
        if (object->ground_layer != 7 && object->ground_layer != 0x10) {
            height = object->floor_height;
            if (height != GameObjectNearFloorNoFloorHeight) {
                if (object->water_height != GameObjectNearFloorNoFloorHeight && object->water_height > height) {
                    height = object->water_height;
                }
                if (WORLD->current_level->hover_height != 0.0f) {
                    return height + WORLD->current_level->hover_height + offset;
                }
                return height + object->character_data->game_character->hover_height + offset;
            }
            return LevelConfigFarDistance;
        }
        return object->water_height + offset;
    }
    return LevelConfigFarDistance;
}
