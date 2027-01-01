// from lij1 nu2api/numusic/sfx_unk.cpp

#include "../../nu2api/nucore/common.h"

typedef struct music_playback_s {
    // size 0x24
    i16 state;
    u8 pad02[0x2];
    i16 primary_stream; // 0x4
    u8 pad06[0x1e];
} MUSICPLAYBACK;

extern MUSICPLAYBACK Music;
extern "C" i32 NOMUSIC;
extern "C" i32 NOSOUND;
#define MUSIC_PLAYBACK_DUAL_STREAM_PENDING 13
#define MUSIC_PLAYBACK_DUAL_STREAM 11
extern i32 PCStereoChannel1B;

int NuSound3PauseStereoStream(int);
typedef void (*NuSound3PauseStereoStream_fn)(i32 index);

void NuSound3CancelCheckStereo(void);

void PauseGameCut(void) {
    struct music_playback_s *music;
    if (NOMUSIC != 0 || NOSOUND != 0 || PCStereoChannel1B == -1) {
        return;
    }

    music = &Music;
    if (music->state != MUSIC_PLAYBACK_DUAL_STREAM && music->state != MUSIC_PLAYBACK_DUAL_STREAM_PENDING) {
        return;
    }
    NuSound3CancelCheckStereo();
    ((NuSound3PauseStereoStream_fn)NuSound3PauseStereoStream)(1 - music->primary_stream);
}

extern int PCStereoChannel1B;
