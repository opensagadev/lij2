// from lb1 batman/text_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdio.h>
#include <string.h>

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct nuvec_s;
typedef struct nuvec_s NUVEC;

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

void FUN_00411e80(i32 sound) {
    switch (sound) {
        case 6:
            GameAudio_PlaySfx(0x47, NULL, 0, 0);
            break;
        case 0:
            GameAudio_PlaySfx(0x46, NULL, 0, 0);
            break;
        case 1:
        case 2:
            GameAudio_PlaySfx(0x45, NULL, 0, 0);
            break;
        case 3:
        case 4:
        case 5:
            GameAudio_PlaySfx(0x44, NULL, 0, 0);
            break;
    }
}
