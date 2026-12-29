// from lb1 nu2api/numusic/numusic_unk.cpp

#include "numusic_unk.h"
#include "../numath/nuinline_unk.h"
#include <stddef.h>
extern NuMusic *the_music_player;
extern "C" const char *NuMusicVoiceStatusText[8];
#define MAX(a, b) ((a) > (b) ? (a) : (b))

extern "C" {
    extern "C" const char *NuMusicVoiceStatusText[8];
    extern "C" u32 NuMusicDebugColour;
}

// from saga-pc nu2api/nusound_music.cpp
i32 NuMusic::SetTrackEntryTimeByClass(u32 class_mask, f32 time) {
    Album *selected_album;
    i32 index;
    if (this == NULL) {
        return 0;
    }
    if (the_music_player == NULL) {
        return 0;
    }
    selected_album = album;
    if (selected_album != NULL) {
        index = ClassToIX(class_mask);
        if (index != -1) {
            selected_album->tracks[index]->start_offset = MAX(0.0f, time);
            return 1;
        }
    }
    return 0;
}

extern "C" const char *NuMusicVoiceStatusText[8];
extern "C" u32 NuMusicDebugColour;
extern "C" const char *NuMusicVoiceStatusText[8];

extern "C" u32 NuMusicDebugColour;
