// from lij1 nu2api/nucore/nupad_gen.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

static void NuFileError(...) {
}

struct NuFileUnkafaff0 {
    u8 pad00[0x8];
    int i8; // 0x8
    u8 pad0c[0x8];
};

extern struct numemfile_s memfiles[];

void *FUN_00652400(int file) {
    char *p;
    void *data;
    int n;
    int *slot;
    int i;

    p = (char *)((NuFileUnkafaff0 *)&memfiles)[file - 0x400].i8;
    data = p + 4;
    p += *(int *)p;
    n = *(int *)p;
    p += 4;
    for (i = 0; i < n; i++) {
        slot = (int *)(*(int *)p + (int)p);
        if (slot != NULL && *slot != 0) {
            *slot += (int)slot;
        }
        p += 4;
    }
    return data;
}

typedef struct nutime_s {
    u32 low;  // 0x0
    i32 high; // 0x4
} NUTIME;

typedef struct nuapi_s {
    u8 pad00[0xc];
    i32 video_swap_mode; // 0xc
    u8 pad10[0xc];
    f32 fps; // 0x1c
    u8 pad20[0x8];
    NUTIME time; // 0x28
    u8 pad30[0x20];
    volatile i32 unk50; // 0x50
    u8 pad54[0xa0];
} NUAPI;

extern NUAPI nuapi;
f32 NuTimeSeconds(NUTIME *t);
extern void NuTimeGetTicksPS(u32 *low, u32 *high);

static inline void NuTimeGetChecked(NUTIME *t) {
    NuTimeGetTicksPS(&t->low, (u32 *)&t->high);
    if (t->high < 0) {
        NuFileError();
    }
}

static inline void NuTimeSubInl(NUTIME *t, NUTIME *a, NUTIME *b) {
    if (a->low >= b->low) {
        t->low = a->low - b->low;
        t->high = a->high - b->high;
    } else {
        t->low = a->low - b->low;
        t->high = a->high - b->high - 1;
    }
}

extern i32 g_unk0104b52c;
extern volatile i32 nuapi_forced_frame_time;

// from lsw2 gameapi/gui/gamemenu/apitext.c
#include <stddef.h>
extern "C" void SmartTextSetWidescreen(int enabled);
extern float g_unk01049800;

extern "C" void SmartTextSetWidescreen(int mode) {
    switch (mode) {
        case 1:
            g_unk01049800 = 0.75f;
            break;
        case 2:
            g_unk01049800 = 0.77f;
            break;
        default:
            g_unk01049800 = 1.0f;
            break;
    }
}

void FUN_00652480(void) {
    i32 frames;
    NUTIME cur;
    NUTIME delta;
    f32 secs;
    f32 per;
    f32 base;

    switch (nuapi.video_swap_mode) {
        case 1:
            frames = 0;
            break;
        case 5:
            frames = 1;
            break;
        case 6:
            frames = 2;
            break;
        default:
            NuFileError();
            break;
    }
    base = 1.0f / nuapi.fps;
    per = base * frames;
    if (g_unk0104b52c == 0 || nuapi_forced_frame_time - nuapi.unk50 < frames) {
        if (nuapi_forced_frame_time - nuapi.unk50 < frames) {
            while (nuapi_forced_frame_time - nuapi.unk50 < frames) {
            }
        }
    } else {
        NuTimeGetChecked(&cur);
        NuTimeSubInl(&delta, &cur, &nuapi.time);
        secs = NuTimeSeconds(&delta);
        if (secs > per * (1.0 - 0.1f) && secs < per * (1.0 + 0.1f)) {
            while (NuTimeSeconds(&delta) < per * (1.0 + 0.1f)) {
                NuTimeSeconds(&delta);
                NuTimeGetChecked(&cur);
                NuTimeSubInl(&delta, &cur, &nuapi.time);
            }
        }
    }
    nuapi.unk50 = nuapi_forced_frame_time;
}
