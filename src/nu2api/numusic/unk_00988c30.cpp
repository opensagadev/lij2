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

int FUN_006ada20(int);
typedef void (*FUN_006ada20_fn)(i32 index);

extern i32 PCStereoChannel1B;

void RestoreGameCut(void) {
    MUSICPLAYBACK *music = &Music;

    if (NOMUSIC != 0 && NOSOUND != 0) {
        return;
    }
    if (PCStereoChannel1B == -1) {
        return;
    }
    if (music->state != MUSIC_PLAYBACK_DUAL_STREAM && music->state != MUSIC_PLAYBACK_DUAL_STREAM_PENDING) {
        return;
    }
    ((FUN_006ada20_fn)FUN_006ada20)(1 - music->primary_stream);
}

extern int PCStereoChannel1B;
