// from lij1 legogame/unk_0046cd40.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>

typedef struct HINT {
    u8 pad00[0xc];

    // size 0x1c

    union { // size 0xc

        struct {                  // size 0xc
            i16 id;               // 0x00
            u8 flags;             // 0x02
            i8 colour_index;      // 0x03
            u32 price;            // 0x04
            f32 display_duration; // 0x08
        };
    }; // 0x00

    u8 pad18[0x10];
} HINT;

typedef struct HINTSYS {
    u8 pad00[0x8];
    HINT *active_hint; // 0x8
    u8 pad0c[0xc];
    f32 display_elapsed; // 0x18
    f32 alpha;           // 0x1c
} HINTSYS;

extern HINTSYS g_unk0105867c;

f32 CurrentHintAlpha(void) {
    f32 alpha;
    f32 fade_start;
    if (g_unk0105867c.active_hint == NULL) {
        return 0.0f;
    }
    alpha = 1.0f;
    if (g_unk0105867c.active_hint->display_duration > 0.0f) {
        fade_start = (f32)((f64)g_unk0105867c.active_hint->display_duration - 0.5);
        if (g_unk0105867c.display_elapsed >= fade_start) {
            alpha = 1.0f - (g_unk0105867c.display_elapsed - fade_start) / (g_unk0105867c.active_hint->display_duration - fade_start);
            if (alpha <= 0.0f) {
                alpha = 0.0f;
            }
        }
    }
    return alpha * g_unk0105867c.alpha;
}
