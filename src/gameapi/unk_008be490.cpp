// from lij1 legogame/powerup_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>

typedef struct nuvec_s {
    f32 x; // 0x0
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

static f32 NuFdiv(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) {
        return 0.0f;
    }
    return a / b;
}

struct nuvec_s;

struct GameObject_s {
    u8 pad00[0x80];
    nuvec_s v80; // 0x80
    u8 pad8c[0x15bc];
};

struct PART_s {
    u8 pad00[0x30];
    nuvec_s pos; // 0x30
    u8 pad3c[0x44];
    nuvec_s v80; // 0x80
    u8 pad8c[0xd0];
    u32 flags148; // 0x15c
    u8 pad160[0x84];
    void (*stop_callback)(struct PART_s *part); // 0x1e4
    u8 pad1e8[0x7c];
};

extern f32 FRAMETIME;

extern "C" GameObject_s *FindNearestGameObject(nuvec_s *position, GameObject_s *exclude, u32 required_flags, f32 radius, f32 extra_radius,
                                               i32 animation, i32 character_id, i32 player_index, f32 *distance_squared,
                                               i32 horizontal_only, i32 (*filter)(GameObject_s *));

f32 SeekValF(f32 current, f32 target, f32 rate);

void FUN_008be490(PART_s *part, f32 timestep) {
    f32 gain;
    if (*(f32 *)((char *)part + 0x104) == 0.0f) {
        gain = 0.0f;
    } else {
        gain = 1.0f - NuFdiv(*(f32 *)((char *)part + 0xfc), *(f32 *)((char *)part + 0x104));
    }
    if (gain <= 0.0f) {
        part->flags148 |= 2;
        if (part->stop_callback != NULL) {
            part->stop_callback(part);
        }
        return;
    }
    GameObject_s *object = FindNearestGameObject(&part->pos, NULL, 0, 0.0f, 0.0f, -1, -1, 99, NULL, 0, NULL);
    if (object != NULL) {
        f32 target = (f32)((f64)(*(f32 *)((char *)object + 0x1ff4) - part->pos.y) * 3.0);
        part->v80.y = SeekValF(part->v80.y, target, 3.0f);
    }
    part->pos.x += part->v80.x * gain * FRAMETIME;
    part->pos.y += part->v80.y * gain * FRAMETIME;
    part->pos.z += part->v80.z * gain * FRAMETIME;
}

struct PART_s;
