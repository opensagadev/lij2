// from lij1 legogame/powerup_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

struct nuvec_s;

struct WORLDINFO_s {
    u8 pad00[0x130];
    struct AREADATA_s *area; // 0x130
    u8 pad134[0x4];
    void *p138; // 0x138
    u8 pad13c[0x528c];
};

extern "C" WORLDINFO_s *WORLD;
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
extern f32 FRAMETIME;

struct Unk489f20Tbl {
    u8 pad00[0x8];
    i32 *ids; // 0x8
};

typedef struct AREADATA_s {
    u8 pad00[0xc0];
    u32 flags; // 0xc0
    u8 padc4[0x4];
    u8 index; // 0xc8
    u8 padc9[0x37];
} AREADATA;

extern f32 g_unk00ecdb1c;
void AddVariableShotDebrisEffect(i32 effect, NUVEC *position, i32 count, i16 z_rotation, i16 y_rotation);

void FUN_008bb3e0(i32 index, nuvec_s *position) {
    i32 effect = ((Unk489f20Tbl *)WORLD->p138)->ids[index * 5];
    i32 count;
    if (effect == -1) {
        return;
    }
    count = ParticlesPerSecond(WORLD->area != NULL && (WORLD->area->flags & 0x104) == 4 ? g_unk00ecdb1c * 0.5 : g_unk00ecdb1c, FRAMETIME);
    if (count > 0) {
        AddVariableShotDebrisEffect(effect, position, count, 0, 0);
    }
}
