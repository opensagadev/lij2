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
    extern i32 SfxFileCount;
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

// from lsw2 gameapi/gamelib/audio.c
typedef struct instNUGCUTSCENE_s instNUGCUTSCENE;

typedef enum {
    NUSOUNDPLAYTOK_NULL = 0,
    NUSOUNDPLAYTOK_END = 1,
    NUSOUNDPLAYTOK_STEREOSTREAM = 2,
    NUSOUNDPLAYTOK_SAMPLE = 3,
    NUSOUNDPLAYTOK_SAMPLEL = 4,
    NUSOUNDPLAYTOK_SAMPLER = 5,
    NUSOUNDPLAYTOK_VOL = 6,
    NUSOUNDPLAYTOK_VOLL = 7,
    NUSOUNDPLAYTOK_VOLR = 8,
    NUSOUNDPLAYTOK_PITCH = 9,
    NUSOUNDPLAYTOK_STARTOFFSET = 10,
    NUSOUNDPLAYTOK_LOOPTYPE = 11,
    NUSOUNDPLAYTOK_PAUSED = 12,
    NUSOUNDPLAYTOK_CNT = 13
} NUSOUNDPLAYTOK;

extern "C" void NuSoundStopStereoStream(int stereostream);
typedef void (*NuSoundPlayStereoV_fn_9882a0)(NUSOUNDPLAYTOK tok, ...);
extern "C" i32 NuSoundPlayStereoV(i32 token, ...);
extern "C" void NuSoundUpdate(void);

enum {
    MUSIC_NONE = 0,
    MUSIC_INSTANT = 1,
    MUSIC_FADE = 2,
    MUSIC_QUICKFADE = 3,
    MUSIC_ACTIVE = 4,
    MUSIC_SWAPFADE = 5,
    MUSIC_SWAPQUICKFADE = 6,
    MUSIC_ACTIVEFADE = 7,
    MUSIC_ACTIVEFADEWAIT = 8,
    MUSIC_ACTIVEQUICKFADE = 9,
    MUSIC_ACTIVEQUICKFADEWAIT = 10,
    MUSIC_CUT = 11,
    MUSIC_CUTNONE = 12,
    MUSIC_CUTHOLDSOUND = 13
};

typedef struct {
    i16 CurMode;
    i16 CurPreSeek;
    i16 CurStream;
    i16 CurSfx;
    i16 CurPlayCnt;
    i16 OppSfx;
    i16 CurSeekChan;
    i16 CutSceneWaitCnt;
    unsigned char SeekNotDone;
    unsigned char UnpaseMusic;
    unsigned char CutSound[2];
    float PreSeekStartPoint;
    float CurVol;
    i16 AltActive;
    i16 AltSfx;
    instNUGCUTSCENE *CutInst;
} AUDIOMUSIC;

extern "C" i32 NOSOUND;
extern i32 NOMUSIC;
void MusicPreSeek(int Sfx);

static void PlayAMusicOffset(int stereostream, int sfx, int vol, int paused, float offset) {
    if ((*(int *)&NOSOUND) == 0 && (*(int *)&NOMUSIC) == 0) {
        NuSoundStopStereoStream(stereostream);
        ((NuSoundPlayStereoV_fn_9882a0)NuSoundPlayStereoV)(NUSOUNDPLAYTOK_STEREOSTREAM, stereostream, NUSOUNDPLAYTOK_SAMPLE, sfx,
                                                           NUSOUNDPLAYTOK_VOL, vol, NUSOUNDPLAYTOK_STARTOFFSET, offset,
                                                           paused ? NUSOUNDPLAYTOK_PAUSED : NUSOUNDPLAYTOK_NULL, NUSOUNDPLAYTOK_END);
        NuSoundUpdate();
        (*(AUDIOMUSIC *)&(*(struct music_playback_s *)&Music)).CurSeekChan = stereostream;
        (*(AUDIOMUSIC *)&(*(struct music_playback_s *)&Music)).CurPlayCnt = 0;
    }
}

void MusicPreSeek(int Sfx) {
    if ((*(int *)&NOSOUND) == 0 && (*(int *)&NOMUSIC) == 0 && Sfx >= 0) {
        if (Sfx <= (*(int *)&SfxFileCount) - 1 && (*(AUDIOMUSIC *)&(*(struct music_playback_s *)&Music)).CurMode == MUSIC_ACTIVE &&
            ((*(AUDIOMUSIC *)&(*(struct music_playback_s *)&Music)).CurPreSeek != Sfx ||
             (*(AUDIOMUSIC *)&(*(struct music_playback_s *)&Music)).SeekNotDone != 0)) {
            (*(AUDIOMUSIC *)&(*(struct music_playback_s *)&Music)).CurPreSeek =
                (*(AUDIOMUSIC *)&(*(struct music_playback_s *)&Music)).OppSfx =
                    (*(AUDIOMUSIC *)&(*(struct music_playback_s *)&Music)).AltSfx = Sfx;
            (*(AUDIOMUSIC *)&(*(struct music_playback_s *)&Music))
                .CutSound[(*(AUDIOMUSIC *)&(*(struct music_playback_s *)&Music)).CurStream] = 0;
            if ((*(AUDIOMUSIC *)&(*(struct music_playback_s *)&Music)).CurPlayCnt >= 0x40) {
                (*(AUDIOMUSIC *)&(*(struct music_playback_s *)&Music)).SeekNotDone = 0;
                PlayAMusicOffset(1 - (*(AUDIOMUSIC *)&(*(struct music_playback_s *)&Music)).CurStream, Sfx, 0, 1,
                                 (*(AUDIOMUSIC *)&(*(struct music_playback_s *)&Music)).PreSeekStartPoint);
                (*(AUDIOMUSIC *)&(*(struct music_playback_s *)&Music)).PreSeekStartPoint = 0.0f;
            } else {
                (*(AUDIOMUSIC *)&(*(struct music_playback_s *)&Music)).SeekNotDone = 1;
            }
        }
        if (Sfx <= (*(int *)&SfxFileCount) - 1 &&
            ((*(AUDIOMUSIC *)&(*(struct music_playback_s *)&Music)).CurMode == MUSIC_CUT ||
             (*(AUDIOMUSIC *)&(*(struct music_playback_s *)&Music)).CurMode == MUSIC_CUTNONE ||
             (*(AUDIOMUSIC *)&(*(struct music_playback_s *)&Music)).CurMode == MUSIC_CUTHOLDSOUND) &&
            ((*(AUDIOMUSIC *)&(*(struct music_playback_s *)&Music)).CurSfx != Sfx ||
             (*(AUDIOMUSIC *)&(*(struct music_playback_s *)&Music)).SeekNotDone != 0)) {
            (*(AUDIOMUSIC *)&(*(struct music_playback_s *)&Music)).CurPreSeek =
                (*(AUDIOMUSIC *)&(*(struct music_playback_s *)&Music)).OppSfx =
                    (*(AUDIOMUSIC *)&(*(struct music_playback_s *)&Music)).CurSfx = Sfx;
            (*(AUDIOMUSIC *)&(*(struct music_playback_s *)&Music)).CurMode = MUSIC_CUT;
            (*(AUDIOMUSIC *)&(*(struct music_playback_s *)&Music))
                .CutSound[(*(AUDIOMUSIC *)&(*(struct music_playback_s *)&Music)).CurStream] = 0;
            if ((*(AUDIOMUSIC *)&(*(struct music_playback_s *)&Music)).CurPlayCnt >= 0x40) {
                (*(AUDIOMUSIC *)&(*(struct music_playback_s *)&Music)).SeekNotDone = 0;
                PlayAMusicOffset((*(AUDIOMUSIC *)&(*(struct music_playback_s *)&Music)).CurStream, Sfx, 0, 1,
                                 (*(AUDIOMUSIC *)&(*(struct music_playback_s *)&Music)).PreSeekStartPoint);
                (*(AUDIOMUSIC *)&(*(struct music_playback_s *)&Music)).CurPlayCnt = 0;
                (*(AUDIOMUSIC *)&(*(struct music_playback_s *)&Music)).PreSeekStartPoint = 0.0f;
            } else {
                (*(AUDIOMUSIC *)&(*(struct music_playback_s *)&Music)).SeekNotDone = 1;
            }
        }
    }
}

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

extern "C" {
    extern SFX_GROUP NuSound3Groups[240];
}

extern "C" {
    extern char plathitid[8];
}

extern "C" {
    extern i32 SfxFileCount;
}

#define NUSOUND3_TAG_END 1 /* ends the list */

#define NUSOUND3_TAG_NONE 0 /* no value */

#define NUSOUND3_TAG_VOLUME 6 /* both channels */

#define NUSOUND3_TAG_SAMPLE 3 /* a single sample (first, and last = first + 1) */

#define NUSOUND3_TAG_STREAM 2 /* the stream index */

extern "C" i32 NuSoundPlayStereoV(i32 token, ...);

void NuSound3Update(void);

extern i32 NOMUSIC;

extern i32 g_unk00a28b4c;

extern "C" {
    extern u16 SfxBits[100];
}

extern "C" {
    extern u16 g_globalSfxBits[100];
}

// from saga-pc gameapi/gameliball.cpp
void FUN_006adb90(i32 stream, i32 unk);
void FUN_006f2ef0(void);

void PlayAMusic(i32 stream, i32 track, i32 volume, i32 one_shot) {
    {
        FUN_006adb90(stream, 1);
        FUN_006f2ef0();
        NuSoundPlayStereoV(NUSOUND3_TAG_STREAM, stream, NUSOUND3_TAG_SAMPLE, track, NUSOUND3_TAG_VOLUME, volume,
                           one_shot != 0 ? 12 : NUSOUND3_TAG_NONE, NUSOUND3_TAG_END);
        FUN_006f2ef0();
        Music.secondary_stream = (i16)stream;
        Music.transition_frames = 0;
    }
}

#define NUSOUND3_TAG_START_OFFSET 10 /* a double */

static void MusicPlayStream(i32 stream, i32 track, i32 volume, f32 seek_offset, i32 one_shot) {
    FUN_006adb90(stream, 1);
    FUN_006f2ef0();
    NuSoundPlayStereoV(NUSOUND3_TAG_STREAM, stream, NUSOUND3_TAG_SAMPLE, track, NUSOUND3_TAG_VOLUME, volume, NUSOUND3_TAG_START_OFFSET,
                       seek_offset, one_shot != 0 ? 12 : NUSOUND3_TAG_NONE, NUSOUND3_TAG_END);
    FUN_006f2ef0();
    Music.secondary_stream = (i16)stream;
    Music.transition_frames = 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void MusicPreSeekNow(i32 track) {
    if (track < 0 || track > SfxFileCount - 1) {
        return;
    }
    Music.queued_track = (i16)track;
    Music.requested_track = (i16)track;
    (&Music.stream_ready)[Music.primary_stream] = 0;
    Music.pause_requested = 0;
    MusicPlayStream(1 - Music.primary_stream, track, 0, Music.seek_offset, 1);
    Music.seek_offset = 0.0f;
}

#define MUSIC_PLAYBACK_CROSSFADE_FAST_START 10

#define MUSIC_PLAYBACK_CROSSFADE_FAST 9

#define MUSIC_PLAYBACK_CROSSFADE_START 8

#define MUSIC_PLAYBACK_CROSSFADE 7

#define MUSIC_PLAYBACK_SWAP_FADE_FAST 6

#define MUSIC_PLAYBACK_SWAP_FADE 5

i32 NuSound3ResumeStereoStream(i32 index);

extern i32 PCStereoChannel1B;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void RestoreGameMusic(void) {
    if ((NOMUSIC == 0 || g_unk00a28b4c == 0) && PCStereoChannel1B != -1) {
        if (Music.transition_frames <= 0x18) {
            Music.restore_requested = 1;
            return;
        }
        if (Music.state != MUSIC_PLAYBACK_DUAL_STREAM && Music.state != MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP &&
            Music.state != MUSIC_PLAYBACK_DUAL_STREAM_PENDING) {
            NuSound3ResumeStereoStream(Music.primary_stream);
            switch (Music.state) {
                case MUSIC_PLAYBACK_SWAP_FADE:
                case MUSIC_PLAYBACK_SWAP_FADE_FAST:
                case MUSIC_PLAYBACK_CROSSFADE:
                case MUSIC_PLAYBACK_CROSSFADE_START:
                case MUSIC_PLAYBACK_CROSSFADE_FAST:
                case MUSIC_PLAYBACK_CROSSFADE_FAST_START:
                    NuSound3ResumeStereoStream(1 - Music.primary_stream);
                    break;
            }
        }
    }
}

extern "C" {
    extern i32 g_numGroups;
}

extern i32 g_unk00a28b4c;

extern i32 NOMUSIC;

extern i32 g_unk00a28b4c;

extern i32 NOMUSIC;

// from lij1 nu2api/numusic/sfx_unk.cpp
#include <xmmintrin.h>

typedef struct sfx_file_info_sLij1 {
    u8 pad00[0x88];
    i32 index; // 0x88
    u8 pad8c[0x1c];
} SFX_FILE_INFOLij1;

typedef struct music_playback_sLij1 {
    // size 0x24
    i16 state;
    i16 requested_track;   // 0x2
    i16 primary_stream;    // 0x4
    i16 current_track;     // 0x6
    i16 transition_frames; // 0x8
    i16 queued_track;      // 0xa
    i16 secondary_stream;  // 0xc
    u8 pad0e[0x2];
    u8 pause_requested;   // 0x10
    u8 restore_requested; // 0x11
    u8 stream_ready;      // 0x12
    u8 pad13;
    f32 seek_offset;  // 0x14
    f32 transition;   // 0x18
    u16 update_delay; // 0x1c
    i16 resume_track; // 0x1e
    void *track_data; // 0x20
} MUSICPLAYBACKLij1;

i32 NuSound3PlayStereoV(i32 token, ...);
extern "C" i32 NOSOUND;
extern SFX_FILE_INFOLij1 *SfxFileTable;
#define MUSIC_PLAYBACK_PLAYING 4

static void MusicPlayStreamLij1(i32 stream, i32 track, i32 volume, f32 seek_offset, i32 one_shot) {
    if (NOSOUND == 0 && NOMUSIC == 0) {
        NuSound3StopStereoStream(stream);
        NuSound3Update();
        NuSound3PlayStereoV(NUSOUND3_TAG_STREAM, stream, NUSOUND3_TAG_SAMPLE, track, NUSOUND3_TAG_VOLUME, volume, NUSOUND3_TAG_START_OFFSET,
                            seek_offset, one_shot != 0 ? 12 : NUSOUND3_TAG_NONE, NUSOUND3_TAG_END);
        NuSound3Update();
        (*(MUSICPLAYBACKLij1 *)&Music).secondary_stream = (i16)stream;
        (*(MUSICPLAYBACKLij1 *)&Music).transition_frames = 0;
    }
}

extern f32 MusicVolume;

void MusicSeekOffset(i32 track, f32 seek_offset) {
    if (seek_offset < 0.0f) {
        seek_offset = (*(MUSICPLAYBACKLij1 *)&Music).seek_offset;
    }
    if (track < 0) {
        return;
    }
    if (track <= SfxFileCount - 1 && ((*(MUSICPLAYBACKLij1 *)&Music).state == MUSIC_PLAYBACK_DUAL_STREAM ||
                                      (*(MUSICPLAYBACKLij1 *)&Music).state == MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP ||
                                      (*(MUSICPLAYBACKLij1 *)&Music).state == MUSIC_PLAYBACK_DUAL_STREAM_PENDING)) {
        if ((*(MUSICPLAYBACKLij1 *)&Music).current_track != track || (*(MUSICPLAYBACKLij1 *)&Music).pause_requested != 0) {
            (*(MUSICPLAYBACKLij1 *)&Music).current_track = (i16)track;
            (*(MUSICPLAYBACKLij1 *)&Music).queued_track = (i16)track;
            (*(MUSICPLAYBACKLij1 *)&Music).requested_track = -1;
            (*(MUSICPLAYBACKLij1 *)&Music).state = MUSIC_PLAYBACK_DUAL_STREAM;
            (&(*(MUSICPLAYBACKLij1 *)&Music).stream_ready)[(*(MUSICPLAYBACKLij1 *)&Music).primary_stream] = 0;
            if ((*(MUSICPLAYBACKLij1 *)&Music).transition_frames >= 0x40) {
                (*(MUSICPLAYBACKLij1 *)&Music).pause_requested = 0;
                MusicPlayStreamLij1((*(MUSICPLAYBACKLij1 *)&Music).primary_stream, track,
                                    (i32)((f32)SfxFileTable[track].index * MusicVolume), seek_offset, 1);
                (*(MUSICPLAYBACKLij1 *)&Music).seek_offset = 0.0f;
                (*(MUSICPLAYBACKLij1 *)&Music).transition_frames = 0;
            } else {
                (*(MUSICPLAYBACKLij1 *)&Music).pause_requested = 1;
            }
        }
        return;
    }
    if (track <= SfxFileCount - 1) {
        (*(MUSICPLAYBACKLij1 *)&Music).current_track = (i16)track;
        (*(MUSICPLAYBACKLij1 *)&Music).queued_track = (i16)track;
        (*(MUSICPLAYBACKLij1 *)&Music).requested_track = (i16)track;
        (*(MUSICPLAYBACKLij1 *)&Music).state = MUSIC_PLAYBACK_PLAYING;
        (*(MUSICPLAYBACKLij1 *)&Music).pause_requested = 0;
        (*(MUSICPLAYBACKLij1 *)&Music).transition_frames = 0;
        (&(*(MUSICPLAYBACKLij1 *)&Music).stream_ready)[(*(MUSICPLAYBACKLij1 *)&Music).primary_stream] = 0;
        MusicPlayStreamLij1((*(MUSICPLAYBACKLij1 *)&Music).primary_stream, track, (i32)((f32)SfxFileTable[track].index * MusicVolume),
                            seek_offset, 1);
    }
}

// from lij1 nu2api/numusic/sfx_unk.cpp
typedef struct sfx_file_info_sLij1_9887f0 {
    u8 pad00[0x88];
    i32 index; // 0x88
    u8 pad8c[0x1c];
} SFX_FILE_INFOLij1_9887f0;

typedef struct music_playback_sLij1_9887f0 {
    // size 0x24
    i16 state;
    i16 requested_track;   // 0x2
    i16 primary_stream;    // 0x4
    i16 current_track;     // 0x6
    i16 transition_frames; // 0x8
    i16 queued_track;      // 0xa
    i16 secondary_stream;  // 0xc
    u8 pad0e[0x2];
    u8 pause_requested;   // 0x10
    u8 restore_requested; // 0x11
    u8 stream_ready;      // 0x12
    u8 pad13;
    f32 seek_offset;  // 0x14
    f32 transition;   // 0x18
    u16 update_delay; // 0x1c
    i16 resume_track; // 0x1e
    void *track_data; // 0x20
} MUSICPLAYBACKLij1_9887f0;

#define MUSIC_PLAYBACK_STOPPED 0
void FUN_006ad990(int which, int vol);
extern f32 g_unk00ed2d64;
extern "C" i32 NuSoundGetStereoStreamStatus(i32 stream);
int FUN_006ada20(int which);

i32 PlayCutMusic(i32 track, i32 state, void *context) {
    i32 started = 0;
    if (NOSOUND != 0 || NOMUSIC != 0) {
        return 0;
    }
    if (track >= 0 && track <= SfxFileCount - 1) {
        (*(MUSICPLAYBACKLij1_9887f0 *)&Music).transition_frames = 0;
        (*(MUSICPLAYBACKLij1_9887f0 *)&Music).queued_track = (i16)track;
        (&(*(MUSICPLAYBACKLij1_9887f0 *)&Music).stream_ready)[1 - (*(MUSICPLAYBACKLij1_9887f0 *)&Music).primary_stream] = 6;
        NuSound3CancelCheckStereo();
        NuSound3PauseStereoStream((*(MUSICPLAYBACKLij1_9887f0 *)&Music).primary_stream);
        FUN_006ad990((*(MUSICPLAYBACKLij1_9887f0 *)&Music).primary_stream,
                     (i32)((f32)(*(SFX_FILE_INFOLij1_9887f0 **)&SfxFileTable)[track].index * g_unk00ed2d64));
        if ((*(MUSICPLAYBACKLij1_9887f0 *)&Music).requested_track == track && (*(MUSICPLAYBACKLij1_9887f0 *)&Music).pause_requested == 0 &&
            NuSoundGetStereoStreamStatus(1 - (*(MUSICPLAYBACKLij1_9887f0 *)&Music).primary_stream) != 2) {
            FUN_006ada20(1 - (*(MUSICPLAYBACKLij1_9887f0 *)&Music).primary_stream);
            FUN_006ad990(1 - (*(MUSICPLAYBACKLij1_9887f0 *)&Music).primary_stream,
                         (i32)((f32)(*(SFX_FILE_INFOLij1_9887f0 **)&SfxFileTable)[track].index * g_unk00ed2d64));
            FUN_006f2ef0();
        } else {
            started = 1;
            NuSoundPlayStereoV(1 - (*(MUSICPLAYBACKLij1_9887f0 *)&Music).primary_stream, track,
                               (i32)((f32)(*(SFX_FILE_INFOLij1_9887f0 **)&SfxFileTable)[track].index * g_unk00ed2d64), 0);
        }
        (*(MUSICPLAYBACKLij1_9887f0 *)&Music).transition = 1.0f;
        (*(MUSICPLAYBACKLij1_9887f0 *)&Music).requested_track = -1;
        (*(MUSICPLAYBACKLij1_9887f0 *)&Music).pause_requested = 0;
        if (state == MUSIC_PLAYBACK_DUAL_STREAM_PENDING) {
            (*(MUSICPLAYBACKLij1_9887f0 *)&Music).state = MUSIC_PLAYBACK_DUAL_STREAM_PENDING;
        } else if (state == MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP) {
            (*(MUSICPLAYBACKLij1_9887f0 *)&Music).state = MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP;
        } else {
            (*(MUSICPLAYBACKLij1_9887f0 *)&Music).state = (*(MUSICPLAYBACKLij1_9887f0 *)&Music).state != MUSIC_PLAYBACK_STOPPED
                                                              ? MUSIC_PLAYBACK_DUAL_STREAM
                                                              : MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP;
        }
        (*(MUSICPLAYBACKLij1_9887f0 *)&Music).track_data = context;
    }
    return started;
}

// from lij1 nu2api/numusic/sfx_unk.cpp
typedef struct music_playback_sLij1_9889d0 {
    // size 0x24
    i16 state;
    i16 requested_track;   // 0x2
    i16 primary_stream;    // 0x4
    i16 current_track;     // 0x6
    i16 transition_frames; // 0x8
    i16 queued_track;      // 0xa
    i16 secondary_stream;  // 0xc
    u8 pad0e[0x2];
    u8 pause_requested;   // 0x10
    u8 restore_requested; // 0x11
    u8 stream_ready;      // 0x12
    u8 pad13;
    f32 seek_offset;  // 0x14
    f32 transition;   // 0x18
    u16 update_delay; // 0x1c
    i16 resume_track; // 0x1e
    void *track_data; // 0x20
} MUSICPLAYBACKLij1_9889d0;

typedef void (*NuSound3PauseStereoStream_fn)(i32 index);

void PauseGameMusic(void) {
    if (NOMUSIC == 0 && NOSOUND == 0 && PCStereoChannel1B != -1 &&
        (*(MUSICPLAYBACKLij1_9889d0 *)&Music).state != MUSIC_PLAYBACK_DUAL_STREAM &&
        (*(MUSICPLAYBACKLij1_9889d0 *)&Music).state != MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP &&
        (*(MUSICPLAYBACKLij1_9889d0 *)&Music).state != MUSIC_PLAYBACK_DUAL_STREAM_PENDING) {
        NuSound3CancelCheckStereo();
        ((NuSound3PauseStereoStream_fn)NuSound3PauseStereoStream)((*(MUSICPLAYBACKLij1_9889d0 *)&Music).primary_stream);
        switch ((*(MUSICPLAYBACKLij1_9889d0 *)&Music).state) {
            case MUSIC_PLAYBACK_SWAP_FADE:
            case MUSIC_PLAYBACK_SWAP_FADE_FAST:
            case MUSIC_PLAYBACK_CROSSFADE:
            case MUSIC_PLAYBACK_CROSSFADE_START:
            case MUSIC_PLAYBACK_CROSSFADE_FAST:
            case MUSIC_PLAYBACK_CROSSFADE_FAST_START:
                ((NuSound3PauseStereoStream_fn)NuSound3PauseStereoStream)(1 - (*(MUSICPLAYBACKLij1_9889d0 *)&Music).primary_stream);
                break;
        }
    }
    (*(MUSICPLAYBACKLij1_9889d0 *)&Music).restore_requested = 0;
}

// from lij1 nu2api/numusic/sfx_unk.cpp

typedef struct music_playback_sLb1 {
    // size 0x24
    i16 state;
    i16 requested_track;       // 0x2
    i16 primary_stream;        // 0x4
    i16 current_track;         // 0x6
    i16 transition_frames;     // 0x8
    i16 queued_track;          // 0xa
    i16 secondary_stream;      // 0xc
    i16 resume_frames;         // 0xe
    u8 pause_requested;        // 0x10
    u8 restore_requested;      // 0x11
    u8 stream_ready;           // 0x12
    u8 stream_ready_secondary; // 0x13
    f32 seek_offset;           // 0x14
    f32 transition;            // 0x18
    u16 update_delay;          // 0x1c
    i16 resume_track;          // 0x1e
    u8 pad20[0x4];
} MUSICPLAYBACKLb1;

typedef void (*FUN_006adb90_fn)(i32 index);

void SoundStopMusic(void) {
    if (NOSOUND == 0 && NOMUSIC == 0) {
        ((FUN_006adb90_fn)FUN_006adb90)(0);
        ((FUN_006adb90_fn)FUN_006adb90)(1);

        (*(MUSICPLAYBACKLb1 *)&Music).transition = 0.0f;
        (*(MUSICPLAYBACKLb1 *)&Music).state = MUSIC_PLAYBACK_STOPPED;
        (*(MUSICPLAYBACKLb1 *)&Music).requested_track = -1;
        (*(MUSICPLAYBACKLb1 *)&Music).current_track = -1;
        (*(MUSICPLAYBACKLb1 *)&Music).queued_track = -1;
        (*(MUSICPLAYBACKLb1 *)&Music).primary_stream = 0;
        (*(MUSICPLAYBACKLb1 *)&Music).transition_frames = 0;
        (*(MUSICPLAYBACKLb1 *)&Music).pause_requested = 0;
        (*(MUSICPLAYBACKLb1 *)&Music).resume_frames = 0;
        (*(MUSICPLAYBACKLb1 *)&Music).stream_ready = 0;
        (*(MUSICPLAYBACKLb1 *)&Music).stream_ready_secondary = 0;
        (*(MUSICPLAYBACKLb1 *)&Music).update_delay = 0;
        (*(MUSICPLAYBACKLb1 *)&Music).restore_requested = 0;
        (*(MUSICPLAYBACKLb1 *)&Music).resume_track = -1;
    }
}

// from saga-pc gameapi/gameliball.cpp
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <stdio.h>
#include <float.h>

typedef struct music_playback_sTcs {
    // size 0x24
    i16 state;
    i16 requested_track;   // 0x2
    i16 primary_stream;    // 0x4
    i16 current_track;     // 0x6
    i16 transition_frames; // 0x8
    i16 queued_track;      // 0xa
    i16 secondary_stream;  // 0xc
    u8 pad0e[0x2];
    u8 pause_requested; // 0x10
    u8 pad11;
    u8 stream_ready; // 0x12
    u8 pad13;
    f32 seek_offset; // 0x14
    u8 pad18[0x4];
    u16 update_delay; // 0x1c
    i16 resume_track; // 0x1e
    u8 pad20[0x4];
} MUSICPLAYBACKTcs;

typedef struct sfx_file_info_sTcs {
    u8 pad00[0x88];
    i32 index; // 0x88
} SFX_FILE_INFOTcs;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
struct sfx_file_info_sTcs;
#pragma pack(push, 1)
#pragma pack(pop)
typedef i32 (*FUN_006ad990_fn)(i32 index, i32 volume);

extern "C" void SetMusicVolume(f32 volume) {
    if (NOSOUND == 0 && NOMUSIC == 0) {
        MusicVolume = volume;
        if ((*(MUSICPLAYBACKTcs *)&Music).state == MUSIC_PLAYBACK_PLAYING) {
            ((FUN_006ad990_fn)FUN_006ad990)(
                (*(MUSICPLAYBACKTcs *)&Music).primary_stream,
                (i32)((f32)(*(SFX_FILE_INFOTcs **)&SfxFileTable)[(*(MUSICPLAYBACKTcs *)&Music).current_track].index * volume));
        }
    }
}

// from saga-pc gameapi/gameliball.cpp
typedef struct music_playback_sTcs_988750 {
    // size 0x24
    i16 state;
    i16 requested_track;   // 0x2
    i16 primary_stream;    // 0x4
    i16 current_track;     // 0x6
    i16 transition_frames; // 0x8
    i16 queued_track;      // 0xa
    i16 secondary_stream;  // 0xc
    u8 pad0e[0x2];
    u8 pause_requested; // 0x10
    u8 pad11;
    u8 stream_ready; // 0x12
    u8 pad13;
    f32 seek_offset; // 0x14
    u8 pad18[0x4];
    u16 update_delay; // 0x1c
    i16 resume_track; // 0x1e
    u8 pad20[0x4];
} MUSICPLAYBACKTcs_988750;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

extern "C" i32 PlayingCutMusic(void) {
    u8 *delay = &(&(*(MUSICPLAYBACKTcs_988750 *)&Music).stream_ready)[1 - (*(MUSICPLAYBACKTcs_988750 *)&Music).primary_stream];
    if (*delay != 0) {
        --*delay;
        return 0;
    }
    if (NOSOUND != 0 || NOMUSIC != 0) {
        return 0;
    }
    return NuSoundGetStereoStreamStatus(1 - (*(MUSICPLAYBACKTcs_988750 *)&Music).primary_stream) != 2;
}

// from saga-pc gameapi/gameliball.cpp
typedef struct music_playback_sTcs_988ab0 {
    // size 0x24
    i16 state;
    i16 requested_track;   // 0x2
    i16 primary_stream;    // 0x4
    i16 current_track;     // 0x6
    i16 transition_frames; // 0x8
    i16 queued_track;      // 0xa
    i16 secondary_stream;  // 0xc
    u8 pad0e[0x2];
    u8 pause_requested; // 0x10
    u8 pad11;
    u8 stream_ready; // 0x12
    u8 pad13;
    f32 seek_offset; // 0x14
    u8 pad18[0x4];
    u16 update_delay; // 0x1c
    i16 resume_track; // 0x1e
    u8 pad20[0x4];
} MUSICPLAYBACKTcs_988ab0;

typedef struct sfx_file_info_sTcs_988ab0 {
    u8 pad00[0x88];
    i32 index; // 0x88
} SFX_FILE_INFOTcs_988ab0;

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 2)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
struct sfx_file_info_sTcs_988ab0;
#pragma pack(push, 1)
#pragma pack(pop)
typedef void (*FUN_006ada20_fn)(i32 index);

extern "C" void PlayAltGameMusic(i32 track) {
    (*(MUSICPLAYBACKTcs_988ab0 *)&Music).update_delay = 1;
    if ((*(MUSICPLAYBACKTcs_988ab0 *)&Music).requested_track == track && (*(MUSICPLAYBACKTcs_988ab0 *)&Music).pause_requested == 0) {
        ((FUN_006ada20_fn)FUN_006ada20)(1 - (*(MUSICPLAYBACKTcs_988ab0 *)&Music).primary_stream);
        ((FUN_006ad990_fn)FUN_006ad990)(1 - (*(MUSICPLAYBACKTcs_988ab0 *)&Music).primary_stream,
                                        (i32)((f32)(*(SFX_FILE_INFOTcs_988ab0 **)&SfxFileTable)[track].index * MusicVolume));
        FUN_006f2ef0();
        (*(MUSICPLAYBACKTcs_988ab0 *)&Music).resume_track = -1;
    } else {
        NuSoundPlayStereoV(1 - (*(MUSICPLAYBACKTcs_988ab0 *)&Music).primary_stream, track,
                           (i32)((f32)(*(SFX_FILE_INFOTcs_988ab0 **)&SfxFileTable)[track].index * MusicVolume), 0);
    }
}
