// from lb1 gameapi/terrain_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdio.h>
#include <string.h>
typedef struct LEVELPROGRESS_s LEVELPROGRESS;
struct WORLDINFO_s;
struct nuvec_s;
extern "C" i32 NuSPrintf(char *dest, const char *format, ...);
float NuFmod(float a, float b);

static f32 FUN_007f6480(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

typedef struct nuvec_s NUVEC;

extern f32 STATSPOSY;
extern struct TIMER_s g_unk00a95ff0;

struct StreamState00ab39d0 {
    i32 abort;            // 0x0
    f32 timer;            // 0x4
    i32 target;           // 0x8
    volatile i32 current; // 0xc
};

extern StreamState00ab39d0 lb1_var_00ab39d0;

struct TIMER_s {
    // size 0x10
    union {
        struct {
            f32 time_elapsed;             // 0x00
            f32 last_time_elapsed;        // 0x04
            f32 time_elapsed_mod_seconds; // 0x08
        };

        nuvec_s elapsed_components; // 0x00
    };

    u8 pad0c[0x4];
};

typedef struct TIMER_s TIMER;
static f32 FUN_007f6480(i32 angle);

typedef struct LEVELDATA_s {
    u8 pad00[0x4];
    char dir[0x40];  // 0x4
    char name[0x20]; // 0x44
    u8 pad64[0x4];
    u32 flags; // 0x68
    u8 pad6c[0x9b];
    i8 area_index; // 0x107
    u8 pad108[0x2c];
    i8 area_level_index; // 0x134
    u8 pad135[0x3db];
} LEVELDATA;

typedef struct AREADATA_s {
    u8 pad00[0x7c];
    u32 flags; // 0x7c
    u8 pad80[0xe];
    i8 episode_index; // 0x8e
    u8 pad8f[0x2d];
} AREADATA;

typedef struct WORLDINFO_s {
    char name[0x80];        // 0x0
    char config_file[0x80]; // 0x80
    u32 buffer_start;       // 0x100
    u32 giz_buffer;         // 0x104
    void *giz_buffer_end;   // 0x108
    u8 pad10c[0xc];
    i32 loaded; // 0x118
    u8 pad11c[0x8];
    i32 level_idx;                 // 0x124
    i32 area_index;                // 0x128
    i32 episode_index;             // 0x12c
    LEVELDATA *current_level;      // 0x130
    AREADATA *area;                // 0x134
    LEVELPROGRESS *level_progress; // 0x138
    u8 pad13c[0x29a4];
    i32 page_pp;    // 0x2ae0
    i32 page_part;  // 0x2ae4
    i32 page_anim;  // 0x2ae8
    i32 page_grass; // 0x2aec
    u8 pad2af0[0x1640];
} WORLDINFO;

extern LEVELDATA *LDataList;
i32 FUN_007f6c20(WORLDINFO *world);
struct nulstnode_s *bgGetProcActive(void);

extern "C" void Text3D(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green, u8 blue);

extern i32 g_unk00f12518;

void LevelStreaming_DrawDebugText(int idx, float time) {
    char buf[128];
    u32 r;
    u32 g;
    if (g_unk00f12518 != 0 && bgGetProcActive() != 0) {
        if (lb1_var_00ab39d0.abort != 0) {
            NuSPrintf(buf, "Aborting ''%s''", (char *)LDataList + idx * 0x510 + 0x40);
            r = 0xff;
            g = 0;
        } else {
            NuSPrintf(buf, "Loading ''%s''", (char *)LDataList + idx * 0x510 + 0x40);
            r = 0;
            g = 0xff;
        }
        Text3D(buf, (f32)FUN_007f6480((u16)(i32)(NuFmod(time, 0.479f) / (f64)0.479f * 65536.0)) * (f64)0.035f,
               FUN_007f6480((u16)(i32)(NuFmod(time, 0.43f) / (f64)0.43f * 65536.0)) * (f64)0.035f - STATSPOSY, 1.0f, 0.3f, 0.3f, 0.3f, 0, r,
               g, 0);
    }
}

struct AreaView005c9920 {
    u8 pad00[0xc0];
    u8 flags; // 0xc0
    u8 padc1[0x7];
    u8 area; // 0xc8
};

struct LevelView005c9920 {
    u8 pad00[0x64];
    u32 flags; // 0x64
};

struct WorldView005c9920 {
    u8 pad00[0x124];
    i32 unk124; // 0x124
    u8 pad128[0x4];
    LevelView005c9920 *level; // 0x12c
    u8 pad130[0x4];
    AreaView005c9920 *area; // 0x134
};

extern LEVELDATA *NewLData;
extern i32 lb1_var_00acb6d8;
extern TIMER g_unk00a95ff0;
extern i32 FUN_0084eae0(i32 area);

void LevelStreaming_DrawDebugDestination(WorldView005c9920 *world) {
    char buf[256];
    i32 idx;
    if (g_unk00f12518 != 0 && NewLData == 0 && world->area != NULL && (world->area->flags & 8) == 0) {
        if (FUN_0084eae0(world->area->area) != 0 && ((world->level->flags & 0x1000000) == 0 || lb1_var_00acb6d8 == 0)) {
            idx = FUN_007f6c20((WORLDINFO *)world);
            if (idx != -1) {
                NuSPrintf(buf, "''%s''", (char *)LDataList + idx * 0x510 + 0x40);
                Text3D(buf, (f32)FUN_007f6480((u16)(i32)(NuFmod(g_unk00a95ff0.time_elapsed, 0.479f) / (f64)0.479f * 65536.0)) * (f64)0.035f,
                       FUN_007f6480((u16)(i32)(NuFmod(g_unk00a95ff0.time_elapsed, 0.43f) / (f64)0.43f * 65536.0)) * (f64)0.035f - STATSPOSY,
                       1.0f, 0.3f, 0.3f, 0.3f, 0, 0xff, 0xff, 0xff);
            }
        }
    }
}

struct TIMER_s;
