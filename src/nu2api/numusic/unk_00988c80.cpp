// from lij1 nu2api/numusic/sfx_unk.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
#include <stddef.h>
#include <stdlib.h>

typedef struct sfx_file_info_s {
    u8 pad00[0xc];
    i32 index; // 0xc
    u8 pad10[0xc];
} SFX_FILE_INFO;

extern "C" i32 SfxFileCount;

typedef struct music_playback_s {
    // size 0x24
    i16 state;
    i16 requested_track;   // 0x2
    i16 primary_stream;    // 0x4
    i16 current_track;     // 0x6
    i16 transition_frames; // 0x8
    i16 queued_track;      // 0xa
    i16 secondary_stream;  // 0xc
    i16 resume_frames;     // 0xe
    u8 pause_requested;    // 0x10
    u8 restore_requested;  // 0x11
    u8 stream_ready;       // 0x12
    u8 pad13[0x5];
    f32 transition;   // 0x18
    u16 update_delay; // 0x1c
    u8 pad1e[0x2];
    void *track_data; // 0x20
} MUSICPLAYBACK;

extern MUSICPLAYBACK Music;
void FUN_006f2ef0(void);

void FUN_006adb90(int, int);
typedef void (*FUN_006adb90_fn)(i32 index);

extern "C" i32 NOMUSIC;
extern "C" i32 NOSOUND;
extern SFX_FILE_INFO *SfxFileTable;
void PlayAMusic(i32 stream, i32 track, i32 volume, i32 one_shot);
#define MUSIC_PLAYBACK_DUAL_STREAM_PENDING 13
#define MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP 12
#define MUSIC_PLAYBACK_DUAL_STREAM 11
#define MUSIC_PLAYBACK_STOPPED 0
#define MUSIC_PLAYBACK_PLAYING 4
extern f32 MusicVolume;
void FUN_006ad990(int which, int vol);
void MusicPreSeek(i32 track);
extern "C" i32 NuSoundGetStereoStreamStatus(i32 stream);
#define MUSIC_PLAYBACK_CROSSFADE_FAST_START 10
#define MUSIC_PLAYBACK_CROSSFADE_FAST 9
#define MUSIC_PLAYBACK_CROSSFADE_START 8
#define MUSIC_PLAYBACK_CROSSFADE 7
#define MUSIC_PLAYBACK_SWAP_FADE_FAST 6
#define MUSIC_PLAYBACK_SWAP_FADE 5
extern "C" void NuSound3ResumeStereoStream(i32 index);
extern i32 PCStereoChannel1B;

int NuSound3PauseStereoStream(int);
typedef void (*NuSound3PauseStereoStream_fn)(i32 index);

int FUN_006ada20(int which);
void RestoreGameMusic(void);
extern int PCStereoChannel1B;

void PlayMusic(i32 track, i32 mode) {
    if (NOSOUND != 0 || NOMUSIC != 0) {
        return;
    }
    if (track < 0 || track > SfxFileCount - 1) {
        Music.primary_stream = (i16)(1 - Music.primary_stream);
        Music.restore_requested = 0;
        Music.state = mode == 3 ? MUSIC_PLAYBACK_CROSSFADE_FAST : MUSIC_PLAYBACK_CROSSFADE;
        Music.queued_track = Music.current_track;
        Music.current_track = (i16)track;
        Music.transition = 0.0f;
        return;
    }
    Music.queued_track = Music.current_track;
    Music.current_track = (i16)track;
    Music.transition_frames = 0;
    if (Music.state != MUSIC_PLAYBACK_STOPPED && mode != 1 && PCStereoChannel1B != -1) {
        Music.primary_stream = (i16)(1 - Music.primary_stream);
        (&Music.stream_ready)[Music.primary_stream] = 0;
        if (Music.requested_track == track && Music.pause_requested == 0) {
            Music.state = mode == 3 ? MUSIC_PLAYBACK_CROSSFADE_FAST : MUSIC_PLAYBACK_CROSSFADE;
            FUN_006ada20(Music.primary_stream);
            FUN_006ad990(Music.primary_stream, 0);
            FUN_006f2ef0();
        } else {
            Music.state = mode == 3 ? MUSIC_PLAYBACK_CROSSFADE_FAST_START : MUSIC_PLAYBACK_CROSSFADE_START;
            PlayAMusic(Music.primary_stream, track, 0, 0);
        }
        Music.pause_requested = 0;
        Music.transition = 0.0f;
        Music.restore_requested = 0;
        Music.requested_track = -1;
        return;
    }
    (&Music.stream_ready)[Music.primary_stream] = 0;
    if (Music.requested_track == track && Music.state != MUSIC_PLAYBACK_DUAL_STREAM) {
        Music.primary_stream = (i16)(1 - Music.primary_stream);
    }
    ((FUN_006adb90_fn)FUN_006adb90)(1 - Music.primary_stream);
    if (Music.requested_track == track && Music.pause_requested == 0 && NuSoundGetStereoStreamStatus(Music.primary_stream) != 2) {
        FUN_006ada20(Music.primary_stream);
        FUN_006ad990(Music.primary_stream, (i32)((f32)SfxFileTable[track].index * MusicVolume));
        FUN_006f2ef0();
    } else {
        PlayAMusic(Music.primary_stream, track, (i32)((f32)SfxFileTable[track].index * MusicVolume), 0);
    }
    Music.pause_requested = 0;
    Music.transition = 1.0f;
    Music.restore_requested = 0;
    Music.state = MUSIC_PLAYBACK_PLAYING;
    Music.requested_track = -1;
}

extern "C" void NuSound3SetStreamVolume(i32 stream, i32 vol);

struct INSTNUGCUTSCENE {
    u8 pad00[0x88];
    u32 flags_88; // 0x88
};

#define NUGCUTSCENE_INST_PLAYING 2

// from lij1 nu2api/numusic/sfx_unk.cpp

typedef struct music_playback_sLb1 {
    // size 0x24
    i16 state;
    u8 pad02[0x2];
    i16 primary_stream; // 0x4
    i16 current_track;  // 0x6
    u8 pad08[0x2];
    i16 queued_track; // 0xa
    u8 pad0c[0xc];
    f32 transition; // 0x18
    u8 pad1c[0x8];
} MUSICPLAYBACKLb1;

extern struct music_playback_s Music;
void FUN_006f2ef0(void);
extern "C" i32 NOMUSIC;
extern "C" i32 NOSOUND;
extern SFX_FILE_INFO *SfxFileTable;
extern f32 MusicVolume;
void lij1_fn_NuSoundUnk0052bb70(int which, int vol);
int FUN_006ada20(int which);
void FUN_006ad990(int, int);
typedef int (*FUN_006ad990_fn)(int which);

void SwapMusic(i32 mode) {
    i32 previous_track;
    i32 track;
    if (NOSOUND != 0 || NOMUSIC != 0) {
        return;
    }
    previous_track = (*(MUSICPLAYBACKLb1 *)&Music).current_track;
    (*(MUSICPLAYBACKLb1 *)&Music).primary_stream = (i16)(1 - (*(MUSICPLAYBACKLb1 *)&Music).primary_stream);
    (*(MUSICPLAYBACKLb1 *)&Music).current_track = (*(MUSICPLAYBACKLb1 *)&Music).queued_track;
    (*(MUSICPLAYBACKLb1 *)&Music).queued_track = (i16)previous_track;
    track = (*(MUSICPLAYBACKLb1 *)&Music).current_track;
    FUN_006ada20((*(MUSICPLAYBACKLb1 *)&Music).primary_stream);
    if (mode == 1) {
        lij1_fn_NuSoundUnk0052bb70((*(MUSICPLAYBACKLb1 *)&Music).primary_stream, (i32)((f32)SfxFileTable[track].index * MusicVolume));
        ((FUN_006ad990_fn)FUN_006ad990)(1 - (*(MUSICPLAYBACKLb1 *)&Music).primary_stream);
        lij1_fn_NuSoundUnk0052bb70(1 - (*(MUSICPLAYBACKLb1 *)&Music).primary_stream, 0);
        (*(MUSICPLAYBACKLb1 *)&Music).transition = 1.0f;
        (*(MUSICPLAYBACKLb1 *)&Music).state = MUSIC_PLAYBACK_PLAYING;
    } else {
        if ((*(MUSICPLAYBACKLb1 *)&Music).state == 5 || (*(MUSICPLAYBACKLb1 *)&Music).state == 6) {
            (*(MUSICPLAYBACKLb1 *)&Music).transition = 1.0f - (*(MUSICPLAYBACKLb1 *)&Music).transition;
        } else {
            (*(MUSICPLAYBACKLb1 *)&Music).transition = 0.0f;
        }
        lij1_fn_NuSoundUnk0052bb70((*(MUSICPLAYBACKLb1 *)&Music).primary_stream,
                                   (i32)((f32)SfxFileTable[track].index * (*(MUSICPLAYBACKLb1 *)&Music).transition));
        (*(MUSICPLAYBACKLb1 *)&Music).state = mode == 3 ? 6 : 5;
    }
    FUN_006f2ef0();
}

void SoundUpdate(f32 frame_time) {
    if (Music.update_delay != 0 || frame_time == 0.0f) {
        return;
    }
    switch (Music.state) {
        case MUSIC_PLAYBACK_CROSSFADE_START:
        case MUSIC_PLAYBACK_CROSSFADE_FAST_START:
            if (NuSoundGetStereoStreamStatus(Music.primary_stream) != 2) {
                Music.state = MUSIC_PLAYBACK_CROSSFADE;
            }
            break;
        case MUSIC_PLAYBACK_SWAP_FADE:
        case MUSIC_PLAYBACK_SWAP_FADE_FAST:
        case MUSIC_PLAYBACK_CROSSFADE:
        case MUSIC_PLAYBACK_CROSSFADE_FAST:
            if (Music.state == MUSIC_PLAYBACK_CROSSFADE_FAST || Music.state == MUSIC_PLAYBACK_SWAP_FADE_FAST) {
                Music.transition = frame_time + frame_time + Music.transition;
            } else {
                Music.transition = frame_time * 0.2f + Music.transition;
            }
            if (Music.transition >= 1.0f) {
                Music.transition = 1.0f;
                if (Music.state == MUSIC_PLAYBACK_SWAP_FADE || Music.state == MUSIC_PLAYBACK_SWAP_FADE_FAST) {
                    ((NuSound3PauseStereoStream_fn)NuSound3PauseStereoStream)(1 - Music.primary_stream);
                } else {
                    ((FUN_006adb90_fn)FUN_006adb90)(1 - Music.primary_stream);
                }
                Music.state = MUSIC_PLAYBACK_PLAYING;
                Music.transition_frames = 0;
            }
            if (Music.current_track != -1) {
                NuSound3SetStreamVolume(Music.primary_stream,
                                        (i32)((f32)SfxFileTable[Music.current_track].index * Music.transition * MusicVolume));
            }
            if (Music.queued_track != -1) {
                NuSound3SetStreamVolume(1 - Music.primary_stream,
                                        (i32)((f32)SfxFileTable[Music.queued_track].index * (1.0f - Music.transition) * MusicVolume));
            }
            break;
        case MUSIC_PLAYBACK_DUAL_STREAM:
        case MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP:
        case MUSIC_PLAYBACK_DUAL_STREAM_PENDING:
            if ((Music.track_data != NULL && (((INSTNUGCUTSCENE *)Music.track_data)->flags_88 & NUGCUTSCENE_INST_PLAYING) != 0) ||
                NuSoundGetStereoStreamStatus(1 - Music.primary_stream) == 2) {
                Music.resume_frames = 0;
            } else {
                if (Music.resume_frames < 0x40) {
                    Music.resume_frames++;
                }
                if (Music.resume_frames > 8 && Music.current_track != -1 && Music.state != MUSIC_PLAYBACK_DUAL_STREAM_PENDING &&
                    NuSoundGetStereoStreamStatus(Music.primary_stream) != 2 && Music.pause_requested == 0) {
                    if (Music.state == MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP) {
                        Music.state = MUSIC_PLAYBACK_STOPPED;
                        ((FUN_006adb90_fn)FUN_006adb90)(1 - Music.primary_stream);
                        ((FUN_006adb90_fn)FUN_006adb90)(Music.primary_stream);
                    } else {
                        Music.state = MUSIC_PLAYBACK_PLAYING;
                        ((FUN_006adb90_fn)FUN_006adb90)(1 - Music.primary_stream);
                        NuSound3ResumeStereoStream(Music.primary_stream);
                    }
                    Music.transition = 1.0f;
                    NuSound3SetStreamVolume(Music.primary_stream, (i32)((f32)SfxFileTable[Music.current_track].index * MusicVolume));
                    FUN_006f2ef0();
                    Music.transition_frames = 0;
                    Music.requested_track = -1;
                }
            }
            if (NuSoundGetStereoStreamStatus(Music.secondary_stream) != 2) {
                if (Music.transition_frames < 0x80) {
                    Music.transition_frames++;
                }
                if (Music.transition_frames > 0x40 && Music.pause_requested != 0) {
                    MusicPreSeek(Music.requested_track);
                }
            }
            break;
        case MUSIC_PLAYBACK_PLAYING:
            if (NuSoundGetStereoStreamStatus(Music.secondary_stream) != 2) {
                if (Music.transition_frames < 0x80) {
                    Music.transition_frames++;
                }
                if (Music.transition_frames > 0x40 && Music.pause_requested != 0) {
                    MusicPreSeek(Music.requested_track);
                }
                if (Music.transition_frames > 0x18 && Music.restore_requested != 0) {
                    RestoreGameMusic();
                    Music.restore_requested = 0;
                }
            }
            break;
    }
}
