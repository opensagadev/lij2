// from lb1 nu2api/numusic/sfx_unk.cpp

#include "../gamelib/crc_unk.h"
#include "../nucore/common.h"
#include "../nucore/numem.h"
#include "../nucore/nustring.h"
#include "../numath/nufloat.h"
#include "../nusound/nusound_api.h"
#include "numusic_types.h"
#include "sfx_id.h"
#include <string.h>
#include "../nufile/nufpar.h"
#include "../numath/nuvec.h"

typedef struct reverbdef_s {
    char name[0x20]; // 0x00
    void *effect;    // 0x20
} REVERBDEF;

struct SFX_GROUP { // size 0x8
    i16 first_sample;
    i16 sample_count;
    i16 cursor;
    i16 unknown_0006;
};

extern "C" {
    extern SFX_GROUP NuSound3Groups[240];
}

extern i32 num_reverb_defs;
extern REVERBDEF reverb_defs[64];
extern "C" {
    extern char plathitid[8];
}

extern "C" {
    extern i32 g_sfxFileCount;
}

REVERBDEF *FUN_00988080(i32 index) {
    if (index >= 0 && index < num_reverb_defs) {
        return &reverb_defs[index];
    }
    return 0;
}

void *FUN_009880a0(const char *name) {
    for (i32 i = 0; i < num_reverb_defs; i++) {
        if (NuStrICmp(reverb_defs[i].name, name) == 0) {
            return reverb_defs[i].effect;
        }
    }
    return 0;
}

// TCS layout, from saga-pc legoapi/render/core/gameliball.h
typedef struct music_playback_s { // size 0x24
    i16 state;                    // 0x00
    i16 requested_track;          // 0x02
    i16 primary_stream;           // 0x04
    i16 current_track;            // 0x06
    i16 transition_frames;        // 0x08
    i16 queued_track;             // 0x0a
    i16 secondary_stream;         // 0x0c
    i16 resume_frames;            // 0x0e
    u8 pause_requested;           // 0x10
    u8 restore_requested;         // 0x11
    u8 stream_ready;              // 0x12
    u8 stream_ready_secondary;    // 0x13
    f32 seek_offset;              // 0x14
    f32 transition;               // 0x18
    u16 update_delay;             // 0x1c
    i16 resume_track;             // 0x1e
    void *track_data;             // 0x20
} MUSICPLAYBACK;

extern MUSICPLAYBACK Music;
extern "C" {
    extern u16 SfxBits[100];
}

extern "C" {
    extern u16 g_globalSfxBits[100];
}

#include <stddef.h>
#define MUSIC_PLAYBACK_DUAL_STREAM_PENDING 13

#define MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP 12

#define MUSIC_PLAYBACK_DUAL_STREAM 11

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void ResetPreSeek(void) {
    if (Music.state == MUSIC_PLAYBACK_DUAL_STREAM) {
        Music.current_track = -1;
    } else {
        Music.queued_track = -1;
        Music.requested_track = -1;
        Music.pause_requested = 0;
    }
    Music.seek_offset = 0.0f;
}

void MusicPreSeek(i32 track);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void ClearLinkedCutSceneMusic(void *context) {
    if (context == NULL || context == Music.track_data) {
        Music.track_data = NULL;
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void SetLinkedCutSceneMusic(void *context, i32 state) {
    Music.track_data = context;
    if (Music.state == MUSIC_PLAYBACK_DUAL_STREAM || Music.state == MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP ||
        Music.state == MUSIC_PLAYBACK_DUAL_STREAM_PENDING) {
        Music.state = state == MUSIC_PLAYBACK_DUAL_STREAM_PENDING ? MUSIC_PLAYBACK_DUAL_STREAM_PENDING : MUSIC_PLAYBACK_DUAL_STREAM;
    }
}

int NuSound3PauseStereoStream(int which);

void NuSound3CancelCheckStereo(void);

void NuSound3CancelCheckStereo(void);

void NuSound3CancelCheckStereo(void);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void StopAltGameMusic(void) {
    NuSound3CancelCheckStereo();
    NuSound3PauseStereoStream(1 - Music.primary_stream);
    Music.update_delay = 0;
    Music.queued_track = -1;
    Music.requested_track = -1;
    if (Music.resume_track >= 0) {
        MusicPreSeek(Music.resume_track);
    }
}

#include <stdlib.h>
#include "debris_types.h"
#include "../numath/numtx.h"
#include "../numath/numtx_inline_unk.h"
extern "C" {
    extern i32 g_numGroups;
}

extern MUSICPLAYBACK Music;
extern REVERBDEF reverb_defs[64];
extern i32 num_reverb_defs;
extern MUSICPLAYBACK Music;
extern REVERBDEF reverb_defs[64];
extern i32 num_reverb_defs;
