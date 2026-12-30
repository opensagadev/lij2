// from lb1 batman/powerup_unk.cpp

#include "../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <string.h>

typedef struct nuvec_s {
    f32 x;
    f32 y;
    f32 z;
} NUVEC;

f32 NuVecMag(NUVEC *v);

typedef struct numtx_s {
    f32 m00;
    f32 m01;
    f32 m02;
    f32 m03;
    f32 m10;
    f32 m11;
    f32 m12;
    f32 m13;
    f32 m20;
    f32 m21;
    f32 m22;
    f32 m23;
    f32 m30;
    f32 m31;
    f32 m32;
    f32 m33;
} NUMTX;

struct numtx_s;
typedef struct numtx_s NUMTX;
struct nuvec_s;
extern i32 g_unk00aca428;

struct PART_s {
    union {
        numtx_s transform; // 0x00

        struct {
            u8 pad0[0x30];
            nuvec_s position; // 0x30
        };
    };

    u8 pad40[0x40];
    nuvec_s velocity; // 0x80
    u8 pad8c[0x1c4];
};

void GameAudio_PlaySfxAndSetVolume(int, struct nuvec_s *, float);
typedef void (*GameAudio_PlaySfxAndSetVolume_fn)(char *name, nuvec_s *pos, f32 volume);

static f32 FUN_008bb920(i32 angle) {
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

static f32 NuCosApprox(i32 angle) {
    return FUN_008bb920(angle + 0x4000);
}

void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
typedef struct numtx_s NUMTX;
typedef struct nuvec_s NUVEC;
extern f32 g_unk0105f770;
static f32 FUN_008bb920(i32 angle);
static f32 NuCosApprox(i32 angle);
extern struct nuvec_s g_unk00f08050;
extern i32 g_unk00aca428, g_unk00aca424, GAMEDEMO;
extern const f64 g_unk00851bb8;
extern i32 GAMEDEMO;

struct CoinPartViewImpact {
    u8 pad00[0x30];
    nuvec_s position; // 0x30
    u8 pad3c[0x44];
    nuvec_s velocity; // 0x80
    u8 pad8c[0xb6];
    i16 part_id; // 0x142
};

void PartImpact_Coin(PART_s *part) {
    CoinPartViewImpact *p = (CoinPartViewImpact *)part;
    if (g_unk0105f770 <= 0.0f) {
        f32 speed = NuVecMag(&p->velocity);
        if (speed > 0.0f) {
            if (speed > 1.5f) {
                speed = 1.5f;
            }
            speed = NuCosApprox(-(i32)((g_unk00851bb8 - speed) / g_unk00851bb8 * -16384.0));
            if (GAMEDEMO != 0) {
                ((GameAudio_PlaySfxAndSetVolume_fn)GameAudio_PlaySfxAndSetVolume)("PickupCoin", &p->position, speed);
                g_unk0105f770 = 0.1f;
            } else if (p->part_id >= 0x96 && p->part_id <= 0x99) {
                ((GameAudio_PlaySfxAndSetVolume_fn)GameAudio_PlaySfxAndSetVolume)("CoinDropS", &p->position, speed);
            } else {
                ((GameAudio_PlaySfxAndSetVolume_fn)GameAudio_PlaySfxAndSetVolume)("CoinDropG", &p->position, speed);
            }
        }
    }
    NuVecAdd(&p->velocity, &g_unk00f08050, &p->velocity);
}

struct PART_s;
