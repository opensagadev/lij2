// from saga-pc legogame/panel.cpp

#include "../nu2api/nucore/common.h"
#include <new>

typedef struct nuvec_s { // size 0xc
    f32 x;               // 0x0
    f32 y;               // 0x4
    f32 z;               // 0x8
} NUVEC;

struct WORLDINFO_s;
struct gameobject_s;
struct level_data_s;
struct nugspline_s;
i32 OutSideSplineArea(NUVEC *, struct nugspline_s *, NUVEC *, NUVEC *, i32);
extern "C" char **TTab;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct gameobject_s {
    u8 pad00[0x80];
    NUVEC collision_position; // 0x80
    u8 pad8c[0x104c];
} GAMEOBJECT;

extern "C" i32 InDoubleScoreZone(struct gameobject_s *);
#pragma pack(push, 1)
#pragma pack(pop)

typedef struct nugspline_s {
    u8 pad00[0xc];
} NUGSPLINE;

extern "C" void SmartTextEx(char *, f32, f32, f32, f32, f32, f32, u32, u8, u8, u8, f32, i32, void *, i32, i32);
#define CAMERA_SPLINE_DOUBLE_SCORE_FIRST 19
#define CAMERA_SPLINE_DOUBLE_SCORE_LAST 23

typedef struct WORLDINFO_s {
    u8 pad00[0x128];
    struct level_data_s *current_level; // 0x128
    u8 pad12c[0x2998];
    struct nugspline_s **camera_splines; // 0x2ac4
    u8 pad2ac8[0x26e4];
} WORLDINFO;

extern WORLDINFO *WORLD;
extern "C" i16 saga_var_0088098c;
struct nuvec_s;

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

extern "C" f32 DoubleScoreTextY;
extern "C" f32 DoubleScoreTextScale;

extern "C" i32 InDoubleScoreZone(GAMEOBJECT *object) {
    i32 i;
    if ((WORLD->current_level->flags & LEVEL_DOUBLE_SCORE) != 0) {
        return 1;
    }
    for (i = CAMERA_SPLINE_DOUBLE_SCORE_FIRST; i <= CAMERA_SPLINE_DOUBLE_SCORE_LAST; ++i) {
        if (WORLD->camera_splines[i] != NULL &&
            OutSideSplineArea(&object->collision_position, WORLD->camera_splines[i], NULL, NULL, 0) == 0) {
            return 1;
        }
    }
    return 0;
}

f32 FUN_008ecfc0(void);

extern "C" void DrawInDoubleScoreZone(f32 time) {
    i32 alpha = (i32)((f64)FUN_008ecfc0() * 128.0 * (f64)time);
    SmartTextEx(TTab[saga_var_0088098c], 0.0f, DoubleScoreTextY, 1.0f, DoubleScoreTextScale, DoubleScoreTextScale, DoubleScoreTextScale, 0,
                255, 255, 255, 1.5f, 1, NULL, 0, alpha);
}
