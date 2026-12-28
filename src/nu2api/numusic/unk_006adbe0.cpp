// from lb1 nu2api/numusic/numusic_unk.cpp

#include "../nucore/common.h"

f32 NuExp10(f32 x);

f32 NuLog10(f32 value);

f32 NuMusicGainToDecibels(f32 gain) {
    if (gain <= 0.0f) {
        return -100.0f;
    }
    if (gain >= 1.0f) {
        return 0.0f;
    }
    return NuLog10(gain) * 20.0;
}

// Uncalled out of line: the attenuation parsers inline it.
// from saga-pc nu2api/nusound_music.cpp
f32 NuMusicDecibelsToGain(f32 decibels) {
    if (decibels <= -100.0) {
        return 0.0f;
    }
    if (decibels >= 0.0f) {
        return 1.0f;
    }
    return NuExp10((f32)(decibels / 20.0));
}
