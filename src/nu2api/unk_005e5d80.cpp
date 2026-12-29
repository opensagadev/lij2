// from lb1 nu2api/nulgt_unk.cpp

#include "nu3d/nudisplaylist_unk.h"

void FUN_005e5d80(NUDISPLAY_LIST_VIEW *scene) {
    i32 i;
    for (i = 0; i < (i32)scene->clip_count; ++i) {
        if (scene->fade_levels[i] != 0.0f) {
            scene->fade_levels[i] = 99999.0f;
        }
    }
}

// from saga-pc nu2api/nu3d_includes.cpp
void NuDisplaySceneResetClipRanges(NUDISPLAY_LIST_VIEW *scene) {
    i32 i;
    for (i = 0; i < (i32)scene->clip_count; ++i) {
        if (scene->fade_levels[i] != 0.0f) {
            scene->fade_levels[i] = 3.402823466e+38f;
        }
        scene->far_clip_ranges[i] = 3.402823466e+38f;
    }
}
