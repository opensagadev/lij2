// from lb1 nu2api/numusic/numusic_unk.cpp

#include "numusic_unk.h"
#include "../nu2api_types.h"
#include "../nucore/common.h"
#include "../nucore/numem.h"
#include "../nucore/nustring.h"
#include "../nucore/nustub.h"
#include "../nufile/nufpar.h"
#include "../numath/nuinline_unk.h"
#include "../numath/nuvec.h"
#include "../nusound/nusound_api.h"
#include "numusic_types.h"
#include <float.h>
#include <stdarg.h>
#include <stddef.h>
#include <string.h>
f32 NuFParGetFloatRDP(NUFPAR *parser);

typedef void (*NUFPCOMFN)(NUFPAR *parser);

extern "C" const char *NuMusicVoiceStatusText[8];
extern "C" {
    extern "C" const char *NuMusicVoiceStatusText[8];
    extern "C" u32 NuMusicDebugColour;
}

f32 NuMusicDecibelsToGain(f32 decibels);

void NuMusic::xDuck(NUFPAR *parser) {
    current_track->duck_volume = NuFParGetFloatRDP(parser);
    if (current_track->duck_volume < 0.0f) {
        current_track->duck_volume = NuMusicDecibelsToGain(current_track->duck_volume);
    }
    current_track->duck_fade = NuFParGetFloatRDP(parser);
}

void NuMusic::xAttenuation(NUFPAR *parser) {
    current_track->attenuation = NuFParGetFloatRDP(parser);
    if (current_track->attenuation < 0.0f) {
        current_track->attenuation = NuMusicDecibelsToGain(current_track->attenuation);
    }
}

void NuMusic::xGlobalAttenuation(NUFPAR *parser) {
    global_attenuation = NuFParGetFloatRDP(parser);
    if (global_attenuation < 0.0f) {
        global_attenuation = NuMusicDecibelsToGain(global_attenuation);
    }
}

extern "C" const char *NuMusicVoiceStatusText[8];
extern "C" u32 NuMusicDebugColour;
extern "C" const char *NuMusicVoiceStatusText[8];

extern "C" u32 NuMusicDebugColour;

extern "C" {
    extern "C" const char *NuMusicVoiceStatusText[8];
    extern "C" u32 NuMusicDebugColour;
}
