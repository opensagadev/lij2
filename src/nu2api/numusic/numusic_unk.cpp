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
typedef void (*NUFPCOMFN)(NUFPAR *parser);

// NuMusic::Voice::status: the NuMusicVoiceStatusText names.
#define NUMUSIC_VOICE_IDLE_PENDING 0

#define NUMUSIC_VOICE_IDLE 1

#define NUMUSIC_VOICE_PAUSED_PENDING 2

#define NUMUSIC_VOICE_PAUSED 3

#define NUMUSIC_VOICE_SEEKING_PENDING 4

#define NUMUSIC_VOICE_SEEKING 5

#define NUMUSIC_VOICE_PLAYPENDING 6

#define NUMUSIC_VOICE_PLAYING 7

static NuMusic *the_music_player = 0;

// from saga-pc nu2api/nusound_music.cpp
void NuMusic::NoMusic(i32 no_music) {
    if (this != NULL && the_music_player != NULL) {
        track_index = no_music != 0;
    }
}

// from saga-pc nu2api/nusound_music.cpp
NuMusic::Voice *NuMusic::FindVoiceByTrack(Track *track) {
    i32 index;
    if (track != NULL) {
        for (index = 0; index < 2; index++) {
            if (voices[index].tracks[voices[index].track_index] == track) {
                return &voices[index];
            }
        }
    }
    return NULL;
}

// from saga-pc nu2api/nusound_music.cpp
NuMusic::Voice *NuMusic::FindVoiceByClass(u32 class_mask) {
    i32 index;
    for (index = 0; index < 2; index++) {
        Track *track = voices[index].tracks[voices[index].track_index];
        if (track != NULL && track->clazz == class_mask) {
            return &voices[index];
        }
    }
    return NULL;
}

// from saga-pc nu2api/nusound_music.cpp
NuMusic::Voice *NuMusic::FindVoiceByClassAndStatus(u32 class_mask, u32 status) {
    i32 index;
    for (index = 0; index < 2; index++) {
        Track *track = voices[index].tracks[voices[index].track_index];
        if (track != NULL && track->clazz == class_mask && (u32)voices[index].status == status) {
            return &voices[index];
        }
    }
    return NULL;
}

// from saga-pc nu2api/nusound_music.cpp
NuMusic::Voice *NuMusic::FindIdleVoice() {
    i32 index;
    for (index = 0; index < 2; index++) {
        if (voices[index].status == NUMUSIC_VOICE_IDLE) {
            return &voices[index];
        }
    }
    for (index = 0; index < 2; index++) {
        if (voices[index].status == NUMUSIC_VOICE_PAUSED) {
            return &voices[index];
        }
    }
    return NULL;
}

extern "C" const char *NuMusicVoiceStatusText[8];

// from saga-pc nu2api/nusound_music.cpp
i32 NuMusic::ClassToIX(u32 class_mask) {
    for (i32 index = 0; index < 6; index++) {
        if (class_mask == (1u << index)) {
            return index;
        }
    }
    return -1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nusound_music.cpp
i32 NuMusic::Album::GetTracks(u32 class_mask, Track **out_tracks) {
    i32 count = 0;
    i32 index;
    for (index = 0; index < 6; index++) {
        if ((class_mask & (1u << index)) != 0) {
            out_tracks[index] = tracks[index];
            count++;
        } else {
            out_tracks[index] = NULL;
        }
    }
    return count;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nusound_music.cpp
void NuMusic::Album::Initialise() {
    i32 class_index;
    for (class_index = 0; class_index < 6; class_index++) {
        i32 track_index;
        tracks[class_index] = NULL;
        for (track_index = 0; track_index < tracks_count; track_index++) {
            if (tracks_source[track_index].clazz == (1u << class_index)) {
                tracks[class_index] = &tracks_source[track_index];
                break;
            }
        }
    }
}

// from saga-pc nu2api/nusound_music.cpp
i32 NuMusic::SelectTrackByHandle(u32 class_mask, i32 handle) {
    if (this != NULL && the_music_player != NULL && album != NULL) {
        i32 class_index = ClassToIX(class_mask);
        if (class_index >= 0 && class_index < 6) {
            if (handle != -1) {
                i32 track_index = handle & 0x7ff;
                i32 handle_album_index = handle >> 11;
                if (handle_album_index == (album - albums)) {
                    if (track_index >= 0 && track_index < album->tracks_count) {
                        album->tracks[class_index] = &album->tracks_source[track_index];
                        return 1;
                    }
                } else if (handle_album_index == album_count) {
                    if (track_index >= 0 && track_index < track_count) {
                        album->tracks[class_index] = &tracks[track_index];
                        return 1;
                    }
                }
            } else {
                // clears the slot but still reports failure
                album->tracks[class_index] = NULL;
            }
        }
    }
    return 0;
}

// from saga-pc nu2api/nusound_music.cpp
i32 NuMusic::GetStatus(u32 class_mask, i32 *per_class_status) {
    i32 result;
    i32 voice_status;
    i32 voice_index;
    i32 index;
    Voice *voice;
    if (this == NULL) {
        return 0;
    }
    if (the_music_player == NULL) {
        return 0;
    }
    voice_status = 0;
    result = 0;
    if (per_class_status != NULL) {
        for (index = 0; index < 6; index++) {
            per_class_status[index] = 0;
        }
    }
    for (voice_index = 0, voice = voices; voice_index < 2; voice_index++, voice++) {
        if (voice->tracks[voice->track_index] != NULL && (voice->tracks[voice->track_index]->clazz & class_mask) != 0) {
            switch (voice->status) {
                case NUMUSIC_VOICE_IDLE:
                    voice_status = 0;
                    break;
                case NUMUSIC_VOICE_IDLE_PENDING:
                case NUMUSIC_VOICE_PAUSED_PENDING:
                case NUMUSIC_VOICE_SEEKING_PENDING:
                case NUMUSIC_VOICE_SEEKING:
                case NUMUSIC_VOICE_PLAYPENDING:
                    voice_status = 1;
                    break;
                case NUMUSIC_VOICE_PAUSED:
                    voice_status = 2;
                    break;
                case NUMUSIC_VOICE_PLAYING:
                    voice_status = 4;
                    break;
            }
            result |= voice_status;
            index = ClassToIX(voice->tracks[voice->track_index]->clazz);
            if (per_class_status != NULL && index != -1) {
                per_class_status[index] |= voice_status;
            }
        }
    }
    return result;
}

#define MIN(a, b) ((a) < (b) ? (a) : (b))

#define MAX(a, b) ((a) > (b) ? (a) : (b))

// TCS layout, from saga-pc nu2api/nusound/nusound.h
struct nusound_filename_info_s { // size 0x1c
    char *filename;              // 0x00
    i32 pitch;                   // 0x04
    i32 static_sample;           // 0x08
    i32 index;                   // 0x0c
    i32 stream_handle;           // 0x10
    i32 unknown_14;              // 0x14
    i32 unknown_18;              // 0x18
};

// from saga-pc nu2api/nusound_music.cpp
i32 NuMusic::SetAlbum(i32 handle) {
    if (this != NULL && the_music_player != NULL && handle >= 0x12345678) {
        i32 index = handle - 0x12345678;
        if (index < album_count) {
            album = &albums[index];
            return 1;
        }
    }
    return 0;
}

// from saga-pc nu2api/nusound_music.cpp
void NuMusic::SetMasterVolume(f32 volume) {
    if (this == NULL || the_music_player == NULL) {
        return;
    }
    master_volume = MAX(0.0f, MIN(1.0f, volume));
}

// from saga-pc nu2api/nusound_music.cpp
void NuMusic::SetFader(f32 target, f32 fade_seconds) {
    if (this == NULL || the_music_player == NULL) {
        return;
    }
    if (fade_seconds != 0.0f) {
        fader_rate = 1.0f / fade_seconds;
        fader_target = target;
        return;
    }
    fader_target = target;
    fader_current = target;
    fader_rate = 0.0f;
}

// from saga-pc nu2api/nusound_music.cpp
void NuMusic::SetClassVolume(u32 class_mask, f32 volume) {
    if (this == NULL || the_music_player == NULL) {
        return;
    }
    volume = MAX(0.0f, MIN(1.0f, volume));
    if ((class_mask & 0x01) != 0) {
        class_volumes[0] = volume;
    }
    if ((class_mask & 0x02) != 0) {
        class_volumes[1] = volume;
    }
    if ((class_mask & 0x04) != 0) {
        class_volumes[2] = volume;
    }
    if ((class_mask & 0x08) != 0) {
        class_volumes[3] = volume;
    }
    if ((class_mask & 0x10) != 0) {
        class_volumes[4] = volume;
    }
    if ((class_mask & 0x20) != 0) {
        class_volumes[5] = volume;
    }
}

extern "C" {
    extern "C" const char *NuMusicVoiceStatusText[8];
    extern "C" u32 NuMusicDebugColour;
}

// from saga-pc nu2api/nusound_music.cpp
void NuMusic::GetSoundFiles(nusound_filename_info_s **files, i32 *count) {
    if (this != NULL) {
        if (files != NULL) {
            *files = fileinfo;
        }
        if (count != NULL) {
            *count = file_count;
        }
    } else {
        if (files != NULL) {
            *files = NULL;
        }
        if (count != NULL) {
            *count = 0;
        }
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nusound_music.cpp
extern "C" f32 numusicGetDuckVolume() {
    f32 volume;
    if (the_music_player != NULL) {
        volume = the_music_player->duck_current;
    } else {
        volume = 1.0f;
    }
    return volume;
}

extern "C" const char *NuMusicVoiceStatusText[8];
extern "C" u32 NuMusicDebugColour;
extern "C" const char *NuMusicVoiceStatusText[8] = {"IDLE_PENDING",    "IDLE",    "PAUSED_PENDING", "PAUSED",
                                                    "SEEKING_PENDING", "SEEKING", "PLAYPENDING",    "PLAYING"};

extern "C" u32 NuMusicDebugColour = 0x80ffffff;

// from saga-pc nu2api/nusound_music.cpp
void NuMusic::InitVoiceManager() {
    Voice *voice;
    i32 i;
    for (i = 0, voice = voices; i < 2; ++i, ++voice) {
        memset(voice, 0, sizeof(*voice));
        voice->fade_rate = 0.0f;
        voice->stream_index = i;
        voice->status = NUMUSIC_VOICE_IDLE;
        voice->gain = 1.0f;
        *(u8 *)&voice->flags_word = 0;
        voice->last_volume = -1.0f;
        voice->play_time = 0.0f;
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nusound_music.cpp
void NuMusic::Track::ManageEntryTime() {
    if (entry_count != 0) {
        entry_index = (entry_index + 1) % entry_count;
        start_offset = entry_times[entry_index];
    } else {
        start_offset = 0.0f;
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nusound_music.cpp
NuMusic::Track *NuMusic::Album::GetTrack(u32 class_mask) {
    i32 index = ClassToIX(class_mask);
    if (index != -1) {
        return tracks[index];
    }
    return NULL;
}

// from saga-pc nu2api/nusound_music.cpp
char *NuMusic::RemovePath(char *path) {
    char *last = NULL;
    for (char *p = path; *p != '\0'; p++) {
        if (*p == '\\' || *p == '/') {
            last = p;
        }
    }
    if (last != NULL) {
        return last + 1;
    }
    return path;
}

extern "C" {
    extern "C" const char *NuMusicVoiceStatusText[8];
    extern "C" u32 NuMusicDebugColour;
}
