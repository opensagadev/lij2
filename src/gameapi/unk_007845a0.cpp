// from lb1 gameapi/unk_0059f140.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>
struct nuvec_s;
typedef struct nuvec_s NUVEC;

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct GAMEAUDIO;
extern struct SfxTableIndy *g_unk00ec5980;

struct GAMEAUDIO {
    u8 pad00[0x8];
    i16 sfx_ids[201]; // 0x8
    u8 pad19a[0xaa];
};

extern GAMEAUDIO GameAudio_Default;
void PlaySfxByIdAndSetVolume(i32 sfx_id, nuvec_s *position, f32 volume);

void GameAudio_Reset() {
    (*(GAMEAUDIO **)&g_unk00ec5980) = &GameAudio_Default;
    memset(&GameAudio_Default, 0, sizeof(GameAudio_Default));
    for (i32 i = 0; i < 201; ++i) {
        GameAudio_Default.sfx_ids[i] = -1;
    }
}

void GameAudio_PlaySfxAndSetVolume(i32 sfx, nuvec_s *position, f32 volume) {
    if ((u32)sfx <= 0x11c) {
        PlaySfxByIdAndSetVolume((*(GAMEAUDIO **)&g_unk00ec5980)->sfx_ids[sfx], position, volume);
    }
}
