// from lij1 gameapi/cheats_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
struct GameObject_s;
int qrand(void);

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct nuvec_s;
extern i32 ONEPLAYERPOWERUPS;
extern f32 Cheat_PowerUpTime;
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
extern f32 FRAMETIME;
void ConstantRumble(GameObject_s *object, f32 a, f32 b);

void Cheats_UpdatePowerUp005dc950(void) {
    if (ONEPLAYERPOWERUPS == 0 && Cheat_PowerUpTime > 0.0f) {
        Cheat_PowerUpTime -= FRAMETIME;
        if (Cheat_PowerUpTime <= 0.0f) {
            GameAudio_PlaySfx(0x7c, 0, 0, 0);
        } else {
            GameAudio_PlaySfx(0x7b, 0, 0, 0);
            ConstantRumble(0, qrand() * 0.000015259022f * 0.5f, 0.0f);
        }
    }
}
