// from lij1 gameapi/charconfig_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdlib.h>
#include <stddef.h>

static f32 CharConfigFdiv(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) {
        return 0.0f;
    }
    return a / b;
}

void CharConfig_CalculateJumpStats(float jump_speed, float gravity, float *duration, float *height) {
    f32 ascent_time = CharConfigFdiv(0.0f - jump_speed, gravity);
    if (duration != NULL) {
        *duration = ascent_time * 2.0f;
    }
    if (height != NULL) {
        *height = jump_speed * ascent_time + gravity * 0.5 * ascent_time * ascent_time;
    }
}
