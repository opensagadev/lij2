// from lij1 gameapi/unk_0060d480.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stddef.h>
typedef struct numtx_s NUMTX;

static f32 FUN_00793f00(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

typedef struct nuvec_s {
    f32 x; // 0x0
    f32 y; // 0x4
    f32 z; // 0x8
} NUVEC;

struct nuvec_s;

struct GameObject_s {
    u8 pad00[0x80];
    nuvec_s v80; // 0x80
    u8 pad8c[0xec];
    // GameObjectOrigin: v80 -/+ radius and height, then the three points below
    nuvec_s collision_min;
    nuvec_s collision_max; // 0x184
    u8 pad190[0x50];
    f32 height; // 0x1e0
    u8 pad1e4[0x1464];
};

typedef struct tag_transfer_s {
    // size 0x38
    GameObject_s *source;
    NUVEC previous[3];      // 0x4
    f32 height_fraction[3]; // 0x28
    f32 elapsed;            // 0x34
    u8 pad38[0x8];
} TAG_TRANSFER;

extern TAG_TRANSFER Tag_Transfer[2];
#define Tag_TransferResetTimer 0.5f
extern "C" char *Player[];
struct GameObject_s;

static void TagGetPoint(GameObject_s *object, nuvec_s *point, f32 height) {
    f32 lower;
    point->x = object->v80.x;
    point->z = object->v80.z;
    lower = object->collision_min.y;
    point->y = lower + (object->collision_max.y - lower) * height;
}

void AddVariableShotDebrisEffectTimed1(i32 effect, NUVEC *position, i32 count, f32 time, i16 z_rotation, i16 y_rotation,
                                       NUMTX *particle_orientation);

extern f32 FRAMETIME;

static inline void TagGetPoint(char *obj, NUVEC *out, f32 fraction) {
    out->x = *(f32 *)(obj + 0x1ff0);
    out->z = *(f32 *)(obj + 0x1ff8);
    f32 bottom = *(f32 *)(obj + 0x24);
    out->y = (*(f32 *)(obj + 0x30) - bottom) * fraction + bottom;
}

void FUN_00796830(i32 effect0, i32 effect1, i32 count) {
    f32 phase;
    TAG_TRANSFER *transfer = Tag_Transfer;
    for (i32 player = 0; player < 2; ++player, ++transfer) {
        if (Player[player] == 0) {
            transfer->elapsed = Tag_TransferResetTimer;
            continue;
        }
        if (!(transfer->elapsed < Tag_TransferResetTimer)) {
            continue;
        }
        f64 t = transfer->elapsed + FRAMETIME;
        phase = t;
        transfer->elapsed = t;
        if (phase > Tag_TransferResetTimer) {
            transfer->elapsed = Tag_TransferResetTimer;
            continue;
        }
        phase = phase + phase;
        for (i32 particle = 0; particle < 3; ++particle) {
            NUVEC from;
            NUVEC to;
            TagGetPoint((char *)transfer->source, &from, transfer->height_fraction[particle]);
            TagGetPoint(Player[player], &to, transfer->height_fraction[particle]);
            if (particle == 1) {
                phase = FUN_00793f00((i32)(phase * 16384.0));
            } else if (particle == 2) {
                phase = 1.0f - FUN_00793f00((i32)(phase * 16384.0 + 16384.0));
            }
            to.x = from.x + (to.x - from.x) * phase;
            to.y = from.y + (to.y - from.y) * phase;
            f32 target_z = to.z;
            to.z = from.z + (target_z - from.z) * phase;
            if (particle == 1) {
                to.y += FUN_00793f00((i32)(phase * 65536.0)) * (f64)0.005f;
            } else if (particle == 2) {
                to.y += FUN_00793f00(0x4000 - (i32)(phase * -32768.0)) * (f64)0.01f;
            }
            AddVariableShotDebrisEffectTimed1(player == 0 ? effect0 : effect1, &to, count, FRAMETIME, 0, 0, 0);
            transfer->previous[particle] = to;
        }
    }
}
