// from saga-pc legogame/panel.cpp

#include "../nu2api/nucore/common.h"
#include <new>
#include <stdio.h>
struct WORLDINFO_s;

typedef struct ARCADE_MENU_ENTRY_s {
    // size 0x8
    i16 *text;
    i8 index; // 0x4
    u8 pad05[0x3];
} ARCADE_MENU_ENTRY;

typedef struct ARCADE_ITEM_s {
    // size 0x28

    union { // size 0x28

        struct {                                  // size 0x28
            i16 *level_text;                      // 0x00
            i8 level;                             // 0x04
            u8 level_count;                       // 0x05
            u16 unknown_06;                       // 0x06
            i16 *mode_text;                       // 0x08
            i8 mode;                              // 0x0c
            u8 mode_count;                        // 0x0d
            u16 unknown_0e;                       // 0x0e
            i16 *play_text;                       // 0x10
            i8 play;                              // 0x14
            u8 play_count;                        // 0x15
            u16 unknown_16;                       // 0x16
            ARCADE_MENU_ENTRY reset_points_entry; // 0x18
            ARCADE_MENU_ENTRY launch_entry;       // 0x20
        };

        ARCADE_MENU_ENTRY entries[5];
    }; // 0x00
} ARCADE_ITEM;

struct area_data_s;
extern i32 menu_flash;
extern i32 Arcade;
extern "C" ARCADE_ITEM ArcadeItem;
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

extern "C" i32 Arcade_Points[2];
void FUN_008ec5a0(f32, i32, i32, f32, i32 *);
#pragma pack(push, 1)
#pragma pack(pop)
extern "C" i32 PCArcadePointGoals[5];

typedef struct area_data_s {
    u8 pad00[0x7c];
    u8 index; // 0x7c
    u8 pad7d[0x1f];
} AREA_DATA;

#define TEXT_ALIGN_LEFT 0x2
#define TEXT_ALIGN_RIGHT 0x8

void Text3DEx(char *, float, float, float, float, float, float, unsigned int, unsigned int, unsigned int, unsigned int, unsigned char);
typedef void (*Text3DEx_fn)(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, u8 alpha);

typedef struct WORLDINFO_s {
    u8 pad00[0x134];
    struct area_data_s *area; // 0x134
    u8 pad138[0x5074];
} WORLDINFO;

extern WORLDINFO *WORLD;
extern "C" struct area_data_s *HUB_ADATA;
extern "C" i32 PCArcadePointGoals[5];

void FUN_008ec5a0(f32 y, i32 active0, i32 active1, f32 alpha, i32 *scores) {
    i32 in_arcade = Arcade != 0 && (WORLD->area == NULL || WORLD->area != HUB_ADATA);
    i32 goal = in_arcade ? PCArcadePointGoals[ArcadeItem.entries[2].index] : 0;
    char text[32];
    if (!(in_arcade != 0 && goal > 0 && Arcade_Points[0] == goal - 1 && menu_flash != 0)) {
        sprintf(text, "%i", scores[0]);
        ((Text3DEx_fn)Text3DEx)(text, -0.015f, y, 1.0f, .7f, .7f, .7f, TEXT_ALIGN_RIGHT, 255, 255, 255,
                                (u8)(i32)((active0 != 0 ? 128 : 32) * alpha));
    }
    ((Text3DEx_fn)Text3DEx)(":", 0.0f, y, 1.0f, .7f, .7f, .7f, 0, 255, 191, 0, (u8)(i32)(alpha * 128.0));
    if (!(in_arcade != 0 && goal > 0 && Arcade_Points[1] == goal - 1 && menu_flash != 0)) {
        sprintf(text, "%i", scores[1]);
        ((Text3DEx_fn)Text3DEx)(text, 0.015f, y, 1.0f, .7f, .7f, .7f, TEXT_ALIGN_LEFT, 255, 255, 255,
                                (u8)(i32)((active1 != 0 ? 128 : 32) * alpha));
    }
    if (in_arcade != 0 && goal > 0) {
        sprintf(text, "(%i)", goal);
        ((Text3DEx_fn)Text3DEx)(text, 0.0f, (f32)(y - .125), 1.0f, .5f, .5f, .5f, 0, 255, 255, 255, 64);
    }
}
