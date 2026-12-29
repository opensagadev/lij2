// from lij1 legogame/powerup_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

f32 NuVecMag(NUVEC *v);

void GameAudio_PlaySfxAndSetVolume(int, struct nuvec_s *, float);
typedef void (*GameAudio_PlaySfxAndSetVolume_fn)(char *name, nuvec_s *pos, f32 volume);

struct nuvec_s;

struct PART_s {
    u8 pad00[0x30];
    nuvec_s pos; // 0x30
    u8 pad3c[0x44];
    nuvec_s v80; // 0x80
    u8 pad8c[0x1c4];
};

extern f32 AreaPickupScale;
struct PART_s;

void PowerUp_ImpactPart(PART_s *part) {
    f32 lo = AreaPickupScale * 0.1f;
    f32 hi = AreaPickupScale * 2.5f;
    f32 mag = NuVecMag(&part->v80);
    f32 vol;
    if (mag >= hi) {
        vol = 1.0f;
    } else {
        if (!(mag >= lo)) {
            return;
        }
        vol = (mag - lo) / (hi - lo);
        if (!(vol > 0.0f)) {
            return;
        }
    }
    ((GameAudio_PlaySfxAndSetVolume_fn)GameAudio_PlaySfxAndSetVolume)("Gungan_BlueOrbBounce", &part->pos, vol);
}
