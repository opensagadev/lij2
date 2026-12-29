// from lij1 legogame/unk_00596750.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdio.h>
#include <string.h>
float NuFmod(float a, float b);
struct nuvec_s;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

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

    u32 update_count; // 0x0c
    u32 second_count; // 0x10
};

typedef struct TIMER_s TIMER;

void ResetTimer(TIMER *timer, f32 reset_time) {
    timer->last_time_elapsed = reset_time;
    timer->time_elapsed = reset_time;
    timer->time_elapsed_mod_seconds = NuFmod(reset_time, 1.0f);
    timer->update_count = 0;
    timer->second_count = 0;
}

extern f32 FRAMETIME;

void UpdateTimer(TIMER *timer) {
    timer->last_time_elapsed = timer->time_elapsed;
    timer->time_elapsed += FRAMETIME;
    timer->time_elapsed_mod_seconds += FRAMETIME;

    while (timer->time_elapsed_mod_seconds >= 1.0f) {
        timer->time_elapsed_mod_seconds -= 1.0f;
        if (timer->second_count < 0xffffffffu) {
            timer->second_count++;
        }
    }

    if (timer->update_count >= 0xffffffffu) {
        return;
    }

    timer->update_count++;
}

typedef struct main_frame_counters_s {
    // size 0x5
    i8 warmup_frame;
    i8 every_frame;     // 0x1
    i8 alternate_frame; // 0x2
    i8 third_frame;     // 0x3
    i8 fourth_frame;    // 0x4
} MAINFRAMECOUNTERS;

extern MAINFRAMECOUNTERS MainFrameCounters;
void ResetFrameCounters(void);
extern i32 do_multiframe_update;

void UpdateFrameCounters(void) {
    if (do_multiframe_update != 0) {
        if (MainFrameCounters.warmup_frame > 0) {
            MainFrameCounters.every_frame = 1;
            MainFrameCounters.alternate_frame = (MainFrameCounters.alternate_frame + 1) & 1;
            if (++MainFrameCounters.third_frame == 3) {
                MainFrameCounters.third_frame = 0;
            }
            MainFrameCounters.fourth_frame = (MainFrameCounters.fourth_frame + 1) & 3;
        } else {
            ++MainFrameCounters.warmup_frame;
        }
        return;
    }

    ResetFrameCounters();
}
